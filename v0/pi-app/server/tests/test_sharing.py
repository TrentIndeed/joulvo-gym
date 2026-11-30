import base64
import unittest
import zlib
from server.sharing import encode_plan,decode_plan,qr_plan
from server.model import ApiError

class SharingTests(unittest.TestCase):
    def test_unicode_plan_roundtrip_and_real_qr(self):
        plan={'schemaVersion':2,'kind':'kinetiq-plan','plan':{'id':'a','name':'Tirage • 腕','rounds':1,'exercises':[]}}
        self.assertEqual(decode_plan(encode_plan(plan)),plan)
        result=qr_plan(plan)
        self.assertTrue(result['svgDataUrl'].startswith('data:image/svg+xml;base64,'))

    def test_rejects_invalid_and_decompression_bomb(self):
        bomb='KQ2:'+base64.urlsafe_b64encode(zlib.compress(b'x'*1100000)).decode()
        for payload in ['not-a-plan','KQ2:!!!!',bomb]:
            with self.assertRaises(ApiError):decode_plan(payload)

    def test_rejects_nan_and_appended_compressed_data(self):
        for raw in [b'{"x":NaN}',b'null']:
            with self.assertRaises(ApiError):decode_plan('KQ2:'+base64.urlsafe_b64encode(zlib.compress(raw)).decode())

if __name__=='__main__':unittest.main()
