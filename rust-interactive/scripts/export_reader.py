"""Export frozen lessons and prerequisites without quiz or experiment answers."""

import argparse
from hashlib import sha256
import json
from pathlib import Path

from course import load_course
from runner import manifest as cargo_manifest


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('snapshot', type=Path)
    parser.add_argument('output', type=Path)
    parser.add_argument('--target', action='append', required=True)
    args = parser.parse_args()
    course = load_course(args.snapshot)
    needed = set()
    def include(id):
        if id in needed:
            return
        needed.add(id)
        for predecessor in course['lessons'][id].get('prerequisites', []):
            include(predecessor)
    for id in args.target:
        include(id)
    args.output.mkdir(parents=True, exist_ok=True)
    manifest, order = {}, []
    for domain in course['domains']:
        for id in domain['lessons']:
            if id not in needed:
                continue
            item = course['lessons'][id]
            reading = {key: item[key] for key in ('id', 'title', 'category', 'domain', 'question', 'prerequisites',
                       'entry', 'profile', 'action', 'input', 'args', 'rules', 'steps', 'source_files')}
            if item.get('topic'):
                reading['topic'] = item['topic']
            if item.get('commands'):
                reading['commands'] = item['commands']
            if 'Cargo.toml' not in item['source_files']:
                reading['runtime_manifest'] = cargo_manifest(item['profile'])
            reading['experiment'] = {key: value for key, value in item['experiment'].items() if key not in ('expect',)}
            reading['quiz'] = {key: value for key, value in item['quiz'].items() if key in ('question', 'options')}
            if item.get('challenge'):
                reading['challenge'] = {key: value for key, value in item['challenge'].items() if key in
                    ('goal', 'hint', 'entry', 'test_action', 'readonly_files', 'source_files')}
            path = args.output / 'lessons' / id / 'reading.json'
            path.parent.mkdir(parents=True, exist_ok=True)
            path.write_text(json.dumps(reading, ensure_ascii=False, indent=2) + '\n')
            original = args.snapshot / item['source_path']
            manifest[item['source_path']] = sha256(original.read_bytes()).hexdigest()
            order.append(id)
    index = {'targets': args.target, 'reading_order': order, 'source_files': manifest,
             'instructions': '只读目标与其先修。先保存规则复述和变体预测，再运行。参考答案不在此包。'}
    (args.output / 'index.json').write_text(json.dumps(index, ensure_ascii=False, indent=2) + '\n')
    print(json.dumps({'targets': len(args.target), 'lessons_with_prerequisites': len(order)}, ensure_ascii=False))


if __name__ == '__main__':
    main()
