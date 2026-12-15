# 01 GCC 与 g++：编译一个 C++ 程序

GCC 是 GNU 编译器套件。`g++` 是其中的 C++ 驱动，负责调用编译器、汇编器和链接器。
学习一个独立知识点时，可以直接用驱动编译。

编译器的基础操作不要求 Makefile 或 CMakeLists.txt，只需要源码和完整命令。
本篇命令从仓库根目录先进入公共练习：

```bash
cd examples/toolchain-basics
```

## 1. 确认命令实际指向谁

```bash
command -v g++
g++ --version
```

在本机 macOS 上，`/usr/bin/g++` 显示 `Apple clang version 21.0.0`。
它使用 Clang，并不是 GNU GCC。真正的 GNU GCC 可能叫 `g++-14`、`g++-15` 等，先检查安装情况。
以下 GNU GCC 用法按官方接口说明，本机未用 GNU GCC 执行。

## 2. 单文件编译

进入[公共练习](../../examples/toolchain-basics/README.md)目录。
`hello.cpp` 是完整程序，最低需要 C++11；本系列用 C++23 编译。

```cpp
#include <iostream>

int main()
{
    std::cout << "hello\n";
}
```

```bash
mkdir -p build/gcc
g++ -std=c++23 -Wall -Wextra -Wpedantic -g -O0 hello.cpp -o build/gcc/hello
./build/gcc/hello
```

程序输出：

```text
hello
```

| 参数 | 含义 |
|---|---|
| `-std=c++23` | 使用 C++23 语言模式；不承诺所有标准库功能均已实现 |
| `-Wall -Wextra` | 启用两组常见警告，不是“所有警告” |
| `-Wpedantic` | 提示部分偏离所选 ISO 标准的用法 |
| `-g` | 生成调试信息 |
| `-O0` | 关闭大多数优化，方便初学调试 |
| `-O2` | 常用优化等级，优化会影响变量和源码的对应关系 |
| `-o 文件` | 指定输出文件 |

## 3. 多文件编译与链接

公共练习的 `math.hpp` 只声明函数，`math.cpp` 提供定义。

```bash
g++ -std=c++23 -Wall -Wextra -Wpedantic -Iinclude \
  src/main.cpp src/math.cpp -o build/gcc/answer
./build/gcc/answer
```

```text
answer = 42
```

也可以分开生成对象文件，再链接：

```bash
g++ -std=c++23 -Wall -Wextra -Wpedantic -Iinclude -c src/main.cpp -o build/gcc/main.o
g++ -std=c++23 -Wall -Wextra -Wpedantic -Iinclude -c src/math.cpp -o build/gcc/math.o
g++ build/gcc/main.o build/gcc/math.o -o build/gcc/answer
```

`-Iinclude` 是头文件搜索路径。`-c` 只编译，不链接。
这里头文件没有 C++23 特性，所以链接阶段无需重复 `-std=c++23`。
影响运行库或链接行为的选项，例如 sanitizer、`-pthread`，则需在相应阶段保留。

## 4. 查看各阶段

```bash
g++ -std=c++23 -E hello.cpp -o build/gcc/hello.ii
g++ -std=c++23 -S hello.cpp -o build/gcc/hello.s
g++ -std=c++23 -c hello.cpp -o build/gcc/hello.o
g++ -std=c++23 -### hello.cpp -o build/gcc/hello
```

前三条分别观察预处理、汇编文本和对象文件。它们是独立操作。
`-###` 打印驱动将调用的命令，不执行编译；输出通常写到标准错误。

## 5. 常见错误

| 现象 | 检查 |
|---|---|
| 找不到 `math.hpp` | 是否加了 `-Iinclude`，当前目录是否正确 |
| 未定义 `add_one(int)` | 是否把 `math.cpp` 或 `math.o` 交给链接器 |
| 大量 C++ 标准库符号未定义 | GNU 环境中是否用 `gcc` 完成了最终链接；优先改用 `g++` |
| `-std=c++23` 不被识别 | 编译器版本；较旧版本可能只有部分支持或使用 `c++2b` 名称 |

在 GNU GCC 中，`gcc` 可根据 `.cpp` 后缀调用 C++ 前端，但不会自动链接 C++ 标准库。`g++` 默认处理这一链接要求。
这条 GNU 驱动规则不能用来判断 macOS 的同名命令属于哪个编译器。

语义错误由编译器报告。下面是独立错误示例，无需运行：

```cpp
// 编译错误：不能把 int* 隐式转换为 int
int main()
{
    int value = 42;
    int number = &value;
    return number;
}
```

该错误已用本机两套 Clang 验证，GNU GCC 的具体诊断文字可能不同。

## 本项目中的位置

两版书籍的 CMake 实际均设置 C++23 验证模式；第一版书籍内容仍保留 C++11 背景。
默认 VS Code 构建使用 Clang，见[编译配置](../../.vscode/tasks.json)。
`g++` 一条命令不能直接取代第三版的模块构建依赖。

参考：[GCC 调用选项](https://gcc.gnu.org/onlinedocs/gcc/Invoking-GCC.html) · [GNU C++ 驱动](https://gcc.gnu.org/onlinedocs/gcc/Invoking-G_002b_002b.html)。
