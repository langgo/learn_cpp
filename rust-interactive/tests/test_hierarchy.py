"""Three-/four-level course metadata uses the same source for all readers."""
import json
from pathlib import Path
import shutil
import subprocess
import sys
import tempfile
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'scripts'))
from build_catalog import render
from course import ROOT, load_course, validate_hierarchy, validate_structure
from runner import SCRATCH


class HierarchyTests(unittest.TestCase):
    def setUp(self):
        SCRATCH.mkdir(parents=True, exist_ok=True)
        temporary = tempfile.TemporaryDirectory(prefix='hierarchy-', dir=SCRATCH)
        self.addCleanup(temporary.cleanup)
        self.root = Path(temporary.name)
        self.items = []
        source = ROOT / 'content/01-foundations/lessons/foundations-001'
        for id, category, topic in [('one', '起点', None), ('two', '通信', '队列'), ('three', '通信', '状态')]:
            target = self.root / 'content/pilot/lessons' / id
            shutil.copytree(source, target)
            lesson = json.loads((target / 'lesson.json').read_text())
            lesson.update(id=id, title=id, domain='pilot', category=category, prerequisites=[] if id == 'one' else ['one'])
            if topic:
                lesson['topic'] = topic
            (target / 'lesson.json').write_text(json.dumps(lesson))
            self.items.append({key: lesson[key] for key in ('id', 'title', 'category', 'prerequisites')})
            self.items[-1]['rule'] = ' '.join(rule['text'] for rule in lesson['rules'])
            if topic:
                self.items[-1]['topic'] = topic
        self.outline = self.root / 'content/pilot/outline.json'
        self.outline.write_text(json.dumps(self.items))
        self.manifest = {'title': 'pilot', 'target_count': 3, 'core_count': 3, 'supplement_count': 0,
                         'domains': [{'id': 'pilot', 'title': 'pilot', 'kind': 'core', 'planned_count': 3,
                                      'outline': 'pilot/outline.json', 'reworked': True}]}
        (self.root / 'content/course.json').write_text(json.dumps(self.manifest))

    def test_summary_full_catalog_and_reader_preserve_topic(self):
        full, summary = load_course(self.root), load_course(self.root, summary=True)
        self.assertEqual(validate_structure(full, complete=True), [])
        for id in ('one', 'two', 'three'):
            self.assertEqual(full['lessons'][id].get('topic'), summary['lessons'][id].get('topic'))
        text = render(self.root)
        self.assertIn('### 起点', text)
        self.assertIn('#### 队列', text)
        self.assertIn('#### 状态', text)
        self.assertNotIn('topic', full['lessons']['one'])
        self.assertNotIn('topic', summary['lessons']['one'])
        output = self.root / 'reader'
        subprocess.run([sys.executable, '-B', str(ROOT / 'scripts/export_reader.py'), str(self.root), str(output),
                        '--target', 'two'], check=True, capture_output=True)
        reading = json.loads((output / 'lessons/two/reading.json').read_text())
        self.assertEqual(reading['topic'], '队列')
        self.assertNotIn('answer', reading['quiz'])
        self.assertNotIn('expect', reading['experiment'])

    def test_rejects_nonconsecutive_categories_in_reworked_chapter(self):
        items = [{'id': str(n), 'category': c} for n, c in enumerate(['A', 'B', 'A'])]
        self.assertTrue(any('知识类别不连续' in error for error in validate_hierarchy(items, strict=True)))
        self.assertEqual(validate_hierarchy(items), [], 'Unreworked content remains visible, not silently repaired')

    def test_rejects_nonconsecutive_topics(self):
        items = [{'id': str(n), 'category': 'A', 'topic': t} for n, t in enumerate(['a', 'b', 'a'])]
        self.assertTrue(any('子主题不连续' in error for error in validate_hierarchy(items)))

    def test_rejects_mixed_depth_and_empty_or_invalid_topic(self):
        for topic in ('', ' ', 7):
            self.assertTrue(any('非空文字' in e for e in validate_hierarchy([{'id': 'x', 'category': 'A', 'topic': topic}])))
        self.assertTrue(any('混用三层与四层' in e for e in validate_hierarchy(self.items[:2] + [{'id': 'last', 'category': '通信'}])))

    def test_rejects_redundant_single_topic_in_reworked_category(self):
        items = [{'id': str(n), 'category': 'A', 'topic': '唯一分组'} for n in range(3)]
        self.assertTrue(any('只有一个子主题' in e for e in validate_hierarchy(items, strict=True)))
        self.assertEqual(validate_hierarchy(items), [], 'Historical unreworked metadata is not silently changed')
        self.assertEqual(validate_hierarchy([{'id': 'one', 'category': 'A'}], strict=True), [])
        items[-1]['topic'] = '另一分组'
        self.assertEqual(validate_hierarchy(items, strict=True), [])

    def test_catalog_rejects_redundant_single_topic(self):
        self.items[2]['topic'] = '队列'
        self.outline.write_text(json.dumps(self.items))
        with self.assertRaisesRegex(ValueError, '只有一个子主题'):
            render(self.root)

    def test_loader_rejects_outline_lesson_topic_mismatch(self):
        self.items[1]['topic'] = '不同主题'
        self.outline.write_text(json.dumps(self.items))
        with self.assertRaisesRegex(ValueError, '大纲与课节 topic 不一致'):
            load_course(self.root)

    def test_catalog_rejects_invalid_hierarchy(self):
        self.items[2].pop('topic')
        self.outline.write_text(json.dumps(self.items))
        with self.assertRaisesRegex(ValueError, '混用三层与四层'):
            render(self.root)


if __name__ == '__main__':
    unittest.main()
