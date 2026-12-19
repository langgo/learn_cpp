# 分章课件制作与验证

正式版15章、943节，逐章重整及最终同版验证已完成。路线与状态见 [RESTRUCTURING.md](RESTRUCTURING.md)，实际验证与限制见 [VERIFICATION.md](VERIFICATION.md)。下列规则用于后续课件维护，不授权并行写入或继续历史命题。

先读 AGENTS.md、DESIGN.md、CONTENT-FORMAT.md 和所选教程 Skill。Rust 语言为主干，Tokio 和 Web 为补充。根据实际缺口更新已有课节或增加独立课节。

大纲以主干和影响常用写法的关键分支为范围；少见参数、内部机制及叶子组合不为避重独立成课。当前817节主干、126节补充。每批只处理一个一级章节，逐节记录取舍；课序与节数以course.json及outline.json为准，不按旧ID前缀推断归属。旧分批历史见 OPTIMIZATION.md。

每位作者只写所属域的`lessons/<id>/`。不得改其他域、大纲、共享运行器、网页、索引或正式来源记录；修订建议交主会话。其他作者同时工作，不能撤销他们的修改。

每个课节必须：

1. 用该条大纲的唯一规则独立编写完整Rust最小例。普通原例成功，预期错误放在单改实验。2–4步讲解各解释实际语法或语义，代码focus针必须唯一。
2. 将需要首次理解的辅助机制就地解释；需要独立学习的机制放入先修。可用前域outline定位真实ID，不能把整个前域末节设为先修。
3. 实验只改一处，修改前要求读者预测；`from`在文件中唯一。前面的步骤只解释原例和通用规则，不得提前写出实验的具体改动、输出或诊断。编译错误需匹配相应错误码或规则消息，先排除无关语法/依赖错误。不执行UB。
4. 理解题用新的情境检验规则，并说明正确答案的原因。不能每节复用同一道“哪项是实际输出”问题。
5. 根据规则先预测原例与实验结果，再用正式运行器实际编译运行并核对。若失败，修源码或讲解原因；不要用观察到的错误结果替换预期来制造通过。
6. 正常例无有效Rust警告。预期lint/警告使用`original_expect.warnings`或`experiment.expect.warnings`明确声明；允许编译成功且出现预期警告。Cargo固定依赖篮子的unused_dependencies只属于执行配置，不应隐藏源码警告。
7. 保存真实源码、输入、输出和回执。编译和验证使用本课运行器；清理或更换工具链后，重新核对实际 rustc/cargo 版本。

## 术语与目录名称

先区分概念层次，再统一用词。不要为了全课只出现一个中文词，把动作、关系和值写成同一概念。

- **借用（borrowing）**：创建引用以及引用有效期间的访问关系。借用冲突、借用结束、借用规则和借用检查器使用“借用”。
- **引用（reference）**：`&T`、`&mut T` 产生和传递的具体值或类型。分别称“共享引用”和“可变引用”。不用“不可变引用”统称 `&T`，避免与内部可变性冲突。
- **目录命名**：主题名说明能力范围；类别名使用能直接对应代码的具体名词；课节标题写本节可观察的规则。组织 `&T`、`&mut T` 写法的类别称“共享引用和可变引用”，组织冲突区间和结束时点的类别可以使用“借用”。

讲解按主体、动作、对象、时点和结果展开。变量绑定、值、引用、所有权和资源分别写清；一句涉及多个时点时按顺序拆开。先写实际机制，再补需要纠正的误解。修改正文后同步检查规则、步骤、实验和测验解释。

## 正式运行器

`scripts/runner.py` 自动选择本任务独立安装的Rust1.100.1，否则使用PATH编译器。`profile=std`单文件用rustc，多文件或Cargo.toml用Cargo；tokio/web使用已准备的固定依赖与锁文件，执行为offline。

```python
from pathlib import Path
import json
import sys

sys.path.insert(0, 'rust-interactive/scripts')
from verify_course import verify_lesson

directory = Path('rust-interactive/content/01-foundations/lessons/foundations-001')
lesson = json.loads((directory / 'lesson.json').read_text())
lesson['source_files'] = {name: (directory / name).read_text() for name in lesson['files']}
lesson['expected'] = (directory / 'expected.txt').read_text()
receipt = verify_lesson(lesson)
assert receipt['passed'], receipt
```

完整批次产生各节真实`original`和`variant`回执，保存到本任务`.agents`目录。按当前宿主实际工具操作，不假定存在其他环境的执行命令或提权参数。

全课尚在制作时，不用结构完整性不足作为单域验证的借口。可逐节调用verify_lesson；主会话最后统一核对完整先修、目录、链接与全课结果。

## 特殊课节

- 多文件列出全部当前文件，package名称为`lesson`以对应集成测试。运行入口一般为src/main.rs；测试入口可为src/lib.rs或tests文件，action=test。
- 原例test输出的耗时文本会归一化，不据随机调度和精确时间验收。项目测试必须含可暴露常见错误的真实断言。
- 文件/CLI示例可在当前独立执行目录生成输入fixture；测试结束不能改仓库源码或读取个人文件。
- 编译期规则可用action=check及空stdout，保留实际诊断。错误实验也可明确action=check。
- fmt/clippy/doc等工程课需提供对应Cargo文件和命令。暂时没有相应运行目标时明确交给主会话扩展，不改写为只打印命令的假验证。
- 普通例以标准库为主。第13章使用tokio、第15章使用web profile；第14章按已声明JSON依赖执行。主干std课不借框架实现语言机制。

完成所属全部课节后，交付课节数、实际原例/实验通过数、回执路径、未验证项及需要主会话处理的真实缺陷。

## 控制构建缓存

长期验收保留题面、盲答、评分、源码、脚本与日志。Cargo 的 target 目录可重新构建，回执保存后及时清理。批量验证可设置 CARGO_INCREMENTAL=0，避免每份样例长期保留增量编译数据。导出验收每份项目使用独立构建目录，验证后删除该目录，保留下载的 ZIP、解压源码和实际命令结果。清理前核对没有进程正在使用目标目录。
