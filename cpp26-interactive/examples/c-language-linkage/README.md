# C 实现与 C++ 调用：语言链接

`adjust.c` 按 C17 编译，`main.cpp` 按 C++23 编译。
两端通过同一个公共头声明 `adjust`，最后用 C++ 链接器链接，调用 `adjust(3)` 输出 4。

## 公共头同时给 C 和 C++ 使用

[adjust.h](adjust.h) 用 `__cplusplus` 包住 `extern "C"`。
C++ 编译器看到 C 语言链接说明，C 编译器只看到普通 C 函数声明。
保护宏防止同一翻译单元重复包含。

```c
#ifndef CPP_INTERACTIVE_C_LANGUAGE_LINKAGE_ADJUST_H
#define CPP_INTERACTIVE_C_LANGUAGE_LINKAGE_ADJUST_H

// C++ 需要语言链接说明；C 编译器只看到普通 C 函数声明。
#ifdef __cplusplus
extern "C" {
#endif

int adjust(int value);

#ifdef __cplusplus
}
#endif

#endif
```

`extern "C"` 指定语言链接，不把 C++ 源文件改成 C。
这种说明只能出现在命名空间作用域；说明中的花括号不建立新的命名空间。
没有其他 C 语言链接声明时，普通 `extern int adjust(int)` 在 C++ 中仍采用 C++ 语言链接。
若已有可见 C 语言链接声明，后续没有新语言链接说明的定义会继承它。

## 分开编译实现与调用

[adjust.c](adjust.c) 直接包含公共头。

```c
#include "adjust.h"

int adjust(int value) {
    // 本文件按 C17 编译，本例调用参数为 3。
    return value + 1;
}
```

[main.cpp](main.cpp) 同样包含公共头，使用与实现一致的声明。

```cpp
#include "adjust.h"
#include <iostream>

int main() {
    // 声明采用 C 语言链接，连接到单独按 C17 编译的实现。
    std::cout << adjust(3) << '\n';
    return 0;
}
```

在互动教程目录执行。

```bash
mkdir -p .agents/c-language-linkage/build
clang -std=c17 -Wall -Wextra -pedantic \
    -c examples/c-language-linkage/adjust.c \
    -o .agents/c-language-linkage/build/adjust.o
clang++ -std=c++23 -Wall -Wextra -pedantic \
    -c examples/c-language-linkage/main.cpp \
    -o .agents/c-language-linkage/build/main.o
clang++ .agents/c-language-linkage/build/adjust.o \
    .agents/c-language-linkage/build/main.o \
    -o .agents/c-language-linkage/build/example
.agents/c-language-linkage/build/example
```

```text
4
```

真实工程的两端分别使用 C17 和 C++23。
网页的单文件原例最低支持 C++98，其中声明和定义都由 C++ 编译器处理；网页输出不能代替本工程的两语言构建。

## 普通 extern 的失败对照

```cpp
// 链接错误：本次工具链下，普通 C++ extern 声明未匹配按 C 编译的实现。
extern int adjust(int value);
```

把公共头中的语言链接包装改成这个普通声明，两份源文件仍可各自编译。
本机 LLVM 20.1.8 的链接阶段报告找不到调用方引用的 `adjust(int)`。
恢复受 `__cplusplus` 保护的 `extern "C"` 声明后，重新编译 C 实现和 C++ 调用者，再重新链接，输出恢复为 4。

改变公共头后要重编两端及重新链接，不能只替换一份旧目标文件。
具体符号编码由实现决定，不能把本次链接器诊断中的名字格式当成通用语言规则。
这次实测的是所选兼容工具链下的 `int` 接口，不保证任意平台、工具链或 ABI 之间的兼容。

## 声明与定义的语言链接必须一致

在网页原例中，只给定义行添加 `extern "C++"`，它会与前面可见的 `extern "C"` 声明冲突，编译失败。
在函数体里临时写 `extern "C"` 声明也不合法，应放在命名空间作用域的公共头或声明处。

依据：[C++ 标准草案 · 语言链接](https://eel.is/c++draft/dcl.link)，[C++ 标准草案 · 预定义宏](https://eel.is/c++draft/cpp.predefined)。
