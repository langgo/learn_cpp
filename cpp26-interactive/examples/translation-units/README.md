# 多编译单元最小程序

`calc.hpp` 声明接口，`calc.cpp` 定义函数，`main.cpp` 调用。
保护宏防止同一编译单元重复包含，不负责把实现文件链接到程序。

在互动教程目录分开编译两个源文件，再链接两个目标文件。

```bash
mkdir -p .agents/multi-file/build
clang++ -std=c++98 -Wall -Wextra -pedantic -c examples/translation-units/main.cpp \
  -o .agents/multi-file/build/main.o
clang++ -std=c++98 -Wall -Wextra -pedantic -c examples/translation-units/calc.cpp \
  -o .agents/multi-file/build/calc.o
clang++ .agents/multi-file/build/main.o .agents/multi-file/build/calc.o \
  -o .agents/multi-file/build/example
.agents/multi-file/build/example
```

```text
42
```

用 `clang++ -std=c++98 -fsyntax-only examples/translation-units/main.cpp` 可单独检查主文件语法，跳过目标文件生成和链接。
只将 `main.o` 传给链接命令时，会报告缺少 `calc::add` 的定义。

普通函数通常在头文件声明，在实现文件定义。
模板通常需要让定义对实例化使用点可见。满足条件的 `inline` 定义可有跨编译单元的相同定义，但不同宏展开、名字查找等仍可能违反 ODR。[分文件模板与显式实例化](../template-instantiation/README.md)

## 分辨头文件查找和实参检查

分别复制原调用方，每份只改一处。第二份使用 C++11 的 `nullptr`。以下命令从互动教程目录执行。

```bash
phase_dir=.agents/translation-units/phases
phase_src=examples/translation-units
mkdir -p "$phase_dir"
sed 's/"calc.hpp"/"missing.hpp"/' "$phase_src/main.cpp" > "$phase_dir/missing.cpp"
clang++ -std=c++11 -Wall -Wextra -pedantic -I "$phase_src" \
  -E "$phase_dir/missing.cpp" -o "$phase_dir/missing.ii"

sed 's/add(20, 22)/add(20, nullptr)/' "$phase_src/main.cpp" > "$phase_dir/invalid.cpp"
clang++ -std=c++11 -Wall -Wextra -pedantic -I "$phase_src" \
  -E "$phase_dir/invalid.cpp" -o "$phase_dir/invalid.ii"
clang++ -std=c++11 -Wall -Wextra -pedantic -I "$phase_src" \
  -fsyntax-only "$phase_dir/invalid.cpp"
```

第一份在 `-E` 就报告 `'missing.hpp' file not found`。第二份能预处理，语义检查才报告 `cannot initialize a parameter of type 'int' with an rvalue of type 'std::nullptr_t'`。原文件的整数实参通过两步检查，链接后仍输出 42。

## 构造对象时缺少虚表定义

[vtable.hpp](vtable.hpp) 声明 `Report::entries() const`。[vtable-main.cpp](vtable-main.cpp) 只构造一个对象。[vtable-report.cpp](vtable-report.cpp) 提供唯一的非纯虚成员定义。在互动教程目录使用 macOS 的 Clang 实测。

```bash
vtable_dir=.agents/translation-units/vtable
mkdir -p "$vtable_dir"
clang++ -std=c++98 -O0 -Wall -Wextra -pedantic -Werror \
  -c examples/translation-units/vtable-main.cpp -o "$vtable_dir/main.o"
clang++ -std=c++98 -O0 -Wall -Wextra -pedantic -Werror \
  -c examples/translation-units/vtable-report.cpp -o "$vtable_dir/report.o"
llvm-nm -C "$vtable_dir/main.o" "$vtable_dir/report.o"
clang++ "$vtable_dir/main.o" -o "$vtable_dir/check"
```

本机工具链在 `main.o` 中记录对 `vtable for Report` 的未定义引用，`report.o` 提供该定义。最后一条命令漏掉 `report.o`，链接器在构造函数的引用处报告缺少虚表。若实现目标文件已参与链接，也应核对是否定义了声明中的非纯虚成员。用只包含 `vtable.hpp` 的副本替换实现文件，可重现同一链接错误。

```bash
clang++ "$vtable_dir/main.o" "$vtable_dir/report.o" -o "$vtable_dir/check"
"$vtable_dir/check"
```

```text
ready
```

这里没有直接调用 `entries`。非纯虚函数仍构成 ODR 使用，程序必须提供定义。缺少定义时，标准不要求诊断。虚表的位置和诊断措辞由工具链决定。[C++ 工作草案 [basic.def.odr]](https://timsong-cpp.github.io/cppwp/n5050/basic.def.odr)

## 两份目标文件都定义同一个函数

复制 `calc.hpp`、`calc.cpp` 和 `main.cpp` 到同一个临时目录，把 `calc.cpp` 的函数定义移到 `calc.hpp`，用它替换头里的声明。`calc.cpp` 只保留 `#include "calc.hpp"`。按上面的步骤编译两份副本，再链接。

两份源文件分别编译成功，链接时报 `duplicate symbol`。给头中的函数定义加上 `inline`，重编两份目标文件，再链接并运行，结果为 `42`。本例中两个翻译单元中的函数定义一致。

## 头文件直接声明自己的依赖

[points.hpp](points.hpp) 声明的成员使用 `std::vector`，因此它自己包含 `<vector>`。[include-only.cpp](include-only.cpp) 先包含 `points.hpp`，验证它无需等调用方提前包含其他标准头。

```bash
mkdir -p .agents/multi-file/build
c++ -std=c++98 -Wall -Wextra -pedantic examples/translation-units/include-only.cpp \
  -o .agents/multi-file/build/points
.agents/multi-file/build/points
```

```text
7
```

要观察展开顺序，用 `c++ -std=c++98 -E examples/translation-units/include-only.cpp`。在输出里查找 `struct Points` 与 `Points points`，确认先出现类型的定义，再出现使用该类型的声明。

将两个文件放进同一个临时目录后，只从 `points.hpp` 副本删掉 `#include <vector>`，再次编译会得到找不到 `std::vector` 等诊断。在调用方第一行补 `#include <vector>` 后，这个调用方可以通过。公共头应把直接依赖留在自己内部，这样其他调用方也能以任意有效顺序包含它。

示例用尖括号包含标准头，双引号包含同目录的项目头。具体搜索顺序和搜索目录取决于编译器与构建选项。

## 链接时选择 C++ 驱动

继续使用第一组命令生成的 `main.o` 与 `calc.o`。在本机 Homebrew Clang 环境里，若最后一步改用下面的命令，链接会报告来自 iostream 的 C++ 标准库符号未定义。

```bash
clang .agents/multi-file/build/main.o .agents/multi-file/build/calc.o \
  -o .agents/multi-file/build/example
```

改回 `clang++` 链接同一批目标文件，驱动会带入所需的 C++ 标准库，程序仍输出 `42`。两份目标文件可以直接复用。

## macOS 目标文件的架构不匹配

在 arm64 macOS，用不同 `-arch` 分别生成源文件的目标文件，并用 `file` 查看目标架构。以下命令在互动教程目录执行。最后一条命令预期链接失败。

```bash
lesson_arch=.agents/multi-file/architecture
mkdir -p "$lesson_arch"
clang++ -std=c++98 -Wall -Wextra -pedantic -arch arm64 \
  -c examples/translation-units/main.cpp -o "$lesson_arch/main-arm.o"
clang++ -std=c++98 -Wall -Wextra -pedantic -arch x86_64 \
  -c examples/translation-units/calc.cpp -o "$lesson_arch/calc-x86.o"
file "$lesson_arch/main-arm.o" "$lesson_arch/calc-x86.o"
clang++ -arch arm64 "$lesson_arch/main-arm.o" "$lesson_arch/calc-x86.o" \
  -o "$lesson_arch/example"
```

把 `calc.cpp` 重新用 `-arch arm64` 编译，链接时改用这份同架构产物，程序输出 42。最终链接不负责转换另一架构的机器码。

## 预编译头按语言模式生成

下面使用 Clang 20 预编译本目录的 `points.hpp`。两种模式都能独立编译这个头。

```bash
mkdir -p .agents/translation-units/pch
clang++ -std=c++20 -x c++-header examples/translation-units/points.hpp \
  -o .agents/translation-units/pch/points-cxx20.pch
clang++ -std=c++23 -include-pch .agents/translation-units/pch/points-cxx20.pch \
  examples/translation-units/include-only.cpp -o .agents/translation-units/pch/check
```

第二条编译命令加载 PCH 时失败。Clang 20 报告 `C++23 was disabled in AST file … but is currently enabled`。用相同模式生成另一份头文件缓存。

```bash
clang++ -std=c++23 -x c++-header examples/translation-units/points.hpp \
  -o .agents/translation-units/pch/points-cxx23.pch
clang++ -std=c++23 -include-pch .agents/translation-units/pch/points-cxx23.pch \
  examples/translation-units/include-only.cpp -o .agents/translation-units/pch/check
.agents/translation-units/pch/check
```

```text
7
```

## 生成的源文件没有 C++ 扩展名

在上面生成 `main.o` 后，用一份扩展名为 `.generated` 的实现文件完成同一个程序。Clang 的 `-x c++` 指定后续输入按 C++ 源码读取，接到目标文件前用 `-x none` 恢复按文件类型识别。

```bash
cp examples/translation-units/calc.cpp .agents/multi-file/build/calc.generated
clang++ -std=c++98 -Wall -Wextra -pedantic -I examples/translation-units \
  -x c++ .agents/multi-file/build/calc.generated \
  -x none .agents/multi-file/build/main.o -o .agents/multi-file/build/generated
.agents/multi-file/build/generated
```

```text
42
```

去掉 `-x none` 后，Clang 会在链接前把 `main.o` 当成 C++ 源码读取并报错。[Clang 参数手册](https://clang.llvm.org/docs/ClangCommandLineReference.html#cmdoption-clang-x)

## 跨文件的 RTTI 选项

负责生成多态基类 `Event` 类型信息的源文件使用 `-fno-rtti` 时，另一份源文件中的 `dynamic_cast` 可能在链接时缺少 `typeinfo for Event`。统一选项后需要重编相关源文件。[Clang 的 RTTI 链接诊断](../clang-rtti/README.md)

## 给双引号包含单独配置目录

在教程目录准备两份同名头。源文件放在另一目录，该目录没有 `quota.h`。

```bash
lesson_headers=.agents/translation-units/include-groups
mkdir -p "$lesson_headers"/{app,product,defaults}
printf 'constexpr int quota = 8;\n' > "$lesson_headers/product/quota.h"
printf 'constexpr int quota = 3;\n' > "$lesson_headers/defaults/quota.h"
cat > "$lesson_headers/app/main.cpp" <<'CPP'
#include <cstdio>
#ifdef USE_ANGLE
#include <quota.h>
#else
#include "quota.h"
#endif
int main() { std::printf("%d\n", quota); }
CPP
clang++ -std=c++23 -Wall -Wextra -pedantic \
  -I "$lesson_headers/defaults" -iquote "$lesson_headers/product" \
  "$lesson_headers/app/main.cpp" -o "$lesson_headers/quoted"
clang++ -std=c++23 -Wall -Wextra -pedantic -DUSE_ANGLE \
  -I "$lesson_headers/defaults" -iquote "$lesson_headers/product" \
  "$lesson_headers/app/main.cpp" -o "$lesson_headers/angle"
"$lesson_headers/quoted"
"$lesson_headers/angle"
```

```text
8
3
```

Clang 用双引号时，先查源文件目录，再查 `-iquote` 分组，然后搜索普通 `-I` 目录。尖括号跳过前两组。这里两条命令都先写 `-I`，结果仍按搜索分组决定。[Clang 参数手册](https://clang.llvm.org/docs/ClangCommandLineReference.html)
