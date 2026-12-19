import json
from pathlib import Path
import shutil
import sys
import subprocess
import tempfile
import unittest
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'scripts'))
from build_catalog import render
from course import ROOT, load_course, load_lesson, validate_structure
from runner import SCRATCH


class CourseCountTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        SCRATCH.mkdir(parents=True, exist_ok=True)
        temporary = tempfile.TemporaryDirectory(prefix='course-count-', dir=SCRATCH)
        cls.addClassCleanup(temporary.cleanup)
        cls.root = Path(temporary.name)
        shutil.copytree(ROOT / 'content', cls.root / 'content')

    def setUp(self):
        self.manifest = self.root / 'content' / 'course.json'
        self.manifest.write_bytes((ROOT / 'content' / 'course.json').read_bytes())

    def change_manifest(self, change):
        declaration = json.loads(self.manifest.read_text())
        change(declaration)
        self.manifest.write_text(json.dumps(declaration))

    def test_current_declaration_matches_real_lessons(self):
        self.assertEqual(validate_structure(load_course(self.root), complete=True), [])
        render(self.root)

    def test_summary_reads_only_manifest_and_outlines(self):
        allowed = {self.root / 'content/course.json'} | set((self.root / 'content').glob('*/outline.json'))
        read_text = Path.read_text
        reads = []

        def read(path, *args, **kwargs):
            self.assertIn(path, allowed, 'Directory request must not read lesson sources')
            reads.append(path)
            return read_text(path, *args, **kwargs)

        with patch.object(Path, 'read_text', read):
            summary = load_course(self.root, summary=True)
        self.assertEqual(len(reads), 1 + len(summary['domains']))
        self.assertEqual(len(summary['lessons']), summary['declaration']['target_count'])
        self.assertTrue(all('source_files' not in lesson and 'quiz' not in lesson for lesson in summary['lessons'].values()))
        lesson = summary['lessons']['ownership-023']
        current = load_lesson(self.root / lesson['source_path'], self.root)
        self.assertEqual(current, load_course(self.root)['lessons']['ownership-023'])
        source = self.root / lesson['source_path']
        metadata = json.loads(source.read_text())
        metadata['question'] += '（实时读取检查）'
        try:
            source.write_text(json.dumps(metadata))
            self.assertEqual(load_lesson(source, self.root)['question'], metadata['question'])
        finally:
            source.write_bytes((ROOT / lesson['source_path']).read_bytes())

    def test_summary_metadata_matches_current_lessons(self):
        complete = load_course(self.root)
        summary = load_course(self.root, summary=True)
        self.assertEqual([domain['lessons'] for domain in complete['domains']], [domain['lessons'] for domain in summary['domains']])
        for id, lesson in complete['lessons'].items():
            for key in ('title', 'category', 'topic', 'prerequisites'):
                self.assertEqual(summary['lessons'][id].get(key), lesson.get(key), (id, key))

    def test_ownership_categories_prerequisites_and_redirects_are_consistent(self):
        course = load_course(self.root)
        domain = next(domain for domain in course['domains'] if domain['id'] == '03-ownership')
        categories = [course['lessons'][id]['category'] for id in domain['lessons']]
        segments = [value for index, value in enumerate(categories) if index == 0 or categories[index - 1] != value]
        self.assertEqual(len(segments), len(set(categories)))
        outline = json.loads((self.root / 'content/03-ownership/outline.json').read_text())
        self.assertEqual(len(domain['lessons']), 22)
        self.assertEqual(len(segments), 6)
        self.assertIn('负责持有和释放', course['lessons']['ownership-001']['rules'][0]['text'])
        self.assertEqual(course['lessons']['ownership-044']['domain'], '07-text-collections-iteration')
        self.assertEqual([item['id'] for item in outline], domain['lessons'])
        for item in outline:
            lesson = course['lessons'][item['id']]
            for key in ('title', 'category', 'prerequisites'):
                self.assertEqual(item[key], lesson[key])
            self.assertEqual(item['rule'], ' '.join(rule['text'] for rule in lesson['rules']))
        self.assertEqual(validate_structure(course, complete=True), [])
        for old_id, target in course['redirects'].items():
            self.assertNotIn(old_id, course['lessons'])
            self.assertIn(target, course['lessons'])
            self.assertTrue(any(target in item['lessons'] for item in course['domains']))
            self.assertFalse(list((self.root / 'content').glob('*/lessons/' + old_id)))
        course['redirects']['broken-redirect'] = 'missing-lesson'
        self.assertTrue(any('broken-redirect' in error for error in validate_structure(course)))

    def test_foundations_merge_preserves_order_targets_and_metadata(self):
        course = load_course(self.root)
        domain = next(item for item in course['domains'] if item['id'] == '01-foundations')
        self.assertEqual(len(domain['lessons']), 57)
        categories = [course['lessons'][id]['category'] for id in domain['lessons']]
        segments = [value for index, value in enumerate(categories) if index == 0 or categories[index - 1] != value]
        self.assertEqual(len(segments), 12)
        self.assertEqual(len(segments), len(set(categories)))
        self.assertEqual(course['lessons']['foundations-033']['domain'], '02-functions-control')
        control = next(item for item in course['domains'] if item['id'] == '02-functions-control')
        local_ids = ['control-008', 'foundations-033', 'control-015']
        positions = [control['lessons'].index(id) for id in local_ids]
        self.assertEqual(positions, list(range(positions[0], positions[0] + 3)))
        self.assertEqual({course['lessons'][id]['category'] for id in local_ids}, {'提前返回与不返回'})
        self.assertIn('{same_type}', course['lessons']['foundations-004']['steps'][0]['text'])
        self.assertIn('content/02-functions-control/', course['lessons']['foundations-033']['source_path'])
        self.assertLess(domain['lessons'].index('foundations-003'), domain['lessons'].index('foundations-004'))
        self.assertEqual(course['lessons']['foundations-026']['domain'], '04-data-patterns')
        self.assertLess(domain['lessons'].index('foundations-print'), domain['lessons'].index('foundations-027'))
        self.assertLess(domain['lessons'].index('foundations-041'), domain['lessons'].index('foundations-017'))
        self.assertNotIn('foundations-006', course['lessons'])
        self.assertIn('E0384', course['lessons']['foundations-008']['rules'][0]['text'])
        self.assertEqual(validate_structure(course, complete=True), [])
        for item in json.loads((self.root / 'content/01-foundations/outline.json').read_text()):
            lesson = course['lessons'][item['id']]
            for key in ('title', 'category', 'prerequisites'):
                self.assertEqual(item[key], lesson[key])
            self.assertEqual(item['rule'], ' '.join(rule['text'] for rule in lesson['rules']))
        self.assertEqual(course['redirects']['foundations-006'], 'foundations-008')

    def test_control_merge_moves_advanced_examples_after_actual_prerequisites(self):
        course = load_course(self.root)
        control = next(item for item in course['domains'] if item['id'] == '02-functions-control')
        self.assertEqual(len(control['lessons']), 32)
        categories = [course['lessons'][id]['category'] for id in control['lessons']]
        segments = [value for index, value in enumerate(categories) if index == 0 or categories[index - 1] != value]
        self.assertEqual(len(segments), 7)
        self.assertEqual(len(segments), len(set(categories)))
        expected = {'control-049': '05-generics-traits-closures', 'control-057': '07-text-collections-iteration', 'control-059': '07-text-collections-iteration',
                    'control-058': '06-errors', 'control-062': '06-errors', 'control-064': '04-data-patterns'}
        for id, domain in expected.items():
            self.assertEqual(course['lessons'][id]['domain'], domain)
            self.assertIn('content/' + domain + '/', course['lessons'][id]['source_path'])
            self.assertNotIn(id, control['lessons'])
        self.assertEqual(len([id for id in course['redirects'] if id.startswith('control-')]), 19)
        self.assertEqual(validate_structure(course, complete=True), [])
        self.assertLess(control['lessons'].index('control-010'), control['lessons'].index('control-008'))
        for id in ('control-function-entry', 'control-initialization', 'control-compound-order', 'control-label-targets'):
            self.assertIn(id, control['lessons'])
        self.assertIn('engineering-088', course['lessons'])
        for item in json.loads((self.root / 'content/02-functions-control/outline.json').read_text()):
            self.assertEqual(item['rule'], ' '.join(rule['text'] for rule in course['lessons'][item['id']]['rules']))

    def test_modeling_short_syntax_merges_preserve_targets_and_dependencies(self):
        course = load_course(self.root)
        targets = {'modeling-003': 'modeling-001', 'modeling-007': 'modeling-006',
                   'modeling-059': 'modeling-006', 'modeling-012': 'modeling-011'}
        for old, target in targets.items():
            self.assertNotIn(old, course['lessons'])
            self.assertEqual(course['redirects'][old], target)
            self.assertIn(target, course['lessons'])
        for lesson in course['lessons'].values():
            self.assertFalse(set(lesson['prerequisites']) & set(targets))
        self.assertIn('field: field', course['lessons']['modeling-001']['rules'][0]['text'])
        data = next(d for d in course['domains'] if d['id'] == '04-data-patterns')
        self.assertEqual(len(data['lessons']), 50)
        self.assertEqual(course['lessons']['modeling-001']['domain'], '04-data-patterns')
        self.assertNotIn('ownership-062', course['lessons']['modeling-001']['prerequisites'])
        shape = course['lessons']['modeling-006']
        self.assertIn('struct Ready;', shape['source_files']['main.rs'])
        self.assertIn('let distance = Metres(7);', shape['source_files']['main.rs'])
        self.assertNotIn('type Distance', shape['source_files']['main.rs'])
        self.assertIn('单元结构体', shape['rules'][0]['text'])
        self.assertIn('-> Self', course['lessons']['modeling-011']['source_files']['main.rs'])
        self.assertEqual(validate_structure(course, complete=True), [])

    def test_modeling_borrow_modes_share_one_taught_target(self):
        course = load_course(self.root)
        for old in ('modeling-023', 'modeling-033'):
            self.assertNotIn(old, course['lessons'])
            self.assertEqual(course['redirects'][old], 'modeling-022')
        target = course['lessons']['modeling-022']
        self.assertIn('ref mut', target['rules'][0]['text'])
        self.assertIn('Rust 2024', target['rules'][0]['text'])
        self.assertIn('text: ref mut changed', target['source_files']['main.rs'])
        self.assertIn('let &Note', target['source_files']['main.rs'])
        self.assertEqual(course['redirects']['modeling-049'], 'modeling-051')
        self.assertNotIn('modeling-049', course['lessons'])
        self.assertLess(course['domains'].index(next(d for d in course['domains'] if d['id'] == '04-data-patterns')),
                        course['domains'].index(next(d for d in course['domains'] if d['id'] == '08-engineering')))
        self.assertIn('modeling-058', next(d for d in course['domains'] if d['id'] == '05-generics-traits-closures')['lessons'])
        self.assertNotIn('Option', course['lessons']['modeling-055']['source_files']['main.rs'])
        for lesson in course['lessons'].values():
            self.assertFalse(set(lesson['prerequisites']) & {'modeling-023', 'modeling-033'})
        self.assertEqual(validate_structure(course, complete=True), [])

    def test_abstractions_chapter_has_real_topic_groups_and_earlier_dependencies(self):
        course = load_course(self.root)
        chapter = next(d for d in course['domains'] if d['id'] == '05-generics-traits-closures')
        self.assertEqual(len(chapter['lessons']), 100)
        outline = json.loads((self.root / 'content/05-generics-traits-closures/outline.json').read_text())
        self.assertEqual(len({row['category'] for row in outline}), 8)
        self.assertEqual(len({(row['category'], row['topic']) for row in outline if row.get('topic')}), 12)
        for row in outline:
            item = course['lessons'][row['id']]
            self.assertEqual(row.get('topic'), item.get('topic'))
            self.assertEqual(row['rule'], ' '.join(rule['text'] for rule in item['rules']))
        self.assertLess(chapter['lessons'].index('control-009'), chapter['lessons'].index('library-038'))
        self.assertLess(chapter['lessons'].index('library-042'), chapter['lessons'].index('traits-088'))
        self.assertNotIn('Option', course['lessons']['traits-003']['source_files']['main.rs'])
        self.assertNotIn('Vec<', course['lessons']['traits-051']['source_files']['main.rs'])
        self.assertNotIn('AtomicUsize', course['lessons']['traits-084']['source_files']['main.rs'])
        for id in ('traits-087', 'traits-102'):
            self.assertNotIn(id, chapter['lessons'])
            self.assertIn(id, course['lessons'])
        self.assertEqual(validate_structure(course, complete=True), [])

    def test_errors_chapter_keeps_state_and_propagation_before_applications(self):
        course = load_course(self.root)
        chapter = next(d for d in course['domains'] if d['id'] == '06-errors')
        self.assertEqual(len(chapter['lessons']), 57)
        outline = json.loads((self.root / 'content/06-errors/outline.json').read_text())
        self.assertEqual(len({row['category'] for row in outline}), 9)
        for row in outline:
            item = course['lessons'][row['id']]
            self.assertEqual(row['rule'], ' '.join(rule['text'] for rule in item['rules']))
            self.assertNotIn('topic', row)
        ids = chapter['lessons']
        self.assertLess(ids.index('resources-011'), ids.index('traits-091'))
        self.assertLess(ids.index('modeling-046'), ids.index('resources-004'))
        self.assertLess(ids.index('resources-016'), ids.index('resources-017'))
        self.assertIn('errors-default-loss', ids)
        self.assertIn('errors-copy-view', ids)
        inspect = course['lessons']['resources-005']
        self.assertNotIn('Vec', inspect['question'])
        self.assertNotIn('Vec', str(inspect['quiz']))
        self.assertIn('String', inspect['question'])
        fallback = course['lessons']['modeling-079']['rules'][1]['text']
        self.assertIn('方法调用前准备', fallback)
        self.assertIn('只有 None 时才执行闭包体', fallback)
        self.assertNotIn('unwrap_or_default', course['lessons']['resources-007']['source_files']['main.rs'])
        self.assertNotIn('Fields', course['lessons']['traits-047']['source_files']['main.rs'])
        self.assertNotIn('size_of', course['lessons']['modeling-052']['source_files']['main.rs'])
        self.assertNotIn('set_hook', course['lessons']['resources-030']['source_files']['main.rs'])
        abort = course['lessons']['resources-031']
        changed = abort['source_files']['main.rs'].replace(abort['experiment']['from'], abort['experiment']['to'])
        self.assertNotIn('abort()', changed)
        self.assertEqual(abort['experiment']['expect']['exit_code'], 0)
        for id in ('resources-020', 'resources-083'):
            self.assertNotIn(id, ids)
            self.assertIn(id, course['lessons'])
        self.assertEqual(validate_structure(course, complete=True), [])

    def test_collections_chapter_groups_actual_mechanisms_and_retains_bridges(self):
        course = load_course(self.root)
        chapter = next(d for d in course['domains'] if d['id'] == '07-text-collections-iteration')
        self.assertEqual(len(chapter['lessons']), 164)
        rows = json.loads((self.root / 'content/07-text-collections-iteration/outline.json').read_text())
        self.assertEqual(len({row['category'] for row in rows}), 13)
        self.assertEqual(len({(row['category'], row['topic']) for row in rows if row.get('topic')}), 26)
        for row in rows:
            lesson = course['lessons'][row['id']]
            self.assertEqual(row.get('topic'), lesson.get('topic'))
            self.assertEqual(row['rule'], ' '.join(r['text'] for r in lesson['rules']))
        ids = chapter['lessons']
        self.assertLess(ids.index('collections-collect'), ids.index('library-047'))
        self.assertLess(ids.index('library-124'), ids.index('collections-borrow-fields'))
        self.assertLess(ids.index('library-059'), ids.index('collections-sum'))
        for old, target in {'ownership-046': 'library-003', 'ownership-051': 'library-007', 'library-033': 'library-032'}.items():
            self.assertNotIn(old, course['lessons'])
            self.assertEqual(course['redirects'][old], target)
        self.assertIn('第四项，偏移6', course['lessons']['library-005']['quiz']['options'][0])
        self.assertIn('源本次返回None不等于谓词false', course['lessons']['library-120']['rules'][1]['text'])
        self.assertNotIn('set_hook', course['lessons']['library-134']['source_files']['main.rs'])
        self.assertNotIn('set_hook', course['lessons']['library-138']['source_files']['main.rs'])
        self.assertIn('for _ in 0..count', course['lessons']['modeling-057']['source_files']['main.rs'])
        self.assertIn('duplicate key', course['lessons']['modeling-054']['source_files']['main.rs'])
        self.assertEqual(validate_structure(course, complete=True), [])

    def test_engineering_chapter_uses_real_crates_and_per_command_proof(self):
        course = load_course(self.root)
        chapter = next(d for d in course['domains'] if d['id'] == '08-engineering')
        self.assertEqual(len(chapter['lessons']), 86)
        rows = json.loads((self.root / 'content/08-engineering/outline.json').read_text())
        self.assertEqual(len({r['category'] for r in rows}), 8)
        self.assertEqual(len({(r['category'], r['topic']) for r in rows if r.get('topic')}), 9)
        for row in rows:
            lesson = course['lessons'][row['id']]
            self.assertEqual(row.get('topic'), lesson.get('topic'))
            self.assertEqual(row['rule'], ' '.join(r['text'] for r in lesson['rules']))
        ids = chapter['lessons']
        self.assertLess(ids.index('engineering-014'), ids.index('engineering-007'))
        self.assertLess(ids.index('engineering-030'), ids.index('engineering-test-output'))
        self.assertEqual(course['lessons']['engineering-077']['entry'], 'src/main.rs')
        self.assertNotIn('trim_matches', course['lessons']['engineering-096']['source_files']['mac/src/lib.rs'])
        self.assertIn('TokenTree::Literal(literal)', course['lessons']['engineering-096']['source_files']['mac/src/lib.rs'])
        self.assertNotIn('SystemClock', course['lessons']['engineering-106']['source_files']['main.rs'])
        self.assertNotIn('Cell', course['lessons']['engineering-091']['source_files']['src/lib.rs'])
        self.assertIn('mod validated', course['lessons']['modeling-076']['source_files']['main.rs'])
        self.assertIn('src/lib.rs', course['lessons']['traits-096']['source_files'])
        for id in ('engineering-070', 'engineering-077', 'engineering-083', 'engineering-workspace-tests'):
            self.assertIn('commands', course['lessons'][id]['original_expect'])
        self.assertEqual(validate_structure(course, complete=True), [])

    def test_resources_chapter_groups_guards_after_actual_prerequisites(self):
        course = load_course(self.root)
        chapter = next(d for d in course['domains'] if d['id'] == '09-resources')
        self.assertEqual(len(chapter['lessons']), 61)
        rows = json.loads((self.root / 'content/09-resources/outline.json').read_text())
        self.assertEqual(len({r['category'] for r in rows}), 8)
        self.assertEqual(len({(r['category'], r['topic']) for r in rows if r.get('topic')}), 6)
        ids = chapter['lessons']
        for before, after in [('resources-019', 'traits-049'), ('traits-075', 'traits-102'),
                              ('resources-041', 'resources-044'), ('resources-044', 'resources-035')]:
            self.assertLess(ids.index(before), ids.index(after))
        for row in rows:
            lesson = course['lessons'][row['id']]
            self.assertEqual(row.get('topic'), lesson.get('topic'))
            self.assertEqual(row['rule'], ' '.join(r['text'] for r in lesson['rules']))
            for source in lesson['source_files'].values():
                self.assertNotIn('thread::spawn', source)
                self.assertNotIn('thread::scope', source)
                self.assertNotIn('set_hook', source)
        self.assertNotIn('Pin', course['lessons']['resources-019']['source_files']['main.rs'])
        self.assertIn('候选', course['lessons']['traits-102']['rules'][0]['text'])
        self.assertIn('至少', course['lessons']['traits-069']['rules'][1]['text'])
        self.assertIn('Cleanup', course['lessons']['resources-cleanup-test']['source_files']['src/lib.rs'])
        self.assertEqual(course['lessons']['engineering-088']['domain'], '09-resources')
        self.assertEqual(validate_structure(course, complete=True), [])

    def test_io_chapter_keeps_ownership_and_real_project_contracts(self):
        course = load_course(self.root)
        chapter = next(d for d in course['domains'] if d['id'] == '10-io-cli')
        self.assertEqual(len(chapter['lessons']), 88)
        rows = json.loads((self.root / 'content/10-io-cli/outline.json').read_text())
        self.assertEqual(len({r['category'] for r in rows}), 9)
        self.assertEqual(len({(r['category'], r['topic']) for r in rows if r.get('topic')}), 13)
        for row in rows:
            lesson = course['lessons'][row['id']]
            self.assertEqual(row['rule'], ' '.join(r['text'] for r in lesson['rules']))
            self.assertEqual(row.get('topic'), lesson.get('topic'))
        ids = chapter['lessons']
        self.assertLess(ids.index('io-owned-fixture'), ids.index('resources-072'))
        self.assertLess(ids.index('io-cursor-basic'), ids.index('engineering-044'))
        child = course['lessons']['resources-089']
        self.assertNotIn('Command::new("sh")', child['source_files']['main.rs'])
        self.assertIn('permit', child['source_files']['main.rs'])
        self.assertNotIn('drop(child)', child['source_files']['main.rs'])
        fixture = course['lessons']['io-owned-fixture']['source_files']['fixture.rs']
        self.assertIn('for index in 0..32', fixture)
        self.assertIn('match (result, cleanup)', fixture)
        project = course['lessons']['engineering-056']
        self.assertIn('rows.sort_by(compare_counts)', project['source_files']['src/lib.rs'])
        self.assertIn('comparator_uses_the_word_when_counts_are_equal', project['source_files']['tests/contract.rs'])
        self.assertIn('BrokenPipe', project['source_files']['tests/contract.rs'])
        self.assertEqual(len(project['commands']), 1)
        self.assertIn('15 passed; 0 failed', project['original_expect']['stdout_contains'])
        self.assertEqual(len(course['lessons']['io-cargo-cwd']['original_expect']['commands']), 4)
        self.assertEqual(validate_structure(course, complete=True), [])

    def test_threads_chapter_places_rules_before_finite_applications(self):
        course = load_course(self.root)
        chapter = next(d for d in course['domains'] if d['id'] == '11-threads-network')
        self.assertEqual(len(chapter['lessons']), 73)
        rows = json.loads((self.root / 'content/11-threads-network/outline.json').read_text())
        self.assertEqual(len({r['category'] for r in rows}), 9)
        self.assertEqual(len({(r['category'], r['topic']) for r in rows if r.get('topic')}), 10)
        for row in rows:
            lesson = course['lessons'][row['id']]
            self.assertEqual(row['rule'], ' '.join(r['text'] for r in lesson['rules']))
            self.assertNotIn('set_hook', lesson['source_files']['main.rs'])
        ids = chapter['lessons']
        self.assertLess(ids.index('concurrency-020'), ids.index('threads-work-queue'))
        self.assertLess(ids.index('concurrency-032'), ids.index('engineering-061'))
        self.assertNotIn('traits-080', ids)
        self.assertIn('traits-080', course['lessons'])
        self.assertIn('wait_timeout_while', course['lessons']['concurrency-051']['source_files']['main.rs'])
        self.assertNotIn('cv.wait_timeout(q,', course['lessons']['concurrency-051']['source_files']['main.rs'])
        self.assertIn('RMW', course['lessons']['concurrency-055']['rules'][0]['text'])
        tcp = course['lessons']['engineering-061']['source_files']['main.rs']
        self.assertIn('listener.set_nonblocking(true)', tcp)
        self.assertLess(tcp.index('let client='), tcp.index('let joined=server.join()'))
        self.assertLess(tcp.index('let joined=server.join()'), tcp.index('client?'))
        self.assertIn('let config=&config;', course['lessons']['threads-once-publish']['source_files']['main.rs'])
        self.assertEqual(validate_structure(course, complete=True), [])

    def test_unsafe_layout_chapter_keeps_guarantees_and_safe_boundaries(self):
        course = load_course(self.root)
        chapter = next(d for d in course['domains'] if d['id'] == '12-unsafe-layout')
        self.assertEqual(len(chapter['lessons']), 27)
        rows = json.loads((self.root / 'content/12-unsafe-layout/outline.json').read_text())
        self.assertEqual(len({r['category'] for r in rows}), 8)
        self.assertTrue(all(not r.get('topic') for r in rows))
        for row in rows:
            lesson = course['lessons'][row['id']]
            self.assertEqual(row['rule'], ' '.join(r['text'] for r in lesson['rules']))
            self.assertNotIn('#[allow(', lesson['source_files']['main.rs'])
        ids = chapter['lessons']
        self.assertLess(ids.index('resources-078'), ids.index('modeling-064'))
        self.assertLess(ids.index('resources-051'), ids.index('resources-050'))
        self.assertLess(ids.index('resources-062'), ids.index('resources-048'))
        self.assertIn('至多一个', course['lessons']['resources-096']['rules'][0]['text'])
        self.assertIn('不放宽&mut', course['lessons']['resources-094']['rules'][1]['text'])
        self.assertIn('保守优化提示', course['lessons']['resources-098']['rules'][0]['text'])
        self.assertIn('fn first_two(values: &[i32]) -> Option<&[i32]>', course['lessons']['unsafe-slice-borrow']['source_files']['main.rs'])
        env = course['lessons']['engineering-074']['source_files']['main.rs']
        self.assertIn('let before = std::env::var_os(key);', env)
        self.assertIn('match before.as_ref()', env)
        self.assertIn('单线程', env)
        self.assertEqual(course['lessons']['resources-095']['original_expect']['warnings'], ['unnecessary_transmutes'])
        self.assertEqual(validate_structure(course, complete=True), [])

    def test_async_chapter_preserves_real_inputs_and_cleanup_contracts(self):
        course = load_course(self.root)
        chapter = next(d for d in course['domains'] if d['id'] == '13-tokio')
        self.assertEqual(len(chapter['lessons']), 70)
        rows = json.loads((self.root / 'content/13-tokio/outline.json').read_text())
        self.assertEqual(len({r['category'] for r in rows}), 13)
        self.assertEqual(len({(r['category'], r['topic']) for r in rows if r.get('topic')}), 19)
        for row in rows:
            lesson = course['lessons'][row['id']]
            self.assertEqual(row['rule'], ' '.join(r['text'] for r in lesson['rules']))
            self.assertNotIn('set_hook', '\n'.join(lesson['source_files'].values()))
        ids = chapter['lessons']
        self.assertLess(ids.index('traits-099'), ids.index('async-future-poll'))
        self.assertLess(ids.index('supplements-003'), ids.index('supplements-002'))
        self.assertLess(ids.index('supplements-082'), ids.index('async-lines-cancel'))
        self.assertIn('traits-080', ids)
        self.assertNotIn('supplements-057', course['lessons'])
        self.assertNotIn('supplements-087', course['lessons'])
        job = course['lessons']['supplements-024']
        driver = job['source_files']['src/main.rs']
        self.assertEqual(driver, job['challenge']['source_files']['src/main.rs'])
        self.assertIn('verify(40, 23, false).await;', driver)
        self.assertIn('dropped_at_return', driver)
        self.assertIn('必须实际执行输入Future', driver)
        self.assertIn('取消或超时的工作不得提交结果', driver)
        self.assertIn('processor(mut receiver: mpsc::Receiver<Job>)', job['source_files']['src/lib.rs'])
        peek = course['lessons']['async-tcp-peek']['source_files']['main.rs']
        self.assertIn('peeked[..n] != read_back[..n]', peek)
        self.assertIn('let joined = worker.await;', peek)
        self.assertIn('Ok(joined)', course['lessons']['supplements-013']['source_files']['main.rs'])
        self.assertEqual(validate_structure(course, complete=True), [])

    def test_json_chapter_distinguishes_shapes_and_field_policies(self):
        course = load_course(self.root)
        chapter = next(d for d in course['domains'] if d['id'] == '14-serde-json')
        self.assertEqual(len(chapter['lessons']), 16)
        rows = json.loads((self.root / 'content/14-serde-json/outline.json').read_text())
        self.assertEqual(len({r['category'] for r in rows}), 5)
        self.assertTrue(all(not r.get('topic') for r in rows))
        for row in rows:
            lesson = course['lessons'][row['id']]
            self.assertEqual(row['rule'], ' '.join(r['text'] for r in lesson['rules']))
            self.assertNotIn('use axum', lesson['source_files']['main.rs'])
            self.assertNotIn('#[tokio::', lesson['source_files']['main.rs'])
            self.assertNotIn('#[allow(', lesson['source_files']['main.rs'])
        ids = chapter['lessons']
        self.assertLess(ids.index('json-value'), ids.index('supplements-026'))
        self.assertLess(ids.index('json-enum-external'), ids.index('supplements-051'))
        self.assertLess(ids.index('json-enum-adjacent'), ids.index('modeling-071'))
        self.assertIn('必需字段缺失', course['lessons']['supplements-025']['rules'][0]['text'])
        self.assertIn('字段序列', course['lessons']['json-struct-sequence']['rules'][0]['text'])
        self.assertIn('多字段tuple', course['lessons']['supplements-051']['rules'][1]['text'])
        self.assertIn('is_null()', course['lessons']['supplements-061']['source_files']['main.rs'])
        self.assertEqual(validate_structure(course, complete=True), [])

    def test_web_chapter_preserves_actual_status_and_failure_cleanup(self):
        course = load_course(self.root)
        chapter = next(d for d in course['domains'] if d['id'] == '15-axum-web')
        self.assertEqual(len(chapter['lessons']), 40)
        rows = json.loads((self.root / 'content/15-axum-web/outline.json').read_text())
        self.assertEqual(len({r['category'] for r in rows}), 8)
        self.assertEqual(rows[0]['category'], 'HTTP消息与头字段')
        self.assertEqual(rows[5]['category'], '路由匹配与方法分派')
        self.assertEqual(len({(r['category'], r['topic']) for r in rows if r.get('topic')}), 6)
        for row in rows:
            if row['category'] in ('HTTP消息与头字段', '路由匹配与方法分派'):
                self.assertNotIn('topic', row)
                self.assertNotIn('topic', course['lessons'][row['id']])
            lesson = course['lessons'][row['id']]
            self.assertEqual(row['rule'], ' '.join(r['text'] for r in lesson['rules']))
            self.assertNotIn('set_hook', '\n'.join(lesson['source_files'].values()))
        ids = chapter['lessons']
        self.assertLess(ids.index('supplements-028'), ids.index('supplements-029'))
        self.assertLess(ids.index('web-body-kind'), ids.index('supplements-032'))
        self.assertLess(ids.index('supplements-037'), ids.index('supplements-040'))
        self.assertNotIn('supplements-089', course['lessons'])
        self.assertEqual(course['lessons']['web-json-nonfinite']['domain'], '15-axum-web')
        outer = course['lessons']['web-json-key-error']['source_files']['main.rs']
        self.assertIn('let outer_status=outer.status().as_u16();', outer)
        self.assertIn('outer status={outer_status}', outer)
        self.assertNotIn('println!("outer status=201', outer)
        body = course['lessons']['supplements-053']['source_files']['main.rs']
        self.assertIn('match to_bytes(body, 1024).await', body)
        self.assertIn('LengthLimitError', body)
        for id in ['supplements-037', 'supplements-038', 'supplements-040']:
            lesson = course['lessons'][id]
            main = lesson['source_files'][lesson['entry'] if id != 'supplements-040' else 'src/main.rs']
            self.assertIn('from_millis(500)', main)
            helper = lesson['source_files']['managed.rs' if id != 'supplements-040' else 'src/managed.rs']
            self.assertIn('&mut server', helper)
            self.assertLess(helper.index('server.abort()'), helper.index('let _ = server.await'))
        project = course['lessons']['supplements-040']
        self.assertEqual(project['source_files']['src/main.rs'], project['challenge']['source_files']['src/main.rs'])
        self.assertEqual(project['source_files']['src/managed.rs'], project['challenge']['source_files']['src/managed.rs'])
        self.assertIn('src/managed.rs', project['challenge']['readonly_files'])
        main = project['source_files']['src/main.rs']
        self.assertLess(main.index('let cleanup=managed::finish'), main.index('assert_eq!(created_status'))
        self.assertEqual(validate_structure(course, complete=True), [])

    def test_final_course_has_only_confirmed_chapters_and_retains_cargo_facets(self):
        course = load_course(self.root)
        self.assertEqual(len(course['domains']), 15)
        self.assertEqual(len(course['lessons']), 943)
        self.assertTrue(all(d['reworked'] for d in course['declaration']['domains']))
        self.assertEqual(
            {p.name for p in (self.root / 'content').iterdir() if p.is_dir()},
            {d['id'] for d in course['declaration']['domains']},
        )
        self.assertNotIn('engineering-003', course['lessons'])
        self.assertEqual(course['lessons']['engineering-001']['domain'], '08-engineering')
        self.assertEqual(course['lessons']['engineering-008']['domain'], '08-engineering')
        create = course['lessons']['engineering-001']['commands']
        note = next(i for i, x in enumerate(create) if x.get('file') == 'initialized/note.txt')
        init = next(i for i, x in enumerate(create) if x['action'] == 'cargo' and x['args'][0] == 'init')
        self.assertLess(note, init)
        self.assertEqual(course['lessons']['engineering-002']['experiment']['expect']['commands'][0]['exit_code'], 0)
        self.assertEqual(course['lessons']['engineering-002']['experiment']['expect']['commands'][1]['diagnostic'], 'E0080')
        self.assertEqual(course['lessons']['engineering-004']['original_expect']['commands'][3]['exit_code'], 101)
        self.assertEqual(validate_structure(course, complete=True), [])

    def test_complete_check_rejects_stale_total(self):
        self.change_manifest(lambda manifest: manifest.update(target_count=manifest['target_count'] - 1))
        errors = validate_structure(load_course(self.root), complete=True)
        self.assertTrue(any('target_count' in error for error in errors), errors)

    def test_complete_check_rejects_wrong_core_split_and_domain_count(self):
        def change(manifest):
            manifest['core_count'] -= 1
            manifest['supplement_count'] += 1
            manifest['domains'][0]['planned_count'] -= 1
        self.change_manifest(change)
        errors = validate_structure(load_course(self.root), complete=True)
        for key in ('core_count', 'supplement_count', '01-foundations'):
            self.assertTrue(any(key in error for error in errors), (key, errors))

    def test_catalog_rejects_stale_counts_instead_of_printing_them(self):
        self.change_manifest(lambda manifest: manifest.update(target_count=manifest['target_count'] - 1))
        with self.assertRaisesRegex(ValueError, 'target_count'):
            render(self.root)

    def test_complete_course_can_grow_beyond_six_hundred_lessons(self):
        course = load_course(self.root)
        lesson = dict(course['lessons']['foundations-001'], id='foundations-count-test')
        course['lessons'][lesson['id']] = lesson
        course['domains'][0]['lessons'].insert(1, lesson['id'])
        declaration = course['declaration']
        declaration['target_count'] += 1
        declaration['core_count'] += 1
        declaration['domains'][0]['planned_count'] += 1
        self.assertGreater(declaration['target_count'], 600)
        self.assertEqual(validate_structure(course, complete=True), [])

    def test_complete_check_uses_declared_scope_not_an_arbitrary_minimum_count(self):
        course = load_course(self.root)
        first = course['lessons']['foundations-001']
        course['lessons'] = {first['id']: first}
        for domain in course['domains']:
            domain['lessons'] = [first['id']] if domain['id'] == '01-foundations' else []
        declaration = course['declaration']
        declaration.update(target_count=1, core_count=1, supplement_count=0, redirects={})
        for domain in declaration['domains']:
            domain['planned_count'] = 1 if domain['id'] == '01-foundations' else 0
        course.pop('redirects', None)
        self.assertEqual(validate_structure(course, complete=True), [])
        declaration['target_count'] = 2
        self.assertTrue(any('target_count' in error for error in validate_structure(course, complete=True)))

    def test_reader_export_keeps_operations_and_dependencies_without_answers(self):
        with tempfile.TemporaryDirectory(prefix='reader-export-', dir=SCRATCH) as temporary:
            subprocess.run([sys.executable, '-B', str(ROOT / 'scripts/export_reader.py'),
                            str(self.root), temporary, '--target', 'engineering-077',
                            '--target', 'supplements-060'], check=True, capture_output=True)
            for id in ('engineering-077', 'supplements-060'):
                packet = json.loads((Path(temporary) / 'lessons' / id / 'reading.json').read_text())
                if id == 'engineering-077':
                    self.assertEqual(packet['commands'][1]['args'], ['test', '--lib'])
                    self.assertTrue(packet['commands'][1]['continue_on_error'])
                else:
                    self.assertIn('tokio', packet['runtime_manifest'])
                self.assertNotIn('expect', packet['experiment'])
                self.assertNotIn('answer', packet['quiz'])
                self.assertNotIn('expected', packet)


if __name__ == '__main__':
    unittest.main()
