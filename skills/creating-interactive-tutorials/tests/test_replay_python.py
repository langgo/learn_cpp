"""Check that accepted question IDs select the intended drafts and replay order."""

from hashlib import sha256
import json
from pathlib import Path
import subprocess
import sys
import tempfile
import unittest


SCRIPT = Path(__file__).resolve().parents[1] / 'scripts/replay_python.py'


class ReplaySelectionTests(unittest.TestCase):
    def test_selects_reserve_and_revised_draft_in_scoring_order(self):
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            first = root / 'round-1.json'
            revised = root / 'round-1-extra.json'
            selection = root / 'selection.json'
            first.write_text(json.dumps({
                'main': [{'id': 'Q01', 'answer': 'raise AssertionError("discarded")', 'expected': ''}],
                'reserve': [{'id': 'R01', 'answer': 'print("reserve")', 'expected': 'reserve\n'}],
            }), encoding='utf-8')
            revised.write_text(json.dumps({
                'main': [{'id': 'Q01', 'answer': 'print("revised")', 'expected': 'revised\n'}],
            }), encoding='utf-8')
            picked = ['round-1-extra:Q01', 'round-1:R01']
            selection.write_text(json.dumps(picked), encoding='utf-8')
            command = [sys.executable, '-B', str(SCRIPT), sys.executable, str(first), str(revised),
                       '--selection', str(selection), '--work-dir', str(root / 'work')]
            result = subprocess.run(command, capture_output=True, text=True)
            self.assertEqual(result.returncode, 0, result.stderr)
            receipt = json.loads(result.stdout)
            self.assertEqual(receipt['passed'], 2)
            self.assertEqual([row['id'] for row in receipt['results']], picked)
            self.assertEqual([row['stdout'] for row in receipt['results']], ['revised\n', 'reserve\n'])
            self.assertEqual(receipt['results'][0]['source_sha256'], sha256(b'print("revised")').hexdigest())

            for ids, reason in [([picked[0], picked[0]], 'duplicate IDs'),
                                (['round-1:R03'], 'unknown selected IDs')]:
                with self.subTest(ids=ids):
                    selection.write_text(json.dumps(ids), encoding='utf-8')
                    rejected = subprocess.run(command, capture_output=True, text=True)
                    self.assertNotEqual(rejected.returncode, 0)
                    self.assertIn(reason, rejected.stderr)

    def test_replay_preserves_line_endings_in_both_streams(self):
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            submission = root / 'round-1.json'
            source = 'import sys; sys.stdout.buffer.write(b"out\\r\\n"); sys.stderr.buffer.write(b"err\\r\\n")'
            submission.write_text(json.dumps({'main': [{'id': 'Q01', 'answer': source,
                                                        'expected': 'out\n', 'expected_stderr': 'err\n'}]}),
                                  encoding='utf-8')
            command = [sys.executable, '-B', str(SCRIPT), sys.executable, str(submission),
                       '--work-dir', str(root / 'work')]
            result = subprocess.run(command, capture_output=True, text=True)
            self.assertEqual(result.returncode, 1, result.stderr)
            row = json.loads(result.stdout)['results'][0]
            self.assertEqual((row['stdout'], row['stderr']), ('out\r\n', 'err\r\n'))

    def test_stderr_pattern_matches_only_the_complete_expected_block(self):
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            submission = root / 'round-1.json'
            patterns = root / 'diagnostics.json'
            pattern = r'collector run [0-9]+\n'
            patterns.write_text(json.dumps({'round-1:Q01': pattern}), encoding='utf-8')
            command = [sys.executable, '-B', str(SCRIPT), sys.executable, str(submission),
                       '--stderr-patterns', str(patterns), '--work-dir', str(root / 'work')]
            for trailing, expected_status in [('', 'passed'), ('unrelated diagnostic\n', 'failed')]:
                with self.subTest(trailing=trailing):
                    diagnostic = 'collector run 14\n' + trailing
                    source = f'import sys\nsys.stderr.write({diagnostic!r})\nprint("ok")\n'
                    submission.write_text(json.dumps({'main': [{'id': 'Q01', 'answer': source, 'expected': 'ok\n'}]}),
                                          encoding='utf-8')
                    result = subprocess.run(command, capture_output=True, text=True)
                    receipt = json.loads(result.stdout)['results'][0]
                    self.assertEqual((receipt['status'], receipt['stderr'], receipt['stderr_pattern']),
                                     (expected_status, diagnostic, pattern))
