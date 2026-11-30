"""Generate read-only watchdog endpoints from an official 0.6.12-1 device manifest.

This edits one header, never connects to or writes the motor controller.
"""
import argparse, hashlib, json, pathlib

def extract(path):
    raw = path.read_bytes()
    data = json.loads(raw)
    if data['fw_version'] != '0.6.12-1':
        raise ValueError('Firmware must match the pinned released 0.6.12-1 exactly')
    hw = [int(n) for n in data['hw_version'].split('.')]
    if len(hw) != 3 or not all(0 <= n <= 255 for n in hw) or hw[0] == 0:
        raise ValueError('Invalid hardware identity')
    endpoints = data['endpoints']
    ids = []
    for name, kind in [('axis0.config.enable_watchdog', 'bool'), ('axis0.config.watchdog_timeout', 'float'),
                       ('axis0.motor.motor_thermistor.config.enabled', 'bool'),
                       ('axis0.config.torque_soft_max', 'float'), ('axis0.config.torque_soft_min', 'float')]:
        endpoint = endpoints[name]
        if endpoint['type'] != kind or not 0 < endpoint['id'] < 65536:
            raise ValueError('Unexpected watchdog endpoint type or ID')
        ids.append(endpoint['id'])
    if len(set(ids)) != len(ids):
        raise ValueError('Duplicate endpoint IDs')
    return ('#pragma once\n// Generated from official manifest SHA256 ' + hashlib.sha256(raw).hexdigest() +
        '\nnamespace odrive_endpoints {\n' +
        f'constexpr unsigned short watchdogEnable={ids[0]},watchdogTimeout={ids[1]},motorThermistorEnable={ids[2]};\n' +
        f'constexpr unsigned short torqueMax={ids[3]},torqueMin={ids[4]};\n' +
        f'constexpr unsigned char hwProductLine={hw[0]},hwVersion={hw[1]},hwVariant={hw[2]};\n}}\n')

if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('manifest', type=pathlib.Path)
    parser.add_argument('--output', type=pathlib.Path, default=pathlib.Path(__file__).resolve().parents[1]/'include/odrive_endpoints.h')
    args = parser.parse_args()
    args.output.write_text(extract(args.manifest), encoding='utf-8')
    print('Generated watchdog readback identities; hardware commissioning remains disabled.')
