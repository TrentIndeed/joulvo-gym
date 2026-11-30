"""Compile and execute the actual portable C++ control core, not a Python rewrite.
Uses g++/clang++ or `--zig <zig executable>` when Windows has no C++ compiler.
"""
import argparse, pathlib, shutil, subprocess

root = pathlib.Path(__file__).resolve().parents[1]
parser = argparse.ArgumentParser()
parser.add_argument('--zig', type=pathlib.Path)
args = parser.parse_args()
compiler = [str(args.zig), 'c++'] if args.zig else [shutil.which('g++') or shutil.which('clang++') or 'g++']
# ArduinoJson as PlatformIO installs it for any environment (a first build of v0_bench_esp32s3 or teensy40 puts it there).
found = sorted((root / '.pio' / 'libdeps').glob('*/ArduinoJson/src'))
arduinojson = found[0] if found else root / '.pio/libdeps/teensy40/ArduinoJson/src'
output = root / '.pio' / 'native-tests'
output.mkdir(parents=True, exist_ok=True)
for source in ('main', 'advanced', 'setup', 'bench', 'letgo'):
    exe = output / (source + ('_tests.exe' if __import__('os').name == 'nt' else '_tests'))
    subprocess.run(compiler + ['-std=c++17', '-Wall', '-Wextra'] + (['-DKINETIQ_V0_BENCH', '-O1'] if source in ('bench', 'letgo') else []) + ['-I'+str(root/'include'),
        '-I'+str(arduinojson),
        str(root/'test/native'/f'{source}.cpp'), '-o', str(exe)], check=True)
    subprocess.run([str(exe)], check=True)
