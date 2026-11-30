import hmac
import ipaddress
import json
import mimetypes
import secrets
from http.server import BaseHTTPRequestHandler, ThreadingHTTPServer
from pathlib import Path
from urllib.parse import unquote, urlsplit
from .model import ApiError


def loopback(address):
    try:
        return ipaddress.ip_address(address).is_loopback
    except ValueError:
        return False


class Server(ThreadingHTTPServer):
    daemon_threads = True

    def __init__(self, address, service, web=None, token=None):
        if not loopback(address[0]) and not token:
            raise ValueError('LAN binding requires explicit KINETIQ_PAIRING_TOKEN')
        self.service = service
        self.web = Path(web or Path(__file__).parent.parent/'web').resolve()
        self.token = token or secrets.token_urlsafe(32)
        super().__init__(address, Handler)


class Handler(BaseHTTPRequestHandler):
    server_version = 'Joulvo/0.1'

    def log_message(self, fmt, *args):
        # Neither tokens, command bodies nor workout details belong in logs.
        pass

    def _headers(self, status, mime, length):
        self.send_response(status)
        self.send_header('Content-Type', mime)
        self.send_header('Content-Length', str(length))
        self.send_header('Cache-Control', 'no-store')
        self.send_header('X-Content-Type-Options', 'nosniff')
        self.send_header('Referrer-Policy', 'no-referrer')
        self.send_header('Content-Security-Policy', "default-src 'self'; script-src 'self'; style-src 'self'; img-src 'self' data:; connect-src 'self'; frame-ancestors 'none'; base-uri 'self'")
        self.end_headers()

    def _json(self, value, status=200):
        body = json.dumps(value, allow_nan=False, separators=(',', ':')).encode()
        self._headers(status, 'application/json; charset=utf-8', len(body))
        self.wfile.write(body)

    def _origin(self):
        # Host validation prevents DNS rebinding from obtaining a loopback token.
        host = self.headers.get('Host', '')
        try:
            authority = urlsplit('http://'+host)
            expected_port = self.server.server_address[1]
            if authority.port != expected_port:
                raise ApiError('Invalid Host header', 403)
            if loopback(self.server.server_address[0]):
                if authority.hostname not in {'localhost', '127.0.0.1', '::1'}:
                    raise ApiError('Invalid local host', 403)
            elif authority.hostname is None:
                raise ApiError('Invalid Host header', 403)
        except ValueError as exc:
            raise ApiError('Invalid Host header', 403) from exc
        origin = self.headers.get('Origin')
        if origin and origin != 'http://'+host:
            raise ApiError('Cross-origin requests are not allowed', 403)
        if self.headers.get('Sec-Fetch-Site') == 'cross-site':
            raise ApiError('Cross-site requests are not allowed', 403)

    def _auth(self):
        auth = self.headers.get('Authorization', '')
        if not hmac.compare_digest(auth.encode('utf-8'), ('Bearer '+self.server.token).encode('utf-8')):
            raise ApiError('Pair this device before changing controls', 401)

    def do_GET(self):
        try:
            self._origin()
            path = urlsplit(self.path).path
            if path == '/api/bootstrap':
                if not loopback(self.client_address[0]) or not loopback(self.server.server_address[0]):
                    raise ApiError('Enter the configured pairing token on this device', 403)
                self._json({'token': self.server.token})
            elif path == '/api/state':
                self._json(self.server.service.snapshot())
            elif path == '/api/history':
                self._auth()
                self._json(self.server.service.get_history())
            elif path == '/api/plan':
                self._auth()
                self._json(self.server.service.get_plan())
            elif path.startswith('/api/v2/'):
                self._auth()
                self._json(self.server.service.training.get(unquote(path[8:])))
            elif path.startswith('/api/'):
                raise ApiError('Not found', 404)
            else:
                path = unquote(path)
                file = (self.server.web/path.lstrip('/')).resolve()
                if not file.is_relative_to(self.server.web):
                    raise ApiError('Not found', 404)
                if file.is_dir():
                    file /= 'index.html'
                if not file.is_file():
                    raise ApiError('Not found', 404)
                body = file.read_bytes()
                mime = mimetypes.guess_type(file.name)[0] or 'application/octet-stream'
                self._headers(200, mime, len(body))
                self.wfile.write(body)
        except ApiError as exc:
            self._json({'error': str(exc)}, exc.status)
        except (ConnectionError, BrokenPipeError):
            pass
        except Exception:
            self._json({'error': 'Service request failed'}, 500)

    def do_POST(self):
        try:
            self._origin()
            self._auth()
            if self.headers.get_content_type() != 'application/json':
                raise ApiError('Content-Type must be application/json', 415)
            if self.headers.get('Transfer-Encoding'):
                raise ApiError('Chunked request bodies are not supported')
            try:
                size = int(self.headers.get('Content-Length', '-1'))
            except ValueError as exc:
                raise ApiError('Invalid Content-Length') from exc
            maximum = 1048576 if urlsplit(self.path).path.startswith('/api/v2/') else 32768
            if size < 0 or size > maximum:
                raise ApiError(f'Request body must be at most {maximum} bytes', 413)
            self.connection.settimeout(2)
            try:
                body = self.rfile.read(size)
                if len(body) != size:
                    raise ValueError()
                raw = json.loads(body, parse_constant=lambda _: (_ for _ in ()).throw(ValueError()))
            except (ValueError, UnicodeError, TimeoutError) as exc:
                raise ApiError('Invalid JSON body') from exc
            if not isinstance(raw, dict):
                raise ApiError('JSON body must be an object')
            route = urlsplit(self.path).path
            if route.startswith('/api/v2/'):
                self._json(self.server.service.training.post(unquote(route[8:]), raw))
                return
            handlers = {'/api/command': self.server.service.command, '/api/profile': self.server.service.set_profile,
                        '/api/adjust': self.server.service.adjust,
                        '/api/finish': self.server.service.finish, '/api/plan': self.server.service.set_plan,
                        '/api/test-limit': self.server.service.set_test_limit,
                        '/api/home-force': self.server.service.set_home_force}
            if route not in handlers:
                raise ApiError('Not found', 404)
            self._json(handlers[route](raw))
        except ApiError as exc:
            self._json({'error': str(exc)}, exc.status)
        except (ConnectionError, BrokenPipeError):
            pass
        except Exception:
            self._json({'error': 'Service request failed'}, 500)
