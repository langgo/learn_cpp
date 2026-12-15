# 13 clang-format 与 clang-tidy：格式和静态检查

clang-format 调整代码排版。clang-tidy 根据源码和编译参数进行静态检查。
前者不需要完成工程编译，后者通常需要真实编译数据库。

## 1. 先预览格式结果

在[公共练习目录](../../examples/toolchain-basics/README.md)执行：

```bash
clang-format --version
clang-format --style=LLVM hello.cpp
```

不加 `-i` 时，格式化结果写到标准输出，源文件不变。
本机工具不在默认 PATH，可使用 `/opt/homebrew/opt/llvm@20/bin/clang-format`。

## 2. 为练习设置风格

公共练习根目录已经提供[完整 .clang-format](../../examples/toolchain-basics/.clang-format)，内容如下：

```yaml
BasedOnStyle: LLVM
IndentWidth: 4
BreakBeforeBraces: Allman
AllowShortFunctionsOnASingleLine: None
ColumnLimit: 100
SortIncludes: Never
```

```bash
clang-format --style=file hello.cpp
clang-format --style=file --dry-run --Werror hello.cpp
```

`--dry-run --Werror` 可用于检查是否符合选定风格；有差异时退出状态非零。
确认范围后可用 `clang-format -i --style=file hello.cpp` 修改文件。
不同工具版本的格式结果可能变化，团队应固定版本。

## 3. 用 clang-tidy 检查真实编译命令

公共练习同时提供[完整 .clang-tidy](../../examples/toolchain-basics/.clang-tidy)：

```yaml
Checks: '-*,clang-analyzer-*,bugprone-*'
WarningsAsErrors: ''
```

`Checks` 决定启用的检查，`WarningsAsErrors` 决定哪些诊断作为错误处理。
配置中的 `-*` 先关闭默认检查，再选择本篇关注的规则。
该文件放在源码所在目录或其父目录；工具会查找相应配置。

从仓库根目录先执行 `cd examples/toolchain-basics`，再生成 Debug 数据库：

```bash
cmake --preset debug
cmake --build --preset debug --parallel 4
clang-tidy src/main.cpp -p build/debug
clang-tidy --dump-config
clang-tidy --list-checks
```

本机入口为 `/opt/homebrew/opt/llvm@20/bin/clang-tidy`。
`-p` 指向数据库所在目录，而不是数据库文件本身。
`-*` 先关闭默认检查，再按模式开启所需检查。

没有数据库的独立文件，可以在 `--` 后传入完整编译参数：

```bash
clang-tidy hello.cpp --checks='-*,clang-analyzer-*' -- -std=c++23
```

对于需要包含目录、宏或模块的工程，不宜只传一项标准参数来替代真实数据库。

## 4. 检查与自动修改分开

| 工具选项 | 行为 |
|---|---|
| `clang-format` | 输出格式化文本 |
| `clang-format -i` | 修改指定文件 |
| `clang-tidy` | 报告所选检查的诊断 |
| `clang-tidy --fix` | 应用部分可自动修复的诊断，需审查 diff |

静态检查没有报告，不证明程序没有错误。
检查集合不同，结论范围也不同。
不用一次性全开命名、风格和所有现代化检查来替代具体问题分析。

## 5. 本项目中的位置

根 VS Code 设置给 clangd 传入 `--clang-tidy`，可在编辑过程中显示部分检查结果。
它不等于对仓库逐个文件执行一次完整 clang-tidy。
本次只验证公共练习的格式和静态检查，不批量重排书籍源码。

参考：[clang-format](https://clang.llvm.org/docs/ClangFormat.html) · [风格选项](https://clang.llvm.org/docs/ClangFormatStyleOptions.html) · [clang-tidy](https://clang.llvm.org/extra/clang-tidy/)。
