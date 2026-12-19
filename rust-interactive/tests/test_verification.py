"""Per-operation evidence must prove the selected test actually ran."""
import sys
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'scripts'))
from verify_course import matches


class VerificationContractTests(unittest.TestCase):
    def test_required_and_absent_output_fragments(self):
        result = {'status': 'complete', 'exit_code': 0, 'stdout': 'unit passed\n',
                  'stderr': '', 'diagnostics': []}
        self.assertEqual(matches(result, {'stdout_contains': ['unit', 'passed'],
                                         'stdout_absent': 'integration'}), [])
        self.assertTrue(matches(result, {'stdout_contains': ['unit', 'integration']}))
        self.assertTrue(matches(result, {'stdout_absent': ['unit']}))

    def test_each_operation_has_its_own_contract(self):
        first = {'status': 'complete', 'exit_code': 0, 'stdout': 'unit passed\n', 'stderr': ''}
        second = {'status': 'complete', 'exit_code': 0, 'stdout': 'doc passed\n', 'stderr': ''}
        result = dict(first, stdout=first['stdout'] + second['stdout'], commands=[first, second])
        expected = {'commands': [{'stdout_contains': 'unit', 'stdout_absent': 'doc'},
                                 {'stdout_contains': 'doc'}]}
        self.assertEqual(matches(result, expected), [])
        self.assertTrue(matches(dict(result, commands=[first, first]), expected))
        self.assertTrue(matches(dict(result, commands=[first]), expected))

    def test_existing_string_contract_and_elapsed_time_normalization(self):
        result = {'status': 'complete', 'exit_code': 0, 'stdout': 'finished in 0.12s\n',
                  'stderr': '', 'diagnostics': []}
        self.assertEqual(matches(result, {'stdout': 'finished in 0.00s\n',
                                         'stdout_contains': 'finished'}), [])


if __name__ == '__main__':
    unittest.main()
