"""Load the human-readable source used by the page and validators."""

import json
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DOMAINS = [
    ('foundations', '起步、类型与表达式', 64), ('control', '函数、控制流与作用域', 48),
    ('ownership', '所有权、借用与生命周期', 64), ('modeling', '数据建模与模式', 48),
    ('traits', '泛型与 trait', 64), ('library', '集合、文本与迭代', 80),
    ('resources', '错误与资源管理', 56), ('engineering', 'Cargo、模块、宏与测试', 56),
    ('concurrency', '标准库线程与同步', 40), ('supplements', 'Tokio 与 Web 补充', 40),
]


def load_lesson(metadata, root=ROOT):
    item = json.loads(metadata.read_text())
    item['source_files'] = {name: (metadata.parent / name).read_text() for name in item['files']}
    expected_path = metadata.parent / 'expected.txt'
    item['expected'] = expected_path.read_text() if expected_path.exists() else ''
    item['source_path'] = str(metadata.relative_to(root))
    challenge = item.get('challenge')
    if challenge:
        starter = metadata.parent / challenge['starter_dir']
        challenge['source_files'] = {
            p.relative_to(starter).as_posix(): p.read_text()
            for p in sorted(starter.rglob('*')) if p.is_file() and p.suffix in ('.rs', '.toml', '.txt', '.lock', '.json')
        }
    return item


def load_course(root=ROOT, summary=False):
    lessons, domains = {}, []
    manifest_path = root / 'content' / 'course.json'
    declaration = json.loads(manifest_path.read_text()) if manifest_path.exists() else None
    declared = [(d['id'], d['title']) for d in declaration['domains']] if declaration else [(d, t) for d, t, _ in DOMAINS]
    for domain, title in declared:
        path = root / 'content' / domain
        outline_path = path / 'outline.json'
        outline = json.loads(outline_path.read_text()) if outline_path.exists() else []
        order = [item['id'] for item in outline]
        sources = {item['id']: path / 'lessons' / item['id'] / 'lesson.json' for item in outline} if summary else {
            p.parent.name: p for p in path.glob('lessons/*/lesson.json')
        }
        order += sorted(set(sources) - set(order))
        summaries = {item['id']: item for item in outline}
        ids = []
        for lesson_id in order:
            if lesson_id not in sources:
                continue
            metadata = sources[lesson_id]
            if summary:
                record = summaries[lesson_id]
                item = {key: record[key] for key in ('id', 'title', 'category', 'prerequisites')}
                if record.get('topic'):
                    item['topic'] = record['topic']
                item['rules'] = [{'text': record['rule']}]
                item['source_path'] = str(metadata.relative_to(root))
            else:
                item = load_lesson(metadata, root)
                if lesson_id in summaries:
                    record = summaries[lesson_id]
                    for key in ('id', 'title', 'category', 'topic', 'prerequisites'):
                        if record.get(key) != item.get(key):
                            raise ValueError(f'{lesson_id}: 大纲与课节 {key} 不一致')
            if item['id'] in lessons:
                raise ValueError('重复课节 ID: ' + item['id'])
            lessons[item['id']] = item
            ids.append(item['id'])
        domains.append({'id': domain, 'title': title, 'lessons': ids})
    result = {'title': 'Rust 互动教程', 'domains': domains, 'lessons': lessons, 'declaration': declaration}
    if declaration and declaration.get('redirects'):
        result['redirects'] = declaration['redirects']
    return result


def validate_counts(declaration, counts):
    if declaration is None:
        return ['缺少 content/course.json，无法核对完整课程计数。']
    errors = []
    actual = {'target_count': sum(counts.values()), 'core_count': 0, 'supplement_count': 0}
    for domain in declaration['domains']:
        count = counts.get(domain['id'], 0)
        if domain['planned_count'] != count:
            errors.append(f'{domain["id"]}: planned_count={domain["planned_count"]}，实际{count}')
        field = 'supplement_count' if domain['kind'] == 'supplement' else 'core_count'
        actual[field] += count
    for field, count in actual.items():
        if declaration[field] != count:
            errors.append(f'course.json {field}={declaration[field]}，实际{count}')
    return errors


def validate_hierarchy(items, strict=False):
    errors, categories, topics, depths = [], set(), set(), {}
    category_topics = {}
    previous_category, previous_topic = None, None
    for item in items:
        category, topic = item['category'], item.get('topic')
        if 'topic' in item and (not isinstance(topic, str) or not topic.strip()):
            errors.append(f'{item["id"]}: 子主题必须是非空文字')
            continue
        if category != previous_category:
            if strict and category in categories:
                errors.append(f'{item["id"]}: 知识类别不连续 {category}')
            categories.add(category)
            topics, previous_topic = set(), None
        if category in depths and depths[category] != bool(topic):
            errors.append(f'{item["id"]}: 同一知识类别混用三层与四层 {category}')
        depths[category] = bool(topic)
        if topic:
            category_topics.setdefault(category, set()).add(topic)
        if topic and topic != previous_topic:
            if topic in topics:
                errors.append(f'{item["id"]}: 子主题不连续 {topic}')
            topics.add(topic)
        previous_category, previous_topic = category, topic
    if strict:
        for category, names in category_topics.items():
            if len(names) == 1:
                errors.append(f'{category}: 只有一个子主题，应直接使用三层目录')
    return errors


def validate_structure(course, complete=False):
    errors, seen = [], set()
    for old_id, target in course.get('redirects', {}).items():
        if old_id in course['lessons'] or target not in course['lessons']:
            errors.append(f'{old_id}: 旧课节跳转无效 {target}')
    declarations = {item['id']: item for item in (course.get('declaration') or {}).get('domains', [])}
    for domain in course['domains']:
        items = [course['lessons'][id] for id in domain['lessons']]
        # 逐章迁移期间保留未重整章节的问题；已重整章不允许用显示层掩盖混排。
        errors += validate_hierarchy(items, strict=declarations.get(domain['id'], {}).get('reworked', False))
        for lesson_id in domain['lessons']:
            lesson = course['lessons'][lesson_id]
            for prerequisite in lesson.get('prerequisites', []):
                if prerequisite not in seen:
                    errors.append(f'{lesson_id}: 先修尚未出现 {prerequisite}')
            seen.add(lesson_id)
            files = lesson['source_files']
            for step in lesson['steps']:
                focus = step['focus']
                if focus['file'] not in files or files[focus['file']].count(focus['needle']) != 1:
                    errors.append(f'{lesson_id}: 步骤代码定位不唯一 {focus}')
            experiment = lesson['experiment']
            if experiment['file'] not in files or files[experiment['file']].count(experiment['from']) != 1:
                errors.append(f'{lesson_id}: 实验改动位置不唯一')
            if not 2 <= len(lesson['steps']) <= 6:
                errors.append(f'{lesson_id}: 缺少实质分步讲解')
            if len(lesson['quiz']['options']) < 2 or not 0 <= lesson['quiz']['answer'] < len(lesson['quiz']['options']):
                errors.append(f'{lesson_id}: 理解题格式无效')
            if lesson.get('challenge'):
                challenge = lesson['challenge']
                if not challenge.get('source_files') or challenge['entry'] not in challenge['source_files']:
                    errors.append(f'{lesson_id}: 练习起始文件缺失')
                for name in challenge.get('readonly_files', []):
                    if name not in challenge['source_files']:
                        errors.append(f'{lesson_id}: 练习验收文件缺失 {name}')
    if complete:
        errors += validate_counts(course.get('declaration'), {
            domain['id']: len(domain['lessons']) for domain in course['domains']
        })
    return errors
