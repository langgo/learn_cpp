# 教学范围与来源

课程面向零基础读者。课件讲解语言语法、标准库基础和并发语义。Go 语言版本为 1.27。2026-12-14 查阅官方稳定版清单并下载 Go 1.27.5，使用该版本实际运行。示例采用数值、文本、容器和通道。[Go 发布清单](https://go.dev/dl/?mode=json) · [Go 1.27 发布说明](https://go.dev/doc/go1.27)

## 公开材料与能力映射

| 实读材料及范围 | 最早讲解与课内验证 |
|---|---|
| Go 1.27 规范的包声明、入口、字面量、变量、常量、预声明类型和转换 | `hello`、`variables`、`numbers`、`strings`。运行程序、改常量、比较整数除法与浮点除法、观察字符的字节与 rune。 |
| Go 1.27 规范的块、作用域、if、switch、for、函数、return 和 defer | `branches`、`switch`、`loops`、`scope`、`functions`、`defer`。验收边界、跳过条件、遮蔽、参数和清理顺序。 |
| Go 1.27 规范的数组、切片、映射、结构体、指针、方法、接口和类型参数 | `arrays`、`slices`、`slice-alias`、`maps`、`structs`、`pointers`、`methods`、`interfaces`、`generics`。比较赋值后的存储、读缺失键、接收者修改与泛型编译约束。 |
| Go 1.27 规范和 A Tour of Go 的 go、channel、select、关闭与同步章节 | `channels`、`channel-close`、`cancel`。从等待结果到关闭后排空，再用取消信号退出。 |
| Go 标准库的 `fmt.Fscan`、`encoding/json.Decoder`、`net/http.ResponseWriter`、`http.MaxBytesReader`、`httptest.NewRequest` 和 `NewRecorder` | `scan`、`input-fold`、`json`、`http`、`endpoint`。实跑输入错误、严格解码、状态码以及模拟请求。 |
| Go 官方入门和 `testing` 包的测试函数、错误报告和子测试 | `testing` 及结课项目。补齐 `go mod init`、`go test`、`go run`、`go fmt` 和失败断言。 |

[Go 1.27 语言规范](https://go.dev/ref/spec) · [A Tour of Go 目录](https://go.dev/tour/list) · [Go 官方入门](https://go.dev/doc/tutorial/getting-started) · [Go 1.27.5 文档](https://pkg.go.dev/std@go1.27.5) · [HTTP 测试 API](https://pkg.go.dev/net/http/httptest)

另查看 Exercism Go 的词频用例和并行字母频率用例。词频测试用重复键、标点、数字及大小写区分规则，启发本课程用重复键和缺失键区分统计行为。并行练习含空输入、多输入及 Unicode 字母，启发本课程使用空批、稳定汇总和多字节文本进行检查。课件示例与题面自行编写。[词频测试用例](https://github.com/exercism/go/blob/main/exercises/practice/word-count/cases_test.go) · [并行字母频率测试用例](https://github.com/exercism/go/blob/main/exercises/practice/parallel-letter-frequency/cases_test.go)

`unsafe`、反射、泛型实现细节、调度器和生产级 Web 部署留待后续专题。课程演示 HTTP 处理器、请求边界与测试，项目另提供本机监听入口。

独立出题后补读了 `strconv.Atoi` / `Itoa`、`errors.Is`、`csv.Reader.Read`、JSON 切片编码、`http.ServeMux` 的方法模式和路径值。相应补写 `parse-int`、`error-wrap`、`csv`、`json-output`、`http-route`。校验时分别复跑错误数值、错误类型判断、CSV 引号、nil 切片以及路由和查询参数。[数值转换](https://pkg.go.dev/strconv) · [错误链](https://pkg.go.dev/errors#Is) · [CSV](https://pkg.go.dev/encoding/csv#Reader) · [JSON 编码](https://pkg.go.dev/encoding/json#Marshal) · [HTTP 路由](https://pkg.go.dev/net/http#ServeMux)

另核对 `bufio.Scanner.Scan`、`Err` 与 `Buffer`，以及 Go 规范的接口动态类型。对应 `scanner` 的长行实验和 `typed-nil` 的错误返回值实验。[扫描器](https://pkg.go.dev/bufio#Scanner) · [接口](https://go.dev/ref/spec#Interface_types)

## 200 节扩展版

课程扩展以 Go 1.27 语言规范为主。各课末尾附对应章节的链接。此次重点补齐声明与作用域、表达式、控制流、函数、集合、方法集、类型断言、约束、迭代函数和同步。课节标题与表格均用语法或 API 规则命名，代码以最小的数值、字符串、切片和通道展示行为。

Go 1.27 的提升字段字面量、泛型方法和按目标函数类型推断分别在独立课节演示。提升字段在字面量中直接用字段名，例如 `X{N: 3}`。运行结论以 Go 1.27 工具链实测为准。[Go 1.27 发布说明](https://go.dev/doc/go1.27#language) · [复合字面量](https://go.dev/ref/spec#Composite_literals) · [语言版本](https://go.dev/ref/spec#Language_versions)

后续使用本机 Go 1.27.0 的 `go doc` 核对 `io.Reader`、`io.ReadAll`、`io.CopyN`、`io.MultiReader`、`io.ReadFull`、`io.LimitReader` 和 `bufio.Reader.Peek` 的契约。原课已经说明的数据与错误同时返回、ReadAll 正常 EOF、CopyN 提前结束等规则保持原样；补充短读、零字节返回、拼接输入的错误传播、ReadFull 的完成条件和 Peek 的不足字节错误，并在 Go 1.27.0、1.27.5 实跑对照。[Reader](https://pkg.go.dev/io#Reader) · [MultiReader](https://pkg.go.dev/io#MultiReader) · [ReadFull](https://pkg.go.dev/io#ReadFull) · [Peek](https://pkg.go.dev/bufio#Reader.Peek)
