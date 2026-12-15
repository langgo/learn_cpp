# C++ 模块的本地构建

从互动教程目录运行以下命令。这里使用 Homebrew LLVM 20.1.8。模块接口和使用方采用匹配的编译器、标准模式和标准库。

## 自定义命名模块

[course_math.cppm](course_math.cppm) 导出 `math::twice` 和函数模板 `math::add_two`。[named-main.cpp](named-main.cpp) 导入接口，实例化 `add_two<int>` 并比较两处结果。未导出的 `double_value` 由模板定义中的调用使用。

接口先预编译成 BMI（本例为 `.pcm`），再生成目标文件。使用方编译时读取 BMI，链接时还要加入模块的目标文件。

```bash
module_cxx=/opt/homebrew/opt/llvm@20/bin/clang++
named_dir=.agents/modules/build/cpp20
mkdir -p "$named_dir"

"$module_cxx" -std=c++20 --precompile examples/modules/course_math.cppm \
  -o "$named_dir/course_math.pcm"
"$module_cxx" -std=c++20 -c "$named_dir/course_math.pcm" -o "$named_dir/course_math.o"
"$module_cxx" -std=c++20 -fmodule-file=course_math="$named_dir/course_math.pcm" \
  -c examples/modules/named-main.cpp -o "$named_dir/named-main.o"
"$module_cxx" "$named_dir/named-main.o" "$named_dir/course_math.o" -o "$named_dir/named-main"
"$named_dir/named-main"
```

```text
6
```

分别做三次实验，每次恢复上一处改动。

- 去掉使用方编译命令里的 `-fmodule-file`，观察找不到模块的编译诊断。
- 省略链接命令里的 `course_math.o`，观察缺少模块定义的链接诊断。
- 临时把使用方的 `math::twice(3)` 改成 `math::double_value(3)`，观察未导出函数的编译诊断。

验证网页教材中的同一导入入口时，将使用方源码换为 [ch18-03/main.cpp](../../content/modules/ch18-03/main.cpp)，并在该条编译命令加入 `-DCPP26_USE_MODULE`。

## 模块接口与使用方使用相同的语言模式

保留上方用 C++20 生成的 `course_math.pcm`，只把客户端的模式改为 C++23。

```bash
"$module_cxx" -std=c++23 -Wall -Wextra -pedantic \
  -fmodule-file=course_math="$named_dir/course_math.pcm" \
  -c examples/modules/named-main.cpp -o "$named_dir/mismatched.o"
```

Clang 20.1.8 找到了文件，随后报告 `C++23 was disabled in AST file … but is currently enabled` 和 `cannot be loaded due to a configuration mismatch`。这次失败发生在编译阶段。用新的模式重建接口和目标文件。

```bash
mode_dir=.agents/modules/build/compatible
mkdir -p "$mode_dir"
"$module_cxx" -std=c++23 -Wall -Wextra -pedantic \
  --precompile examples/modules/course_math.cppm -o "$mode_dir/course_math.pcm"
"$module_cxx" -std=c++23 -c "$mode_dir/course_math.pcm" -o "$mode_dir/course_math.o"
"$module_cxx" -std=c++23 -Wall -Wextra -pedantic \
  -fmodule-file=course_math="$mode_dir/course_math.pcm" \
  -c examples/modules/named-main.cpp -o "$mode_dir/named-main.o"
"$module_cxx" "$mode_dir/named-main.o" "$mode_dir/course_math.o" -o "$mode_dir/named-main"
"$mode_dir/named-main"
```

```text
6
```

## 模块声明使用固定名称

下面只把模块声明中的 `course_math` 换成对象式宏的名字。用课件目录中的原接口作对照。

```bash
module_cxx=/opt/homebrew/opt/llvm@20/bin/clang++
lesson_module=.agents/modules/build/name
mkdir -p "$lesson_module"
sed '/^export module course_math;/c\
module;\
#define MODULE_NAME course_math\
export module MODULE_NAME;
' examples/modules/course_math.cppm > "$lesson_module/macro.cppm"
"$module_cxx" -std=c++26 --precompile "$lesson_module/macro.cppm" \
  -o "$lesson_module/macro.pcm"
"$module_cxx" -module-file-info "$lesson_module/macro.pcm" | rg 'Module name:'
```

Clang 20.1.8 的这次检查打印 `Module name: course_math`，说明它仍展开了宏。GCC 16.2 用 `-std=c++26 -fmodules` 编译相同文本，报告 `module name 'MODULE_NAME' cannot be an object-like macro`。N5050 要求模块声明的模块名与分区名避开当前定义的对象式宏。[N5050 模块声明预处理规则](https://timsong-cpp.github.io/cppwp/n5050/cpp.module) · [P3034R1](https://www.open-std.org/jtc1/sc22/wg21/docs/papers/2024/p3034r1.html)

实际工程保留 `export module course_math;`。用相同本机编译器重新生成 BMI 和模块目标文件，再编译、链接 `named-main.cpp`，启动输出 `6`。

## 接口边界、实现单元与分区

本目录还提供以下独立工程：

- [reach.cppm](reach.cppm) 与 [reach-main.cpp](reach-main.cpp)：隐藏类型名字不可见，但通过 `auto` 使用公开接口时所需语义仍可达。
- [base.cppm](base.cppm)、[facade.cppm](facade.cppm) 与 [facade-main.cpp](facade-main.cpp)：`export import base;` 建立公开的传递依赖。
- [separated.cppm](separated.cppm)、[separated_impl.cpp](separated_impl.cpp) 与 [separated-main.cpp](separated-main.cpp)：接口元数据和实现目标文件承担不同构建阶段。
- [partition_add.cppm](partition_add.cppm)、[partition_math.cppm](partition_math.cppm)、[partition_impl.cpp](partition_impl.cpp) 与 [partition-main.cpp](partition-main.cpp)：接口分区先于主接口构建，外部只导入 `partition_math`。
- [wrapper.cppm](wrapper.cppm) 与 [wrapper-main.cpp](wrapper-main.cpp)：在全局模块片段包含旧头文件，宏不会传播给导入者。

它们沿用上文的 `module_cxx` 和 BMI/目标文件两步。依赖构建顺序为：

```text
reach.cppm → reach-main.cpp → 链接 reach.o + main.o
base.cppm → facade.cppm → facade-main.cpp → 链接 base.o + facade.o + main.o
separated.cppm → separated_impl.cpp / separated-main.cpp → 链接全部目标文件
partition_add.cppm → partition_math.cppm → partition_impl.cpp / partition-main.cpp → 链接全部目标文件
wrapper.cppm → wrapper-main.cpp → 链接 wrapper.o + main.o
```

Clang 显式指定依赖模块时使用模块名到 PCM 的映射。例如构建 facade 主接口与使用者：

```bash
"$module_cxx" -std=c++20 --precompile examples/modules/base.cppm \
  -o "$named_dir/base.pcm"
"$module_cxx" -std=c++20 -c "$named_dir/base.pcm" -o "$named_dir/base.o"
"$module_cxx" -std=c++20 -fmodule-file=base="$named_dir/base.pcm" \
  --precompile examples/modules/facade.cppm -o "$named_dir/facade.pcm"
"$module_cxx" -std=c++20 -fmodule-file=base="$named_dir/base.pcm" \
  -c "$named_dir/facade.pcm" -o "$named_dir/facade.o"
"$module_cxx" -std=c++20 -fmodule-file=base="$named_dir/base.pcm" \
  -fmodule-file=facade="$named_dir/facade.pcm" \
  -c examples/modules/facade-main.cpp -o "$named_dir/facade-main.o"
"$module_cxx" "$named_dir/base.o" "$named_dir/facade.o" \
  "$named_dir/facade-main.o" -o "$named_dir/facade-main"
"$named_dir/facade-main"
```

接口分区的模块名映射使用完整名字，例如：

```bash
-fmodule-file='partition_math:add'="$named_dir/partition_math-add.pcm"
```

针对每组工程分别做一个失败实验：直接写未导出的 `Hidden`、把 `export import base` 改成普通 `import base`、漏链接 `separated_impl.o`、删除主接口中的 `export import :add`、在导入者中使用 `WRAPPER_INTERNAL_MODE`。这些失败分别验证可见性、重新导出、定义链接、分区公开边界和宏边界。

## 导入依赖与动态初始化

[startup.cppm](startup.cppm) 调用函数初始化导出的 `quota`。[startup-main.cpp](startup-main.cpp) 导入接口后调用函数初始化 `budget`。两项都是非模板、非 `inline` 的非局部变量，具有静态存储期。它们的初始化有副作用，便于记录先后。

```bash
init_dir=.agents/modules/build/startup
mkdir -p "$init_dir"
"$module_cxx" -std=c++20 -Wall -Wextra -pedantic \
  --precompile examples/modules/startup.cppm -o "$init_dir/startup.pcm"
"$module_cxx" -std=c++20 -c "$init_dir/startup.pcm" -o "$init_dir/startup.o"
"$module_cxx" -std=c++20 -Wall -Wextra -pedantic \
  -fmodule-file=startup="$init_dir/startup.pcm" \
  -c examples/modules/startup-main.cpp -o "$init_dir/main.o"
"$module_cxx" "$init_dir/main.o" "$init_dir/startup.o" -o "$init_dir/check"
"$init_dir/check"
```

```text
provider
consumer 7
main 8
```

两项初始化都属于有序动态初始化。使用方在 `budget` 的定义前建立了对模块接口的依赖。本例没有启动其他线程，所以 `quota` 的动态初始化先于 `budget`。交换链接命令中两个目标文件的顺序，三行输出保持一致。[C++ 工作草案 [basic.start.dynamic]](https://timsong-cpp.github.io/cppwp/n5050/basic.start.dynamic)

只从链接命令遗漏 `startup.o` 时，使用方仍可编译，但本机链接器报告缺少 `initializer for module startup` 和 `quota@startup`。补回模块目标文件即可运行。

## 标准库模块

[std-main.cpp](std-main.cpp) 用 C++23 的 `import std` 取得 `std::vector` 和 `std::cout` 的声明。这里从已安装的 libc++ 取得官方 `std.cppm`。标准模式决定语法和接口版本，`-fmodule-file` 指定这次构建要用的 BMI。

```bash
module_cxx=/opt/homebrew/opt/llvm@20/bin/clang++
std_interface=/opt/homebrew/opt/llvm@20/share/libc++/v1/std.cppm
std_dir=.agents/modules/build/cpp23
mkdir -p "$std_dir"

"$module_cxx" -std=c++23 -stdlib=libc++ \
  '-DINFINITY=__builtin_inff()' '-DNAN=__builtin_nanf("")' \
  -Wno-reserved-module-identifier -Wno-reserved-user-defined-literal \
  --precompile "$std_interface" -o "$std_dir/std.pcm"
"$module_cxx" -std=c++23 -c "$std_dir/std.pcm" -o "$std_dir/std.o"
"$module_cxx" -std=c++23 -stdlib=libc++ -fmodule-file=std="$std_dir/std.pcm" \
  examples/modules/std-main.cpp "$std_dir/std.o" -o "$std_dir/std-main"
"$std_dir/std-main"
```

```text
3
```

在本机 LLVM 20 和 macOS SDK 的组合中，标准库头文件需要上面两个浮点宏定义作为构建兼容参数。使用其他工具链时，以标准库随附的接口位置和构建方法为准。切换编译器、标准模式或标准库后，重建对应的 BMI 和目标文件。

这套命令显式生成并链接 `std.o`。本机的这个小例子只提供 BMI 也能完成链接，所需的外部标准库符号由 libc++ 提供。其他模块实现或用例是否需要额外目标文件，以各自的构建说明和链接结果为准。

验证网页教材中的导入入口时，将使用方源码换为 [ch18-04/main.cpp](../../content/modules/ch18-04/main.cpp)，并在该条编译命令加入 `-DCPP26_USE_STD_MODULE`。网页默认运行两个例子的单文件路径，输出与本地模块路径一致。
