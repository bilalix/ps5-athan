"""Sender regressions use isolated files/fake sockets; never access a console."""
import hashlib
import importlib.util
import json
from pathlib import Path
import socket
import tempfile
import unittest

spec = importlib.util.spec_from_file_location('probe_sender', Path(__file__).resolve().parents[1] / 'tools/send-probe.py')
sender = importlib.util.module_from_spec(spec)
spec.loader.exec_module(sender)


class FakeSocket:
    def __init__(self, reply=b'ATHAN_C02_OBSERVER pid=106 state=ABSENT\n', fail_send=False, short_writes=False):
        self.reply, self.fail_send, self.short_writes = reply, fail_send, short_writes
        self.data = bytearray()
        self.half_closed = False
        self.closed = False

    def __enter__(self): return self
    def __exit__(self, *args): self.closed = True
    def settimeout(self, timeout): assert timeout > 0
    def send(self, data):
        if self.fail_send and self.data: raise socket.timeout('private endpoint must not appear in results')
        count = min(997, len(data)) if self.short_writes else len(data)
        self.data.extend(data[:count])
        return count
    def shutdown(self, how):
        assert how == socket.SHUT_WR
        self.half_closed = True
    def recv(self, size):
        assert self.half_closed
        chunk, self.reply = self.reply[:size], self.reply[size:]
        return chunk


class SenderTests(unittest.TestCase):
    def setUp(self):
        self.temp = tempfile.TemporaryDirectory()
        self.addCleanup(self.temp.cleanup)
        self.root = Path(self.temp.name)
        (self.root / 'build').mkdir()
        (self.root / '.local/private').mkdir(parents=True)
        (self.root / '.local/private/console.json').write_text(json.dumps({'host': 'console.invalid', 'loader_port': 9021}))
        self.data = b'\x7fELF' + b'x' * 50000
        (self.root / 'build/probe.elf').write_bytes(self.data)
        self.manifest = {'artifact': 'build/probe.elf', 'artifact_sha256': hashlib.sha256(self.data).hexdigest(), 'inputs_sha256': {}}
        self.save_manifest()

    def save_manifest(self):
        (self.root / 'build/manifest.json').write_text(json.dumps(self.manifest))

    def run_send(self, sock, attempt='test'):
        return sender.send_probe(self.root, 'build/manifest.json', attempt, connect=lambda *a, **kw: sock)

    def test_short_writes_preserve_framing_and_half_close(self):
        sock = FakeSocket(short_writes=True)
        result = self.run_send(sock)
        self.assertEqual(bytes(sock.data), self.data)
        self.assertTrue(sock.half_closed and sock.closed)
        self.assertEqual(result['bytes_queued_to_socket'], len(self.data))
        self.assertTrue(result['sendall_completed'])
        self.assertEqual(result['protocol_lines'], ['ATHAN_C02_OBSERVER pid=106 state=ABSENT'])

    def test_partial_send_timeout_is_counted_and_not_retried(self):
        sock = FakeSocket(fail_send=True)
        result = self.run_send(sock)
        self.assertEqual(result['stage'], 'send')
        self.assertEqual(result['bytes_queued_to_socket'], 16384)
        self.assertFalse(result['sendall_completed'])
        self.assertEqual(result['socket_error_type'], 'TimeoutError')
        self.assertNotIn('private endpoint', json.dumps(result))

    def test_duplicate_attempt_is_refused_before_connect(self):
        self.run_send(FakeSocket())
        def unexpected(*a, **kw): self.fail('Duplicate attempt connected')
        with self.assertRaises(FileExistsError):
            sender.send_probe(self.root, 'build/manifest.json', 'test', connect=unexpected)

    def test_changed_artifact_refused_before_connect(self):
        (self.root / 'build/probe.elf').write_bytes(b'changed')
        def unexpected(*a, **kw): self.fail('Changed artifact connected')
        with self.assertRaises(ValueError):
            sender.send_probe(self.root, 'build/manifest.json', 'test', connect=unexpected)

    def test_changed_source_refused_before_connect(self):
        (self.root / 'input.c').write_text('modified')
        self.manifest['inputs_sha256'] = {'input.c': hashlib.sha256(b'original').hexdigest()}
        self.save_manifest()
        with self.assertRaises(ValueError):
            self.run_send(FakeSocket())

    def test_audio_diagnostics_are_allowlisted(self):
        line = b'ATHAN_AUDIO pid=106 init=0 handle=7 output=0 close=0 frames=48128'
        result = self.run_send(FakeSocket(reply=line + b'\n'))
        self.assertEqual(result['protocol_lines'], [line.decode('ascii')])
    def test_routing_diagnostic_is_allowlisted_without_user_identifier(self):
        line = 'ATHAN_AUDIO_DIAG pid=106 init=0 uinit=0 lookup=0'
        for label in ('main', 'bgm', 'user'):
            for field in sender.DIAG_FIELDS:
                line += ' ' + label + '_' + field + '=0'
        result = self.run_send(FakeSocket(reply=line.encode('ascii') + b'\n'))
        self.assertEqual(result['protocol_lines'], [line])
        self.assertFalse(sender.PROTOCOL.fullmatch((line + ' user_id=private').encode('ascii')))
    def test_focus_diagnostic_is_allowlisted_without_focus_pid(self):
        line = 'ATHAN_AUDIO_FOCUS pid=106 init=0 focusrc=0 available=1 handle=7 gain=0 s0=0 r0=0 attach=-1 s1=0 r1=0 close=0'
        result = self.run_send(FakeSocket(reply=line.encode('ascii') + b'\n'))
        self.assertEqual(result['protocol_lines'], [line])
        self.assertFalse(sender.PROTOCOL.fullmatch((line + ' focus_pid=private').encode('ascii')))
    def test_unknown_output_not_exposed(self):
        result = self.run_send(FakeSocket(reply=b'untrusted private data\n'))
        self.assertEqual(result['protocol_lines'], [])
        self.assertNotIn('untrusted private data', json.dumps(result))
        self.assertTrue(result['receive_eof'])

    def test_probe_path_escape_refused(self):
        self.manifest['artifact'] = '../outside.elf'
        self.save_manifest()
        with self.assertRaises(ValueError): self.run_send(FakeSocket())


if __name__ == '__main__': unittest.main()
