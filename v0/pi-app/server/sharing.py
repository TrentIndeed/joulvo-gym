"""Bounded, portable plan sharing. No URL, account or network needed to decode."""
import base64
import json
import zlib
from .model import ApiError

PREFIX='KQ2:'
MAX_JSON=1048576


def encode_plan(envelope):
    raw=json.dumps(envelope,ensure_ascii=False,allow_nan=False,separators=(',',':')).encode()
    if len(raw)>MAX_JSON:raise ApiError('Plan exceeds sharing limit')
    return PREFIX+base64.urlsafe_b64encode(zlib.compress(raw,9)).decode().rstrip('=')


def decode_plan(payload):
    if not isinstance(payload,str) or not payload.startswith(PREFIX) or len(payload)>1400000:
        raise ApiError('Invalid Joulvo QR payload')
    try:
        token=payload[len(PREFIX):]
        binary=base64.b64decode(token+'='*(-len(token)%4),altchars=b'-_',validate=True)
        d=zlib.decompressobj();raw=d.decompress(binary,MAX_JSON+1)
        if len(raw)>MAX_JSON or not d.eof or d.unused_data or d.unconsumed_tail:
            raise ValueError('Oversized or incomplete compressed plan')
        envelope=json.loads(raw,parse_constant=lambda _: (_ for _ in ()).throw(ValueError()))
        if not isinstance(envelope,dict):raise ValueError()
        return envelope
    except (ValueError,UnicodeError,zlib.error,RecursionError) as exc:
        raise ApiError('Invalid or oversized shared plan') from exc


def qr_plan(envelope):
    payload=encode_plan(envelope)
    if len(payload)>1800:
        return dict(payload=payload,svgDataUrl=None,reason='Plan is too large for a reliably sized QR. Use the JSON file or share text.')
    try:
        import qrcode
        from qrcode.image.svg import SvgPathFillImage
    except ImportError:
        return dict(payload=payload,svgDataUrl=None,reason='Install pinned server requirements to enable QR images. Text and JSON sharing remain available.')
    qr=qrcode.QRCode(error_correction=qrcode.constants.ERROR_CORRECT_M,border=4,box_size=8)
    qr.add_data(payload);qr.make(fit=True)
    svg=qr.make_image(image_factory=SvgPathFillImage).to_string()
    return dict(payload=payload,svgDataUrl='data:image/svg+xml;base64,'+base64.b64encode(svg).decode(),reason=None)
