# 分文件模板与显式实例化

这个例子最低使用 C++11，因为头文件使用 `extern template`。
[twice.hpp](twice.hpp) 只声明模板，并声明 `int` 实例由其他翻译单元提供。
[twice.cpp](twice.cpp) 包含模板定义和 `int` 的显式实例化定义。
[main.cpp](main.cpp) 只通过头文件调用 `twice(3)`。

在互动教程目录中，分别编译，再链接：

```bash
mkdir -p .agents/template-instantiation/build
clang++ -std=c++11 -Wall -Wextra -pedantic -c examples/template-instantiation/main.cpp \
  -o .agents/template-instantiation/build/main.o
clang++ -std=c++11 -Wall -Wextra -pedantic -c examples/template-instantiation/twice.cpp \
  -o .agents/template-instantiation/build/twice.o
clang++ .agents/template-instantiation/build/main.o .agents/template-instantiation/build/twice.o \
  -o .agents/template-instantiation/build/example
.agents/template-instantiation/build/example
```

```text
6
```

先只从 `twice.cpp` 删除最后一行 `template int twice<int>(int);`，保留模板定义。重新编译并链接会缺少 `twice<int>` 的实现：定义藏在另一个翻译单元中，链接器不能从调用处的声明生成它。实验后恢复这一行。

另做独立实验，只把调用改成 `twice(3.0)`。保留原来的 `twice.o`，Clang 20 用两种选项编译调用方。

```bash
template_dir=.agents/template-instantiation/build
template_src=examples/template-instantiation
sed 's/twice(3)/twice(3.0)/' "$template_src/main.cpp" > "$template_dir/double.cpp"
clang++ -std=c++11 -Wall -Wextra -pedantic -Werror=undefined-func-template \
  -I "$template_src" -c "$template_dir/double.cpp" -o "$template_dir/double.o"

clang++ -std=c++11 -Wall -Wextra -pedantic -Wno-undefined-func-template \
  -I "$template_src" -c "$template_dir/double.cpp" -o "$template_dir/double.o"
clang++ "$template_dir/double.o" "$template_dir/twice.o" -o "$template_dir/double"
```

开启严格诊断时，编译报 `instantiation of function 'twice<double>' required here, but no definition is available`。显式关闭这条诊断后，会生成 `double.o`，最后一步仍缺少 `double twice<double>(double)`。

把 `twice.hpp` 和 `twice.cpp` 也复制到构建目录。给头文件加 `extern template double twice<double>(double);`，在实现的模板定义之后加 `template double twice<double>(double);`。用 `-Werror=undefined-func-template` 编译副本 `double.cpp` 和 `twice.cpp`，链接后输出 `6`。这次结果来自 `double` 实例。用相同严格选项编译初始的 `int` 版本也通过。

`extern template` 是显式实例化声明，不能单独提供函数实现，也不等于编译器完全不需要分析模板。`template int ...` 是显式实例化定义，不是 `template<>` 开头的全特化；这里仍使用同一份通用函数体。

若接口要支持调用方任意满足要求的类型，通常应让模板定义对实例化使用点可见，例如把定义放进头文件。集中实例化适合事先确定支持类型的接口。
