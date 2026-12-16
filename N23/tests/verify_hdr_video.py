#!/usr/bin/env python3
# SPDX-License-Identifier: Apache-2.0
"""Check UHD30 HEVC HDR signalling; does not prove sensor dynamic range."""
import argparse
import json
import subprocess
from fractions import Fraction


def validate(stream, transfer):
    expected = {
        'codec_name': 'hevc', 'profile': 'Main 10',
        'width': 3840, 'height': 2160,
        'color_primaries': 'bt2020', 'color_space': 'bt2020nc',
        'color_transfer': transfer, 'color_range': 'tv',
    }
    errors = [f'{key}: {stream.get(key)!r}, expected {value!r}'
              for key, value in expected.items() if stream.get(key) != value]
    if stream.get('pix_fmt') not in ('yuv420p10le', 'yuv420p10be', 'p010le', 'p010be'):
        errors.append('pixel format is not 10-bit 4:2:0')
    try:
        fps = Fraction(stream.get('avg_frame_rate', '0/1'))
    except (ValueError, ZeroDivisionError, TypeError):
        fps = Fraction(0)
    if not Fraction(299, 10) <= fps <= Fraction(301, 10):
        errors.append(f'average frame rate is {float(fps):.3f}, expected 30 fps')
    return errors


def self_test():
    stream = dict(codec_name='hevc', profile='Main 10', width=3840, height=2160,
                  color_primaries='bt2020', color_space='bt2020nc',
                  color_transfer='arib-std-b67', color_range='tv',
                  pix_fmt='yuv420p10le', avg_frame_rate='30000/1001')
    assert not validate(stream, 'arib-std-b67')
    for key, value in [('width', 1920), ('pix_fmt', 'yuv420p'),
                       ('color_transfer', 'bt709'), ('avg_frame_rate', '60/1'),
                       ('avg_frame_rate', '0/0'), ('profile', 'Main')]:
        assert validate(dict(stream, **{key: value}), 'arib-std-b67')
    assert not validate(dict(stream, color_transfer='smpte2084'), 'smpte2084')
    print('HDR signalling self-test passed')


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('video', nargs='?')
    parser.add_argument('--profile', choices=('hlg', 'pq'), default='hlg')
    parser.add_argument('--self-test', action='store_true')
    args = parser.parse_args()
    if args.self_test:
        self_test()
        return 0
    if not args.video:
        parser.error('a video file is required')
    try:
        result = subprocess.run(['ffprobe', '-v', 'error', '-select_streams', 'v:0',
                                 '-show_streams', '-of', 'json', args.video],
                                check=True, capture_output=True, text=True)
        stream = json.loads(result.stdout)['streams'][0]
    except (OSError, subprocess.CalledProcessError, ValueError, KeyError, IndexError) as exc:
        print(f'Unable to inspect video: {exc}')
        return 2
    errors = validate(stream, 'arib-std-b67' if args.profile == 'hlg' else 'smpte2084')
    print(json.dumps(stream, indent=2))
    for error in errors:
        print(f'FAIL: {error}')
    if errors:
        return 1
    print('PASS: UHD30 HEVC Main 10 and HDR colour signalling')
    print('This does not validate sensor WDR, actual sample precision, HDR metadata or image quality.')
    return 0


if __name__ == '__main__':
    raise SystemExit(main())
