# 正式课件格式

每个知识点放在 `content/<domain>/lessons/<id>/`。`lesson.json` 保存讲解与交互，Rust 源码和 `expected.txt` 独立保存。元数据不能代替正式源码。稳定ID用于链接与学习记录；移动主题时可以保留ID，源码位置应由实际大纲与source_path查找，不由ID前缀推断。

## 制作范围

正式课节数根据知识覆盖调整。需要独立的先修、示例和实验时，新增课节并同步该域的 `outline.json`、`content/course.json` 中的总数及分域计数，再生成目录。Rust 语言与标准库为主干，Tokio 和 Web 为补充。

| domain | 范围 | 数量 |
|---|---|---:|
| 01-foundations | 已迁入：程序起步、类型、表达式与数值边界 | 57 |
| 02-functions-control | 已重整：函数、控制流与作用域 | 32 |
| 03-ownership | 已重整：所有权与借用 | 22 |
| 04-data-patterns | 已重整：结构体、枚举与模式 | 50 |
| 05-generics-traits-closures | 已重整：泛型、trait与闭包，含必要子主题 | 100 |
| 06-errors | 已重整：缺失值、错误与恢复 | 57 |
| 07-text-collections-iteration | 已重整：文本、集合与迭代，含必要子主题 | 164 |
| 08-engineering | 已重整：模块、Cargo、宏与测试 | 86 |
| 09-resources | 已重整：资源管理、智能指针与内部可变性 | 61 |
| 10-io-cli | 已重整：输入输出、文件、进程与CLI | 88 |
| 11-threads-network | 已重整：标准线程、同步与网络 | 73 |
| 12-unsafe-layout | 已重整：unsafe、布局与外部边界 | 27 |
| 13-tokio | 已重整：异步编程与Tokio，含必要子主题 | 70 |
| 14-serde-json | 已重整：Serde与JSON数据模型，三层目录 | 16 |
| 15-axum-web | 已重整：HTTP与有状态Axum服务，含必要子主题 | 40 |

每章编制 `outline.json`，数组每项为 `{id,title,category,topic?,rule,prerequisites,references}`。`topic`是可选非空子主题；同一类别全部有topic或全部没有，类别和子主题连续排列。没有topic使用三层；类别有两个或更多明确子主题时才使用四层，只有一个子主题应删除该中间层。类别名称应覆盖实际课节范围，不机械沿用已删除的子主题名称。完整加载检查大纲与课节的标题、类别、topic、先修一致；已重整章在course.json标记`reworked: true`，验证器严格拒绝类别混排。ID不决定显示顺序或物理路径，本次不要求旧ID兼容；实际课序由outline决定。每项`rule`说明唯一主要新判断；场景换数字不能成为新课。`category`为中文知识类别。`references`为公开原始章节直达网址。先修必须在实际显示顺序中先出现，不按 ID 数字判断。整理类别时保持同一类别连续，避免重复“续段”。

正式版943节（817语言／标准库、126异步、JSON与Web补充），以 `content/course.json` 为计数依据；正式目录仅15章，详见 [RESTRUCTURING.md](RESTRUCTURING.md)。合并或删除时同步所有先修和索引，不保留已删除源码作为隐藏课节。已有redirect只记录历史去向；本次不要求为每次删除增加兼容映射。

## lesson.json

```json
{
  "id": "foundations-001",
  "title": "从 main 输出第一行文字",
  "category": "首次运行与诊断",
  "domain": "01-foundations",
  "question": "在哪里写程序，怎样看到实际输出？",
  "prerequisites": [],
  "files": ["main.rs"],
  "entry": "main.rs",
  "profile": "std",
  "action": "run",
  "input": "",
  "args": [],
  "rules": [{"key":"main-entry","text":"main 是程序入口，println! 将一行文字写到标准输出。"}],
  "steps": [{"title":"从入口开始","text":"...","focus":{"file":"main.rs","needle":"fn main()"}}],
  "experiment": {
    "file":"main.rs", "from":"Hello, Rust!", "to":"你好，Rust！",
    "prompt":"只改输出文字，预测实际输出。",
    "expect":{"exit_code":0,"stdout":"你好，Rust！\n"}
  },
  "quiz": {"question":"...","options":["...","...","..."],"answer":0,"explanation":"..."},
  "references": [{"title":"Rust Book 1.2","url":"https://doc.rust-lang.org/book/ch01-02-hello-world.html"}]
}
```

每节2–4个实质讲解步骤，首次出现的辅助语法必须就地解释。focus.needle在对应文件中应唯一；它决定步骤定位，不能是含糊的单字。源码主要10–40行，按任务需要调整。讲解不大段散文，也不逐行复述。

`expected.txt` 保存实际确认的原例stdout。普通原例应成功且无有效编译警告；错误行为放在实验。实验只改一个条件，`from`必须唯一出现，`expect`给实测stdout或具体诊断标识，如`diagnostic: "E0382"`。原例或实验的运行错误用非零exit_code和相关stderr子串。不要执行UB。`stdout_contains`可为单个片段或片段数组；`stdout_absent`检查禁止出现的片段。多操作配方可在expect的`commands`数组逐项声明退出码与输出，数量必须与实际回执一致；最终exit0不替代每个目标确实执行。

`profile`为`std`、`tokio`或`web`。std单文件用rustc；多文件或依赖课用Cargo；`action`可为run或test。依赖配置由执行器按profile提供，作者不随意新增第三方库。复杂Cargo/模块课可列出Cargo.toml、src/main.rs、src/lib.rs和tests文件。项目课正文明确普通编辑文件与只读参考。

网页Cargo运行配方会构建后直接执行产物；操作列表明确标注这条路径，不能把环境变量结果当原生cargo run的一般行为。导出RUNNING.md中的cargo命令走原生路径，run-binary步骤直接执行保存产物。

使用 `include_str!` 将 `README.md` 纳入 API 文档时，把 Markdown 文件列入 `files`，本节的 `action` 可设为 `doc-test`。运行器用当前 README 执行文档测试，导出项目使用同一份文件。

迁移题用不同情境检验同一规则，答案要解释原因，不能只复述本节输出。所有references指向实际资料，不写虚构页号或仅搜索摘要。

## 编译与验证

正式批量验证复用 `scripts/runner.py` 的 `execute(files, action, profile, input_text, args)`。准备完成后主会话提供调用方式。作者可先以本机rustc --edition=2024编译std示例；临时文件写入`.agents/rust-course/<task>/build`，不要堆在正式课件目录。每节保存原例、实验的命令与实际输出回执。

编写前先读本仓库AGENTS.md和所选教程Skill。不要同时编辑别人的域、运行器、网页或共享索引。
