# 两个翻译单元中的变量

`main.cpp` 和 `other.cpp` 各自包含 `state.hpp`。主程序比较它在当前文件取到的地址和 `other.cpp` 返回的地址。编译需要 C++17 或更高版本，因为例子用到了 `inline` 变量。

从互动教程目录运行以下命令。

```bash
mkdir -p .agents/linkage/build
clang++ -std=c++17 -Wall -Wextra -pedantic \
  examples/linkage/main.cpp examples/linkage/other.cpp \
  -o .agents/linkage/build/example
.agents/linkage/build/example
```

```text
external shared: true
inline shared: true
internal shared: false
```

- `external_limit` 在头文件中声明，在 `main.cpp` 中定义。两个翻译单元的名字指向同一个变量。
- `inline_limit` 在头文件中定义。两个翻译单元看到一致定义，指向同一个变量。
- 两处 `internal_limit` 的名字和初值相同。`main.cpp` 用 `static`，`other.cpp` 用匿名命名空间，各自定义一个变量，因此地址不同。
