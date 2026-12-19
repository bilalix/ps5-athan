#!/usr/bin/env python3
"""Explicit one-shot probe sender. Destination and raw output remain local."""
import argparse
import datetime
import hashlib
import json
from pathlib import Path
import re
import socket
import time
from zoneinfo import ZoneInfo

CONNECT_TIMEOUT = 5
SEND_TIMEOUT = 15
RECEIVE_TIMEOUT = 12
DIAG_FIELDS = ('h', 's0', 'r0', 'v0', 'g', 's1', 'r1', 'v1', 'ch', 'out', 'close', 'frames')
DIAG_PROTOCOL = rb'ATHAN_AUDIO_DIAG pid=\d+ init=-?\d+ uinit=-?\d+ lookup=-?\d+'
for label in ('main', 'bgm', 'user'):
    for field in DIAG_FIELDS:
        DIAG_PROTOCOL += (' ' + label + '_' + field + r'=-?\d+').encode('ascii')
FOCUS_PROTOCOL = rb'ATHAN_AUDIO_FOCUS pid=\d+ init=-?\d+ focusrc=-?\d+ available=[01] handle=-?\d+ gain=-?\d+ s0=-?\d+ r0=\d+ attach=-?\d+ s1=-?\d+ r1=\d+ close=-?\d+'
PROTOCOL = re.compile(rb'(?:ATHAN_C02(?: START pid=\d+ duration=180|_OBSERVER pid=\d+ state=(?:ABSENT|PRESENT|ZOMBIE|INVALID_RESPONSE|ERROR errno=\d+))|ATHAN_AUDIO pid=\d+ init=-?\d+ handle=-?\d+ output=-?\d+ close=-?\d+ frames=\d+|' + DIAG_PROTOCOL + rb'|' + FOCUS_PROTOCOL + rb'|ATHAN_TOAST rc=-?[0-9]+|ATHAN_TOAST_BATCH a=-?[0-9]+ b=-?[0-9]+|ATHAN_SCHEDULE (?:ARMED pid=\d+ run=\d+ delay=60|ERROR (?:signal|clock|log))|ADHAN_(?:INSTALL|SHORTCUT) result=-?[0-9]+|ADHAN_STORAGE (?:read|write) (?:ok revision=2|error=(?:directory_mode|open_settings|settings_mode_or_size|read_settings|close_settings|wrong_settings|create_file|write_file|sync_file|close_file|rename_settings|sync_directory|path_exists|mkdir|open_directory|close_directory))|ATHAN_HTTP (?:READY pid=\d+ port=(?:8080|18080|18081) duration=(?:0|180)|ERROR (?:listen|random|startup|storage|(?:socket|bind|listen|storage_open|storage_stat|storage_mode|storage_load) errno=\d+)))')


def load_payload(root, manifest_name):
    manifest_path = (root / manifest_name).resolve()
    if not manifest_path.is_relative_to(root / 'build'):
        raise ValueError('Manifest must be a local build output')
    manifest = json.loads(manifest_path.read_text())
    artifact = (root / manifest['artifact']).resolve()
    if not artifact.is_relative_to(root / 'build'):
        raise ValueError('Artifact must be a local build output')
    data = artifact.read_bytes()
    if data[:4] != b'\x7fELF' or hashlib.sha256(data).hexdigest() != manifest['artifact_sha256']:
        raise ValueError('ELF integrity check failed')
    for name, expected in manifest['inputs_sha256'].items():
        path = (root / name).resolve()
        if not path.is_relative_to(root) or hashlib.sha256(path.read_bytes()).hexdigest() != expected:
            raise ValueError('Build input changed: rebuild before sending')
    return manifest, data


def send_probe(root, manifest_name, attempt, connect=socket.create_connection):
    root = Path(root).resolve()
    if not re.fullmatch(r'[a-z0-9-]{1,64}', attempt):
        raise ValueError('Invalid attempt identifier')
    manifest, data = load_payload(root, manifest_name)
    private = root / '.local/private'
    config = json.loads((private / 'console.json').read_text())
    result = {
        'attempt': attempt,
        'started_at': datetime.datetime.now(ZoneInfo('Europe/London')).isoformat(),
        'artifact_sha256': manifest['artifact_sha256'],
        'artifact_size_bytes': len(data),
        'connected': False, 'sendall_completed': False,
        'bytes_queued_to_socket': 0, 'stage': 'connect',
        'connect_timeout_seconds': CONNECT_TIMEOUT,
        'send_total_timeout_seconds': SEND_TIMEOUT,
        'receive_total_timeout_seconds': RECEIVE_TIMEOUT,
        'receive_eof': False, 'protocol_lines': [],
    }
    record = private / (attempt + '.json')
    # Exclusive marker prevents a duplicate attempt; never retry automatically.
    with record.open('x') as stream:
        json.dump(result, stream, indent=2)
    record.chmod(0o600)
    raw = bytearray()
    started = time.monotonic()
    stage_started = started
    try:
        with connect((config['host'], config['loader_port']), timeout=CONNECT_TIMEOUT) as sock:
            result['connected'] = True
            result['connect_elapsed_seconds'] = round(time.monotonic() - started, 3)
            result['stage'] = 'send'
            stage_started = time.monotonic()
            deadline = stage_started + SEND_TIMEOUT
            while result['bytes_queued_to_socket'] < len(data):
                remaining = deadline - time.monotonic()
                if remaining <= 0:
                    raise TimeoutError('Send deadline reached')
                sock.settimeout(remaining)
                offset = result['bytes_queued_to_socket']
                sent = sock.send(data[offset:offset + 16384])
                if sent == 0:
                    raise ConnectionError('Socket closed during send')
                result['bytes_queued_to_socket'] += sent
            result['send_elapsed_seconds'] = round(time.monotonic() - stage_started, 3)
            result['sendall_completed'] = True  # Backward-compatible name; now a counted send loop.
            result['stage'] = 'half-close'
            sock.shutdown(socket.SHUT_WR)
            result['stage'] = 'receive'
            stage_started = time.monotonic()
            deadline = stage_started + RECEIVE_TIMEOUT
            while len(raw) < 32768:
                remaining = deadline - time.monotonic()
                if remaining <= 0:
                    raise TimeoutError('Receive deadline reached')
                sock.settimeout(remaining)
                chunk = sock.recv(min(4096, 32768 - len(raw)))
                if not chunk:
                    result['receive_eof'] = True
                    break
                raw.extend(chunk)
                matches = [line for line in raw.split(b'\n')[:-1] if PROTOCOL.fullmatch(line.rstrip(b'\r'))]
                if matches:
                    result['protocol_lines'] = [line.rstrip(b'\r').decode('ascii') for line in matches]
                    break
            result['receive_elapsed_seconds'] = round(time.monotonic() - stage_started, 3)
            result['stage'] = 'finished'
    except OSError as exc:
        result['socket_error_type'] = type(exc).__name__
        result['socket_errno'] = exc.errno
        result['failed_stage_elapsed_seconds'] = round(time.monotonic() - stage_started, 3)
        # No exception text: it can contain the private destination.
    finally:
        result['elapsed_seconds'] = round(time.monotonic() - started, 3)
        result['receive_bytes'] = len(raw)
        result['sender_closed_at'] = datetime.datetime.now(ZoneInfo('Europe/London')).isoformat()
        response = private / (attempt + '-response.bin')
        response.write_bytes(raw)
        response.chmod(0o600)
        record.write_text(json.dumps(result, indent=2) + '\n')
    return result


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--manifest', required=True)
    parser.add_argument('--attempt', required=True)
    args = parser.parse_args()
    root = Path(__file__).resolve().parents[1]
    try:
        result = send_probe(root, args.manifest, args.attempt)
    except (ValueError, FileExistsError) as exc:
        parser.error('Attempt already exists' if isinstance(exc, FileExistsError) else str(exc))
    print(json.dumps(result, indent=2))


if __name__ == '__main__':
    main()
