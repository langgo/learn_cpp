"""Regression tests for evidence integrity and streak arithmetic, not real exam rounds."""

import copy
from datetime import datetime, timedelta, timezone
from hashlib import sha256
import io
import json
from pathlib import Path
import runpy
import subprocess
import sys
import tempfile
import unittest
from unittest.mock import patch

SCRIPT = Path(__file__).resolve().parents[1] / 'scripts/review.py'


class ReviewTests(unittest.TestCase):
    def setUp(self):
        self.temp = tempfile.TemporaryDirectory()
        self.addCleanup(self.temp.cleanup)
        self.root = Path(self.temp.name)
        self.source = self.root / 'course'
        self.source.mkdir()
        self.quote = 'A slice can share storage with its source.'
        (self.source / 'lesson.md').write_text(self.quote + '\n', encoding='utf-8')
        self.record = self.root / 'review.json'
        self.snapshot_receipt = None

    def call(self, *arguments):
        return subprocess.run([sys.executable, '-B', str(SCRIPT), *map(str, arguments)],
                              capture_output=True, text=True, cwd=self.root)

    def freeze(self):
        result = self.call('freeze', self.source, self.root / 'snapshot')
        self.assertEqual(result.returncode, 0, result.stderr)
        self.snapshot_receipt = json.loads(result.stdout)
        return self.snapshot_receipt

    def round(self, number, digest, score=10):
        return {
            'number': number,
            'snapshot': 'snapshot',
            'snapshot_sha256': digest,
            **({'snapshot_manifest_sha256': self.snapshot_receipt['manifest_sha256']}
               if self.snapshot_receipt and 'manifest_sha256' in self.snapshot_receipt else {}),
            'requested_at': datetime.now(timezone.utc).isoformat(),
            'agent': {'task_id': f'fixture-agent-{number}', 'fork_turns': 'none'},
            'prompt': 'Fixture only; no actual independent questions are claimed.',
            'questions': [{
                'id': f'r{number}-q{i}',
                'question': f'Fixture round {number}, question {i}',
                'answer': 'Reference answer.',
                'explanation': 'Reference explanation.',
                'parent_answer': 'Independent reviewer answer.',
                'dedup_note': 'Fixture tests record structure, not semantic originality.',
                'rules': [{
                    'rule': 'Storage relation.',
                    'covered': i <= score,
                    'evidence': [{'path': 'lesson.md', 'quote': self.quote}] if i <= score else [],
                    'gap': '' if i <= score else 'The required rule is not taught.',
                }],
            } for i in range(1, 11)],
            'replacements': [],
        }

    def record_data(self, scores):
        frozen = self.freeze()
        return {'schema_version': 1, 'topic': 'Fixture topic',
                'rounds': [self.round(i, frozen['sha256'], score) for i, score in enumerate(scores, 1)]}

    def check(self, data, *arguments):
        self.record.write_text(json.dumps(data), encoding='utf-8')
        return self.call('check', self.record, *arguments)

    def test_freeze_preserves_relative_paths_and_refuses_overwrite(self):
        nested = self.source / 'examples'
        nested.mkdir()
        (nested / 'lesson.rs').write_text('fn main() {}\n')
        frozen = self.freeze()
        self.assertEqual((self.root / 'snapshot/content/examples/lesson.rs').read_text(), 'fn main() {}\n')
        self.assertEqual(len(frozen['sha256']), 64)
        again = self.call('freeze', self.source, self.root / 'snapshot')
        self.assertNotEqual(again.returncode, 0)
        self.assertIn('already exists', again.stderr)

    def test_large_inventory_preserves_digest_and_checks_unquoted_files(self):
        nested = self.source / 'examples'
        nested.mkdir()
        (self.source / 'examples.md').write_text('Index\n')
        for index in range(140):
            (nested / f'{index:03}.py').write_text(f'print({index})\n')
        data = self.record_data([10])
        files = sorted(self.source.rglob('*'), key=lambda path: path.relative_to(self.source).parts)
        expected = sha256()
        for path in files:
            if path.is_file():
                name = path.relative_to(self.source).as_posix().encode('utf-8')
                expected.update(name + b'\0' + sha256(path.read_bytes()).digest())
        self.assertEqual(self.snapshot_receipt['sha256'], expected.hexdigest())
        checked = self.check(data)
        self.assertEqual(checked.returncode, 0, checked.stderr)

        (self.root / 'snapshot/content/examples/139.py').write_text('print(140)\n')
        rejected = self.check(data)
        self.assertEqual(rejected.returncode, 1)
        self.assertIn('snapshot file inventory changed', rejected.stderr)

    def test_five_consecutive_perfect_rounds_pass(self):
        result = self.check(self.record_data([10] * 5), '--require-pass')
        self.assertEqual(result.returncode, 0, result.stderr)
        summary = json.loads(result.stdout)
        self.assertTrue(summary['coverage_gate_passed'])
        self.assertEqual(summary['streak'], 5)

    def test_require_proof_rejects_perfect_scores_without_audit_evidence(self):
        result = self.check(self.record_data([10] * 5), '--require-pass', '--require-proof')
        self.assertEqual(result.returncode, 2, result.stderr)
        summary = json.loads(result.stdout)
        self.assertEqual(summary['streak'], 5)
        self.assertFalse(summary['coverage_gate_passed'])
        self.assertTrue(any(item.get('question') == 'r5-q10' for item in summary['proof_issues']))

    def prepare_blind_record(self, round_data):
        round_data['grader'] = 'fixture-grader'
        round_data['blind_answers'] = f"blind-{round_data['number']}.json"
        answers = {}
        for question in round_data['questions']:
            question['title'] = question['question']
            question['compared_with'] = []
            answers[question['id']] = question['parent_answer']
        (self.root / round_data['blind_answers']).write_text(json.dumps(answers))

    def record_review(self, data, *args):
        pending = self.check(data, *args)
        self.assertEqual(pending.returncode, 2, pending.stderr)
        result = json.loads(pending.stdout)
        self.assertEqual(result['proof_issues'], [{'reason': 'missing text: release_review'}])
        data['release_review'] = 'independent-review.json'
        report = {'input_sha256': result['release_review_sha256'], 'reviewer': 'fixture-auditor',
                  'decisions': {i: {'verdict': 'confirm', 'reason': f'Fixture verification for {i}'}
                                for i in result['review_question_ids']}}
        (self.root / data['release_review']).write_text(json.dumps(report))
        return report

    def test_require_proof_checks_only_the_rounds_needed_to_release(self):
        data = self.record_data([10, 10])
        round_data = data['rounds'][1]
        self.prepare_blind_record(round_data)
        round_data['question_basis'] = 'Fixture uses an external reference to select the tested tasks.'
        receipt = self.root / 'replay.txt'
        receipt.write_text('\n'.join(q['id'] for q in round_data['questions']), encoding='utf-8')
        for question in round_data['questions']:
            question['verification'] = {'method': 'run', 'receipt': receipt.name,
                                        'receipt_anchor': question['id'], 'result': 'Fixture output matched.'}
            question['rules'][0]['reasoning'] = 'The storage relation explains where the write is observed.'
        question = round_data['questions'][0]
        other_rule = copy.deepcopy(question['rules'][0])
        other_rule['rule'] = 'Which storage is read.'
        other_rule['reasoning'] = 'The read uses the storage named by the slice.'
        question['rules'].append(other_rule)
        args = ('--streak', '1', '--require-pass', '--require-proof', '--release-source', self.source)
        self.record_review(data, *args)
        result = self.check(data, *args)
        self.assertEqual(result.returncode, 0, result.stderr)
        self.assertEqual(json.loads(result.stdout)['proof_issues'], [])

        other_rule['reasoning'] = question['rules'][0]['reasoning']
        receipt.unlink()
        incomplete = self.check(data, '--streak', '1', '--require-pass', '--require-proof')
        self.assertEqual(incomplete.returncode, 2, incomplete.stderr)
        issues = json.loads(incomplete.stdout)['proof_issues']
        self.assertTrue(any('reasoning' in item['reason'] for item in issues))
        self.assertTrue(any('receipt' in item['reason'] for item in issues))

    def test_require_proof_accepts_a_static_verification_reason(self):
        data = self.record_data([10])
        self.prepare_blind_record(data['rounds'][0])
        data['rounds'][0]['question_basis'] = 'Fixture uses independent domain knowledge.'
        for question in data['rounds'][0]['questions']:
            question['verification'] = {'method': 'static',
                                        'result': 'Fixture legality is determined by the quoted language rule.'}
            question['rules'][0]['reasoning'] = 'This rule explains why the observed behavior is allowed.'
        args = ('--streak', '1', '--require-pass', '--require-proof')
        self.record_review(data, *args)
        result = self.check(data, *args)
        self.assertEqual(result.returncode, 0, result.stderr)
        self.assertEqual(json.loads(result.stdout)['review_status'], 'review_confirmed')

    def test_independent_review_is_bound_to_selected_questions_and_actual_inputs(self):
        data = self.record_data([10, 10])
        last = data['rounds'][-1]
        self.prepare_blind_record(last)
        last['question_basis'] = 'Independent reference'
        receipt = self.root / 'replay.txt'
        receipt.write_text('\n'.join(q['id'] for q in last['questions']))
        for q in last['questions']:
            q['rules'][0]['reasoning'] = 'Reasoning for ' + q['id']
            q['compared_with'] = ['r1-q1']
            q['verification'] = {'method': 'run', 'receipt': receipt.name, 'receipt_anchor': q['id'], 'result': q['id']}
        args = ('--streak', '1', '--require-pass', '--require-proof', '--release-source', self.source)
        report = self.record_review(data, *args)
        self.assertEqual(self.check(data, *args).returncode, 0)

        def rejected(reason):
            result = self.check(data, *args)
            self.assertEqual(result.returncode, 2, result.stderr)
            issues = json.loads(result.stdout)['proof_issues']
            self.assertTrue(any(reason in i['reason'] for i in issues), issues)

        path = self.root / data['release_review']
        for identity in (last['grader'], data['rounds'][0]['agent']['task_id']):
            path.write_text(json.dumps(dict(report, reviewer=identity)))
            rejected('authored or graded')
        partial = copy.deepcopy(report)
        partial['decisions'].pop('r2-q1')
        path.write_text(json.dumps(partial))
        rejected('match all candidate')
        amended = copy.deepcopy(report)
        amended['decisions']['r2-q1'] = {'verdict': 'revise', 'reason': 'Missing exception rule'}
        path.write_text(json.dumps(amended))
        rejected('Missing exception rule')
        path.write_text(json.dumps(report))
        receipt.write_text(receipt.read_text() + ' different run')
        rejected('different inputs')
        receipt.write_text('\n'.join(q['id'] for q in last['questions']))
        verification = last['questions'][0]['verification']
        verification['receipt_anchor'] = 'nonexistent command'
        rejected('receipt_anchor missing')
        verification['receipt_anchor'] = 'r2-q2'
        rejected('already used')
        verification['receipt_anchor'] = 'r2-q1'
        data['rounds'][0]['prompt'] += ' Previously undisclosed hint.'
        rejected('different inputs')
        last['questions'][0]['compared_with'] = ['r2-q10']
        rejected('earlier question IDs')
        last['questions'][0]['compared_with'] = []
        last['questions'][0]['parent_answer'] = 'answer substituted after grading'
        rejected('original blind answers')
        self.assertEqual(self.check(data, '--require-pass', '--streak', '1').returncode, 0)

    def test_complete_public_index_catches_partial_exports(self):
        data = self.record_data([10])
        first = data['rounds'][0]['questions'][0]
        first.update(title='Slice bounds', primary_domain='arrays')
        self.record.write_text(json.dumps(data))
        self.assertEqual(self.call('titles', self.record).returncode, 0)
        result = self.call('titles', self.record, '--complete')
        self.assertEqual(result.returncode, 1)
        self.assertIn('r1-q2', result.stderr)
        for question in data['rounds'][0]['questions']:
            question.update(title='Observe a slice', primary_domain='arrays',
                            mechanism='Private solution with the expected return value')
        self.record.write_text(json.dumps(data))
        complete = self.call('titles', self.record, '--complete')
        self.assertEqual(complete.returncode, 0, complete.stderr)
        self.assertIn('r1-q10 Observe a slice', complete.stdout)
        self.assertNotIn('Private solution', complete.stdout)
        self.assertIn('Private solution', self.call('titles', self.record).stdout)

    def test_recorded_acceptance_counts_eight_and_resets_on_seven(self):
        scores = [10, 10, 8, 9, 7, 8, 10, 8]
        data = self.record_data(scores)
        data['acceptance'] = {
            'start_round': 3, 'required_streak': 3, 'passing_score': 8,
            'reason': 'User changed the threshold.',
        }
        result = self.check(data, '--release-source', self.source, '--require-pass')
        self.assertEqual(result.returncode, 0, result.stderr)
        summary = json.loads(result.stdout)
        self.assertEqual(summary['scores'], scores)
        self.assertEqual(summary['required_streak'], 3)
        self.assertEqual(summary['passing_score'], 8)
        self.assertEqual([row['streak'] for row in summary['rounds']], [1, 2, 1, 2, 0, 1, 2, 3])
        self.assertEqual(summary['release_streak'], 3)

    def test_pending_acceptance_does_not_reuse_an_earlier_streak(self):
        data = self.record_data([10] * 5)
        data['acceptance'] = {
            'start_round': 6, 'required_streak': 3, 'passing_score': 8,
            'reason': 'User changed the threshold.',
        }
        result = self.check(data, '--require-pass')
        self.assertEqual(result.returncode, 2, result.stderr)
        summary = json.loads(result.stdout)
        self.assertEqual(summary['scores'], [10] * 5)
        self.assertEqual(summary['rounds'][-1]['streak'], 5)
        self.assertEqual(summary['streak'], 0)

    def test_cli_passing_score_checks_bounds(self):
        data = self.record_data([8, 9, 8])
        result = self.check(data, '--streak', 3, '--passing-score', 8, '--require-pass')
        self.assertEqual(result.returncode, 0, result.stderr)
        invalid = self.check(data, '--passing-score', 11)
        self.assertEqual(invalid.returncode, 1, invalid.stdout)
        self.assertIn('passing score', invalid.stderr)

    def test_release_does_not_revalidate_evidence_from_uncredited_questions(self):
        partial = self.source / 'partial.md'
        partial.write_text('An unrelated covered rule.\n')
        data = self.record_data([8, 8, 8])
        data['rounds'][0]['questions'][-1]['rules'].append({
            'rule': 'An additional rule.', 'covered': True,
            'evidence': [{'path': 'partial.md', 'quote': 'An unrelated covered rule.'}],
        })
        partial.write_text('Changed later.\n')
        receipt = json.loads(self.call('freeze', self.source, self.root / 'snapshot-new').stdout)
        data['rounds'][-1].update(
            snapshot='snapshot-new', snapshot_sha256=receipt['sha256'],
            snapshot_manifest_sha256=receipt['manifest_sha256'],
            requested_at=datetime.now(timezone.utc).isoformat(),
        )
        result = self.check(data, '--release-source', self.source, '--streak', 3,
                            '--passing-score', 8, '--require-pass')
        self.assertEqual(result.returncode, 0, result.stderr)
        summary = json.loads(result.stdout)
        self.assertEqual(summary['release_streak'], 3)
        self.assertEqual(summary['changed_streak_evidence'], [])

    def test_full_course_gate_requires_a_declared_topic_plan(self):
        result = self.check(self.record_data([10] * 5), '--require-pass', '--require-breadth')
        self.assertEqual(result.returncode, 1, result.stderr)
        self.assertIn('coverage_domains', result.stderr)

    def test_titles_export_only_public_question_metadata(self):
        data = self.record_data([7])
        data['coverage_domains'] = ['arrays', 'random']
        first, second = data['rounds'][0]['questions'][:2]
        first.update(title='Index\nrange', primary_domain='arrays', mechanism='slice\nstep')
        second.update(title='Independent generator', primary_domain='random')
        self.record.write_text(json.dumps(data), encoding='utf-8')
        result = self.call('titles', self.record)
        self.assertEqual(result.returncode, 0, result.stderr)
        self.assertIn('## arrays\n\n- r1-q1 Index range · slice step', result.stdout)
        self.assertIn('## random\n\n- r1-q2 Independent generator', result.stdout)
        for private in (first['question'], first['answer'], first['parent_answer'],
                        first['explanation'], first['dedup_note'], self.quote):
            self.assertNotIn(private, result.stdout)

    def test_titles_reports_missing_metadata_without_using_question_text(self):
        data = self.record_data([7])
        self.record.write_text(json.dumps(data), encoding='utf-8')
        result = self.call('titles', self.record)
        self.assertEqual(result.returncode, 1)
        self.assertIn('no questions have both a title and a primary domain', result.stderr)
        self.assertEqual(result.stdout, '')

    def test_titles_api_terms_use_question_only_and_list_each_question_once(self):
        data = self.record_data([7])
        first, second = data['rounds'][0]['questions'][:2]
        first.update(title='Preserve the input', primary_domain='arrays',
                     question='Call np.linalg.norm twice: np.linalg.norm. Use x.sum and y.sum.',
                     answer='np.answer_only')
        second.update(title='Compute reduction', primary_domain='arrays',
                      question='Compare np.sum and alias_np.sum.',
                      explanation='np.explanation_only')
        self.record.write_text(json.dumps(data), encoding='utf-8')
        result = self.call('titles', self.record, '--api-term', 'np', '--api-term', 'sum')
        self.assertEqual(result.returncode, 0, result.stderr)
        self.assertEqual(result.stdout.count('- `sum` r1-q1, r1-q2'), 1)
        self.assertEqual(result.stdout.count('- `np.linalg.norm` r1-q1'), 1)
        self.assertIn('- `np.sum` r1-q2', result.stdout)
        for omitted in ('x.sum', 'y.sum', 'alias_np.sum', 'np.answer_only', 'np.explanation_only', first['question']):
            self.assertNotIn(omitted, result.stdout)

    def test_single_domain_round_fails_even_if_every_answer_is_covered(self):
        data = self.record_data([10] * 5)
        data['coverage_domains'] = ['arrays', 'random', 'linear-algebra']
        for round_data in data['rounds']:
            for question in round_data['questions']:
                question['primary_domain'] = 'arrays'
        result = self.check(data, '--require-pass', '--require-breadth')
        self.assertEqual(result.returncode, 1, result.stderr)
        self.assertIn('round 1 is missing primary domains: linear-algebra, random', result.stderr)

    def test_full_course_gate_accepts_each_round_covering_all_planned_domains(self):
        data = self.record_data([10] * 5)
        domains = ['arrays', 'operations', 'random', 'linear-algebra']
        data['coverage_domains'] = domains
        for round_data in data['rounds']:
            for index, question in enumerate(round_data['questions']):
                question['primary_domain'] = domains[index % len(domains)]
        result = self.check(data, '--require-pass', '--require-breadth')
        self.assertEqual(result.returncode, 0, result.stderr)
        summary = json.loads(result.stdout)
        self.assertEqual(summary['streak'], 5)
        self.assertEqual(summary['rounds'][0]['domain_counts'],
                         {'arrays': 3, 'operations': 3, 'random': 2, 'linear-algebra': 2})
        data['rounds'][-1]['questions'][-1]['primary_domain'] = 'unknown'
        result = self.check(data, '--require-breadth')
        self.assertIn('unknown primary_domain', result.stderr)

    def test_topic_slot_replacement_records_the_actual_missing_domain(self):
        data = self.record_data([10])
        data['coverage_domains'] = ['arrays', 'random']
        round_data = data['rounds'][0]
        for question in round_data['questions']:
            question['primary_domain'] = 'arrays'
        round_data['questions'][-1]['primary_domain'] = 'random'
        replacement = {
            'kind': 'domain_mismatch',
            'question': 'A valid array question delivered for the random slot.',
            'reason': 'It tests only indexing.',
            'original_primary_domain': 'arrays',
            'required_domain': 'random',
            'replacement_id': 'r1-q10',
        }
        round_data['replacements'] = [replacement]
        self.assertEqual(self.check(data, '--require-breadth').returncode, 0)
        replacement['replacement_id'] = 'r1-q1'
        result = self.check(data, '--require-breadth')
        self.assertEqual(result.returncode, 1, result.stderr)
        self.assertIn('replacement must test the required domain', result.stderr)

    def test_miss_resets_streak_even_with_five_perfect_rounds_total(self):
        result = self.check(self.record_data([10, 10, 9, 10, 10, 10]), '--require-pass')
        self.assertEqual(result.returncode, 2, result.stderr)
        summary = json.loads(result.stdout)
        self.assertEqual(summary['streak'], 3)
        self.assertEqual(summary['scores'], [10, 10, 9, 10, 10, 10])

    def test_one_missing_rule_makes_the_question_zero(self):
        data = self.record_data([10])
        data['rounds'][0]['questions'][0]['rules'].append({
            'rule': 'An extra required boundary.', 'covered': False,
            'evidence': [], 'gap': 'Not covered before the question was asked.',
        })
        result = self.check(data)
        self.assertEqual(result.returncode, 0, result.stderr)
        self.assertEqual(json.loads(result.stdout)['scores'], [9])

    def test_repaired_current_source_does_not_change_frozen_grade(self):
        data = self.record_data([9])
        (self.source / 'lesson.md').write_text(self.quote + '\nThe missing rule is now present.\n')
        result = self.check(data)
        self.assertEqual(result.returncode, 0, result.stderr)
        self.assertEqual(json.loads(result.stdout)['scores'], [9])

    def test_incomplete_round_is_rejected(self):
        data = self.record_data([10])
        data['rounds'][0]['questions'].pop()
        result = self.check(data)
        self.assertNotEqual(result.returncode, 0)
        self.assertIn('10 questions', result.stderr)

    def test_claimed_coverage_requires_real_baseline_quote(self):
        data = self.record_data([10])
        data['rounds'][0]['questions'][0]['rules'][0]['evidence'][0]['quote'] = 'A rule added later.'
        result = self.check(data)
        self.assertNotEqual(result.returncode, 0)
        self.assertIn('quote', result.stderr)

    def test_missing_quote_and_escaping_path_are_rejected(self):
        data = self.record_data([10])
        for evidence in [[], [{'path': '../manifest.json', 'quote': 'schema_version'}]]:
            with self.subTest(evidence=evidence):
                changed = copy.deepcopy(data)
                changed['rounds'][0]['questions'][0]['rules'][0]['evidence'] = evidence
                self.assertNotEqual(self.check(changed).returncode, 0)

    def test_json_pointer_allows_decoded_quotes_and_newlines(self):
        quote = 'An "array" stores values.\nA view can share them.'
        (self.source / 'lesson.json').write_text(json.dumps({'lesson': {'text': quote}}))
        data = self.record_data([10])
        data['rounds'][0]['questions'][0]['rules'][0]['evidence'] = [{
            'path': 'lesson.json', 'json_pointer': '/lesson/text', 'quote': quote,
        }]
        result = self.check(data)
        self.assertEqual(result.returncode, 0, result.stderr)

    def test_repeated_json_evidence_is_loaded_once_per_snapshot_per_check(self):
        source_text = json.dumps({'text': self.quote})
        (self.source / 'lesson.json').write_text(source_text, encoding='utf-8')
        data = self.record_data([10, 10])
        for round_data in data['rounds']:
            for question in round_data['questions']:
                question['rules'][0]['evidence'] = [
                    {'path': 'lesson.json', 'json_pointer': '/text', 'quote': self.quote},
                    {'path': 'lesson.json', 'quote': self.quote},
                ]
        self.record.write_text(json.dumps(data), encoding='utf-8')

        checker = runpy.run_path(str(SCRIPT))['check']
        evidence_path = (self.root / 'snapshot/content/lesson.json').resolve()
        open_file = io.open
        reads = []

        def counted_read(path, *args, **kwargs):
            if path in (evidence_path, str(evidence_path)):
                reads.append(path)
            return open_file(path, *args, **kwargs)

        with patch.object(io, 'open', counted_read), patch.object(json, 'loads', wraps=json.loads) as decode:
            self.assertEqual(checker(self.record)['scores'], [10, 10])
            evidence_decodes = sum(call.args[0] == source_text for call in decode.call_args_list)
        # One inventory read and one independently verified evidence read.
        self.assertEqual(len(reads), 2)
        self.assertEqual(evidence_decodes, 1)
        evidence_path.write_text('{"text": "A different rule."}', encoding='utf-8')
        self.assertIn('snapshot', self.call('check', self.record).stderr)

    def test_json_pointer_quote_must_belong_to_the_selected_field(self):
        (self.source / 'lesson.json').write_text(json.dumps({'selected': 'one rule', 'other': 'another rule'}))
        data = self.record_data([10])
        data['rounds'][0]['questions'][0]['rules'][0]['evidence'] = [{
            'path': 'lesson.json', 'json_pointer': '/selected', 'quote': 'another rule',
        }]
        result = self.check(data)
        self.assertNotEqual(result.returncode, 0)
        self.assertIn('quote', result.stderr)

    def test_json_pointer_handles_keys_and_rejects_bad_array_indices(self):
        (self.source / 'lesson.json').write_text(json.dumps({'a/b~c': ['zero', 'one']}))
        data = self.record_data([10])
        entry = {'path': 'lesson.json', 'json_pointer': '/a~1b~0c/1', 'quote': 'one'}
        data['rounds'][0]['questions'][0]['rules'][0]['evidence'] = [entry]
        self.assertEqual(self.check(data).returncode, 0)
        for pointer in ['/a~1b~0c/-1', '/a~1b~0c/2', '/absent', 'a/b~c/1']:
            with self.subTest(pointer=pointer):
                entry['json_pointer'] = pointer
                self.assertNotEqual(self.check(data).returncode, 0)

    def test_tampered_snapshot_is_rejected(self):
        data = self.record_data([10])
        (self.root / 'snapshot/content/lesson.md').write_text('changed\n')
        result = self.check(data)
        self.assertNotEqual(result.returncode, 0)
        self.assertIn('snapshot', result.stderr)

    def test_snapshot_creation_time_is_bound_to_the_freeze_receipt(self):
        data = self.record_data([10])
        manifest = self.root / 'snapshot/manifest.json'
        contents = json.loads(manifest.read_text())
        contents['created_at'] = '2000-01-01T00:00:00+00:00'
        manifest.write_text(json.dumps(contents))
        result = self.check(data)
        self.assertEqual(result.returncode, 1, result.stdout)
        self.assertIn('manifest digest', result.stderr)

    def test_verified_evidence_rejects_file_changed_after_inventory(self):
        data = self.record_data([10])
        self.record.write_text(json.dumps(data))
        target = (self.root / 'snapshot/content/lesson.md').resolve()
        checker = runpy.run_path(str(SCRIPT))['check']
        inventory = checker.__globals__['inventory']

        def mutate_after_inventory(path):
            result = inventory(path)
            if target.parent == path:
                target.write_text(self.quote + '\nNew material.\n')
            return result

        with patch.dict(checker.__globals__, inventory=mutate_after_inventory):
            with self.assertRaisesRegex(ValueError, 'snapshot evidence changed'):
                checker(self.record)

    def test_question_identity_preserves_code_indentation(self):
        data = self.record_data([10])
        questions = data['rounds'][0]['questions']
        questions[0]['question'] = 'Predict output:\n```python\nif False:\n    pass\n    print(1)\n```'
        questions[1]['question'] = 'Predict output:\n```python\nif False:\n    pass\nprint(1)\n```'
        self.assertEqual(self.check(data).returncode, 0)

    def test_scope_change_preserves_history_but_restarts_qualification(self):
        data = self.record_data([10] * 6)
        data['coverage_domains'] = ['arrays']
        data['scope_changes'] = [{'start_round': 3, 'coverage_domains': ['random'],
                                  'reason': 'User approved a new course scope.'}]
        for round_data in data['rounds']:
            for question in round_data['questions']:
                question['primary_domain'] = 'arrays' if round_data['number'] < 3 else 'random'
        result = self.check(data, '--require-breadth', '--require-pass')
        self.assertEqual(result.returncode, 2, result.stderr)
        summary = json.loads(result.stdout)
        self.assertEqual(summary['scores'], [10] * 6)
        self.assertEqual([row['streak'] for row in summary['rounds']], [1, 2, 1, 2, 3, 4])
        data['rounds'][-1]['agent'] = data['rounds'][0]['agent']
        result = self.check(data, '--require-breadth')
        self.assertIn('new question agent', result.stderr)

    def test_release_source_must_match_latest_exam_snapshot(self):
        data = self.record_data([10] * 5)
        self.assertEqual(self.check(data, '--release-source', self.source, '--require-pass').returncode, 0)
        (self.source / 'lesson.md').write_text('A rewritten lesson.\n')
        result = self.check(data, '--release-source', self.source, '--require-pass')
        self.assertEqual(result.returncode, 1, result.stdout)
        self.assertIn('release source differs', result.stderr)

    def test_release_gate_counts_remaining_verified_points(self):
        margin = self.source / 'margin.md'
        margin.write_text('The margin rule.\n')
        data = self.record_data([9, 8, 8])
        data['acceptance'] = {'start_round': 1, 'passing_score': 8, 'required_streak': 3,
                              'reason': 'User changed the threshold.'}
        evidence = [{'path': margin.name, 'quote': 'The margin rule.'}]
        data['rounds'][0]['questions'][8]['rules'][0]['evidence'] = evidence
        margin.write_text('The margin rule was revised.\n')
        receipt = json.loads(self.call('freeze', self.source, self.root / 'snapshot-new').stdout)
        data['rounds'][-1].update(snapshot='snapshot-new', snapshot_sha256=receipt['sha256'],
                                  snapshot_manifest_sha256=receipt['manifest_sha256'],
                                  requested_at=datetime.now(timezone.utc).isoformat())
        result = self.check(data, '--release-source', self.source, '--require-pass')
        self.assertEqual(result.returncode, 0, result.stderr)
        self.assertEqual(json.loads(result.stdout)['release_streak'], 3)

        data['rounds'][0]['questions'][7]['rules'][0]['evidence'] = evidence
        result = self.check(data, '--release-source', self.source, '--require-pass')
        self.assertEqual(result.returncode, 2, result.stderr)
        summary = json.loads(result.stdout)
        self.assertEqual(summary['release_streak'], 2)
        self.assertEqual(summary['changed_streak_evidence'], [{'round': 1, 'paths': ['margin.md']}])

    def test_release_lists_changed_evidence_from_earlier_full_score_rounds(self):
        data = self.record_data([10] * 5)
        (self.source / 'lesson.md').write_text(self.quote + '\nRevised explanation.\n')
        receipt = json.loads(self.call('freeze', self.source, self.root / 'snapshot-new').stdout)
        round_data = data['rounds'][-1]
        round_data.update(snapshot='snapshot-new', snapshot_sha256=receipt['sha256'],
                          snapshot_manifest_sha256=receipt['manifest_sha256'],
                          requested_at=datetime.now(timezone.utc).isoformat())
        result = self.check(data, '--release-source', self.source, '--require-pass')
        self.assertEqual(result.returncode, 2, result.stderr)
        summary = json.loads(result.stdout)
        self.assertEqual(summary['streak'], 5)
        self.assertEqual(summary['release_streak'], 1)
        self.assertEqual(summary['changed_streak_evidence'],
                         [{'round': n, 'paths': ['lesson.md']} for n in range(1, 5)])
        data['release_revalidation'] = {
            'source_sha256': receipt['sha256'],
            'rounds': [{'number': n, 'paths': ['lesson.md'], 'review_note': 'Rule still stated in lesson.md.'}
                       for n in range(1, 5)]
        }
        result = self.check(data, '--release-source', self.source, '--require-pass')
        self.assertEqual(result.returncode, 0, result.stderr)
        self.assertEqual(json.loads(result.stdout)['release_streak'], 5)
        data['release_revalidation']['source_sha256'] = '0' * 64
        result = self.check(data, '--release-source', self.source, '--require-pass')
        self.assertEqual(result.returncode, 2, result.stderr)
        self.assertEqual(json.loads(result.stdout)['release_streak'], 1)
        self.assertEqual(len(json.loads(result.stdout)['changed_streak_evidence']), 4)
        data['release_revalidation']['source_sha256'] = receipt['sha256']
        next_round = copy.deepcopy(round_data)
        next_round['number'] = 6
        next_round['agent']['task_id'] = 'fixture-agent-6'
        for index, question in enumerate(next_round['questions']):
            question['id'] = f'r6-q{index + 1}'
            question['question'] += ' A new scenario.'
        next_round['questions'][-1]['rules'] = [
            {'rule': 'Unknown rule.', 'covered': False, 'evidence': [], 'gap': 'Not taught.'}
        ]
        data['rounds'].append(next_round)
        result = self.check(data, '--release-source', self.source, '--require-pass')
        self.assertEqual(result.returncode, 2, result.stderr)
        self.assertEqual(json.loads(result.stdout)['release_streak'], 0)

    def test_legacy_manifest_without_receipt_still_checks_content(self):
        data = self.record_data([10])
        data['rounds'][0].pop('snapshot_manifest_sha256')
        path = self.root / 'snapshot/manifest.json'
        manifest = json.loads(path.read_text())
        manifest['schema_version'] = 1
        path.write_text(json.dumps(manifest))
        self.assertEqual(self.check(data).returncode, 0)

    def test_dispatch_timestamp_accepts_variable_fraction_on_python_39(self):
        data = self.record_data([10])
        data['rounds'][0]['requested_at'] = '2099-01-01T00:00:00.12345Z'
        self.assertEqual(self.check(data).returncode, 0)

    def test_freezing_after_question_request_is_rejected(self):
        data = self.record_data([10])
        data['rounds'][0]['requested_at'] = '2000-01-01T00:00:00+00:00'
        result = self.check(data)
        self.assertNotEqual(result.returncode, 0)
        self.assertIn('before', result.stderr)

    def test_inherited_context_is_rejected(self):
        data = self.record_data([10])
        data['rounds'][0]['agent']['fork_turns'] = 'all'
        result = self.check(data)
        self.assertNotEqual(result.returncode, 0)
        self.assertIn('fork_turns', result.stderr)

    def test_reusing_the_question_agent_across_rounds_is_rejected(self):
        data = self.record_data([10, 10])
        data['rounds'][1]['agent'] = copy.deepcopy(data['rounds'][0]['agent'])
        result = self.check(data)
        self.assertNotEqual(result.returncode, 0)
        self.assertIn('new question agent', result.stderr)

    def test_dispatch_times_must_follow_round_order(self):
        data = self.record_data([10, 10])
        first, second = data['rounds']
        now = datetime.now(timezone.utc)
        first['requested_at'] = (now + timedelta(seconds=2)).isoformat()
        second['requested_at'] = (now + timedelta(seconds=1)).isoformat()
        result = self.check(data)
        self.assertNotEqual(result.returncode, 0)
        self.assertIn('request times', result.stderr)

    def test_repeated_id_and_exact_question_are_rejected(self):
        data = self.record_data([10])
        for field in ['id', 'question']:
            with self.subTest(field=field):
                changed = copy.deepcopy(data)
                changed['rounds'][0]['questions'][1][field] = changed['rounds'][0]['questions'][0][field]
                self.assertNotEqual(self.check(changed).returncode, 0)

    def test_skipping_a_round_is_rejected(self):
        data = self.record_data([10, 10])
        data['rounds'][1]['number'] = 3
        self.assertNotEqual(self.check(data).returncode, 0)

    def test_non_boolean_verdict_is_rejected(self):
        data = self.record_data([10])
        data['rounds'][0]['questions'][0]['rules'][0]['covered'] = 'false'
        self.assertNotEqual(self.check(data).returncode, 0)

    def test_replacement_must_point_to_an_effective_question(self):
        data = self.record_data([10])
        data['rounds'][0]['replacements'] = [{
            'kind': 'duplicate',
            'question': 'Retired duplicate question.',
            'reason': 'Only the numbers changed.',
            'duplicate_of': 'earlier-question',
            'replacement_id': 'absent',
        }]
        self.assertNotEqual(self.check(data).returncode, 0)
        data['rounds'][0]['replacements'][0]['replacement_id'] = 'r1-q1'
        self.assertEqual(self.check(data).returncode, 0)

    def test_out_of_scope_replacement_requires_scope_evidence_not_duplicate_id(self):
        data = self.record_data([10])
        data['rounds'][0]['replacements'] = [{
            'kind': 'out_of_scope',
            'question': 'Derive a sampling distribution and its confidence interval.',
            'reason': 'The task asks for statistical derivation, not NumPy behavior.',
            'scope_note': 'The declared course scope covers NumPy APIs and array operations.',
            'replacement_id': 'r1-q1',
        }]
        result = self.check(data)
        self.assertEqual(result.returncode, 0, result.stderr)

    def test_out_of_scope_replacement_cannot_omit_scope_reason(self):
        data = self.record_data([10])
        data['rounds'][0]['replacements'] = [{
            'kind': 'out_of_scope', 'question': 'Retired question.',
            'reason': 'Outside the declared topic.',
            'duplicate_of': 'earlier-question', 'replacement_id': 'r1-q1',
        }]
        self.assertNotEqual(self.check(data).returncode, 0)

    def test_unknown_replacement_kind_is_rejected(self):
        data = self.record_data([10])
        data['rounds'][0]['replacements'] = [{
            'kind': 'skip', 'question': 'Retired question.',
            'reason': 'Unspecified.', 'duplicate_of': 'earlier-question',
            'replacement_id': 'r1-q1',
        }]
        self.assertNotEqual(self.check(data).returncode, 0)

    def test_empty_record_is_valid_progress_but_not_success(self):
        result = self.check({'schema_version': 1, 'topic': 'Rust', 'rounds': []}, '--require-pass')
        self.assertEqual(result.returncode, 2, result.stderr)
        self.assertEqual(json.loads(result.stdout)['streak'], 0)

    def test_symlinks_and_nested_destination_are_rejected(self):
        (self.source / 'outside').symlink_to(self.root / 'secret')
        result = self.call('freeze', self.source, self.root / 'snapshot')
        self.assertNotEqual(result.returncode, 0)
        (self.source / 'outside').unlink()
        result = self.call('freeze', self.source, self.source / 'snapshot')
        self.assertNotEqual(result.returncode, 0)
        self.assertFalse((self.source / 'snapshot').exists())

    def test_inventory_preserves_legacy_path_component_order(self):
        (self.source / 'lesson').mkdir()
        (self.source / 'lesson' / 'example.cpp').write_text('int main() {}', encoding='utf-8')
        expected = sha256()
        for name in ('lesson/example.cpp', 'lesson.md'):
            digest = sha256((self.source / name).read_bytes()).digest()
            expected.update(name.encode('utf-8') + b'\0' + digest)

        self.assertEqual(self.freeze()['sha256'], expected.hexdigest())


if __name__ == '__main__':
    unittest.main()
