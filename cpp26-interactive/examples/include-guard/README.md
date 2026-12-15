# 同一翻译单元重复包含头文件

[`main.cpp`](main.cpp) 两次包含 [`limit.hpp`](limit.hpp)。第一次包含会定义 `COURSE_LIMIT_HPP`，第二次会跳过常量定义。编译需要 C++11 或更高版本。

从互动教程目录运行以下命令。

```bash
mkdir -p .agents/include-guard/build
clang++ -std=c++11 -Wall -Wextra -pedantic \
  examples/include-guard/main.cpp -o .agents/include-guard/build/example
.agents/include-guard/build/example
```

```text
6
```

复制这两个文件，删除头文件中的 `#ifndef`、`#define` 和 `#endif`，保留两条包含指令。再次编译时，编译器会在同一翻译单元中看到两份 `course_limit` 定义并报告重定义。

这个例子展示同一源文件重复包含头文件的情况。跨翻译单元的实体关系见[链接示例](../linkage/README.md)。
