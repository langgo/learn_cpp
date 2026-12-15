# Go 互动教程

本教程按 Go 知识点组织，共 319 节。每节用最小示例说明一条规则，可以修改、运行并核对输出或诊断。

## 启动

准备 **Go 1.27、Node.js、Python 3.9 或更新版**。在 macOS 上使用 Node.js 26.14 和 Python 3.9.6，分别用 Go 1.27.0 与 1.27.5 跑过全课。运行课程只使用这些工具的标准库。

在仓库根目录运行下面的命令，再打开 [Go 互动教程](http://127.0.0.1:8768/)。

```bash
python3 -B golang-interactive/serve.py
```

端口占用时可传 `--port 8769`，浏览器使用终端显示的地址。可用 `--go /path/to/go` 指定 Go 可执行文件。课程代码由本机 Go 编译为 WebAssembly，由本机 Node.js WASI 运行。初次编译标准库可能需要多等一会儿。运行器监听回环地址，程序的 WASI 环境不继承终端变量和目录，限制执行时间、内存及输出。课程用于运行自己编写和信任的练习。

## 学习路线

初学时可以先走下面这条路线。课节列出先修时，先补齐对应知识点，再回到当前课节。

1. [运行第一个程序](http://127.0.0.1:8768/#hello)，再学[变量声明](http://127.0.0.1:8768/#variables)、[条件](http://127.0.0.1:8768/#branches)和[循环](http://127.0.0.1:8768/#loops)。
2. 从[函数](http://127.0.0.1:8768/#functions)学到[错误返回](http://127.0.0.1:8768/#errors)，再用[切片](http://127.0.0.1:8768/#slices)和 [map](http://127.0.0.1:8768/#maps)保存与遍历数据。
3. 学习[结构体](http://127.0.0.1:8768/#structs)、[接口](http://127.0.0.1:8768/#interfaces)、[泛型函数](http://127.0.0.1:8768/#generics)和[通道](http://127.0.0.1:8768/#channels)。
4. 完成[标准输入练习](http://127.0.0.1:8768/#input-fold)，再学习 [JSON](http://127.0.0.1:8768/#json) 和 [go test](http://127.0.0.1:8768/#testing)，最后完成 [HTTP 处理器练习](http://127.0.0.1:8768/#endpoint)。

按知识点查阅或逐节学习，可使用下表和[完整目录](CATALOG.md)。目录保留主题、类别、课节三级，各层只显示本层序号；课节在每个类别内从 1 开始。

| 知识点 | 课节 | 讲解范围 |
|---|---:|---|
| [程序、声明与作用域](http://127.0.0.1:8768/#hello) | 28 | 包、注释、标识符、变量、常量和赋值 |
| [控制流](http://127.0.0.1:8768/#branches) | 19 | if、switch、for、range、标签和跳转 |
| [基本类型与表达式](http://127.0.0.1:8768/#numbers) | 37 | 数值字面量、运算、转换、string、byte 和 rune |
| [函数与错误](http://127.0.0.1:8768/#functions) | 25 | 参数、返回值、递归、闭包、defer、error、panic 和 recover |
| [集合](http://127.0.0.1:8768/#arrays) | 39 | 数组、切片、容量、复制、map 与遍历 |
| [自定义类型与接口](http://127.0.0.1:8768/#structs) | 35 | 字段、指针、嵌入、方法集、接口与类型断言 |
| [泛型与迭代器](http://127.0.0.1:8768/#generics) | 26 | 类型参数、类型推断、约束、泛型方法和 yield |
| [并发](http://127.0.0.1:8768/#channels) | 38 | goroutine、通道、select、同步和取消 |
| [输入输出与测试](http://127.0.0.1:8768/#format-verbs) | 72 | 格式化、Reader、Writer、JSON、HTTP 和 go test |

第一次打开时点「运行」，实际输出出现在编辑器下方。展开讲解后点「定位代码」，点代码行号可以回到相应讲解。做实验时先预测，再按提示手动改代码或使用「应用修改」，运行后展开核对。编辑器支持 Ctrl/⌘ + Enter 运行。切课后仍可找回草稿、题目答案和已学进度。

阶段练习从起始程序开始。「运行验收用例」把多个输入交给当前代码，检查输出和失败分支。用「还原」载入可运行原例，用「载入起始代码」再练一次。参考实现可在讲解区展开查看。[完整目录](CATALOG.md)

点击「下载代码」，把文件保存到新的空目录。进入该目录后在终端运行：

```bash
go mod init example.com/lesson
go run main.go
# 若下载的是测试课的代码
go test main_test.go
```

## 在终端运行 HTTP 示例

网页用 `httptest` 构造内存请求。同一处理器也可通过回环 HTTP 服务调用。在仓库根目录执行：

```bash
cd golang-interactive/content/lessons/endpoint
go test -race ./...
go run . serve
```

另开终端发送整数对。处理器计算每对 `n * factor`，返回项数和乘积之和。

```bash
curl -i http://127.0.0.1:8080/summary \
  -H 'Content-Type: application/json' \
  -d '[{"n":2,"factor":250},{"n":1,"factor":120}]'
```

正文是 `{"count":2,"total":620}`。在运行服务的终端按 Ctrl+C 停止监听。

## 在终端运行 Example

把下面的代码保存成 `example_test.go`，执行 `go test -v example_test.go`。测试会把标准输出和 `Output:` 的内容比较。把注释中的 `go` 改成 `stop`，可以看到实际与期望输出。

```go
package example

import "fmt"

func Example() {
	fmt.Println("go")
	// Output: go
}
```

省略 `Output:` 注释时，`go test` 会编译示例并跳过执行。在 Go 1.27 上，运行这类示例要用临时目录捕获输出，因此请在终端执行。[Go testing 文档](https://pkg.go.dev/testing#hdr-Examples)

## 维护课件

`content/course.json` 决定主题、类别和课节顺序。每节目录下的 `lesson.json` 包含先修、步骤、实验、理解题和来源。代码在 `main.go` 或 `main_test.go`。原例输出保存在 `expected.txt`，需要输入时再创建 `input.txt`。阶段练习的起始代码为 `starter.txt`，故意写错的版本为 `wrong.txt`，用于验证用例能区分正确和错误实现。

新增或移动课节时沿用稳定 ID，保证先修排在使用之前。定位选择源码和起始代码中唯一出现的片段。更改理解题语义时递增 `quiz.revision`。

新增课节时先创建空的 `expected.txt`，加载器需要该文件。用 `--write-catalog --write-output --lesson <课节ID>` 运行该节，同时生成原例输出和目录。核对原例输出、实验结果或预期诊断。

```bash
# 更新目录并检查课节、先修以及定位
python3 -B golang-interactive/verify.py --write-catalog --structure-only
# 实跑一节
python3 -B golang-interactive/verify.py --lesson hello
# 实跑当前版本全课
python3 -B golang-interactive/verify.py
```

修改已有课节时，可加 `--write-output --lesson <课节ID>` 用实跑结果更新原例输出。实验输出和验收用例需随题意核对。浏览器页面和验证脚本直接读取同一份课件源。独立副本只需课程目录中的正式文件。

浏览器回归使用 Playwright。启动课程后运行 `node golang-interactive/browser_check.cjs`。可用 `PLAYWRIGHT_MODULE` 指定已安装的 Playwright 路径，使用 `CHROMIUM_EXECUTABLE` 指定 Chromium，以及用 `GO_TUTORIAL_URL` 切换验证地址。截图和下载样例保存在课程的 `.agents/browser/` 中。

[教学范围和来源](SOURCES.md) · [验收记录](ACCEPTANCE.md) · [教程创作 Skill](../skills/creating-interactive-tutorials/SKILL.md)
