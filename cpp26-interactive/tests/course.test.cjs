const { test } = require('node:test');
const assert = require('node:assert/strict');
const fs = require('node:fs');
const vm = require('node:vm');
const path = require('node:path');
const { validateReceipts } = require('./receipts.cjs');
const context = {};
vm.runInNewContext(fs.readFileSync(require('node:path').join(__dirname, '../curriculum.js'), 'utf8'), context);
vm.runInNewContext(fs.readFileSync(require('node:path').join(__dirname, '../source-focus.js'), 'utf8'), context);
const chapters = context.CppCourse.chapters;
const lessons = chapters.flatMap(chapter => chapter.lessons);

test('每个已写知识点都有完整教学、练习、引用和有效代码定位', async () => {
  const { hasMainDefinition } = await import('../scripts/cpp-source.mjs');
  const ids = new Set();
  for (const chapter of chapters) {
    assert.ok(chapter.title && chapter.summary);
    for (const lesson of chapter.lessons) {
      assert.ok(!ids.has(lesson.id), '重复 ID ' + lesson.id); ids.add(lesson.id);
      for (const key of ['title', 'intro', 'code', 'expected', 'trap', 'experiment']) assert.ok(lesson[key]?.trim(), `${lesson.id} 缺少 ${key}`);
      assert.ok(hasMainDefinition(lesson.code), `${lesson.id} 缺少 main 定义`);
      assert.match(lesson.code, /\/\/[^\n]*[\u4e00-\u9fff]/, lesson.id + ' 缺少关键中文注释');
      assert.ok(lesson.steps.length >= 3);
      for (const step of lesson.steps) {
        assert.ok(step.title && step.body);
        assert.ok(step.focus.length);
        for (const focus of step.focus) assert.ok(context.CppSource.focusLines(lesson.code, [focus], { includeComments:step.focusInComments === true }).length, `${lesson.id} 找不到定位文本 ${focus}`);
        assert.ok(context.CppSource.focusLines(lesson.code, step.focus, { includeComments:step.focusInComments === true }).length, lesson.id + ' 步骤只能匹配注释或没有实际代码定位');
      }
      assert.ok(lesson.refs.length);
      for (const ref of lesson.refs) assert.ok(ref.label && new URL(ref.url).protocol === 'https:');
      assert.ok(lesson.quiz.question && lesson.quiz.explanation);
      assert.ok(lesson.quiz.options.length >= 2 && lesson.quiz.correct >= 0 && lesson.quiz.correct < lesson.quiz.options.length);
    }
  }
});

test('完整课程保留旧知识点，并满足明确的核心主题覆盖矩阵', () => {
  const requirements = JSON.parse(fs.readFileSync(path.join(__dirname, '../CURRICULUM-REQUIREMENTS.json'), 'utf8'));
  const ids = new Set(chapters.flatMap(chapter => chapter.lessons).map(lesson => lesson.id));
  assert.ok(chapters.every(chapter => chapter.lessons.length));
  for (const id of requirements.originalLessonIds) assert.ok(ids.has(id), '旧知识点遗漏 ' + id);
  for (const topic of requirements.requiredTopics) {
    for (const id of topic.lessonIds) assert.ok(ids.has(id), topic.title + ' 缺少 ' + id);
  }
  assert.equal(requirements.requiredReviewRounds, 2);
});

test('完整目录和学习路线在使用概念前安排先修课节', () => {
  const byId = new Map(lessons.map(lesson => [lesson.id, lesson]));
  const seenInCatalog = new Set();
  for (const lesson of lessons) {
    for (const required of lesson.prerequisites ?? []) {
      assert.ok(seenInCatalog.has(required), `完整目录：${lesson.id} 需要先学习 ${required}`);
    }
    seenInCatalog.add(lesson.id);
  }

  const routes = context.CppCourse.learningPaths;
  const essentials = new Set(routes.find(route => route.id === 'essentials').lessonIds);
  for (const route of routes) {
    const lessonIds = new Set(route.lessonIds);
    const seenOnRoute = new Set();
    const usesEssentials = route.id === 'library' || route.id === 'frontier';
    for (const id of route.lessonIds) {
      for (const required of byId.get(id).prerequisites ?? []) {
        const learnedOnEssentials = usesEssentials && !lessonIds.has(required) && essentials.has(required);
        assert.ok(seenOnRoute.has(required) || learnedOnEssentials, `${route.title}：${id} 需要先学习 ${required}`);
      }
      seenOnRoute.add(id);
    }
  }
});

test('历史审查记录使用不同快照且散列链连续', () => {
  const crypto = require('node:crypto');
  const review = JSON.parse(fs.readFileSync(path.join(__dirname, '../validation/reviews.json'), 'utf8'));
  const requirements = JSON.parse(fs.readFileSync(path.join(__dirname, '../CURRICULUM-REQUIREMENTS.json'), 'utf8'));
  assert.equal(review.rounds.length, requirements.requiredReviewRounds);
  assert.deepEqual(review.rounds.map(round => round.round), [1, 2]);
  assert.equal(review.rounds[0].beforeLessons, requirements.originalLessonIds.length);
  assert.equal(review.rounds[0].afterLessons, review.rounds[1].beforeLessons);
  assert.notEqual(review.rounds[0].beforeSnapshotSha256, review.rounds[1].beforeSnapshotSha256);
  const currentLessons = lessons;
  const currentHash = crypto.createHash('sha256').update(fs.readFileSync(path.join(__dirname, '../curriculum.js'))).digest('hex');
  const strictSnapshot = process.env.CPP_COURSE_AUDIT_SNAPSHOT === '1';
  let snapshotMatches = false;
  if (review.rounds[1].afterCurriculumSha256 !== currentHash) {
    const formatting = JSON.parse(fs.readFileSync(path.join(__dirname, '../validation/formatting.json'), 'utf8'));
    assert.equal(formatting.beforeCurriculumSha256, review.rounds[1].afterCurriculumSha256);
    assert.equal(formatting.verified, true);
    assert.equal(formatting.entries.length, review.rounds[1].afterLessons);
    assert.ok(formatting.entries.every(entry => entry.tokenEquivalent && entry.idempotent));
    if (formatting.afterCurriculumSha256 !== currentHash) {
      const migration = JSON.parse(fs.readFileSync(path.join(__dirname, '../validation/content-migration.json'), 'utf8'));
      assert.equal(migration.beforeCurriculumSha256, formatting.afterCurriculumSha256);
      assert.equal(migration.verified, true);
      assert.equal(migration.originalLessonIds.length, review.rounds[1].afterLessons);
      const expectedSourceHashes = new Map(Object.entries(migration.originalCodeHashes));
      const expectedIds = new Set([...migration.originalLessonIds, ...migration.addedLessonIds]);
      if (migration.afterCurriculumSha256 !== currentHash) {
        const audit = JSON.parse(fs.readFileSync(path.join(__dirname, '../validation/beginner-review.json'), 'utf8'));
        assert.equal(audit.baseline, migration.afterCurriculumSha256);
        let previous = audit.baseline;
        const reviewed = new Map();
        const chapterLayouts = new Map();
        const draftBaselines = JSON.parse(fs.readFileSync(path.join(__dirname, '../content/legacy-drafts.json'), 'utf8'));
        function recordSourceChange(id, { before, after }) {
          if (expectedSourceHashes.has(id)) {
            assert.equal(before, expectedSourceHashes.get(id), id);
          } else {
            assert.ok(migration.addedLessonIds.includes(id), id);
            assert.ok(draftBaselines[id]?.some(code => crypto.createHash('sha256').update(code).digest('hex') === before), id);
          }
          assert.notEqual(after, before, id);
          expectedSourceHashes.set(id, after);
        }
        for (const stage of audit.stages) {
          assert.equal(stage.before, previous);
          previous = stage.after;
          if (['chapter-layout', 'chapter-expansion', 'chapter-revision'].includes(stage.kind)) {
            for (const chapter of stage.chapters) chapterLayouts.set(chapter.id, chapter);
            for (const change of stage.sourceChanges ?? []) recordSourceChange(change.id, change);
            for (const { id, before, after } of stage.lessonChanges ?? []) {
              assert.equal(reviewed.get(id), before, id);
              assert.notEqual(after, before, id);
              reviewed.set(id, after);
            }
            if (stage.kind === 'chapter-revision') {
              for (const { id, lessonSha256 } of stage.newlyReviewedLessons) {
                assert.ok(expectedIds.has(id) && !reviewed.has(id), id);
                assert.ok(stage.chapters.some(chapter => chapter.lessonIds.includes(id)), id);
                reviewed.set(id, lessonSha256);
              }
            }
            if (stage.kind === 'chapter-expansion') {
              assert.ok(stage.addedLessons.length);
              for (const { id, lessonSha256, sourceSha256 } of stage.addedLessons) {
                assert.ok(!expectedIds.has(id), id);
                assert.ok(stage.chapters.some(chapter => chapter.lessonIds.includes(id)), id);
                expectedIds.add(id);
                reviewed.set(id, lessonSha256);
                expectedSourceHashes.set(id, sourceSha256);
              }
            }
            continue;
          }
          reviewed.set(stage.lessonId, stage.lessonSha256);
          if (stage.sourceChange) {
            const original = stage.compiledExperiments.records.find(record => record.case === 'original');
            assert.equal(stage.sourceChange.after, original.sourceSha256, stage.lessonId);
            recordSourceChange(stage.lessonId, stage.sourceChange);
          }
        }
        snapshotMatches = previous === currentHash;
        if (strictSnapshot) assert.equal(previous, currentHash, '现行课程尚无对应的历史审查快照');
        if (snapshotMatches) {
          for (const [id, layout] of chapterLayouts) {
            const chapter = chapters.find(item => item.id === id);
            assert.ok(chapter, id);
            assert.equal(chapter.title, layout.title, id);
            assert.equal(chapter.section, layout.section, id);
            assert.deepEqual(Array.from(chapter.lessons, lesson => lesson.id), layout.lessonIds, id);
          }
          for (const [id, digest] of reviewed) {
            const lesson = currentLessons.find(item => item.id === id);
            assert.ok(lesson, id);
            assert.equal(crypto.createHash('sha256').update(JSON.stringify(lesson)).digest('hex'), digest, id);
          }
        }
      } else snapshotMatches = true;
      if (snapshotMatches) {
        assert.deepEqual(new Set(currentLessons.map(lesson => lesson.id)), expectedIds);
        for (const [id, expectedHash] of expectedSourceHashes) {
          const lesson = currentLessons.find(item => item.id === id);
          assert.ok(lesson, id);
          assert.equal(expectedHash, crypto.createHash('sha256').update(lesson.code).digest('hex'), id);
        }
      }
    } else assert.equal(currentLessons.length, review.rounds[1].afterLessons);
  }
  assert.deepEqual(review.unresolvedFindings, []);
});

test('当前正式课件源与各生成文件一致', async () => {
  const { loadCourse, loadBaselines, renderCourse, compareGenerated } = await import('../scripts/content.mjs');
  const root = path.resolve(__dirname, '..');
  const { course, errors } = loadCourse(root);
  assert.deepEqual(errors, []);
  assert.deepEqual(compareGenerated(root, renderCourse(course, loadBaselines(root))), []);
});

for (const [kind, file, title] of [
  ['default', 'execution.json', '所有默认执行回执对应现行课件'],
  ['practice', 'practice-execution.json', '所有综合练习用例的执行回执对应现行课件'],
  ['minimum', 'minimum-standards.json', '每个低于 C++26 的示例有现行最低标准执行回执'],
]) {
  test(title, () => {
    const report = JSON.parse(fs.readFileSync(path.join(__dirname, '../validation', file), 'utf8'));
    validateReceipts(report, lessons, kind);
  });
}
