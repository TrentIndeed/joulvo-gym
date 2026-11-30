#pragma once
// Hardware layer for the stand-in board: a Seeed XIAO ESP32-C3 in place of the Teensy 4.0 that died (3.3 V shorted to GND), until a new
// Teensy comes (owner, November 26, 2026). Built only by the v0_bench_xiao_c3 environment; the Teensy builds never include this file.
// Everything here is hardware: the C3's own CAN controller (TWAI) driving the same Waveshare SN65HVD230 board, its USB Serial/JTAG port
// as Serial, and the pins. The control and safety code (control_core.h, commissioning.h, cansimple.h, wire_protocol.h) is the Teensy's,
// unchanged, and main.cpp only swaps these calls in.
#if !defined(ARDUINO_ARCH_ESP32)
#error "hw_esp32c3.h is for the ESP32 stand-in builds only (XIAO ESP32-C3, and since November 26, 2026 the ESP32-S3 board)"
#endif
#if !ARDUINO_USB_CDC_ON_BOOT
#error "Serial must be the USB Serial/JTAG port (ARDUINO_USB_CDC_ON_BOOT=1, the seeed_xiao_esp32c3 board's default)"
#endif
#include <Arduino.h>
#include <ArduinoJson.h>
#include <cstring>
#include "driver/twai.h"
#include "esp_log.h"

namespace hw {
#if CONFIG_IDF_TARGET_ESP32S3
// Pin map (the owner's Hosyond ESP32-S3 N16R8, a copy of Espressif's ESP32-S3-DevKitC-1; owner, November 26, 2026: "switch to esp 32 s3").
// Built by the v0_bench_esp32s3 environment. The CAN pins sit on the header with GND at the top (the antenna end): GND 1st, GPIO1 4th,
// GPIO2 5th, so the CAN board's GND, RX and TX wires run beside each other without crossing. Clear of the strapping pins (0, 3, 45, 46),
// UART0 (43/44, wired to the board's USB-serial chip), the octal PSRAM (35-37) and USB (19/20). TWAI reaches any pin through the GPIO matrix.
constexpr gpio_num_t CAN_TX_PIN=GPIO_NUM_2;  // GND header, 5th from the antenna end -> CAN board TX (the transceiver's D input)
constexpr gpio_num_t CAN_RX_PIN=GPIO_NUM_1;  // GND header, 4th <- CAN board RX (the transceiver's R output)
constexpr uint8_t STOP_LOOP_PIN=6;           // 3V3 header, 6th (GPIO6), INPUT_PULLUP, LOW = closed. Not read by the 10 lb bench program
#else
// Pin map (XIAO ESP32-C3). Clear of the strapping pins (GPIO 2, 8, 9) and of UART0 (D6/D7 = GPIO 21/20). GPIO 4 and 5 are JTAG pads only
// when an eFuse says so; by default JTAG goes over USB, so they are plain pins. TWAI reaches any pin through the GPIO matrix.
constexpr gpio_num_t CAN_TX_PIN=GPIO_NUM_4;  // D2 -> CAN board TX (the transceiver's D input)
constexpr gpio_num_t CAN_RX_PIN=GPIO_NUM_5;  // D3 <- CAN board RX (the transceiver's R output)
constexpr uint8_t STOP_LOOP_PIN=3;           // D1 (GPIO3), INPUT_PULLUP, LOW = closed. Stands in for Teensy pin 2 (commissioning::STOP_LOOP_PIN)
#endif
constexpr size_t SERIAL_RX_BYTES=8192;       // a whole command (the Pi sends at most 4096 bytes, one at a time)
constexpr size_t SERIAL_TX_BYTES=16384;      // about 20 telemetry lines, 0.4 s of a set at 50 a second, so a late read by the Pi drops nothing (was 4096 until Nov 27, 2026); the core's default is 256
}

// The part of FlexCAN_T4's message that main.cpp uses, with the same names.
struct CAN_message_t {
  uint32_t id=0;uint8_t len=0;uint8_t buf[8]={0};
  struct {bool extended=false;bool remote=false;} flags;
};

namespace hw {
// FlexCAN_T4's calls as main.cpp uses them, on the ESP-IDF TWAI driver: classic CAN, 250 kbit/s, normal mode (it acknowledges), every
// frame accepted, standard 11-bit IDs and remote (RTR) frames as CANsimple uses them.
// write() is 1 when the frame was taken for sending, -1 when there is no room. 8 frames can wait (the controller's buffer and a queue of 7),
// as the Teensy's 8 transmit mailboxes, so main.cpp's one-question-at-a-time pacing means the same here. read() is 1 with a frame, 0 without.
// Bus-off recovers by itself, as FlexCAN does (the TWAI driver drops the frames still waiting when it recovers).
class TwaiCan {
 public:
  void begin(){}
  bool setBaudRate(uint32_t bitrate){
    if(running_||bitrate!=250000)return false;  // only the trainer's 250 kbit/s is set up
    const twai_timing_config_t timing=TWAI_TIMING_CONFIG_250KBITS();  // 80 MHz / 16, 20 quanta, sampled at 80 %
    twai_general_config_t general=TWAI_GENERAL_CONFIG_DEFAULT(CAN_TX_PIN,CAN_RX_PIN,TWAI_MODE_NORMAL);
    general.tx_queue_len=7;general.rx_queue_len=64;
    const twai_filter_config_t filter=TWAI_FILTER_CONFIG_ACCEPT_ALL();
    running_=twai_driver_install(&general,&timing,&filter)==ESP_OK&&twai_start()==ESP_OK;
    return running_;
  }
  void enableFIFO(){}                            // the TWAI driver has its own receive queue
  int write(const CAN_message_t& m){
    if(!running_)return -1;                      // never started: every send fails, so arming fails with can_tx
    twai_message_t t;memset(&t,0,sizeof t);
    t.identifier=m.id;t.extd=m.flags.extended;t.rtr=m.flags.remote;t.data_length_code=m.len>8?8:m.len;
    if(!m.flags.remote)memcpy(t.data,m.buf,t.data_length_code);
    return twai_transmit(&t,0)==ESP_OK?1:-1;     // 0 ticks: never waits
  }
  int read(CAN_message_t& m){
    if(!running_)return 0;
    keepRunning();
    twai_message_t t;
    if(twai_receive(&t,0)!=ESP_OK)return 0;
    m.id=t.identifier;m.flags.extended=t.extd;m.flags.remote=t.rtr;m.len=t.data_length_code;  // decode() refuses anything over 8
    memset(m.buf,0,sizeof m.buf);if(!t.rtr)memcpy(m.buf,t.data,t.data_length_code>8?8:t.data_length_code);
    return 1;
  }
 private:
  void keepRunning(){
    const uint32_t now=millis();if(uint32_t(now-checkedAt_)<10)return;checkedAt_=now;
    twai_status_info_t s;if(twai_get_status_info(&s)!=ESP_OK)return;
    if(s.state==TWAI_STATE_BUS_OFF)twai_initiate_recovery();  // waits for 128 x 11 recessive bits, then stops
    else if(s.state==TWAI_STATE_STOPPED)twai_start();         // recovered: start again
  }
  bool running_=false;uint32_t checkedAt_=0;
};

// main.cpp's emit() on this board: a line goes out whole, or not at all, and nothing waits for the host. The USB Serial/JTAG driver
// takes one write per line (one semaphore and one interrupt kick) rather than one per character.
// reserve: room left free after this line. Telemetry leaves ACK_RESERVE free so a command's reply always fits even when the Pi reads late
// (Nov 27, 2026: a dropped reply made the Pi call the link dead in the middle of a set, and the pull went to 0).
constexpr size_t ACK_RESERVE=512;
inline void emitLine(const JsonDocument& doc,size_t length,size_t reserve=0){
  static char line[SERIAL_TX_BYTES];
  if(length+1>sizeof line)return;                        // longer than the Pi accepts anyway
  if(Serial&&Serial.availableForWrite()>=int(length+1+reserve)){
    const size_t n=serializeJson(doc,line,sizeof line);line[n]='\n';
    Serial.write(reinterpret_cast<const uint8_t*>(line),n+1);
  }
}

inline void beginSerial(){
  esp_log_level_set("*",ESP_LOG_NONE);           // no ESP-IDF log text in the middle of a JSON line: the Pi drops the link on any bad line
  Serial.setDebugOutput(false);                  // nor ROM printf (the core's own error messages) into the same port
  Serial.setRxBufferSize(SERIAL_RX_BYTES);       // before begin(), which keeps sizes already set
  Serial.setTxBufferSize(SERIAL_TX_BYTES);
  Serial.begin(115200);                          // USB Serial/JTAG ignores the rate; never waits for a host
}
}
