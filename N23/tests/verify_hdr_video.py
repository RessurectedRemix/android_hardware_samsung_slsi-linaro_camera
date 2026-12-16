#!/usr/bin/env python3
# SPDX-License-Identifier: Apache-2.0
"""Check UHD30 HEVC HDR signalling; does not prove sensor dynamic range."""
import argparse
import array
import sys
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


def validate_pq_metadata(side_data):
    """Validate HDR10 mastering-display signalling, not the actual mastering."""
    mastering = [entry for entry in side_data
                 if entry.get('side_data_type') == 'Mastering display metadata']
    if not mastering:
        return ['missing HDR10 mastering-display metadata']
    errors = []
    for entry in mastering:
        try:
            primaries = [tuple(Fraction(entry[f'{color}_{axis}']) for axis in ('x', 'y'))
                         for color in ('red', 'green', 'blue', 'white_point')]
            minimum = Fraction(entry['min_luminance'])
            maximum = Fraction(entry['max_luminance'])
            if any(x <= 0 or y <= 0 or x + y > 1 for x, y in primaries):
                errors.append('invalid mastering-display chromaticity')
            if not 0 <= minimum < maximum <= 10000:
                errors.append('invalid mastering-display luminance')
            # Reject the old Samsung HAL test constants (1/50000 units).
            if primaries == [(Fraction(x, 50000), Fraction(y, 50000))
                             for x, y in ((140, 150), (160, 170), (180, 190), (80, 90))]:
                errors.append('legacy synthetic Samsung HDR metadata')
        except (KeyError, ValueError, TypeError, ZeroDivisionError):
            errors.append('malformed mastering-display metadata')
    return errors


def validate_hdr10plus(frames):
    """Require parsed ST 2094-40 metadata on a decoded video frame."""
    if not any(entry.get('side_data_type') == 'HDR Dynamic Metadata SMPTE2094-40 (HDR10+)'
               for frame in frames for entry in frame.get('side_data_list', [])):
        return ['no HDR10+ dynamic metadata found in sampled frames']
    return []


def validate_cadence(frames):
    """Check presentation timestamps, not just a container average."""
    try:
        times = [Fraction(frame['best_effort_timestamp_time']) for frame in frames]
    except (KeyError, ValueError, TypeError, ZeroDivisionError):
        return ['missing or malformed frame presentation timestamps']
    if len(times) < 30:
        return ['fewer than 30 decoded frames; use a recording of at least 3 seconds']
    gaps = [b - a for a, b in zip(times, times[1:])]
    if any(gap <= 0 or gap > Fraction(1, 20) for gap in gaps):
        return ['non-monotonic timestamps or a frame gap greater than 50 ms']
    rate = Fraction(len(times) - 1) / (times[-1] - times[0])
    if not Fraction(299, 10) <= rate <= Fraction(301, 10):
        return [f'sampled frame cadence is {float(rate):.3f} fps, expected 30 fps']
    return []


def inspect_p010_luma(data, width, height, stride):
    """Inspect raw, pre-encoder little-endian P010 luma, without padding."""
    if width <= 0 or height <= 0 or stride < width * 2 or stride % 2:
        raise ValueError('invalid luma geometry or byte stride')
    if len(data) != stride * height:
        raise ValueError('input must contain exactly one raw luma plane')
    words = array.array('H')
    words.frombytes(data)
    if sys.byteorder != 'little':
        words.byteswap()
    pitch = stride // 2
    samples = (words[y * pitch + x] for y in range(height) for x in range(width))
    padding_bits = 0
    low_precision_bits = 0
    distinct = set()
    for word in samples:
        padding_bits += bool(word & 63)
        low_precision_bits += bool((word >> 6) & 3)
        distinct.add(word >> 6)
    if padding_bits:
        return ['nonzero low six padding bits: input is not correctly packed P010']
    if not low_precision_bits or len(distinct) <= 256:
        return ['sample lacks evidence of greater-than-8-bit luma precision; use a calibrated ramp']
    return []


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
    assert validate_pq_metadata([])
    mastering = dict(side_data_type='Mastering display metadata',
                     red_x='35400/50000', red_y='14600/50000',
                     green_x='8500/50000', green_y='39850/50000',
                     blue_x='6550/50000', blue_y='2300/50000',
                     white_point_x='15635/50000', white_point_y='16450/50000',
                     min_luminance='50/10000', max_luminance='10000000/10000')
    assert not validate_pq_metadata([mastering])
    assert validate_pq_metadata([dict(mastering, max_luminance='0/1')])
    assert validate_pq_metadata([dict(mastering, red_x='0/0')])
    synthetic = dict(mastering, red_x='140/50000', red_y='150/50000',
                     green_x='160/50000', green_y='170/50000',
                     blue_x='180/50000', blue_y='190/50000',
                     white_point_x='80/50000', white_point_y='90/50000')
    assert validate_pq_metadata([synthetic])
    stock = dict(mastering, red_x='34000/50000', red_y='16000/50000',
                 green_x='13250/50000', green_y='34500/50000',
                 blue_x='7500/50000', blue_y='3000/50000')
    assert not validate_pq_metadata([stock])
    assert validate_hdr10plus([])
    assert validate_hdr10plus([{'side_data_list': [mastering]}])
    assert not validate_hdr10plus([{'side_data_list': [
        {'side_data_type': 'HDR Dynamic Metadata SMPTE2094-40 (HDR10+)'}]}])
    frames = [{'best_effort_timestamp_time': str(Fraction(i, 30))}
              for i in range(60)]
    assert not validate_cadence(frames)
    assert validate_cadence(frames[:2])
    assert validate_cadence(frames[:20] + frames[21:])
    assert validate_cadence([dict(f, best_effort_timestamp_time='0') for f in frames])
    ramp = b''.join((value << 6).to_bytes(2, 'little') for value in range(1024))
    assert not inspect_p010_luma(ramp, 1024, 1, 2048)
    assert inspect_p010_luma(b''.join((value << 8).to_bytes(2, 'little')
                                    for value in range(256)), 256, 1, 512)
    assert inspect_p010_luma(b'\x01\x00' * 1024, 1024, 1, 2048)
    print('HDR signalling, mastering metadata, cadence and raw P010 self-tests passed')


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('video', nargs='?')
    parser.add_argument('--profile', choices=('hlg', 'pq', 'hdr10plus'), default='hlg')
    parser.add_argument('--self-test', action='store_true')
    parser.add_argument('--raw-luma', help='one 3840x2160 pre-encoder P010 luma plane')
    parser.add_argument('--raw-stride', type=int, default=7680,
                        help='raw luma byte stride (default: 7680)')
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
    try:
        frames = subprocess.run(['ffprobe', '-v', 'error', '-select_streams', 'v:0',
                                 '-read_intervals', '%+2', '-show_frames', '-of', 'json',
                                 args.video], check=True, capture_output=True, text=True)
        decoded_frames = json.loads(frames.stdout).get('frames', [])
        errors.extend(validate_cadence(decoded_frames))
        if args.profile in ('pq', 'hdr10plus'):
            side_data = list(stream.get('side_data_list', []))
            for frame in decoded_frames:
                side_data.extend(frame.get('side_data_list', []))
            errors.extend(validate_pq_metadata(side_data))
            if args.profile == 'hdr10plus':
                errors.extend(validate_hdr10plus(decoded_frames))
        if args.raw_luma:
            with open(args.raw_luma, 'rb') as raw:
                errors.extend(inspect_p010_luma(raw.read(), 3840, 2160, args.raw_stride))
    except (OSError, subprocess.CalledProcessError, ValueError, TypeError) as exc:
        print(f'Unable to inspect frames or raw luma: {exc}')
        return 2
    print(json.dumps(stream, indent=2))
    for error in errors:
        print(f'FAIL: {error}')
    if errors:
        return 1
    print('PASS: UHD30 HEVC Main 10 and HDR colour signalling')
    if args.raw_luma:
        print('Raw P010 packing and luma precision heuristic passed; not a transfer-function measurement.')
    print('This does not prove native sensor WDR, calibrated transfer, metadata accuracy or image quality.')
    return 0


if __name__ == '__main__':
    raise SystemExit(main())
