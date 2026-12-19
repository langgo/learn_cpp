"""Generate the lesson catalog from the formal course and outline sources."""

import argparse
import json
from pathlib import Path

from course import ROOT, validate_counts, validate_hierarchy


def render(root=ROOT):
    course = json.loads((root / 'content' / 'course.json').read_text())
    outlines = {
        domain['id']: json.loads((root / 'content' / domain['outline']).read_text())
        for domain in course['domains']
    }
    errors = validate_counts(course, {key: len(items) for key, items in outlines.items()})
    for domain in course['domains']:
        errors += validate_hierarchy(outlines[domain['id']], strict=domain.get('reworked', False))
    if errors:
        raise ValueError('目录计数不一致：' + '; '.join(errors))
    lines = ['# Rust 完整知识点大纲', '',
             f'正式制作清单{course["target_count"]}节：{course["core_count"]}节语言与标准库主干，'
             f'{course["supplement_count"]}节Tokio/Web补充。实际验收范围见VERIFICATION.md。', '']
    for number, domain in enumerate(course['domains'], 1):
        items = outlines[domain['id']]
        lines += [f'## {number:02d} {domain["title"]}（{len(items)} 节）', '']
        category, topic = None, None
        for item in items:
            if category != item['category']:
                category, topic = item['category'], None
                lines += ['### ' + category, '']
            if item.get('topic') and topic != item['topic']:
                topic = item['topic']
                lines += ['#### ' + topic, '']
            link = f'index.html#{item["id"]}'
            lines.append(f'- `{item["id"]}` [{item["title"]}]({link})：{item["rule"]}')
        lines.append('')
    return '\n'.join(lines) + '\n'


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--check', action='store_true')
    args = parser.parse_args()
    target = ROOT / 'CATALOG.md'
    text = render()
    if args.check:
        if target.read_text() != text:
            raise SystemExit('目录生成物已过期，请运行build_catalog.py。')
        print('目录与正式课件大纲一致。')
    else:
        target.write_text(text)
        print('已生成完整知识点目录。')


if __name__ == '__main__':
    main()
