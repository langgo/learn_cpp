import json
from pathlib import Path
import sys
import threading
import unittest
from urllib.error import HTTPError
from urllib.request import urlopen
from http.server import ThreadingHTTPServer

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'scripts'))
from course import load_course
from serve import Handler


class QuietHandler(Handler):
    def log_message(self, *args):
        pass


class CourseApiTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.server = ThreadingHTTPServer(('127.0.0.1', 0), QuietHandler)
        cls.thread = threading.Thread(target=cls.server.serve_forever, daemon=True)
        cls.thread.start()
        cls.base = f'http://127.0.0.1:{cls.server.server_port}'

    @classmethod
    def tearDownClass(cls):
        cls.server.shutdown()
        cls.server.server_close()
        cls.thread.join()

    def get(self, path):
        with urlopen(self.base + path, timeout=10) as response:
            return json.load(response)

    def test_page_and_assets_revalidate_after_a_course_update(self):
        for path in ('/', '/app.js', '/editor.js', '/api/course?summary=1'):
            with self.subTest(path=path), urlopen(self.base + path, timeout=10) as response:
                self.assertEqual(response.headers['Cache-Control'], 'no-cache')

    def test_summary_and_single_lesson_match_formal_source(self):
        summary = self.get('/api/course?summary=1')
        self.assertEqual(len(summary['lessons']), summary['declaration']['target_count'])
        self.assertNotIn('source_files', summary['lessons']['ownership-023'])
        current = self.get('/api/lesson/ownership-023')
        self.assertEqual(current, load_course()['lessons']['ownership-023'])
        self.assertIn('fn main()', current['source_files']['main.rs'])

    def test_full_course_api_remains_available_for_existing_validators(self):
        course = self.get('/api/course')
        self.assertIn('source_files', course['lessons']['engineering-056'])
        self.assertIn('source_files', course['lessons']['engineering-056']['challenge'])

    def test_unknown_or_retired_lesson_has_no_file_access(self):
        for id in ('missing-lesson', '..%2f..%2fAGENTS.md', 'ownership-076'):
            with self.subTest(id=id), self.assertRaises(HTTPError) as error:
                self.get('/api/lesson/' + id)
            self.assertEqual(error.exception.code, 404)
            self.assertEqual(json.load(error.exception)['error'], '课节不存在。')


if __name__ == '__main__':
    unittest.main()
