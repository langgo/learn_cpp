# 不完整类型与 PImpl

`widget.hpp` 只前置声明私有的 `Widget::Impl`，公开类按独占指针保存实现。`widget.cpp` 看到 `Impl` 的完整定义，因此构造、析构、移动操作和成员访问都在这里定义。调用方无需知道 `Impl` 的大小或成员。

在互动教程目录分别编译、链接：

```bash
mkdir -p .agents/incomplete-types/build
clang++ -std=c++14 -Wall -Wextra -pedantic-errors -c examples/incomplete-types/widget.cpp \
  -o .agents/incomplete-types/build/widget.o
clang++ -std=c++14 -Wall -Wextra -pedantic-errors -c examples/incomplete-types/main.cpp \
  -o .agents/incomplete-types/build/main.o
clang++ .agents/incomplete-types/build/widget.o .agents/incomplete-types/build/main.o \
  -o .agents/incomplete-types/build/example
.agents/incomplete-types/build/example
```

```text
42
```

只链接 `main.o` 会缺少 `Widget` 构造、析构和 `value()` 的定义。两个源文件各自编译成功，不等于完整程序已经链接成功。

另做独立编译实验：把头文件中的 `~Widget();` 改成类内 `~Widget() = default;`，同时删掉 `widget.cpp` 的析构定义。调用方销毁 `Widget` 时会实例化 `unique_ptr<Impl>` 的清理，而 `main.cpp` 看不到 `Impl` 的完整定义，常见标准库会报告不完整类型相关诊断。实验后恢复为类外析构定义。

这里显式声明移动构造与移动赋值，是因为用户声明析构会抑制隐式移动。复制操作删除，保持实现对象的独占所有权。

