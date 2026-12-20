# 章节内容维护手册

课程从正式 `content/` 文件生成。维护内容只需要文本编辑器、Node.js；在线编译验证另外需要 Python 3 和网络。网页浏览无需安装 Node/Python。

## 找到要改的知识点

先在 `content/course.json` 找章节目录，再打开该目录的 `chapter.json`。标题、摘要、主题和知识点顺序都在清单中。

```text
content/06-branches/
  chapter.json
  ch01-05/
    lesson.json   标题、讲解、定位、题目、引用
    main.cpp      网页右侧的完整参考代码
    stdin.txt     默认输入
    expected.txt  默认参考输出
```

JSON 文件的 `$schema` 为编辑器提供字段提示。VS Code 的内置 JSON 支持即可显示类型、必填字段和拼写问题。
`id` 用于关联课程数据、学习记录和草稿。网页地址与显示编号按完整目录中的章、节位置生成，例如第 37 章第 1 节使用 `#ch37-01`。移动或插入课节后，编号和大纲链接会随目录顺序更新。

## 修改一节课

例如修改 `ch01-05`：在 `lesson.json` 改标题、介绍、步骤或题目；在 `main.cpp` 改代码；输入和输出直接在文本文件中编辑，不需要写转义字符串。
步骤的 `focus` 填能在代码中找到的片段。匹配忽略代码空白，默认忽略注释；确实讲注释时才设置 `focusInComments: true`。

先确定读者本节要解决的问题。用最小的可运行原例展示第一条规则，给每个步骤起一个能看出具体动作的标题。代码里第一次出现的术语先就地说明。动手实验一次只改一个条件，并说明该观察哪行输出或哪条编译诊断。学完一节，读者应能用这一条规则解释新增的现象。

`experiment` 写具体改法。需要让读者先预测、再核对时，可加 `experimentGuide`。`focus` 填能定位到原例唯一一行的代码片段，匹配规则和讲解步骤一样，忽略注释和空白。`prediction` 写运行前要回答的问题，`observation` 写实际验证过的输出或诊断。用网页先跑原例，再手动做一次改动，确认定位、实跑结果和核对说明一致。

在 `cpp26-interactive/` 目录执行：

```bash
node scripts/format-examples.mjs --write --lesson ch01-05
node scripts/build-course.mjs
python3 scripts/verify-examples.py --lesson ch01-05
python3 scripts/verify-examples.py --minimum --cxx "$(command -v c++)" --lesson ch01-05
node scripts/check-content.mjs
node --test tests/*.test.cjs
```

格式化只处理本节源码。构建会报告缺字段、重复 ID、缺文件、无效定位、依赖循环、完整目录与学习路线的先修顺序错误，以及旧题版本问题。专题路线可依赖未在该路线重复列出的入门主线课节。
默认验证使用课节的编译器、代码、标准输入和 C++26 选项。`--minimum` 按标注的最低标准编译运行，`--cxx` 可选本机编译器。命令只复用匹配当前输入和选项的执行证据，`--fresh` 可重新请求。
若最低标准或本机 ABI 产生已实测的正常差异，在 `minimumExpectedOutputs` 明确登记。守卫分支的输出登记在 `fallbackOutputs` 或 `minimumFallbackOutputs`，回执记录实际走过的路径。
代码、输入或输出改变后，回执必须与当前版本一致。构建成功并不代表程序行为正确。

## 新增知识点

复制正式模板到目标章节，目录名和 `lesson.json.id` 使用相同的新 ID：

```bash
cp -R content/_templates/lesson content/01-run-and-compile/my-new-topic
```

填写标题、介绍、至少三步讲解、错误预防、练习、题目和出处。替换模板程序及真实输出。
在章节 `chapter.json.lessons` 数组的合适位置加入 `my-new-topic`，再运行格式化、构建和验证。模板本身不会出现在课程中。
一个主题集中说明一个问题；错误示例要明确性质，危险代码不执行。

## 改顺序或新增章节

调整本章知识点顺序只改 `chapter.json.lessons`。调整章节顺序只改 `course.json.chapters`。
新增章节时建立有含义的目录和 `chapter.json`，包含 `id/title/summary/section/lessons`；将目录名加入总清单。
主题 ID 来自 `course.json.sections`。总清单顺序决定网页目录；生成器不会按文件名重新排序。
已有知识点可以移动到另一章节，但保留 ID，同时移动目录并更新两个章节清单。

## 维护学习路线和前置知识

`course.json.learningPaths` 中每条路线有固定 `id`、标题、说明和有序的 `lessonIds`。「基础起步」与「入门主线」可从零开始，两条专题路线可复用入门主线的前置知识。

只把理解本节必需的概念填入 `prerequisites`。页面用它生成「建议先学」。在完整目录以及同一条学习路线里，先排先修，再排使用它的课节。单独引入的语法可以用一句话在首次出现的位置说明。若调换顺序，同时检查受影响的网页链接、路线和阶段练习。

`level` 可选 `core/reference/advanced/frontier`，分别标记主线、补充、进阶和前沿。「完整大纲」中的路线数量和网页小节编号均由清单生成。

## 修改题目与保护记录

改变题干、选项、答案或解释时，递增 `quizRevision`。构建会更新并校验 `content/quiz-history.json` 记录的版本和题目摘要。
新题可以省略版本，默认 1。题目版本与知识点 ID 是不同概念，不通过换 ID 重置答案。
`content/legacy-drafts.json` 保存以前原例的精确内容，用于识别未编辑记录；日常维护不要改它。
真实个人代码和输入保存在浏览器，源文件维护不会回写这些记录。用户可以在网页导出、导入备份。

## 添加综合练习

参考现有 `practice-01` 等目录。`main.cpp` 是完整参考实现，`starter.cpp` 是可编译的起始程序。
`challenge` 填目标、任务要求、提示、起始文件及至少三对用例：

```json
{
  "objective": "完成一个带输入检查的统计程序",
  "requirements": ["先检查输入，再累计"],
  "hints": ["空输入应单独处理"],
  "starterFile": "starter.cpp",
  "cases": [
    {"label": "正常输入", "input": "cases/01.stdin", "output": "cases/01.stdout"},
    {"label": "空输入", "input": "cases/02.stdin", "output": "cases/02.stdout"},
    {"label": "非法输入", "input": "cases/03.stdin", "output": "cases/03.stdout"}
  ]
}
```

第一用例对应本节 `stdin.txt/expected.txt`。每个输出必须来自实际运行，不能填写猜测结果。

```bash
python3 scripts/verify-examples.py --lesson practice-01 --cases
```

网页验收使用当前编辑器代码逐个运行用例。通过用例不能替代对所有输入、生命周期与同步协议的检查。

## 发布前检查

```bash
node scripts/format-examples.mjs
node scripts/build-course.mjs --check
node scripts/check-content.mjs
python3 scripts/verify-examples.py --cases
python3 scripts/verify-examples.py --minimum --cxx "$(command -v c++)"
node --test tests/*.test.cjs
```

构建会更新 `curriculum.js`、`draft-baselines.js`、`CATALOG.md`、`content/quiz-history.json`、`generated/clang-format-web.js` 和 `index.html` 的资源版本。提交变更时一并提交更新后的产物与回执。已打开的标签页需要重新加载才能读取更新后的课程。
生成流程只读取正式文件；`.agents/` 只保存运行缓存、日志和临时演练，复制项目时可以全部排除。
发现编译超时或网络失败时重试对应知识点，不把没有结果记为通过。网页响应缺字段、格式无效或输出截断同样属于未完成；阶段验收停止后续请求，需重新运行。
回执必须使用实际验证的编译器身份。已有最低标准记录来自本机 LLVM 时，按上面的 `--minimum --cxx` 路径复验；省略 `--cxx` 会改用远端编译器，不能将 ABI 或兼容分支的输出差异当作同一工具链结果。
发布测试逐项核对默认、练习和最低标准三类回执。回执里的 `attempts` 记录最近一次尝试。历史审查链可以用 `CPP_COURSE_AUDIT_SNAPSHOT=1 node --test tests/course.test.cjs` 对当前快照做严格核验。
默认与最低标准运行器写各自的回执，可以并行运行；读取这些回执的发布测试必须等两者结束后再启动。复制浏览器验收副本时也应等构建完成，避免读取旧生成物。
第三方编辑器和格式化文件保留官方版本与许可证，普通章节维护不修改它们。

## 五阶段覆盖验收

当前固定计划和进度分别在 `validation/coverage-plan.json`、`validation/coverage-staged.json`。工作账本位于本课程的 `.agents/coverage/review.json`，正式教程不依赖临时路径。

新账本显式使用 `mode: staged`，默认五阶段每阶段五套，每套 100/80/60/40/20 题，总体比例严格大于 0%/20%/40%/60%/80%。不导入旧成绩，不使用连续三轮门槛。题面、盲答、解析与运行回执分开保存，逐规则依据来自各套派发前冻结版。

在仓库根目录可检查当前工作账本：

```bash
python3 -B skills/creating-interactive-tutorials/scripts/review.py check \
  cpp26-interactive/.agents/coverage/review.json --require-breadth --require-pass
```

退出 0 只代表所选账本门禁通过；退出 2 表示记录有效但未达标，空账本不能记为通过。覆盖达标后另做当前发布源严格证据检查及最终运行、交互、独立试读、独立维护。新增/变更结果后更新正式状态，再执行读取状态的课程回归。独立任务失败无交稿时保留失败回执，不将派发、计划或自审计为独立成绩。
