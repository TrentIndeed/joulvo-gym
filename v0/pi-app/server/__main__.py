import argparse
import os
from pathlib import Path
from .http import Server
from .serial_link import SerialLink
from .service import Service
from .store import Store


def main():
    parser = argparse.ArgumentParser(description='Joulvo APS app service; simulation unless explicitly selected')
    parser.add_argument('--host', default='127.0.0.1')
    parser.add_argument('--port', default=8767, type=int)
    parser.add_argument('--data', default='data/training.sqlite3')
    parser.add_argument('--transport', choices=('simulation', 'serial'), default='simulation')
    parser.add_argument('--serial-port', default=os.environ.get('KINETIQ_SERIAL_PORT'), help='Teensy USB serial device, e.g. /dev/serial/by-id/...')
    args = parser.parse_args()
    if args.transport == 'serial' and not args.serial_port:
        parser.error('--serial-port is required for serial transport')
    token = os.environ.get('KINETIQ_PAIRING_TOKEN')
    if token is not None and len(token) < 24:
        parser.error('KINETIQ_PAIRING_TOKEN must contain at least 24 characters')
    Path(args.data).parent.mkdir(parents=True, exist_ok=True)
    service = Service(Store(args.data), SerialLink(args.serial_port) if args.transport == 'serial' else None)
    try:
        server = Server((args.host, args.port), service, token=token)
        service.start_thread()
        print(f'Joulvo {args.transport}: http://{args.host}:{args.port} (starts disarmed)', flush=True)
        try:
            server.serve_forever()
        except KeyboardInterrupt:
            pass
        finally:
            server.server_close()
    finally:
        service.close()


if __name__ == '__main__':
    main()
