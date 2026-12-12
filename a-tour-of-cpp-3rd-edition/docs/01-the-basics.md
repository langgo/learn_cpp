# 第 1 章 基础（The Basics）

| 项目 | 说明 |
|---|---|
| 原书 | *A Tour of C++*, 3rd Edition，Bjarne Stroustrup |
| 来源 | 原书第 1–20 页；PDF 第 14–33 页 |
| 标准背景 | 2022 年出版，以 C++20 为主，并介绍部分预期的 C++23 内容 |
| 本教程 | 以 C++23 验证；各示例标明最低所需标准 |

本章保留原书的 `import std;` 入口。
标准库模块按 C++23 编译；`assert` 等宏仍需对应头文件。
头文件兼容构建单独启用，见附录 A.3 和项目 README。

原书题辞：“The first thing we do, let’s kill all the language lawyers.”
—— Shakespeare，*Henry VI, Part II*。这是原书引用。

## 1.1 引言（Introduction）

来源：原书第 1–2 页；PDF 第 14–15 页。

本章介绍 C++ 的记法、内存与计算模型，
以及把代码组织成程序的基础机制。

这些机制支持 C 中常见的过程式编程，
英文术语为 procedural programming。

过程式代码用函数表达操作，用类型描述数据。
下面先把求和操作写成函数，再从 `main()` 调用它。
其余章节逐步说明数组、函数、初始化和循环。

示例：[01_01_procedural_array_sum.cpp](../examples/01_basics/01_01_procedural_array_sum.cpp)。
本运行补充使用 C++23 标准库模块；不含模块导入时的最低标准为 C++11。

```cpp
// 对应《A Tour of C++》第 3 版 §1.1，原书第 1–2 页。
// 教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11；教学重点见本节文档。

#include <cassert>
import std;

// 函数只负责求和；数组引用保留元素个数，避免使用指针时丢失边界。
int sum(const int (&values)[3])
{
    int result{0};
    for (int value : values) {
        result += value;
    }
    return result;
}

int main()
{
    const int values[]{1, 2, 3};
    const int result{sum(values)};
    assert(result == 6);
    std::cout << "sum = " << result << '\n';
}
```

实际输出：

```text
sum = 6
```

## 1.2 程序（Programs）

来源：原书第 2–2 页；PDF 第 15–15 页。

C++ 是编译型语言。编译器把源文件变成目标文件。
链接器把目标文件及所需库组合成可执行程序。
一个程序通常由多个源文件组成。

```text
源文件 1 ──编译──> 目标文件 1 ──┐
                               ├──链接──> 可执行程序
源文件 2 ──编译──> 目标文件 2 ──┘
```

可执行文件针对特定硬件和系统生成。
Android 的可执行文件通常不能直接用于 Windows。
C++ 的可移植性通常指源代码能在不同系统上重新编译。

| ISO C++ 的组成 | 示例 |
|---|---|
| 核心语言 | `char`、`int`、`for`、`while` |
| 标准库 | `vector`、`map`、`<<`、`getline()` |

标准库组件也是普通 C++ 代码，由实现提供。
线程切换等底层环节可能使用少量机器代码。
这说明 C++ 的表达能力和效率足以支持系统编程。

C++ 采用静态类型：使用实体时，必须能确定它的类型。
类型决定可用操作，也决定对象的内存布局。
实体包括对象、值、名字及表达式。

示例：[01_02_static_types_and_compilation.cpp](../examples/01_basics/01_02_static_types_and_compilation.cpp)。
本运行补充使用 C++23 标准库模块；不含模块导入时的最低标准为 C++11。

```cpp
// 对应《A Tour of C++》第 3 版 §1.2，原书第 2–2 页。
// 教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11；教学重点见本节文档。

#include <cassert>
import std;

int main()
{
    // int 和 for 属于语言；vector 和 cout 属于标准库。
    const std::vector<int> values{2, 3, 4};
    int total{0};
    for (int value : values) {
        total += value;
    }
    // 表达式类型在编译期确定，不依赖本次运行的数据。
    static_assert(std::is_same<decltype(total), int>::value, "static type");
    assert(total == 9);
    std::cout << "statically typed total = " << total << '\n';
}
```

实际输出：

```text
statically typed total = 9
```

### 1.2.1 你好，世界（Hello, World!）

来源：原书第 2–4 页；PDF 第 15–17 页。

原书先给出最小程序，再给出标准库模块入口：

```cpp
int main() { }
```

```cpp
import std;

int main()
{
    std::cout << "Hello, World!\n";
}
```

后面的原例定义 `square(double x)` 与 `print_square(double x)`，
由 `main()` 调用 `print_square(1.234)`。
下面的运行程序把两次演示合并，结果仍保留原书的数据和文本。

最小的宿主程序可写成 `int main() { }`。
花括号界定函数体，`//` 开始行注释。
程序从全局 `main()` 开始执行。

宿主程序需要一个全局 `main()` 定义。
独立环境的启动由实现规定，不一定要求 `main()`。

`main()` 返回整数退出状态；到达末尾等价于返回 `0`。
`0` 表示成功，失败优先使用 `<cstdlib>` 的 `EXIT_FAILURE`。
其他整数状态如何解释与执行环境有关。

原书对比了两种使用习惯：Linux/Unix 常用退出状态，
Windows 则较少使用。

现代 Windows 工具和脚本也可以读取程序退出状态。
不要据此忽略错误返回值。

`std::cout << "Hello, World!\n"` 向标准输出写字符串。
`<<` 的左侧是流，右侧是要写入的值。

字符串字面量用双引号界定，`\n` 表示换行。
`std::` 指定标准库命名空间，详见 §3.3。

原书常用 `using namespace std` 引入名字，因而省略 `std::`。
本教程显式限定名字，便于看清库与语言的区别。

原书的 `import std;` 在出版时尚不是标准库模块。
C++20 引入模块语法；C++23 标准化标准库命名模块。

头文件方式自 C++98 起可用；具体依赖见代码的 `#include`。
模块及头文件对照见 §3.2 和附录 A.3。

可执行操作通常位于函数中，由 `main()` 直接或间接调用。
`square()` 返回平方；`print_square()` 负责输出。
`void` 返回类型表示函数不返回值。

示例：[01_02_01_hello_world_and_function_call.cpp](../examples/01_basics/01_02_01_hello_world_and_function_call.cpp)。
本运行补充使用 C++23 标准库模块；不含模块导入时的最低标准为 C++11。

```cpp
// 对应《A Tour of C++》第 3 版 §1.2.1，原书第 2–4 页。
// 教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11；教学重点见本节文档。

import std;

// 通过返回值独立复用计算；平方运算本身不负责输出。
double square(double value)
{
    return value * value;
}

void print_square(double value)
{
    std::cout << "the square of " << value << " is " << square(value) << '\n';
}

int main()
{
    // 包含提供声明的头文件后，cout 才能用于流插入表达式。
    std::cout << "Hello, World!\n";
    print_square(1.234);
    // 到达 main 末尾等价于 return 0。
}
```

实际输出：

```text
Hello, World!
the square of 1.234 is 1.52276
```

平方结果的末位和默认显示精度取决于浮点实现与流格式。

## 1.3 函数（Functions）

来源：原书第 4–5 页；PDF 第 17–18 页。

原书的字符串重载按值接收 `string`，调用处直接传入字面量。
这同时展示重载选择与字符串构造：

```cpp
// 片段：已 import std;，并使用 using namespace std;。
void print(int);
void print(double);
void print(string);

void user()
{
    print(42);
    print(9.65);
    print("Barcelona");
}
```

下面补齐三个函数的输出实现。类型和调用实参与原书一致。

调用函数是程序执行任务的主要方式。
函数声明说明怎样调用，定义描述操作怎样完成。
调用函数前，必须能看到它的声明。

| 声明 | 约定 |
|---|---|
| `Elem* next_elem();` | 无参数，返回指针 |
| `void exit(int);` | 接收整数，不返回值 |
| `double sqrt(double);` | 接收并返回 `double` |
| `double get(const vector<double>&, int);` | 参数序列参与函数类型 |
| `char& String::operator[](int);` | 成员函数还涉及所属类 |

以上展示了几种声明形式；`Elem`、`String` 需另行定义。
返回类型放在名字之前，参数类型放在括号内。

参数传递采用初始化语义，检查类型并进行允许的转换。
例如 `std::sqrt(2)` 以浮点计算，字符串实参则不匹配。

声明中的参数名便于阅读；只作声明时，参数名不影响调用。
函数类型由返回类型和参数类型序列等信息决定。
成员函数指针类型还包含所属类，以及相关限定符。

把计算拆成有意义的函数和类，为数据与操作赋予名称。
标准算法 `find`、`sort`、`iota` 提供常见操作。
这些算法与通用或业务函数可以组合成更复杂的计算。

随着代码量和复杂度增加，错误通常也会增加。
短函数有助于减少重复；函数名还能说明操作及其依赖。
难以命名一个函数时，应检查职责是否混杂。

同名函数参数类型不同，就构成重载（overloading）。
编译器选择最佳可行函数；不存在唯一最佳函数时报告歧义。

重载函数应保持同一概念含义，例如都是输出实参。
这也是泛型编程的重要机制，见 §8.2。

| 错误调用 | 原因 |
|---|---|
| `std::sqrt("three")` | 字符串不能作为算术实参 |
| `print(0, 0)`，已有 `(int,double)` 与 `(double,int)` | 两个候选各有一个参数匹配得更好，调用有歧义 |

两种编译错误均已用完整上下文验证。

示例：[01_03_function_signatures_and_overloads.cpp](../examples/01_basics/01_03_function_signatures_and_overloads.cpp)。
本运行补充使用 C++23 标准库模块；不含模块导入时的最低标准为 C++11。

```cpp
// 对应《A Tour of C++》第 3 版 §1.3，原书第 4–5 页。
// 教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11；教学重点见本节文档。

#include <cassert>
import std;

double square(double value);
void print(int value);
void print(double value);
void print(std::string value);

int main()
{
    // 声明足以支持调用；定义可位于调用之后。
    static_assert(std::is_same<decltype(&square), double (*)(double)>::value,
                  "function signature");
    print(42);
    print(9.65);
    print("Barcelona");
    const double root{std::sqrt(2)};
    assert(root > 1.4 && root < 1.5);
    std::cout << "square(3) = " << square(3) << '\n';
}

double square(double value) { return value * value; }
// 同名重载均执行输出，类型不同并不改变操作含义。
void print(int value) { std::cout << "int: " << value << '\n'; }
void print(double value) { std::cout << "double: " << value << '\n'; }
void print(std::string value) { std::cout << "string: " << value << '\n'; }
```

实际输出：

```text
int: 42
double: 9.65
string: Barcelona
square(3) = 9
```

## 1.4 类型、变量与算术（Types, Variables, and Arithmetic）

来源：原书第 5–7 页；PDF 第 18–20 页。

原书给出的十进制 π 字面量完整写法是
`3.14159'26535'89793'23846'26433'83279'50288`。
它与表中的十六进制写法说明同一种浮点字面量机制，
写出更多数字不表示 `double` 能保存每一位。

名字和表达式都有类型，类型决定允许的操作。
声明引入实体并说明其类型，例如 `int inch;`。
使用局部整数前仍须赋予确定值。

| 术语 | 定义 |
|---|---|
| 类型（type） | 可能值的集合，以及能对对象执行的操作 |
| 对象（object） | 保存某种类型值的内存 |
| 值（value） | 按类型解释的一组位 |
| 变量（variable） | 有名字的对象 |

| 基础类型 | 原书示值或用途 |
|---|---|
| `bool` | `true`、`false` |
| `char` | `'a'`、`'z'`、`'9'` |
| `int` | `-273`、`42`、`1066` |
| `double` | `-273.15`、`3.14`、`6.626e-34` |
| `unsigned` | `0`、`1`、`999`；此处是 `unsigned int`，用于位操作 |

基础类型直接对应硬件设施。
对某个实现而言，类型大小固定，可表示的范围也受其限制。
原书的内存图表示各类型占据不同宽度的连续存储。

```text
bool、char、int、double、unsigned
        └── 各自占据 sizeof(T) 个 C++ 字节
            宽度随实现而定，不是统一的位数
```

`sizeof(char)` 保证为 `1`，一个字节不保证恰好八位。
其他对象大小以 `char` 的大小为单位。

`sizeof(int)` 常为 `4`；具体大小由实现决定。
需精确宽度时可使用 `<cstdint>` 的 `int32_t` 等别名。
精确宽度类型只在实现能提供相应类型时存在，见 §17.8。

| 字面量 | 解释 |
|---|---|
| `3.14`、`314e-2` | 小数点或指数表示浮点 |
| `42` | 默认十进制整数 |
| `0b10101010` | 二进制，C++14 |
| `0xBAD12CE3` | 十六进制整数 |
| `0334` | 前导零表示八进制 |
| `1'000'000` | 数字分隔符，C++14；不改变数值 |
| `3.14159'26535'89793` | 浮点字面量也可分隔 |
| `0x1.921F'B544'42D1'8P+1` | 十六进制浮点，C++17；`P` 后是二的指数 |

以下大小与浮点格式化输出是本机结果。
只断言 `sizeof(char)==1` 和确定的整数值。

示例：[01_04_fundamental_types_and_literals.cpp](../examples/01_basics/01_04_fundamental_types_and_literals.cpp)。
本运行补充使用 C++23 标准库模块；不含模块导入时的最低标准为 C++17。

```cpp
// 对应《A Tour of C++》第 3 版 §1.4，原书第 5–7 页。
// 教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++17；教学重点见本节文档。

#include <cassert>
#include <climits>
import std;

int main()
{
    const bool ready{true};
    const char letter{'a'};
    const int year{1'066};
    const unsigned mask{0b10101010};
    const double pi{0x1.921F'B544'42D1'8P+1};
    // sizeof 的单位是 C++ 字节；每个字节的位数由 CHAR_BIT 给出。
    static_assert(sizeof(char) == 1, "char is one byte");
    assert(mask == 170 && 0334 == 220);
    std::cout << std::boolalpha << ready << ' ' << letter << ' ' << year << '\n';
    std::cout << "binary = " << mask << ", octal = " << 0334 << '\n';
    std::cout << std::setprecision(8) << "pi = " << pi << '\n';
    std::cout << "sizes = " << sizeof(bool) << ' ' << sizeof(char) << ' '
              << sizeof(int) << ' ' << sizeof(double) << ' ' << sizeof(unsigned)
              << ", CHAR_BIT = " << CHAR_BIT << '\n';
}
```

实际输出：

```text
true a 1066
binary = 170, octal = 220
pi = 3.1415927
sizes = 1 1 4 8 4, CHAR_BIT = 8
```

上面的类型大小、字节位数及浮点文本是当前实现结果。

### 1.4.1 算术（Arithmetic）

来源：原书第 7–8 页；PDF 第 20–21 页。

原书保留隐式浮点转整数，以说明普通赋值会截断：

```cpp
void some_function()
{
    double d = 2.2;
    int i = 7;
    d = d + i;
    i = d * i; // 乘积可由 int 表示；去掉小数部分，i 变为 64。
}
```

下面的运行程序使用 `static_cast<int>` 明确表达同一转换，
并补充位运算、复合赋值和短路行为；这些附加操作不是原书原例。

基础类型支持算术、比较、位操作和逻辑操作。
操作必须适用于实参类型；余数运算 `%` 用于整数。

| 类别 | 运算符与意义 |
|---|---|
| 算术 | `x+y`、`+x`、`x-y`、`-x`、`x*y`、`x/y`、`x%y` |
| 比较 | `==`、`!=`、`<`、`>`、`<=`、`>=` |
| 位操作 | `&` 按位与、`\|` 按位或、`^` 按位异或、`~` 按位取反 |
| 逻辑 | `&&` 与、`\|\|` 或、`!` 非；结果是 `bool` |
| 修改 | `+=`、`-=`、`*=`、`/=`、`%=`、`++`、`--` |

`+x` 是一元正号，`-x` 是一元负号。
它们只接受一个操作数，也会执行整数提升。

位操作对各位执行操作；整数提升可能改变结果类型。
逻辑运算判断真假，`&&`、`||` 还会短路求值。

`=` 是赋值；`==` 是相等比较。
复合赋值只对左操作数求值一次。
左侧有副作用时，不能机械地把它展开为普通赋值。

混合算术遵循通常算术转换。

| 中文术语 | 英文术语 |
|---|---|
| 通常算术转换 | usual arithmetic conversions |
例如 `double + int` 按 `double` 计算。

原例先将 `2.2` 与 `7` 相加得到 `9.2`，再把乘积截断成 `64`。
本例使用显式转换，说明浮点数转为整数会丢失小数部分。

原书用“最高精度”概括转换目的。
该说法不覆盖所有有符号、无符号及整数提升组合。

例如有符号负数转换成无符号数可能改变比较结果。
转换、溢出和范围规则应分别考虑。

| 原书列举的求值规则 | C++17 起的精确边界 |
|---|---|
| `x.y`、`x->y` | 先确定对象，再访问成员 |
| `x(y)`、`x[y]`、`x<<y`、`x>>y` | 内置或运算符记法中，左侧先于右侧 |
| `x&&y`、`x\|\|y` | 左侧先求值，必要时才求右侧 |
| `x=y`、`x+=y` 等 | 右操作数先于左操作数 |
| `f(x)+g(y)` | 两侧先后未指定 |
| `h(f(x),g(y))` | 参数间先后未指定；C++17 起互不交错 |

函数名表达式先于实参，但多个实参没有固定从左到右顺序。
内置成员访问并没有一个可单独求值的成员名字操作数。

不要把原书的简写解释成所有子表达式均从左到右。
本例只核对短路语义，不依赖未指定的顺序。

示例：[01_04_01_arithmetic_conversion_and_sequencing.cpp](../examples/01_basics/01_04_01_arithmetic_conversion_and_sequencing.cpp)。
本运行补充使用 C++23 标准库模块；不含模块导入时的最低标准为 C++11。

```cpp
// 对应《A Tour of C++》第 3 版 §1.4.1，原书第 7–8 页。
// 教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11；教学重点见本节文档。

#include <cassert>
import std;

int main()
{
    double value{2.2};
    int count{7};
    value = value + count;
    // 只有截断后的整数能用 int 表示，浮点到整数转换才有定义。
    count = static_cast<int>(value * count);
    assert(count == 64);
    unsigned bits{0x0f};
    bits &= 0x0a;
    bits |= 0x10;
    bits ^= 0x02;
    assert(bits == 24);
    int calls{0};
    const bool result{false && (++calls > 0)};
    assert(!result && calls == 0);
    // 前缀和后缀形式都会修改对象；此处将多个修改分开表达。
    int step{5};
    step += 3;
    ++step;
    --step;
    step -= 2;
    step *= 3;
    step /= 2;
    step %= 5;
    std::cout << "mixed = " << value << ", truncated = " << count << '\n';
    std::cout << "bits = " << bits << ", remainder = " << 7 % 3 << '\n';
    std::cout << std::boolalpha << "short circuit = " << result
              << ", calls = " << calls << ", step = " << step << '\n';
}
```

实际输出：

```text
mixed = 9.2, truncated = 64
bits = 24, remainder = 1
short circuit = false, calls = 0, step = 4
```

### 1.4.2 初始化（Initialization）

来源：原书第 8–9 页；PDF 第 21–22 页。

使用对象前，应先赋予适合的初值。
传统 `=` 写法来自 C；列表初始化（list-initialization）使用 `{}`。

| 写法 | 含义 |
|---|---|
| `double d1 = 2.3;` | 复制初始化 |
| `double d2{2.3};` | 直接列表初始化 |
| `double d3 = {2.3};` | 复制列表初始化 |
| `complex<double> z = 1;` | 从实数构造复数 |
| `complex<double> z2{d1,d2};` | 实部和虚部 |
| `complex<double> z3 = {d1,d2};` | 同样给出实部和虚部 |
| `vector<int> v{1,2,3,4,5,6};` | 用六个值初始化序列 |

显式写出类型时，通常优先采用 `{}` 初始化；它拒绝窄化转换。
`int i1 = 7.8;` 允许截断，`int i2{7.8};` 则编译错误。

整数到 `char` 等转换也可能窄化；常量可表示时存在例外。
两种列表写法对 `explicit` 构造函数等仍有差别，见 §5.2.1。

常量不能省略必要的初始化。
普通变量也应等到有合适初值时再声明。

用户类型可用构造函数自动建立有效初值。
原书列举 `string`、`vector`、矩阵及控制器等类型。

`auto` 由初始化器推导类型，通常用 `=` 避免重复类型名。
在泛型代码中，类型名字较长或难以直接写出时，`auto` 尤其适用。
`auto b{true}` 在当前规则下也是 `bool`。

| 推导形式 | 类型 |
|---|---|
| `auto b = true;` | `bool` |
| `auto ch = 'x';` | `char` |
| `auto i = 123;` | `int` |
| `auto d = 1.2;` | `double` |
| `auto z = sqrt(y);` | 所选重载的返回类型 |
| `auto bb{true};` | `bool` |

| 应显式写类型的情况 | 理由 |
|---|---|
| 声明位于较大作用域 | 让读者直接看到类型 |
| 初始化器类型不明显 | 避免读者追踪定义 |
| 要指定范围或精度 | 例如明确使用 `double` 而非 `float` |

还应区分 `auto x{1}` 的单个值与 `auto x = {1}` 的列表。
后者推导为 `std::initializer_list<int>`，不是整数。

示例：[01_04_02_list_initialization_and_auto.cpp](../examples/01_basics/01_04_02_list_initialization_and_auto.cpp)。
本运行补充使用 C++23 标准库模块；不含模块导入时的最低标准为 C++17。

```cpp
// 对应《A Tour of C++》第 3 版 §1.4.2，原书第 8–9 页。
// 教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++17；教学重点见本节文档。

#include <cassert>
import std;

int main()
{
    double d1 = 2.3;
    double d2{2.3};
    double d3 = {2.3};
    const std::complex<double> real = 1;
    const std::complex<double> z2{d1, d2};
    const std::complex<double> z3 = {d1, d2};
    const std::vector<int> values{1, 2, 3, 4, 5, 6};
    // auto 避免重复写类型；使用 = 的列表初始化则得到 initializer_list。
    auto integer = 123;
    auto flag{true};
    auto list = {1, 2, 3};
    static_assert(std::is_same<decltype(integer), int>::value, "int deduced");
    static_assert(std::is_same<decltype(flag), bool>::value, "bool deduced");
    assert(values.size() == 6 && list.size() == 3);
    std::cout << "double forms = " << d1 << ' ' << d2 << ' ' << d3 << '\n';
    std::cout << "complex = " << real << ' ' << z2 << ' ' << z3 << '\n';
    std::cout << std::boolalpha << "auto = " << integer << ' ' << flag
              << ", list size = " << list.size() << '\n';
}
```

实际输出：

```text
double forms = 2.3 2.3 2.3
complex = (1,0) (2.3,2.3) (2.3,2.3)
auto = 123 true, list size = 3
```

## 1.5 作用域与生命周期（Scope and Lifetime）

来源：原书第 9–10 页；PDF 第 22–23 页。

原书片段中的名字和对象关系如下。`Record` 的定义在使用前补齐：

```cpp
// 资源泄漏：此原书简化片段没有为 new 创建的 Record 配对 delete。
// 片段：已 import std;，并使用 using namespace std;；不运行泄漏路径。
struct Record { string name; };
vector<int> vec;

void fct(int arg)
{
    string motto{"Who dares wins"};
    auto p = new Record{"Hume"};
    // arg、motto、p 是局部名字，Record::name 是成员。
}
```

下面是现代补充：用 `make_unique` 承担动态对象的删除责任，
并用构造、析构输出观察生命周期。

声明把名字引入作用域（scope）。
作用域决定名字在哪里可见，生命周期决定对象何时存在。
两者不是同一概念，对象也可以没有名字。

| 作用域 | 原书规则及边界 |
|---|---|
| 局部 | 函数或 lambda 中的局部名字；通常从声明到所在块结束 |
| 参数 | 参数名用于函数体；lambda 参数也属于局部名字 |
| 类 | 类的数据、函数及类型成员；完整类上下文还能引用后声明成员 |
| 命名空间 | 从声明点到命名空间后续相关位置；可多次打开命名空间 |
| 全局 | 不在其他构造内的名字；属于全局命名空间 |

块用 `{}` 界定；类或命名空间中的函数体仍有自己的局部作用域。
原书将类成员作用域概括为整个类定义。
实际查找还取决于是否处于完整类上下文，见后续类章节。

原例声明了全局 `vector<int> vec` 和函数 `fct(int arg)`。
`arg` 和字符串 `motto` 是局部名字，`Record::name` 是成员。
`new Record{"Hume"}` 创建无名动态对象；指针 `p` 有名字。

| 对象类别 | 通常何时结束生命周期 |
|---|---|
| 自动局部对象 | 离开所在作用域 |
| 静态存储期对象 | 正常程序终止时 |
| 成员子对象 | 随其所属对象销毁 |
| 动态对象 | 匹配的 `delete` 或所有者销毁它时 |
| 临时对象 | 通常在完整表达式结束；引用绑定存在延寿规则 |

原书的裸 `new` 片段没有释放动态对象。
本例使用 C++14 的 `make_unique`，由局部所有者负责销毁动态对象。
动态对象本身不会因离开创建处的作用域而自动销毁。

示例：[01_05_scope_and_owned_object_lifetime.cpp](../examples/01_basics/01_05_scope_and_owned_object_lifetime.cpp)。
本运行补充使用 C++23 标准库模块；不含模块导入时的最低标准为 C++14。

```cpp
// 对应《A Tour of C++》第 3 版 §1.5，原书第 9–10 页。
// 教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++14；教学重点见本节文档。

#include <cassert>
import std;

std::vector<int> values{1, 2};

struct Record {
    std::string name;
    explicit Record(std::string text) : name{std::move(text)}
    {
        std::cout << "construct " << name << '\n';
    }
    ~Record() { std::cout << "destroy " << name << '\n'; }
};

void inspect(int argument)
{
    const std::string motto{"Who dares wins"};
    // 所有者是局部对象；其管理的 Record 是动态存储期的无名对象。
    const auto owner = std::make_unique<Record>("Hume");
    assert(argument == 2 && owner->name == "Hume");
    std::cout << "local: " << motto << ", argument = " << argument << '\n';
}

int main()
{
    inspect(static_cast<int>(values.size()));
    // inspect 返回前，owner 已负责销毁 Record。
    std::cout << "back in main\n";
}
```

实际输出：

```text
construct Hume
local: Who dares wins, argument = 2
destroy Hume
back in main
```

销毁顺序由本例局部所有者的生命周期决定。

## 1.6 常量（Constants）

来源：原书第 10–11 页；PDF 第 23–24 页。

原书常量与只读求和的原数据如下：

```cpp
// 片段：已 import std;，并使用 using namespace std;；sum 需另行定义。
constexpr int dmv = 17;
int var = 17;
const double sqv = sqrt(var);
double sum(const vector<double>&);
vector<double> v{1.2, 3.4, 4.5};
const double s1 = sum(v);
```

```cpp
// 编译错误：sum 未声明 constexpr，且 v 不是常量表达式对象。
constexpr double s2 = sum(v);
```

原书用 `square` 与 `square2` 对照可选、必需的常量求值。
下面分别用于独立的上下文，重复的 `max1` 名字不放在同一作用域：

```cpp
constexpr double square(double x) { return x * x; }
constexpr double max1 = 1.4 * square(17);
// const double max3 = 1.4 * square(var); 允许运行期参数。
```

```cpp
consteval double square2(double x) { return x * x; }
constexpr double max1 = 1.4 * square2(17);
```

原书的 `nth` 使用 `while`，其前提为 `0 <= n`：

```cpp
constexpr double nth(double x, int n)
{
    double res = 1;
    int i = 0;
    while (i < n) {
        res *= x;
        ++i;
    }
    return res;
}
```

下面是补充实现：检查负指数，另用 `bump` 验证限定符的副作用边界。
它不取代原书的 `while` 算法或 `square2` 名称。

`const` 限制通过该接口修改对象。
它常用于只读指针或引用参数；对象的初值可以在运行期计算。

`constexpr` 对象必须用常量表达式初始化。
它常用于命名常量、编译期数据和只读存储设计。

`const` 引用提供只读访问；原对象仍可能通过其他可写别名修改。
把数据放进物理只读内存或省去运行期指令，仍由实现决定。

| 原书例子 | 是否成立 |
|---|---|
| `constexpr int dmv = 17;` | 编译期常量 |
| `int var = 17;` | 可修改变量 |
| `const double sqv = sqrt(var);` | 可在运行期求值的常量 |
| `double sum(const vector<double>&);` | 接口限制修改向量 |
| `const double s1 = sum(v);` | 允许运行期调用 |
| `constexpr double s2 = sum(v);` | 非 `constexpr` 调用不是常量表达式 |

常量表达式中调用的函数需满足相应规则。
`constexpr` 函数可以用于编译期，也可以接收运行期参数。
`consteval`（C++20）声明立即函数，通常调用必须产生常量表达式。

| 调用 | 结果 |
|---|---|
| `constexpr double a = 1.4*square(17);` | 可在编译期计算 |
| `constexpr double b = 1.4*square(var);` | `var` 非常量表达式，编译错误 |
| `const double c = 1.4*square(var);` | 允许运行期求值 |
| `constexpr double a = 1.4*square2(17);` | `consteval` 调用合法 |
| `const double c = 1.4*square2(var);` | 运行期实参不满足立即调用要求 |

原书把 `constexpr` 和 `consteval` 函数概括为“纯函数”。
**规则澄清：限定符本身不保证无副作用。**
本例的 `bump()` 可以在运行期修改传入的原对象。

常量求值可修改该次求值中创建的局部对象。
它也可读取可用于常量表达式的非局部常量。

不能在常量求值中任意修改外部状态。
`constexpr` 函数的运行期执行则可具有这种副作用。

原例 `nth(x,n)` 用局部变量和循环计算非负整数次幂。
前提为 `n>=0`；本例对负指数明确报错。

需要常量表达式的位置包括数组界限、`case` 标签、
模板非类型实参，以及 `constexpr` 对象初值。

保持数据不变也是设计要求，不应只为提高性能而使用常量。
本节编译错误和限定符边界均已验证。

示例：[01_06_constexpr_consteval_and_runtime_effects.cpp](../examples/01_basics/01_06_constexpr_consteval_and_runtime_effects.cpp)。
本运行补充使用 C++23 标准库模块；不含模块导入时的最低标准为 C++20。

```cpp
// 对应《A Tour of C++》第 3 版 §1.6，原书第 10–11 页。
// 教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20；教学重点见本节文档。

#include <cassert>
import std;

constexpr double square(double value) { return value * value; }
consteval double compile_square(double value) { return value * value; }

constexpr double nth(double value, int exponent)
{
    // 显式检查指数非负的前提；有效常量求值不能进入抛异常分支。
    if (exponent < 0) {
        throw std::invalid_argument{"negative exponent"};
    }
    double result{1};
    for (int index{0}; index < exponent; ++index) {
        result *= value;
    }
    return result;
}

constexpr int bump(int& value)
{
    // constexpr 不保证函数无副作用；运行期调用可以修改调用者的对象。
    return ++value;
}

int main()
{
    constexpr int kLimit{17};
    constexpr double power{nth(2, 5)};
    constexpr double compile_result{compile_square(17)};
    static_assert(power > 31 && power < 33, "constant exponentiation");
    int variable{17};
    const double root{std::sqrt(variable)};
    const double runtime_result{square(variable)};
    const int changed{bump(variable)};
    assert(changed == 18 && variable == 18);
    std::cout << "limit = " << kLimit << ", power = " << power << '\n';
    std::cout << "compile square = " << compile_result
              << ", runtime square = " << runtime_result << '\n';
    std::cout << "root = " << root << ", runtime side effect = " << variable << '\n';
}
```

实际输出：

```text
limit = 17, power = 32
compile square = 289, runtime square = 289
root = 4.12311, runtime side effect = 18
```

平方根文本是本次格式化结果，不据此断言浮点精确值。

## 1.7 指针、数组与引用（Pointers, Arrays, and References）

来源：原书第 11–13 页；PDF 第 24–26 页。

以下保留原书的三种遍历，修正 `print` 中 `v1`／`v` 不一致的笔误：

```cpp
// 片段：已 import std;，并使用 using namespace std;。
void print()
{
    int v[10] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9};
    for (auto i = 0; i != 10; ++i)
        cout << v[i] << '\n';
}

void print2()
{
    int v[] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9};
    for (auto x : v)
        cout << x << '\n';
    for (auto x : {10, 21, 32, 43, 54, 65})
        cout << x << '\n';
}

void increment()
{
    int v[] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9};
    for (auto& x : v)
        ++x;
}
```

下面补充打印修改后的数组、调用排序和求和。
这些输出用于验证行为，原书没有给出此组合输出。

数组（array）是连续存储的同类型元素序列。
它直接对应硬件，是语言提供的基础集合。

`char v[6]` 含六个元素，下标为 `0` 到 `5`。
内置数组的界限必须是常量表达式。

声明中的 `[]` 表示数组，`*` 表示指针。
表达式中 `&v[3]` 取第四个元素地址，`*p` 访问所指对象。
只有对象仍存在且访问满足边界等规则时，解引用才合法。

```text
p ───────────────────────┐
v: [0] [1] [2] [3] [4] [5]
                ↑────────┘
```

普通 `for` 用初值、条件和递增控制遍历。
原例从 `i=0` 开始，至 `i==10` 时停止。

原书的打印片段声明 `v1`，却访问 `v[i]`。
该拼写已核对 PDF 第 25 页；本例统一了数组名。

范围 `for`（C++11）从序列开头到末尾遍历。
数组长度可由初值列表推导；范围循环还可直接遍历列表。

原例遍历十元素数组及 `{10,21,32,43,54,65}`。
适用范围详见 §13.1。

| 循环变量 | 行为 |
|---|---|
| `auto value` | 取得副本，改副本不影响元素 |
| `auto& value` | 引用原元素，可直接修改它 |

引用（reference）绑定到对象，访问时无需显式 `*`。
初始化后不能重新绑定；给引用赋值会改它绑定的对象。

`sort(vector<double>&)` 使用非常量引用，修改调用者的容器。
按值传入会修改副本；常量引用适合只读且避免复制的参数。
原书用 `sum(const vector<double>&)` 表示只读求和。

| 声明符 | 类型及含义 |
|---|---|
| `T a[n]` | `T[n]`：`n` 个 `T` 的数组 |
| `T* p` | `T*`：指向 `T` 的指针 |
| `T& r` | `T&`：对 `T` 的引用 |
| `T f(A)` | `T(A)`：接收 `A`、返回 `T` 的函数 |

这里使用数组说明语言规则；日常可变长序列优先用 `vector`。
固定长度标准容器可用 `array`，见后续容器章节。

示例：[01_07_arrays_pointers_and_reference_iteration.cpp](../examples/01_basics/01_07_arrays_pointers_and_reference_iteration.cpp)。
本运行补充使用 C++23 标准库模块；不含模块导入时的最低标准为 C++11。

```cpp
// 对应《A Tour of C++》第 3 版 §1.7，原书第 11–13 页。
// 教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11；教学重点见本节文档。

#include <cassert>
import std;

void sort_values(std::vector<double>& values)
{
    // 非常量引用避免复制；排序修改调用者的序列。
    std::sort(values.begin(), values.end());
}

double sum(const std::vector<double>& values)
{
    double result{0};
    for (double value : values) { result += value; }
    return result;
}

int main()
{
    char letters[6]{'a', 'b', 'c', 'd', 'e', 'f'};
    char* pointer{&letters[3]};
    char& reference{letters[3]};
    std::cout << "fourth = " << *pointer << '\n';
    reference = 'x';
    assert(*pointer == 'x');
    int values[]{0, 1, 2, 3, 4, 5, 6, 7, 8, 9};
    // 以引用作为循环变量，修改的是原元素，而非复制出的局部整数。
    for (auto& value : values) { ++value; }
    std::cout << "incremented:";
    for (int index{0}; index != 10; ++index) { std::cout << ' ' << values[index]; }
    std::cout << "\nlist:";
    for (int value : {10, 21, 32, 43, 54, 65}) { std::cout << ' ' << value; }
    std::vector<double> sequence{3, 1, 2};
    sort_values(sequence);
    std::cout << "\nsorted:";
    for (double value : sequence) { std::cout << ' ' << value; }
    std::cout << ", sum = " << sum(sequence) << '\n';
}
```

实际输出：

```text
fourth = d
incremented: 1 2 3 4 5 6 7 8 9 10
list: 10 21 32 43 54 65
sorted: 1 2 3, sum = 6
```

### 1.7.1 空指针（The Null Pointer）

来源：原书第 13–14 页；PDF 第 26–27 页。

原书两次定义同名 `count_x`，表示两种可替换实现。
下面保留第一种的名字、类型、条件和循环：

```cpp
int count_x(const char* p, char x)
{
    if (p == nullptr)
        return 0;
    int count = 0;
    for (; *p != 0; ++p)
        if (*p == x)
            ++count;
    return count;
}
```

第二种把 `for` 换为 `while (*p)`，在循环体末尾执行 `++p`。
独立替换前面的定义，不能在同一作用域同时定义同签名函数：

```cpp
int count_x(const char* p, char x)
{
    if (p == nullptr)
        return 0;
    int count = 0;
    while (*p) {
        if (*p == x)
            ++count;
        ++p;
    }
    return count;
}
```

运行程序分别命名为 `count_for` 与 `count_while`，便于在同一程序中比较。

没有可指向的对象时，用 `nullptr` 表示“没有对象”，
例如表示链表结尾或可选指针参数。
它可转换为不同指针类型的空指针值。

`nullptr` 是 `std::nullptr_t` 类型的字面量，不是整数。
`double* pd = nullptr;` 合法，`int x = nullptr;` 编译错误。
非空指针仍可能悬空，不能只靠非空检查证明对象有效。

原书的 `count_x` 接受空指针或有效零终止字符数组。
先检查空指针，再检查字符是否为 `\0`。
指针递增移动到下一个数组元素，不会自动变成空指针。

参数是 `const char*`，因此可以读取不可修改的字符串字面量。
字面量包含结尾零字符，所以可用此方式遍历。
**第三版原例已正确检查终止字符，无需第一版的越界修正。**

| 条件 | 等价判断 |
|---|---|
| `while (*p)` | 所指字符不为零；前提为 `p` 可解引用 |
| `if (p)` | `p != nullptr` |
| `for (; *p != 0; ++p)` | 省略初值，直到零字符 |

原书同时给出 `for` 和 `while` 两种实现。
下面运行两者，覆盖正常字符串、空字符串和空指针。

旧代码常用 `0` 或 `NULL`，容易与整数实参混淆。
C++11 的 `nullptr` 在重载等场合更明确。
引用没有合法的“空引用”状态；应始终绑定有效对象。

示例：[01_07_01_nullptr_and_zero_terminated_strings.cpp](../examples/01_basics/01_07_01_nullptr_and_zero_terminated_strings.cpp)。
本运行补充使用 C++23 标准库模块；不含模块导入时的最低标准为 C++11。

```cpp
// 对应《A Tour of C++》第 3 版 §1.7.1，原书第 13–14 页。
// 教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11；教学重点见本节文档。

#include <cassert>
import std;

int count_for(const char* text, char target)
{
    if (text == nullptr) { return 0; }
    int count{0};
    // 前提是有效零终止数组；终止条件检查字符，不是指针值。
    for (; *text != '\0'; ++text) {
        if (*text == target) { ++count; }
    }
    return count;
}

int count_while(const char* text, char target)
{
    if (text == nullptr) { return 0; }
    int count{0};
    while (*text) {
        if (*text == target) { ++count; }
        ++text;
    }
    return count;
}

int main()
{
    double* missing{nullptr};
    assert(missing == nullptr);
    const int first{count_for("Hello!", 'l')};
    const int second{count_while("Hello!", 'l')};
    assert(first == 2 && second == 2);
    const int empty{count_for("", 'l')};
    const int absent{count_while(nullptr, 'l')};
    assert(empty == 0 && absent == 0);
    std::cout << "for = " << first << ", while = " << second << '\n';
    std::cout << "empty = " << empty << ", null = " << absent << '\n';
}
```

实际输出：

```text
for = 2, while = 2
empty = 0, null = 0
```

## 1.8 条件测试（Tests）

来源：原书第 14–16 页；PDF 第 27–29 页。

原书的交互接口是无参数函数；固定输入流只是运行验证的补充：

```cpp
// 片段：已 import std;，并使用 using namespace std;。
bool accept()
{
    cout << "Do you want to proceed (y or n)?\n";
    char answer = 0;
    cin >> answer;
    if (answer == 'y')
        return true;
    return false;
}

bool accept2()
{
    cout << "Do you want to proceed (y or n)?\n";
    char answer = 0;
    cin >> answer;
    switch (answer) {
    case 'y': return true;
    case 'n': return false;
    default:
        cout << "I'll take that for a no.\n";
        return false;
    }
}
```

游戏原例的核心是 `action()` 中每处理一个字符就移动并刷新。
`Point`、`current`、`scale`、`move` 和 `update_display` 由游戏环境提供：

```cpp
// 片段：已 import std; 并引入 std 名字；上述游戏实体需由调用环境定义。
void action()
{
    while (true) {
        cout << "enter action:\n";
        string act;
        cin >> act;
        Point delta{0, 0};
        for (char ch : act) {
            switch (ch) {
            case 'u': case 'n': ++delta.y; break;
            case 'r': case 'e': ++delta.x; break;
            default: cout << "I freeze!\n";
            }
            move(current + delta * scale);
            update_display();
        }
    }
}
```

原片段没有输入失败出口，不作为自动运行程序。
下面的补充实现注入输入流、补齐坐标操作，并在提取失败时退出。

`if`、`switch`、`while` 和 `for` 表达选择与重复执行。
这里的 Tests 指条件判断，并非测试框架。

原例提示输入 `y` 或 `n`，再用 `cin >> answer` 读取字符。
`>>` 从左侧流读取，右操作数类型决定要读取的数据。

`<<` 向流写入；`\n` 结束提示行。
字符初值为零，读取失败时不会误判为 `y`。

变量可在需要的语句位置声明，不必集中到函数开头。
应等到有合适初值时再声明变量，尽量缩小作用域。
本例用固定字符串流保留读取操作，运行无需交互。

`switch` 将条件值与互不重复的常量 `case` 比较。
未匹配时执行 `default`；无 `default` 则不执行任何分支。

| 分支行为 | 结果 |
|---|---|
| `return` | 退出包含它的函数 |
| `break` | 退出 `switch`，随后继续执行 |
| 无跳转 | 继续后面的分支；多个标签可共享同一操作 |

原游戏解析器用 `while(true)` 连续读取动作字符串。
范围循环逐个处理字符，每次都更新位移、移动对象并刷新显示。

| 字符 | 动作 |
|---|---|
| `u`、`n` | 增加纵向位移 |
| `r`、`e` | 增加横向位移 |
| 其他 | 输出 `I freeze!`，仍执行随后显示步骤 |

本例补齐坐标、缩放、移动和显示操作。
处理每个字符时，仍按原例的时机使用累计 `delta`；输入结束后停止。
若一直从失败的流读取，循环就不会结束，因此先检查提取是否成功。

C++17 可在 `if` 中用初始化语句限制名字作用域。
`if (auto n=v.size(); n!=0)` 中的 `n` 在两个分支内都可见，
离开整个 `if` 后便不可见。

只需与零比较时，可用条件声明 `if (auto n=v.size())`。
指针也可按同一形式与 `nullptr` 隐式比较。
原书建议适用时采用这个更短的形式。

示例：[01_08_selection_scopes_and_game_commands.cpp](../examples/01_basics/01_08_selection_scopes_and_game_commands.cpp)。
本运行补充使用 C++23 标准库模块；不含模块导入时的最低标准为 C++17。

```cpp
// 对应《A Tour of C++》第 3 版 §1.8，原书第 14–16 页。
// 教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++17；教学重点见本节文档。

#include <cassert>
import std;

bool accept(std::istream& input)
{
    char answer{};
    input >> answer;
    if (answer == 'y') { return true; }
    return false;
}

bool accept_choice(std::istream& input)
{
    char answer{};
    input >> answer;
    switch (answer) {
    case 'y': return true;
    case 'n': return false;
    default:
        std::cout << "I'll take that for a no.\n";
        return false;
    }
}

struct Point { int x; int y; };
Point operator+(Point left, Point right) { return {left.x + right.x, left.y + right.y}; }
Point operator*(Point point, int scale) { return {point.x * scale, point.y * scale}; }

Point actions(std::istream& input)
{
    Point current{0, 0};
    constexpr int kScale{1};
    std::string action;
    // 输入结束或读取失败时停止循环，处理每个字符的其余顺序与原例一致。
    while (input >> action) {
        Point delta{0, 0};
        for (char command : action) {
            switch (command) {
            case 'u': case 'n': ++delta.y; break;
            case 'r': case 'e': ++delta.x; break;
            default: std::cout << "I freeze!\n";
            }
            current = current + delta * kScale;
            std::cout << "display = " << current.x << ',' << current.y << '\n';
        }
    }
    return current;
}

int main()
{
    std::istringstream yes{"y"};
    const bool accepted{accept(yes)};
    std::cout << std::boolalpha << "if accepts = " << accepted << '\n';
    std::istringstream choices{"y n ?"};
    for (int index{0}; index != 3; ++index) {
        const bool result{accept_choice(choices)};
        std::cout << "choice " << index << " = " << result << '\n';
    }
    std::istringstream commands{"ur?"};
    const Point final{actions(commands)};
    assert(final.x == 2 && final.y == 3);
    const std::vector<int> values{1, 2, 3};
    if (auto count = values.size(); count != 0) {
        std::cout << "if-init size = " << count << '\n';
    }
    // 条件声明隐式与零比较，count 只在该 if 内可见。
    if (auto count = values.size()) { std::cout << "condition size = " << count << '\n'; }
}
```

实际输出：

```text
if accepts = true
choice 0 = true
choice 1 = false
I'll take that for a no.
choice 2 = false
display = 0,1
display = 1,2
I freeze!
display = 2,3
if-init size = 3
condition size = 3
```

## 1.9 映射到硬件（Mapping to Hardware）

来源：原书第 16–17 页；PDF 第 29–30 页。

C++ 的基础操作直接对应硬件能力。
整数加法通常能映射为整数加法机器指令。
这有助于解释 C 和 C++ 的底层性能。

“通常一条机器操作”是模型说明，不是指令数保证。
编译器可以常量折叠、合并或消除操作。
目标硬件也可能需要多条指令。

在这个实现模型中，内存是可存放有类型对象的地址序列。
指针用于定位对象，数组用于表示连续存储的同类对象。

```text
示意地址: 100 101 102 103 104 105 ...
                     ↑
p 的示意目标:       103
```

原图的 `103` 是示意地址，不是任何本机地址。
指针常以机器地址实现；标准不保证简单整数编码。
指针算术按元素大小移动，不能任意跨越不同对象。

C/C++ 的这个机器模型源于硬件设施。
它不是对任意数学数值和无限内存的保证。
本例只比较同一数组中的位置，不输出易变地址。

示例：[01_09_contiguous_storage_and_pointer_offsets.cpp](../examples/01_basics/01_09_contiguous_storage_and_pointer_offsets.cpp)。
本运行补充使用 C++23 标准库模块；不含模块导入时的最低标准为 C++11。

```cpp
// 对应《A Tour of C++》第 3 版 §1.9，原书第 16–17 页。
// 教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11；教学重点见本节文档。

#include <cassert>
import std;

int main()
{
    const int values[]{10, 20, 30, 40, 50, 60};
    const int* pointer{&values[3]};
    const std::ptrdiff_t offset{pointer - values};
    // 指针减法只在同一数组及其尾后位置内有定义。
    assert(offset == 3 && *pointer == 40);
    assert(pointer + 1 == &values[4]);
    const int result{values[1] + values[2]};
    std::cout << "element offset = " << offset << ", value = " << *pointer << '\n';
    std::cout << "next value = " << *(pointer + 1) << ", integer sum = " << result << '\n';
    std::cout << "array bytes = " << sizeof(values) << '\n';
}
```

实际输出：

```text
element offset = 3, value = 40
next value = 50, integer sum = 50
array bytes = 24
```

数组字节数随 `sizeof(int)` 变化，元素偏移保证按元素计算。

### 1.9.1 赋值（Assignment）

来源：原书第 17–18 页；PDF 第 30–31 页。

对基础类型赋值时，复制的是值。
`x=y` 后两个整数相等，但仍是独立对象。
之后修改一个不会自动修改另一个。

```text
x:2  y:3 ── x=y ──> x:3  y:3
                     x=99 只改 x
```

若要共享所指对象，必须用指针、引用等方式明确表达。
指针赋值复制指针值，不复制目标对象。
`p=q` 后两个独立指针对象指向同一目标。

```text
赋值前: p ──> x:2     q ──> y:3
赋值后: p ──┐
             └────────────> y:3 <── q
        x:2 不变
```

随后给 `p` 另一个地址不会改变 `q`。
但通过任一指针修改共同目标，两者都能观察到变化。
原图地址 `88` 和 `92` 只是作者任选的示意值。

引用的赋值修改绑定对象，不会重新绑定。
`r=r2` 从 `r2` 所指对象读取，写入 `r` 所指对象。

```text
r ──> x:2   r2 ──> y:3
       r=r2
r ──> x:3   r2 ──> y:3   绑定关系不变
```

原书把指针、引用都画成地址。
这是常见实现模型；标准不要求引用有独立存储。
指针用 `*` 访问目标，引用自动访问绑定对象。

对于正常的基础类型值或设计良好的值类型，赋值后通常相等。
浮点 NaN 不与自身相等，不能把该说法当作无条件定理。
用户类型也能定义共享资源语义，见第 5、6 章。

示例：[01_09_01_value_pointer_and_reference_assignment.cpp](../examples/01_basics/01_09_01_value_pointer_and_reference_assignment.cpp)。
本运行补充使用 C++23 标准库模块；不含模块导入时的最低标准为 C++11。

```cpp
// 对应《A Tour of C++》第 3 版 §1.9.1，原书第 17–18 页。
// 教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11；教学重点见本节文档。

#include <cassert>
import std;

int main()
{
    int x{2};
    int y{3};
    x = y;
    x = 99;
    assert(y == 3);
    std::cout << "value copy = " << x << ',' << y << '\n';
    int* pointer{&x};
    int* other{&y};
    // 复制地址后，两指针对象独立，却共享目标 y。
    pointer = other;
    assert(pointer == other);
    *pointer = 8;
    std::cout << "shared target = " << *pointer << ',' << *other << '\n';
    pointer = &x;
    assert(other == &y);
    int& reference{x};
    int& other_reference{y};
    // 给引用赋值不会重新绑定；它把 y 的当前值写入 x。
    reference = other_reference;
    assert(&reference == &x && x == 8);
    std::cout << "reference assignment = " << x << ',' << y << '\n';
}
```

实际输出：

```text
value copy = 99,3
shared target = 8,8
reference assignment = 8,8
```

### 1.9.2 初始化（Initialization）

来源：原书第 18–19 页；PDF 第 31–32 页。

原书的初始化和赋值片段为：

```cpp
int x = 7;
int& r{x}; // 绑定到 x。
r = 7;     // 写入 x。
```

```cpp
// 编译错误：引用必须在定义时绑定对象。
int& r2;
r2 = 99;
```

运行示例补充传值、传引用和合法的未初始化整数直接赋值。

初始化建立对象的有效初始状态。
赋值作用于已经存在的对象。
两者可以都使用 `=`，不能只看标点判断。

`int& r{x}` 和 `int& r=x` 都把引用绑定到 `x`。
随后 `r=7` 是给 `x` 赋值，不改变引用的绑定。
引用必须初始化；`int& r2;` 是编译错误，已验证。

原书说，对未初始化变量的读写几乎都属于未定义行为。
**规则澄清：未初始化的局部 `int` 可以直接赋值。**

`int n; n=99;` 不读取旧值，执行后可读取 `n`。
C++23 下读取不确定的普通 `int` 值会导致未定义行为。
本节不执行这种读取。

类对象的赋值可能需要读取或释放旧状态。
例如 `string`、`vector` 已管理的资源需要按其规则处理。
不能把这些要求照搬到基础整数的直接写入。

参数传递和函数返回值采用初始化语义，见 §3.4。
引用形参绑定原对象；值形参初始化新对象。
本例分别展示传值、传引用和返回值的行为。

示例：[01_09_02_binding_and_assignment_semantics.cpp](../examples/01_basics/01_09_02_binding_and_assignment_semantics.cpp)。
本运行补充使用 C++23 标准库模块；不含模块导入时的最低标准为 C++11。

```cpp
// 对应《A Tour of C++》第 3 版 §1.9.2，原书第 18–19 页。
// 教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11；教学重点见本节文档。

#include <cassert>
import std;

int increment_copy(int value)
{
    // 值形参是独立对象；修改它不会改变调用者的原整数。
    return ++value;
}

void increment_reference(int& value) { ++value; }

int main()
{
    int source{7};
    int& reference{source};
    reference = 9;
    assert(source == 9 && &reference == &source);
    int& equal_form = source;
    equal_form = 10;
    // 直接写入未初始化 int 不读取不确定值，是合法的赋值。
    int written_later;
    written_later = 99;
    const int returned{increment_copy(source)};
    assert(source == 10 && returned == 11);
    increment_reference(source);
    std::string text{"old resource"};
    text = "new resource";
    std::cout << "bound value = " << source << ", returned = " << returned << '\n';
    std::cout << "assigned int = " << written_later << ", string = " << text << '\n';
}
```

实际输出：

```text
bound value = 11, returned = 11
assigned int = 99, string = new resource
```

## 1.10 建议（Advice）

来源：原书第 19–20 页；PDF 第 32–33 页。

本章建议选自 C++ Core Guidelines，
引用标识为 [Stroustrup,2015]。

`[CG: ES.23]` 指 ES 部分的第 23 条。
ES 全称为 Expressions and Statements。

对应指南还提供理由和进一步示例。
以下保留原书 37 条的顺序。

| 序号 | 原书建议 |
|---|---|
| 1 | 不要慌张；相关机制会逐步解释（§1.1；In.0）。 |
| 2 | 不要只用内置设施；通过标准库等库间接使用它们（第 9–18 章；P.13）。 |
| 3 | `#include` 或优先 `import` 所需库以简化编程（§1.2.1；支持条件见附录 A.3）。 |
| 4 | 写好程序不必掌握 C++ 的每项细节。 |
| 5 | 关注编程技术，不只关注语言特性。 |
| 6 | ISO C++ 标准是语言定义的最终依据（§19.1.3；P.2）。 |
| 7 | 用准确命名的函数组织有意义的操作（§1.3；F.1）。 |
| 8 | 一个函数只完成一个逻辑操作（§1.3；F.2）。 |
| 9 | 保持函数短小（§1.3；F.3）。 |
| 10 | 对不同类型执行同一概念操作时使用重载（§1.3）。 |
| 11 | 函数可能需要编译期求值时，声明为 `constexpr`（§1.6；F.4）。 |
| 12 | 函数必须编译期求值时，声明为 `consteval`（§1.6）。 |
| 13 | 原书建议无副作用函数用 `constexpr` 或 `consteval`（§1.6；F.4）。 |
| 14 | 理解语言基础设施怎样映射到硬件（§1.4、§1.7、§1.9、§2.3、§5.2.2、§5.4）。 |
| 15 | 用数字分隔符提高长字面量的可读性（§1.4；NL.11）。 |
| 16 | 避免复杂表达式（ES.40）。 |
| 17 | 避免窄化转换（§1.4.2；ES.46）。 |
| 18 | 尽量缩小变量作用域（§1.5、§1.8）。 |
| 19 | 保持作用域小（§1.5；ES.5）。 |
| 20 | 避免没有含义的数字常量，使用命名常量（§1.6；ES.45）。 |
| 21 | 优先使用不可变数据（§1.6；P.10）。 |
| 22 | 每个声明只声明一个名字（ES.10）。 |
| 23 | 常见及局部名字可短些；少见及非局部名字应更长（ES.7）。 |
| 24 | 避免外形相似的名字（ES.8）。 |
| 25 | 避免全大写名字（ES.9）。 |
| 26 | 显式写出变量类型时，优先用 `{}` 初始化（§1.4；ES.23）。 |
| 27 | 用 `auto` 避免重复类型名（§1.4.2；ES.11）。 |
| 28 | 避免未初始化变量（§1.4；ES.20）。 |
| 29 | 有合适初值后再声明变量（§1.7、§1.8；ES.21）。 |
| 30 | `if` 条件声明适合时，优先隐式与零或空指针比较（§1.8）。 |
| 31 | 优先范围 `for`，减少显式循环变量（§1.7）。 |
| 32 | 只将 `unsigned` 用于位操作（§1.4；ES.101、ES.106）。 |
| 33 | 指针用法保持直接清楚（§1.7；ES.42）。 |
| 34 | 使用 `nullptr`，代替 `0` 或 `NULL`（§1.7；ES.47）。 |
| 35 | 注释不要重复代码已清楚表达的内容（NL.1）。 |
| 36 | 注释说明意图（NL.2）。 |
| 37 | 保持一致的缩进风格（NL.4）。 |

第 13 条是原书建议，不是限定符提供的无副作用保证。
实际边界见 §1.6，运行期 `constexpr` 调用也可能修改状态。
第 32 条是接口设计建议，标准库大小类型仍常为无符号类型。

[Stroustrup,2015]：Bjarne Stroustrup、Herb Sutter 等，
[C++ Core Guidelines](https://isocpp.github.io/CppCoreGuidelines/CppCoreGuidelines)。

下面用命名常量、只读输入、短函数和局部初始化实践建议。

示例：[01_10_named_constants_and_small_operations.cpp](../examples/01_basics/01_10_named_constants_and_small_operations.cpp)。
本运行补充使用 C++23 标准库模块；不含模块导入时的最低标准为 C++11。

```cpp
// 对应《A Tour of C++》第 3 版 §1.10，原书第 19–20 页。
// 教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11；教学重点见本节文档。

#include <cassert>
import std;

constexpr int kMaximumScore{100};
constexpr int doubled(int value) { return 2 * value; }

bool valid_score(int value)
{
    // 为边界值命名，避免多个函数重复硬编码同一规则。
    return value >= 0 && value <= kMaximumScore;
}

int main()
{
    const int score{42};
    auto bonus = doubled(score);
    const bool valid{valid_score(bonus)};
    assert(valid);
    std::cout << std::boolalpha << "bonus = " << bonus << ", valid = " << valid << '\n';
    std::cout << "limit = " << kMaximumScore << '\n';
}
```

实际输出：

```text
bonus = 84, valid = true
limit = 100
```

各运行补充可分别构建运行；标准库模块接口由 CMake 准备。
以本章首例为例，在本教程根目录执行：

```bash
cmake -B build
cmake --build build --target 01_01_procedural_array_sum
ctest --test-dir build --output-on-failure -R "^(01_01_procedural_array_sum)$"
```

本章 16 个示例均实际按 C++23 及各自最低标准编译运行。
启用上述警告和断言，检查退出状态，运行上限为 5 秒。
文中的编译错误用完整上下文核对；未定义行为不执行。
