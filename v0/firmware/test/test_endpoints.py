import importlib.util
import json
import pathlib
import tempfile
import unittest

ROOT = pathlib.Path(__file__).resolve().parents[1]
spec = importlib.util.spec_from_file_location('extract_endpoints', ROOT/'tools/extract_endpoints.py')
extractor = importlib.util.module_from_spec(spec)
spec.loader.exec_module(extractor)
FIXTURE = ROOT/'test/fixtures/odrive-pro-0.6.12-1-flat_endpoints.json'

class EndpointTests(unittest.TestCase):
    def test_official_pro_release(self):
        header = extractor.extract(FIXTURE)
        self.assertIn('watchdogEnable=268,watchdogTimeout=267', header)
        self.assertIn('hwProductLine=4,hwVersion=4,hwVariant=58', header)
        self.assertIn('motorThermistorEnable=631', header)

    def test_reject_mismatched_manifest(self):
        raw = json.loads(FIXTURE.read_text())
        for path, value in [('fw_version', '0.6.12'), ('fw_version', '0.6.11'), ('hw_version', 'invalid')]:
            data = dict(raw);data[path] = value
            with tempfile.TemporaryDirectory() as tmp:
                p = pathlib.Path(tmp)/'manifest.json';p.write_text(json.dumps(data))
                with self.assertRaises(ValueError):extractor.extract(p)

    def test_reject_wrong_endpoint_type(self):
        data = json.loads(FIXTURE.read_text())
        data['endpoints']['axis0.config.enable_watchdog']['type'] = 'float'
        with tempfile.TemporaryDirectory() as tmp:
            p = pathlib.Path(tmp)/'manifest.json';p.write_text(json.dumps(data))
            with self.assertRaises(ValueError):extractor.extract(p)

if __name__ == '__main__':unittest.main()
