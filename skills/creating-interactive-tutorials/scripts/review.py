"""Freeze teaching sources, check coverage records, and export assessed titles.

The checks cover record integrity, arithmetic, and the presence of audit evidence.
The parent agent judges rule coverage, question originality and observed behavior.
"""

import argparse
from concurrent.futures import ThreadPoolExecutor
from datetime import datetime, timezone
from hashlib import sha256
import io
import json
import os
from pathlib import Path, PurePosixPath
import re
import shutil
import sys


class ReviewError(ValueError):
    pass


def require(condition, message):
    if not condition:
        raise ReviewError(message)


def read_json(path):
    return json.loads(path.read_text(encoding='utf-8'))


def text_field(record, key):
    value = record.get(key)
    require(isinstance(value, str) and bool(value.strip()), f'missing text: {key}')
    return value


def parse_time(value):
    require(isinstance(value, str), 'timestamp must be an ISO 8601 string')
    # Python 3.9 accepts only three or six fractional digits.
    normalized = re.sub(r'\.(\d+)(?=Z$|[+-]\d)', lambda m: '.' + m[1][:6].ljust(6, '0'), value)
    parsed = datetime.fromisoformat(normalized.replace('Z', '+00:00'))
    require(parsed.tzinfo is not None, 'timestamp must include a timezone')
    return parsed


def inventory(directory):
    require(directory.is_dir() and not directory.is_symlink(), 'snapshot source must be a directory')

    def scan(current, prefix):
        with os.scandir(current) as entries:
            children = sorted(entries, key=lambda entry: os.path.normcase(entry.name))
        for entry in children:
            require(not entry.is_symlink(), f'symlinks are not supported: {entry.path}')
            name = prefix + entry.name
            if entry.is_dir(follow_symlinks=False):
                yield from scan(entry.path, name + '/')
            elif entry.is_file(follow_symlinks=False):
                yield name, entry.path

    def read_group(group):
        digests = {}
        for name, path in group:
            with io.open(path, 'rb') as source:
                digests[name] = sha256(source.read()).hexdigest()
        return digests

    # Keep component order even when file reads complete out of order.
    paths = list(scan(directory, ''))
    if len(paths) < 128:
        files = read_group(paths)
    else:
        files = {}
        groups = (paths[index:index + 32] for index in range(0, len(paths), 32))
        with ThreadPoolExecutor(max_workers=4) as executor:
            for group in executor.map(read_group, groups):
                files.update(group)
    require(bool(files), 'snapshot source is empty')
    combined = sha256()
    for name, digest in files.items():
        combined.update(name.encode('utf-8') + b'\0' + bytes.fromhex(digest))
    return files, combined.hexdigest()


def freeze(source, destination):
    source, destination = Path(source).absolute(), Path(destination).absolute()
    require(not source.is_symlink(), 'snapshot source must be a directory, not a symlink')
    source = source.resolve()
    require(not destination.exists() and not destination.is_symlink(), 'snapshot destination already exists')
    require(not destination.resolve().is_relative_to(source), 'snapshot destination must be outside the source')
    # Inventory first: reject unsupported sources before making a destination.
    files, digest = inventory(source)
    destination.mkdir(parents=True)
    try:
        shutil.copytree(source, destination / 'content', symlinks=True)
        copied, copied_digest = inventory(destination / 'content')
        require(copied == files and copied_digest == digest, 'source changed during snapshot creation')
        manifest = {
            'schema_version': 2,
            'created_at': datetime.now(timezone.utc).isoformat(),
            'sha256': digest,
            'files': files,
        }
        payload = (json.dumps(manifest, ensure_ascii=False, indent=2) + '\n').encode('utf-8')
        (destination / 'manifest.json').write_bytes(payload)
        return {'snapshot': str(destination), 'sha256': digest, 'files': len(files),
                'created_at': manifest['created_at'], 'manifest_sha256': sha256(payload).hexdigest()}
    except Exception:
        # Only remove the new destination owned by this call, never a prior snapshot.
        shutil.rmtree(destination)
        raise


def load_snapshot(directory, expected_digest, expected_manifest_digest=None):
    payload = (directory / 'manifest.json').read_bytes()
    manifest = json.loads(payload)
    version = manifest.get('schema_version')
    require(version in (1, 2), 'unsupported snapshot schema')
    if version == 2 or expected_manifest_digest is not None:
        require(sha256(payload).hexdigest() == expected_manifest_digest, 'snapshot manifest digest mismatch')
    files, digest = inventory(directory / 'content')
    require(files == manifest.get('files'), 'snapshot file inventory changed')
    require(digest == manifest.get('sha256') == expected_digest, 'snapshot digest mismatch')
    parse_time(manifest['created_at'])
    return manifest, expected_manifest_digest


def selected_json_text(value, pointer):
    require(isinstance(pointer, str) and (pointer == '' or pointer.startswith('/')),
            'json_pointer must be empty or start with /')
    for part in pointer.split('/')[1:] if pointer else []:
        require(re.search(r'~(?![01])', part) is None, 'invalid json_pointer escape')
        key = part.replace('~1', '/').replace('~0', '~')
        if isinstance(value, dict):
            require(key in value, f'json_pointer key is missing: {key}')
            value = value[key]
        elif isinstance(value, list):
            require(re.fullmatch(r'0|[1-9][0-9]*', key) is not None,
                    'json_pointer array index must be a nonnegative integer')
            position = int(key)
            require(position < len(value), 'json_pointer array index is out of range')
            value = value[position]
        else:
            raise ReviewError('json_pointer cannot continue through a scalar')
    require(isinstance(value, str), 'json_pointer must select a text field')
    return value


def check_evidence(evidence, content, files, sources, decoded):
    require(isinstance(evidence, list), 'evidence must be a list')
    for entry in evidence:
        name = text_field(entry, 'path')
        path = PurePosixPath(name)
        require(not path.is_absolute() and '..' not in path.parts and name in files,
                f'evidence path is not in the snapshot: {name}')
        quote = text_field(entry, 'quote')
        source = verified_text(content, name, files[name], sources)
        path = content / name
        if 'json_pointer' in entry:
            if path not in decoded:
                decoded[path] = json.loads(source)
            source = selected_json_text(decoded[path], entry['json_pointer'])
        require(quote in source, f'evidence quote is not in snapshot file: {name}')


def verified_text(content, name, digest, sources):
    path = content / name
    if path not in sources:
        payload = path.read_bytes()
        require(sha256(payload).hexdigest() == digest, f'snapshot evidence changed: {name}')
        sources[path] = payload.decode('utf-8').replace('\r\n', '\n').replace('\r', '\n')
    return sources[path]


def domain_plan(domains, question_count):
    require(isinstance(domains, list) and 1 <= len(domains) <= question_count,
            'coverage_domains must list the planned primary domains within the round question count')
    require(all(isinstance(domain, str) and domain and domain == domain.strip() for domain in domains),
            'coverage_domains entries must be nonempty text without surrounding whitespace')
    require(len(set(domains)) == len(domains), 'coverage_domains entries must be unique')
    return domains


def release_coverage(release_source, latest_manifest, streak_evidence, revalidations, passing_score):
    require(latest_manifest is not None, 'release source requires at least one settled round')
    files, digest = inventory(Path(release_source).resolve())
    require(digest == latest_manifest['sha256'], 'release source differs from the latest round snapshot')
    changed = {}
    for number, question_evidence in streak_evidence:
        changed_questions = [
            {name for name, expected in evidence if files.get(name) != expected}
            for evidence in question_evidence
        ]
        if sum(not paths for paths in changed_questions) < passing_score:
            changed[number] = sorted(set().union(*changed_questions))
    confirmed = set()
    seen_digests = set()
    for revalidation in revalidations:
        source_digest = text_field(revalidation, 'source_sha256')
        require(re.fullmatch(r'[0-9a-f]{64}', source_digest) is not None and source_digest not in seen_digests,
                'release revalidation source digests must be distinct SHA-256 values')
        seen_digests.add(source_digest)
        if source_digest != digest:
            continue
        entries = revalidation.get('rounds')
        require(isinstance(entries, list), 'release revalidation rounds must be a list')
        seen_rounds = set()
        for entry in entries:
            number = entry.get('number')
            require(type(number) is int and number > 0 and number not in seen_rounds,
                    'release revalidation must identify distinct positive round numbers')
            seen_rounds.add(number)
            if number not in changed:
                continue
            paths = entry.get('paths')
            require(isinstance(paths, list) and sorted(paths) == changed[number],
                    f'release revalidation must list every changed evidence path for round {number}')
            text_field(entry, 'review_note')
            confirmed.add(number)
    pending = [{'round': number, 'paths': paths} for number, paths in changed.items() if number not in confirmed]
    last_pending = max((entry['round'] for entry in pending), default=0)
    return {
        'release_source_sha256': digest,
        'release_streak': sum(number > last_pending for number, _ in streak_evidence),
        'changed_streak_evidence': pending,
    }


def review_file(record_dir, name):
    path = Path(name)
    resolved = (record_dir / path).resolve()
    require(not path.is_absolute() and resolved.is_relative_to(record_dir),
            'receipt must be relative to the review directory')
    require(resolved.is_file() and resolved.stat().st_size > 0, f'missing or empty receipt: {name}')
    return resolved


def release_proof_issues(rounds, record_dir, earlier_ids):
    issues, receipt_bytes, used_anchors = [], {}, set()
    for round_data in rounds:
        number = round_data['number']
        blind = {}
        try:
            text_field(round_data, 'question_basis')
            blind = read_json(review_file(record_dir, text_field(round_data, 'blind_answers')))
            require(isinstance(blind, dict), 'blind_answers must map question IDs to original answers')
            text_field(round_data, 'grader')
        except (ValueError, OSError) as exc:
            issues.append({'round': number, 'reason': str(exc)})
        for question in round_data['questions']:
            identifier = question['id']
            try:
                text_field(question, 'title')
                neighbors = question.get('compared_with')
                require(isinstance(neighbors, list) and all(isinstance(i, str) and i in earlier_ids for i in neighbors),
                        'compared_with must list existing earlier question IDs')
                require(isinstance(blind, dict) and blind.get(identifier) == question['parent_answer'],
                        'parent_answer differs from or is missing in the original blind answers')
                reasoning = [' '.join(text_field(rule, 'reasoning').split()).casefold()
                             for rule in question['rules'] if rule['covered']]
                require(len(reasoning) == len(set(reasoning)), 'covered rules need distinct reasoning')
                verification = question.get('verification')
                require(isinstance(verification, dict), 'missing question verification')
                method = text_field(verification, 'method')
                require(method in ('run', 'static'), 'verification method must be run or static')
                text_field(verification, 'result')
                if method == 'run':
                    receipt = review_file(record_dir, text_field(verification, 'receipt'))
                    name = receipt.relative_to(record_dir).as_posix()
                    if name not in receipt_bytes:
                        receipt_bytes[name] = receipt.read_bytes()
                    anchor = text_field(verification, 'receipt_anchor')
                    require(anchor.encode('utf-8') in receipt_bytes[name], 'receipt_anchor missing in replay receipt')
                    require((name, anchor) not in used_anchors, 'receipt_anchor already used in this shared receipt')
                    used_anchors.add((name, anchor))
            except (ValueError, OSError) as exc:
                issues.append({'round': number, 'question': identifier, 'reason': str(exc)})
            earlier_ids.add(identifier)
    return issues, {name: sha256(raw).hexdigest() for name, raw in receipt_bytes.items()}


def check_release_review(data, result, record_dir, required_streak):
    rounds = data['rounds']
    candidates = rounds[-required_streak:]
    earlier = {q['id'] for r in rounds[:-required_streak] for q in r['questions']}
    issues, receipts = release_proof_issues(candidates, record_dir, earlier)
    ids = [q['id'] for r in candidates for q in r['questions']]
    # Bind the review to the history used for deduplication, the actual release
    # settings, and the replay bytes. The independent report is produced last.
    inputs = {key: value for key, value in data.items() if key != 'release_review'}
    encoded = json.dumps([inputs, result, receipts], ensure_ascii=False, sort_keys=True,
                         separators=(',', ':')).encode('utf-8')
    digest = sha256(encoded).hexdigest()
    result.update(release_review_sha256=digest, review_question_ids=ids,
                  proof_issues=issues, review_status='pending_review')
    if not issues:
        try:
            report = read_json(review_file(record_dir, text_field(data, 'release_review')))
            require(isinstance(report, dict), 'release review must be a JSON object')
            require(text_field(report, 'input_sha256') == digest, 'release review is for different inputs')
            reviewer = text_field(report, 'reviewer').strip()
            participants = {r['agent']['task_id'].strip() for r in rounds}
            participants.update(r['grader'].strip() for r in rounds if isinstance(r.get('grader'), str))
            require(reviewer not in participants, 'release reviewer also authored or graded a round')
            decisions = report.get('decisions')
            require(isinstance(decisions, dict) and set(decisions) == set(ids),
                    'release review decisions must match all candidate question IDs')
            for identifier in ids:
                decision = decisions[identifier]
                require(isinstance(decision, dict), f'invalid review decision: {identifier}')
                verdict = text_field(decision, 'verdict')
                require(verdict in ('confirm', 'revise'), f'invalid review verdict: {identifier}')
                reason = text_field(decision, 'reason')
                if verdict == 'revise':
                    issues.append({'question': identifier, 'reason': reason})
            result['review_status'] = 'revision_required' if issues else 'review_confirmed'
        except (ValueError, OSError) as exc:
            issues.append({'reason': str(exc)})
    result['coverage_gate_passed'] = not issues


def check(record_path, questions_per_round=10, required_streak=None, *, passing_score=None,
          require_breadth=False, release_source=None, require_proof=False):
    require(type(questions_per_round) is int and questions_per_round > 0, 'question count must be positive')
    record_path = Path(record_path).resolve()
    data = read_json(record_path)
    require(data.get('schema_version') == 1, 'unsupported review schema')
    topic = text_field(data, 'topic')
    acceptance = data.get('acceptance', {})
    require(isinstance(acceptance, dict), 'acceptance must be an object')
    acceptance_start = acceptance.get('start_round', 1)
    require(type(acceptance_start) is int and acceptance_start >= 1, 'acceptance start_round must be positive')
    if acceptance:
        text_field(acceptance, 'reason')
    if required_streak is None:
        required_streak = acceptance.get('required_streak', 5)
    if passing_score is None:
        passing_score = acceptance.get('passing_score', questions_per_round)
    require(type(required_streak) is int and required_streak > 0, 'required streak must be positive')
    require(type(passing_score) is int and 1 <= passing_score <= questions_per_round,
            'passing score must be between 1 and the question count')
    domains = data.get('coverage_domains')
    if require_breadth or 'coverage_domains' in data:
        domains = domain_plan(domains, questions_per_round)
    rounds = data.get('rounds')
    require(isinstance(rounds, list), 'rounds must be a list')
    changes = data.get('scope_changes', [])
    require(isinstance(changes, list), 'scope_changes must be a list')
    scope_changes = {}
    previous_change = 0
    for change in changes:
        start = change.get('start_round')
        require(type(start) is int and start > previous_change, 'scope changes must have increasing start_round values')
        text_field(change, 'reason')
        scope_changes[start] = domain_plan(change.get('coverage_domains'), questions_per_round)
        previous_change = start
    seen_ids, seen_questions, seen_agents = set(), set(), set()
    scores, details = [], []
    streak = best = 0
    previous = None
    previous_request = None
    latest_manifest = None
    latest_streak_evidence = []
    snapshots = {}
    sources, decoded = {}, {}
    for round_data in rounds:
        number = round_data.get('number')
        require(type(number) is int and number > 0, 'round number must be a positive integer')
        require(previous is None or number == previous + 1, 'round numbers must be consecutive and ordered')
        previous = number
        if number in scope_changes:
            domains = scope_changes.pop(number)
            streak = 0
            latest_streak_evidence.clear()
        if number == acceptance_start:
            streak = best = 0
            latest_streak_evidence.clear()
        snapshot = (record_path.parent / text_field(round_data, 'snapshot')).resolve()
        fingerprint = text_field(round_data, 'snapshot_sha256')
        manifest_digest = round_data.get('snapshot_manifest_sha256')
        if 'snapshot_manifest_sha256' in round_data:
            manifest_digest = text_field(round_data, 'snapshot_manifest_sha256')
        if snapshot not in snapshots:
            snapshots[snapshot] = load_snapshot(snapshot, fingerprint, manifest_digest)
        manifest, verified_manifest_digest = snapshots[snapshot]
        require(manifest['sha256'] == fingerprint, 'snapshot digest mismatch between rounds')
        require(verified_manifest_digest == manifest_digest, 'snapshot manifest digest mismatch between rounds')
        latest_manifest = manifest
        requested = parse_time(round_data['requested_at'])
        require(parse_time(manifest['created_at']) <= requested, 'snapshot must be created before requesting questions')
        require(previous_request is None or requested >= previous_request, 'request times must follow round order')
        previous_request = requested
        agent = round_data.get('agent', {})
        task_id = text_field(agent, 'task_id')
        require(task_id not in seen_agents, 'each round requires a new question agent')
        seen_agents.add(task_id)
        require(agent.get('fork_turns') == 'none', 'question agent must use fork_turns=none')
        text_field(round_data, 'prompt')
        questions = round_data.get('questions')
        require(isinstance(questions, list) and len(questions) == questions_per_round,
                f'round {number} requires exactly {questions_per_round} questions')
        score = 0
        current_ids = set()
        question_domains = {}
        round_evidence = []
        domain_counts = dict.fromkeys(domains or (), 0)
        for question in questions:
            identifier = text_field(question, 'id')
            require(identifier not in seen_ids, f'duplicate question id: {identifier}')
            seen_ids.add(identifier)
            current_ids.add(identifier)
            if domain_counts:
                domain = text_field(question, 'primary_domain')
                require(domain in domain_counts, f'unknown primary_domain for {identifier}: {domain}')
                domain_counts[domain] += 1
                question_domains[identifier] = domain
            body = text_field(question, 'question').replace('\r\n', '\n').replace('\r', '\n')
            require(body not in seen_questions, f'duplicate question text: {identifier}')
            seen_questions.add(body)
            for field in ('answer', 'explanation', 'parent_answer', 'dedup_note'):
                text_field(question, field)
            rules = question.get('rules')
            require(isinstance(rules, list) and bool(rules), f'question {identifier} needs required rules')
            question_evidence = set()
            for rule in rules:
                text_field(rule, 'rule')
                require(type(rule.get('covered')) is bool, 'covered must be a JSON boolean')
                evidence = rule.get('evidence', [])
                check_evidence(evidence, snapshot / 'content', manifest['files'], sources, decoded)
                if rule['covered']:
                    require(bool(evidence), f'covered rule needs a baseline quote: {identifier}')
                    question_evidence.update((item['path'], manifest['files'][item['path']]) for item in evidence)
                else:
                    text_field(rule, 'gap')
            if all(rule['covered'] for rule in rules):
                score += 1
                round_evidence.append(question_evidence)
        missing_domains = sorted(domain for domain, count in domain_counts.items() if count == 0)
        require(not missing_domains, f'round {number} is missing primary domains: {", ".join(missing_domains)}')
        replacements = round_data.get('replacements', [])
        require(isinstance(replacements, list), 'replacements must be a list')
        for replacement in replacements:
            kind = replacement.get('kind')
            require(kind in ('duplicate', 'out_of_scope', 'domain_mismatch'),
                    'replacement kind must be duplicate, out_of_scope or domain_mismatch')
            for field in ('question', 'reason'):
                text_field(replacement, field)
            if kind == 'duplicate':
                text_field(replacement, 'duplicate_of')
            elif kind == 'out_of_scope':
                text_field(replacement, 'scope_note')
                require('duplicate_of' not in replacement, 'out_of_scope replacement must not claim a duplicate')
            replacement_id = replacement.get('replacement_id')
            require(replacement_id in current_ids, 'replacement must identify an effective question in this round')
            if kind == 'domain_mismatch':
                original = text_field(replacement, 'original_primary_domain')
                required = text_field(replacement, 'required_domain')
                require(original in domain_counts and required in domain_counts and original != required,
                        'domain_mismatch must identify different planned domains')
                require(question_domains.get(replacement_id) == required, 'replacement must test the required domain')
        threshold = passing_score if number >= acceptance_start else questions_per_round
        streak = streak + 1 if score >= threshold else 0
        if streak:
            latest_streak_evidence.append((number, round_evidence))
        else:
            latest_streak_evidence.clear()
        best = max(best, streak)
        scores.append(score)
        detail = {'number': number, 'score': score, 'streak': streak}
        if domain_counts:
            detail['domain_counts'] = domain_counts
        details.append(detail)
    require(not scope_changes or (previous is not None and set(scope_changes) == {previous + 1}),
            'scope changes must refer to a recorded round or the next round')
    require(acceptance_start <= (previous or 0) + 1,
            'acceptance must begin at a recorded round or the next round')
    if acceptance_start == (previous or 0) + 1:
        best = 0
    if scope_changes or acceptance_start == (previous or 0) + 1:
        streak = 0
        latest_streak_evidence.clear()
    result = {
        'topic': topic, 'rounds': details, 'scores': scores,
        'questions_per_round': questions_per_round, 'required_streak': required_streak,
        'passing_score': passing_score, 'acceptance_start_round': acceptance_start,
        'streak': streak, 'best_streak': best, 'coverage_gate_passed': streak >= required_streak,
    }
    if release_source is not None:
        revalidations = data.get('release_revalidation', [])
        if isinstance(revalidations, dict):
            revalidations = [revalidations]
        require(isinstance(revalidations, list), 'release_revalidation must be a list of release records')
        result.update(release_coverage(release_source, latest_manifest, latest_streak_evidence,
                                       revalidations, passing_score))
        result['coverage_gate_passed'] = result['release_streak'] >= required_streak
    result['review_status'] = 'counts_only'
    if require_proof:
        if result['coverage_gate_passed']:
            check_release_review(data, result, record_path.parent, required_streak)
        else:
            result.update(proof_issues=[], review_status='below_threshold')
    return result


def question_titles(record, api_terms=(), *, complete=False):
    data = read_json(record)
    groups = {domain: [] for domain in data.get('coverage_domains', [])}
    api_pattern = re.compile(r'[A-Za-z_][A-Za-z_0-9]*(?:\.[A-Za-z_][A-Za-z_0-9]*)*')
    require(all(api_pattern.fullmatch(term) for term in api_terms),
            'API terms must be identifier names or dotted prefixes')
    api_prefixes = tuple(f'{term}.' for term in api_terms)
    simple_terms = {term for term in api_terms if '.' not in term}
    api_references = {}
    for entry in data['rounds']:
        for question in entry['questions']:
            if 'title' not in question or 'primary_domain' not in question:
                require(not complete, f'missing public title or primary domain: {question.get("id")}')
                continue
            domain = text_field(question, 'primary_domain')
            title = ' '.join(text_field(question, 'title').split())
            if not complete and 'mechanism' in question:
                mechanism = ' '.join(text_field(question, 'mechanism').split())
                title = f'{title} · {mechanism}'
            ident = text_field(question, 'id')
            groups.setdefault(domain, []).append((ident, title))
            if api_terms:
                candidates = set(api_pattern.findall(question.get('question', '')))
                matches = {name for name in candidates
                           if name in api_terms or name.startswith(api_prefixes)}
                matches.update(name.rsplit('.', 1)[-1] for name in candidates
                               if name.rsplit('.', 1)[-1] in simple_terms)
                for name in matches:
                    api_references.setdefault(name, []).append(ident)
    require(any(groups.values()), 'no questions have both a title and a primary domain')
    lines = ['# 已考题型索引', '', '同一接口可以再次出现。新题应增加一个目标主题内的必要判断。']
    for domain, titles in groups.items():
        if titles:
            lines.extend(['', f'## {domain}', '', *(f'- {ident} {title}' for ident, title in titles)])
    if api_references:
        lines.extend(['', '## 题面接口索引', ''])
        lines.extend(f"- `{name}` {', '.join(ids)}" for name, ids in sorted(api_references.items()))
    return '\n'.join(lines)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    commands = parser.add_subparsers(dest='command', required=True)
    snapshot_parser = commands.add_parser('freeze', help='Copy a teaching-source directory into a new snapshot')
    snapshot_parser.add_argument('source', type=Path)
    snapshot_parser.add_argument('destination', type=Path)
    checker = commands.add_parser('check', help='Check baseline evidence and calculate the qualifying streak')
    checker.add_argument('record', type=Path)
    checker.add_argument('--questions', type=int, default=10)
    checker.add_argument('--streak', type=int, help='Number of consecutive qualifying rounds')
    checker.add_argument('--passing-score', type=int, help='Minimum score to qualify in each round')
    checker.add_argument('--require-pass', action='store_true', help='Exit 2 if the valid record has not met the threshold')
    checker.add_argument('--require-breadth', action='store_true', help='Require a topic plan and all planned primary domains in each round')
    checker.add_argument('--require-proof', action='store_true', help='Require original blind answers, replay evidence and an independent review of release rounds')
    checker.add_argument('--release-source', type=Path, help='Match delivery content to the latest snapshot and list changed streak evidence')
    titles = commands.add_parser('titles', help='Export question titles and public mechanism labels by primary domain')
    titles.add_argument('record', type=Path)
    titles.add_argument('--complete', action='store_true', help='Export every question using its public title, without free-form mechanism notes')
    titles.add_argument('--api-term', action='append', default=[], metavar='NAME',
                        help='Also index this public identifier, member name or dotted prefix')
    options = parser.parse_args()
    try:
        if options.command == 'freeze':
            result = freeze(options.source, options.destination)
        elif options.command == 'titles':
            print(question_titles(options.record, options.api_term, complete=options.complete))
            return 0
        else:
            result = check(options.record, options.questions, options.streak,
                           passing_score=options.passing_score, require_breadth=options.require_breadth,
                           release_source=options.release_source, require_proof=options.require_proof)
        print(json.dumps(result, ensure_ascii=False, indent=2))
        return 2 if options.command == 'check' and options.require_pass and not result['coverage_gate_passed'] else 0
    except (OSError, ValueError, KeyError, TypeError, AttributeError) as error:
        print(f'Review error: {error}', file=sys.stderr)
        return 1


if __name__ == '__main__':
    sys.exit(main())
