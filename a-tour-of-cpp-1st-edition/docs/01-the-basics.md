# 1 基础（The Basics）

> “我们先做的第一件事，就是杀掉所有语言律师。”——《亨利六世》第二部。

本章依据 Bjarne Stroustrup 的 *A Tour of C++*（2014）。
讲解保留原书的 C++11 背景。
原书页码 1–14，PDF 第 12–25 页。

后续标准的说明另行标注。
完整示例最低支持 C++11，已在 C++11 与 C++23 下验证。

以下示例可独立编译，无第三方依赖。
输出来自 Apple Clang 21.0.0、arm64 macOS 环境的实际运行。

## 1.1 引言（Introduction）

来源：原书第 1 页，PDF 第 12 页。

本章概述 C++ 的记法、内存与计算模型，以及把代码组织成程序的基本机制。
这些机制支持过程式编程（procedural programming）：把计算拆成函数，由函数操作数据。
这也是 C 程序常见的组织方式。

先从类型、变量、表达式、函数和控制流入手。
函数说明如何完成操作；类型说明对象能保存哪些值，以及允许执行哪些操作。
后续章节再用类、模板和标准库扩展这些基础。

**补充示例：** 原书 §1.1 仅说明本章范围，没有求和代码。
下面把求和操作命名为 `sum()`。
数组保存三个整数，函数逐个读取，`main()` 调用它并核对结果。
数组长度由调用者提供；本例中，传入的指针有效，长度正确。

```cpp
// 对应《A Tour of C++》§1.1，原书第 1 页。
// 来源说明：补充示例：原书该节没有求和程序，代码用于说明过程式组织。
// 教学重点：过程式组织：把数组求和封装成函数，区分数据、计算与调用入口。

#include <cassert>
#include <iostream>

// const int* 允许移动指针，但不允许通过它修改元素；size 单独说明可读元素数量。
// 调用者保证 size 非负，且访问范围内的元素有效；函数不拥有或释放数组。
int sum(const int* values, int size)
{
    // 用零初始化局部累加器；每次调用都有独立的 result。
    int result{0};
    // 索引只在这个循环的作用域内可见；条件限制下标在 [0, size) 内。
    for (int index{0}; index < size; ++index) {
        result += values[index];
    }
    return result;
}

int main()
{
    // 根据初始化列表推导数组长度，得到三个元素；const 防止修改原始数据。
    const int values[]{1, 2, 3};
    // 传参时数组转换为首元素指针；函数不能仅凭这个指针得知数组长度。
    const int total{sum(values, 3)};
    // 用确定的整数结果检查返回值，输出只用于展示。
    assert(total == 6);
    std::cout << "sum = " << total << '\n';
}
```

实际输出：

```text
sum = 6
```

示例：[01_01_array_sum_with_function.cpp](../examples/01_basics/01_01_array_sum_with_function.cpp)。最低标准：C++11。

## 1.2 程序（Programs）

来源：原书第 1–2 页，PDF 第 12–13 页。

C++ 是编译型语言。源代码先由编译器生成目标文件（object file），
再由链接器（linker）把目标文件和所需库组合为可执行程序。
一个程序通常包含多个源文件，各文件可以分别编译。

| 阶段 | 输入 | 结果 |
|---|---|---|
| 编译 | 每个源文件 | 对应的目标文件 |
| 链接 | 目标文件、库 | 可执行文件 |

可执行文件面向特定的硬件与操作系统组合。
Mac 上生成的程序通常不能直接在 Windows 上运行。

C++ 的可移植性通常指源代码的可移植性。
同一份源码可以在不同系统上重新编译并运行。

ISO C++ 标准规定核心语言与标准库两部分。

| 部分 | 本书举例 | 职责 |
|---|---|---|
| 核心语言 | `char`、`int`、`for`、`while` | 类型、表达式和程序控制 |
| 标准库 | `vector`、`map`、流的 `<<`、`getline()` | 容器、输入输出和常用操作 |

标准库组件主要用普通 C++ 代码编写，由符合标准的 C++ 实现提供。
线程上下文切换等底层操作可能需要少量机器相关代码。
程序员也能用相同的语言机制编写自己的库；本书以此说明 C++ 能胜任要求严格的系统编程任务。

C++ 采用静态类型。使用一个实体时，编译器必须知道它的类型。
实体包括对象、值、名字和表达式；对象的类型决定可对它执行的操作。
**补充示例：** 原书 §1.2 没有完整程序。下面的 `vector<int>` 来自标准库，整数、循环、函数调用来自核心语言。

```cpp
// 对应《A Tour of C++》§1.2，原书第 1–2 页。
// 来源说明：补充示例：原书该节没有完整程序，代码用于组合核心语言与标准库。
// 教学重点：核心语言与标准库共同组成程序；此源文件可先编译为目标文件，再链接。

#include <cassert>
#include <iostream>
// 头文件提供 vector 的声明；容器操作由标准库实现。
#include <vector>

// 通过常量引用借用调用者的容器，不复制整个 vector，也不通过该接口修改元素。
int total(const std::vector<int>& values)
{
    int result{0};
    // 范围循环按值取得每个整数；value 是元素副本，循环只读取容器。
    for (int value : values) {
        result += value;
    }
    return result;
}

int main()
{
    // 容器属于标准库；int、循环和函数属于核心语言。
    // 花括号按元素列表初始化：创建三个元素，而不是创建长度为 2 的容器。
    const std::vector<int> values{2, 3, 5};
    const int result{total(values)};
    // 检查核心语言的循环与标准库容器组合得到的整数求和结果。
    assert(result == 10);
    // std:: 限定标准库名字；size() 返回容器实际保存的元素数。
    std::cout << "elements = " << values.size() << '\n';
    std::cout << "total = " << result << '\n';
}
```

实际输出：

```text
elements = 3
total = 10
```

从笔记目录执行，分别观察编译和链接：

```bash
clang++ -std=c++23 -Wall -Wextra -Wpedantic -Wshadow -Werror -pthread -c examples/01_basics/01_02_standard_vector_and_core_language.cpp -o /tmp/tour_01_02.o
clang++ -pthread /tmp/tour_01_02.o -o /tmp/tour_01_02
/tmp/tour_01_02
```

上述命令已实际执行，输出与本节相同。
有多个源文件时，先分别生成目标文件，再一起交给链接器。

示例：[01_02_standard_vector_and_core_language.cpp](../examples/01_basics/01_02_standard_vector_and_core_language.cpp)。最低标准：C++11。

## 1.3 你好，世界（Hello, World!）

来源：原书第 2–3 页，PDF 第 13–14 页。

在通常的宿主执行环境中，程序需要且只能有一个全局 `main()`。
本书的最小程序如下：`main()` 不接收参数，也不执行其他操作。

```cpp
int main() {}
```

花括号界定函数体，也用于把语句组成一个块。
`//` 表示注释开始，注释延续到行末，编译器会忽略它。

程序的用户代码从 `main()` 开始，其他函数由它直接或间接调用。
`main()` 返回 `int`，供执行环境判断结果。

执行到 `main()` 末尾等价于返回 `0`，表示成功。
本书用非零值表示失败。
严格可移植的失败状态可用 `<cstdlib>` 中的 `EXIT_FAILURE`。

原文说 Linux/Unix 环境常使用退出值，而 Windows 环境较少使用。
这是原书对当时使用习惯的描述；当前各系统的终端、脚本和测试工具都能读取退出状态。

`#include <iostream>` 引入标准流输入输出设施的声明。
`std::cout` 是标准输出流；`std::` 表示名字来自标准库命名空间。
`<<` 把右操作数写入左边的流，并返回流以便继续连接输出。

双引号包围字符串字面量。反斜线引出转义字符；`\n` 表示换行。
原书讲解标准库时常省略 `std::`，并用 `using namespace std` 使名字可见。
本笔记的完整示例保留限定名，命名空间规则见第 3.3 节。

`double square(double)` 返回平方。
`void print_square(double)` 执行输出，不返回值。
本例保留原书 `1.234` 的计算与输出意图。

```cpp
// 对应《A Tour of C++》§1.3，原书第 2–3 页。
// 来源说明：原例补全：合并最小输出与平方调用，保留原书字符串、1.234 和输出意图。
// 教学重点：main、流输出和函数调用；函数返回类型区分计算结果与输出操作。

// 引入标准流声明后才能使用 std::cout 和相应的 << 重载。
#include <iostream>

// 参数按值传入，return 交回 double 结果；调用者变量不会被这个计算修改。
double square(double value)
{
    return value * value;
}

// void 表示没有返回值；这个函数把求平方与输出组合成一个命名操作。
void print_square(double value)
{
    // 每次 << 都返回流，因而能连接多个输出；浮点显示会按流的格式舍入。
    std::cout << "the square of " << value << " is " << square(value) << '\n';
}

// 在宿主执行环境中，main 是用户程序入口；返回的 int 是退出状态。
int main()
{
    // 字符串字面量中的 \n 是换行转义，不是要输出的两个普通字符。
    std::cout << "Hello, World!\n";
    // 调用链为 main → print_square → square，执行语句由函数组织。
    print_square(1.234);
    // 到达 main 的末尾等价于返回 0。
}
```

实际输出：

```text
Hello, World!
the square of 1.234 is 1.52276
```

平方结果按流的默认格式舍入后显示；`1.52276` 是本次输出文本，
不表示二进制浮点数精确等于该十进制数。

示例：[01_03_main_streams_and_function_calls.cpp](../examples/01_basics/01_03_main_streams_and_function_calls.cpp)。最低标准：C++11。

## 1.4 函数（Functions）

来源：原书第 3–5 页，PDF 第 14–16 页。

C++ 主要通过函数调用完成操作；函数定义说明操作如何执行。
函数调用处需要先有声明。声明给出名字、返回类型，以及参数的数量和类型。
返回类型放在函数名前，参数类型写在名字后的圆括号里。

| 原文声明的意图 | 含义 |
|---|---|
| `Elem* next_elem()` | 无参数，返回指向 `Elem` 的指针 |
| `void exit(int)` | 接收一个整数，不返回值 |
| `double sqrt(double)` | 接收并返回 `double` |
| `double square(double)` | 接收一个浮点值，返回平方 |

声明中的参数名有助于理解函数用途。
对于不包含定义的声明，参数名不影响调用和函数类型。
形参初始化采用复制初始化的规则，包括类型检查和允许的隐式转换。

| 实参 | 结果 |
|---|---|
| `std::sqrt(2)` | 整数 `2` 转成 `double`，按 `double` 计算 |
| `std::sqrt("three")` | 编译错误；字符串不能转换为所需数值 |

普通函数的类型包括返回类型和参数类型。
函数接收向量的常量引用和一个整数，并返回 `double` 时，其类型如下：

```cpp
// 类型说明片段：需要先包含 <vector>。
using Getter = double(const std::vector<double>&, int);
```

原文把类名也写入成员函数的类型说明，以区分所属类。
严格说，类名出现在成员函数指针类型中。

| 指针类型 | 含义 |
|---|---|
| `char& (String::*)(int)` | 指向 `String` 的成员函数 |
| `char& (*)(int)` | 指向普通函数 |

把计算拆分为易于理解、命名准确的函数与类，是保持代码可维护的基础。
函数描述操作，类型描述数据。标准算法 `find`、`sort`、`iota` 提供常用操作，
程序再把通用或专用函数组合成更大的计算。

代码量和复杂度越高，出错机会越多。短小、职责明确的函数可以减少重复，
也促使程序员为操作命名，并明确其依赖。
一个函数应执行一个逻辑操作；不要把互不相关的工作塞在同一函数里。

函数重载（overloading）允许同名函数采用不同的参数类型。
编译器按每次调用的实参选择最合适的版本。

原书的声明与调用片段如下。补齐 `<string>` 并使 `std::string` 可见后，字符串字面量可隐式构造字符串实参；第三个重载按值传递。

```cpp
// 接口片段：Elem、String 由使用者定义；函数体在其他位置提供。
struct Elem;
Elem* next_elem();
void exit(int);
double sqrt(double);
double get(const std::vector<double>& vec, int index);
class String { public: char& operator[](int index); };
```

```cpp
// 调用片段：需要 <string>，并为三个 print 提供定义。
void print(int);
void print(double);
void print(std::string);
void user()
{
    print(42);
    print(9.65);
    print("D is for Digital");
}
```

```cpp
// 编译错误：两个重载分别在一个实参上更好，print(0, 0) 存在歧义。
void print(int, double);
void print(double, int);
void user2() { print(0, 0); }
```

原书三个 `print` 重载分别接收整数、浮点值和字符串，都表示输出。
同名重载应保持相同的操作含义。
完整程序保留按值字符串重载和字符串字面量调用。

若候选函数都可调用，却不存在更好的候选，调用就有歧义。
例如调用 `print(0, 0)` 时，`print(int, double)` 与 `print(double, int)` 都可匹配。
两者各需要一次转换，无法选出更好的候选函数，编译器会报错。

重载也是第 5.4 节泛型编程的一项基础机制。

```cpp
// 对应《A Tour of C++》§1.4，原书第 3–5 页。
// 来源说明：原例补全：保留按值字符串重载和字面量调用；函数体及验证是补全。
// 教学重点：先声明后调用、函数类型、实参转换与重载选择。

#include <cassert>
#include <cmath>
#include <iostream>
#include <string>
#include <type_traits>

// 声明给出调用所需的类型；定义可以出现在后面。
double square(double value);
// 同名函数用参数类型区分重载；三个 print 都保持“输出实参”的操作含义。
void print(int value);
void print(double value);
void print(std::string value);

int main()
{
    // 取函数地址得到函数指针；decltype 取得类型，static_assert 在编译期核对签名。
    static_assert(std::is_same<decltype(&square), double (*)(double)>::value,
                  "function pointer type");
    // 整数字面量的类型是 int，优先选择精确匹配的 print(int)。
    print(42);
    // 无后缀的浮点字面量是 double，选择 print(double)。
    print(9.65);
    // 字符串字面量隐式构造 std::string，按原书方式传给按值重载。
    print("D is for Digital");
    // 标准 sqrt 接受整数并按 double 计算，结果仍用 double 保存。
    const double root{std::sqrt(2)};
    // 用范围检查确认平方根的大致值，不依赖浮点精确相等。
    assert(root > 1.4 && root < 1.5);
    // square 的形参明确是 double，此处的整数 3 在传参时隐式转换。
    std::cout << "square(3) = " << square(3) << '\n';
}

double square(double value)
{
    return value * value;
}

void print(int value)
{
    std::cout << "int: " << value << '\n';
}

void print(double value)
{
    std::cout << "double: " << value << '\n';
}

// 按值参数拥有自己的字符串；与原书 print(string) 的接口一致。
void print(std::string value)
{
    std::cout << "string: " << value << '\n';
}
```

实际输出：

```text
int: 42
double: 9.65
string: D is for Digital
square(3) = 9
```

示例：[01_04_function_declarations_and_overloads.cpp](../examples/01_basics/01_04_function_declarations_and_overloads.cpp)。最低标准：C++11。

## 1.5 类型、变量与算术（Types, Variables, and Arithmetic）

来源：原书第 5–8 页，PDF 第 16–19 页。

每个名字和表达式都有类型，类型决定允许执行的操作。
声明把名字引入程序，并说明实体的类型。
声明整数变量，就是为一块保存整数的内存命名。

| 术语 | 原文定义 |
|---|---|
| 类型（type） | 一组可能的值，以及能对对象执行的一组操作 |
| 对象（object） | 保存某种类型值的一块内存 |
| 值（value） | 按类型解释的一组位 |
| 变量（variable） | 有名字的对象 |

常见基础类型直接对应硬件设施。
在给定实现中，它们的大小固定，可表示的值域也因此受限。

| 类型 | 用途和原文示例值 |
|---|---|
| `bool` | 布尔值：`true`、`false` |
| `char` | 字符：`'a'`、`'z'`、`'9'` |
| `int` | 整数：`-273`、`42`、`1066` |
| `double` | 双精度浮点：`-273.15`、`3.14`、`299793.0` |
| `unsigned` | 非负整数：`0`、`1`、`999`；这里指 `unsigned int` |

`char` 占一个 C++ 字节，通常为八位，但标准不保证八位。
其他类型的大小以 `char` 为单位，由实现决定。

`sizeof(char)` 保证为 `1`，`sizeof(int)` 常见为 `4`。
本机输出的大小取决于当前实现，并非所有平台都保证相同。

| 类别 | 运算符 | 含义 |
|---|---|---|
| 算术 | `+x`、`-x` | 一元正号、负号 |
| 算术 | `x+y`、`x-y`、`x*y`、`x/y` | 加、减、乘、除 |
| 整数算术 | `x%y` | 余数 |
| 比较 | `==`、`!=`、`<`、`>`、`<=`、`>=` | 相等、不等与次序比较 |
| 按位操作 | `&`、`|`、`^`、`~` | 按位与、或、异或、取反 |
| 逻辑操作 | `&&`、`||` | 逻辑与、逻辑或，产生 `bool` |

按位操作分别处理每个位。
结果类型受整数提升和通常算术转换影响，未必与原始操作数类型相同。

逻辑操作按操作数的真假计算，`&&`、`||` 具有短路求值规则。
`=` 是赋值，`==` 是相等测试。

基础类型在赋值和混合类型的算术运算中可能发生隐式转换。
原例先计算 `2.2 + 7`，得到 `double` 的 `9.2`。
再把它与 `7` 相乘，将结果赋给整数时截去小数部分，得到 `64`。

原书通过隐式转换说明兼容 C 的赋值规则；下面是原来的计算形式。`d * i` 的结果在 `int` 范围内，转换截去小数。

```cpp
// 原书计算片段：d 得到 9.2，i 得到 64。
double d = 2.2;
int i = 7;
d = d + i;
i = d * i;
```

原书的初始化组保留相同类型、数值和三种复数写法。需要 `<complex>`、`<vector>`。

```cpp
double d1 = 2.3;
double d2{2.3};
std::complex<double> z = 1;
std::complex<double> z2{d1, d2};
std::complex<double> z3 = {1, 2};
std::vector<int> v{1, 2, 3, 4, 5, 6};
```

```cpp
// 编译错误：后两个声明含浮点到整数的窄化；首个声明合法，值为 7。
int i1 = 7.2;
int i2{7.2};
int i3 = {7.2};
```

```cpp
// 推导片段：需要 <cmath>，且 y 已定义为可求平方根的数值。
auto b = true;
auto ch = 'x';
auto i = 123;
auto d = 1.2;
auto z = std::sqrt(y);
```

本例用 `static_cast<int>` 明确表达取整意图。

这些表达式使用通常算术转换（usual arithmetic conversions）。
`double` 与 `int` 的加法按 `double` 计算。
原文将其概括为使用操作数中较高的精度。

有符号与无符号整数混合时，还需要考虑等级和值域。
混合运算并不总能保留全部信息。

C 的 `=` 初始化仍可使用，C++11 增加花括号列表初始化。
显式写类型时，原书建议优先用 `{}`。

| 初始化对象 | 原书提供的值 |
|---|---|
| `double` | 单个浮点值 |
| `complex<double>` | 实部与虚部；也可由单个数值构造 |
| `vector<int>` | 整数元素列表 |

列表初始化可以带 `=`，也可以省略它。

花括号还能拒绝窄化转换（narrowing conversion）。

| 写法 | 结果 |
|---|---|
| `int i = 7.2` | 得到 `7`，丢弃小数部分 |
| `int i{7.2}` | 编译错误：浮点到整数是窄化 |
| `int i = {7.2}` | 同样是编译错误 |

其他初始化或赋值形式仍允许某些隐式窄化，
例如浮点到整数的转换，以及某些整数到字符的转换。
原书指出，这是兼容 C 带来的问题之一，见第 14.3 节。

常量必须初始化。变量也应在已有合适初值时才声明。
类类型可通过构造函数提供默认初始化，例如 `string`、`vector`。
未初始化的局部基础类型变量不能按有效值读取。

C++11 的 `auto` 从初始化器推导类型。

| 初始化器 | 推导类型 |
|---|---|
| `true` | `bool` |
| `'x'` | `char` |
| `123` | `int` |
| `1.2` | `double` |
| 普通返回值的函数调用 | 相应返回值类型 |

原书用 `=` 初始化 `auto` 变量，以免重复写出类型名。
这尤其适合精确类型难以直接写出、类型名很长的泛型代码。

以下情况有理由显式写类型：

- 声明位于较大作用域，需要让读者直接看到类型。
- 需要明确值域或精度，例如要求 `double` 而不是 `float`。

| 修改变量的记法 | 对整数或基础算术的理解 |
|---|---|
| `x += y`、`x -= y` | 加后赋值、减后赋值 |
| `x *= y`、`x /= y`、`x %= y` | 乘后、除后、求余后赋值 |
| `++x`、`--x` | 加一、减一 |

复合赋值比重复写左操作数更简洁，而且左操作数只求值一次。
下面的完整程序展示类型、初始化、转换和复合赋值的行为。

```cpp
// 对应《A Tour of C++》§1.5，原书第 5–7 页。
// 来源说明：运行对照：类型与算术主题来自原书；显式转换和集中输出是补充，原写法见文档。
// 教学重点：基础类型、列表初始化、通常算术转换、auto 与运算符的行为。

#include <cassert>
#include <complex>
#include <iostream>
#include <type_traits>
#include <vector>

int main()
{
    // 显式写类型并用花括号初始化；不同基础类型决定值域及允许的操作。
    bool enabled{true};
    char letter{'x'};
    int count{7};
    double value{2.2};
    // unsigned 在这里就是 unsigned int；适合本例非负的按位操作数。
    unsigned mask{6};
    // double 与 int 混合运算时，整数转成 double；复合赋值把结果存回 value。
    value += count;
    // 明确表示取整意图；列表初始化拒绝隐式的浮点到整数转换。
    count = static_cast<int>(value * count);
    // 这里核对转换后的整数结果；浮点转整数截去小数，且结果必须在 int 可表示范围内。
    assert(count == 64);
    // 直接写 int{7.2} 会因窄化被拒绝；显式转换先取得 int，表明有意截断。
    const int truncated{static_cast<int>(7.2)};
    // 相同的花括号记法可调用用户类型的构造函数；这里分别提供实部和虚部。
    const std::complex<double> number{1, 2};
    // vector 的列表初始化把六个整数作为六个元素。
    const std::vector<int> values{1, 2, 3, 4, 5, 6};
    // auto 从初始化器推导出 int，不是动态类型；后续赋值不能把变量类型变成别的类型。
    auto inferred = 123;
    static_assert(std::is_same<decltype(inferred), int>::value, "auto deduces int");
    // sizeof 以 C++ 字节计；char 的大小保证为 1，一个字节的位数由实现决定。
    static_assert(sizeof(char) == 1, "char is one C++ byte");
    // 前缀递增修改原变量；随后 %= 把求余结果存回同一变量。
    ++inferred;
    inferred %= 10;
    // 改变布尔输出格式，后续比较结果显示为 true 或 false。
    std::cout << std::boolalpha;
    std::cout << "enabled = " << enabled << ", letter = " << letter << '\n';
    std::cout << "mixed = " << value << ", converted = " << count << '\n';
    std::cout << "truncated = " << truncated << ", auto result = " << inferred << '\n';
    std::cout << "complex = " << number << ", vector size = " << values.size() << '\n';
    // 3U 是 unsigned 字面量；& 逐位计算，< 比较数值并产生 bool。
    std::cout << "bitwise and = " << (mask & 3U) << ", less = " << (2 < 3) << '\n';
    // int 的大小由实现决定，这一行是当前环境的结果，不是跨平台固定值。
    std::cout << "sizeof(char) = " << sizeof(char) << ", sizeof(int) = " << sizeof(int) << '\n';
}
```

实际输出：

```text
enabled = true, letter = x
mixed = 9.2, converted = 64
truncated = 7, auto result = 4
complex = (1,2), vector size = 6
bitwise and = 2, less = true
sizeof(char) = 1, sizeof(int) = 4
```

最后一行的 `sizeof(int) = 4` 是本机结果。
十进制浮点输出也只展示本次流格式化的结果；断言不依赖浮点精确相等。

示例：[01_05_types_initialization_and_arithmetic.cpp](../examples/01_basics/01_05_types_initialization_and_arithmetic.cpp)。最低标准：C++11。

## 1.6 作用域与生命周期（Scope and Lifetime）

来源：原书第 8 页，PDF 第 19 页。

声明把名字引入一个作用域（scope）。作用域决定名字在哪里可用，
生命周期（lifetime）决定对象何时存在；两者需要区分。

| 作用域 | 名字与范围 |
|---|---|
| 局部作用域 | 函数、lambda 或局部块中的名字；从声明处到所在块结尾。函数参数也是局部名字 |
| 类作用域 | 类中声明的数据、函数、类型等成员；成员函数体能使用类成员，包括后面声明的成员 |
| 命名空间作用域 | 命名空间中、不属于函数或类等内部构造的名字；一般从声明处可见 |
| 全局命名空间 | 没有放进其他命名空间等构造的全局名字 |

原文将类作用域概括为类定义的左右花括号之间，
将命名空间作用域概括为声明处到命名空间末尾。
类成员查找、重新打开命名空间等情形还有具体规则；此处先介绍基本组织方式。

| 原例的对象或名字 | 归属 |
|---|---|
| 全局 `vector<int>`、全局函数 | 全局作用域 |
| 字符串成员 `name` | 类作用域 |
| 整数参数、字符串 `motto` | 局部作用域 |
| `new Record{"Hume"}` 的结果 | 无名动态对象，由局部指针保存地址 |

指针变量有名字，动态对象本身可以没有名字。
临时对象也可以没有名字。

对象使用前应完成初始化。

| 对象 | 销毁时机 |
|---|---|
| 普通局部自动对象 | 离开所属块时 |
| 命名空间中的静态对象 | 通常在程序结束时 |
| 成员对象 | 随所属对象销毁 |
| `new` 创建的对象 | 使用匹配的 `delete`；数组使用 `delete[]` |

动态对象不会因创建它的块结束而自动销毁。
资源管理见第 4.2.2 节。

原书的作用域片段保持全局向量、成员、参数、局部字符串与无名动态对象这五种落点。需要 `<string>`、`<vector>`。

```cpp
// 资源泄漏：若函数仅执行所示代码且没有后续释放，new 的 Record 会泄漏。
std::vector<int> vec;
struct Record { std::string name; };
void fct(int arg)
{
    std::string motto{"Who dares win"};
    auto p = new Record{"Hume"};
    // 原书在这里省略后续操作；实际程序必须释放或移交 p 的所有权。
}
```

此片段用于说明名字与对象的区别，不作为运行版本。下面另用拥有者补齐释放并观察析构时机；新增的名字和输出是补充。

下面在内层块创建局部对象和动态对象。
局部对象先销毁，动态对象仍可在块外使用。

本例用 C++11 的 `unique_ptr` 管理动态对象，并通过 `reset()` 释放它。
原例略去了这部分资源管理。

```cpp
// 对应《A Tour of C++》§1.6，原书第 8 页。
// 来源说明：所有权对照：用 unique_ptr 与析构输出说明生命周期；原书 Hume 片段见文档。
// 教学重点：名字的作用域与对象生命周期不同；动态对象不随创建它的块自动销毁。

#include <cassert>
#include <iostream>
#include <memory>
#include <string>

// version 属于命名空间作用域，具有静态存储期；通过 records::version 查找。
namespace records {
const int version{1};
}

struct Record {
    // name 属于类作用域；每个 Record 对象保存自己的字符串成员。
    std::string name;

    // 构造函数用成员初始化列表复制字符串；成员在进入函数体前已初始化。
    explicit Record(const std::string& value) : name{value}
    {
        std::cout << "construct " << name << '\n';
    }

    // 析构函数在对象销毁时执行；其函数体结束后再销毁 name 成员。
    ~Record()
    {
        std::cout << "destroy " << name << '\n';
    }
};

// argument 是函数调用的局部参数；motto 是局部对象，离开 show 时销毁。
void show(int argument)
{
    const std::string motto{"Who dares win"};
    std::cout << "local argument = " << argument << ", motto = " << motto << '\n';
}

int main()
{
    std::cout << "namespace version = " << records::version << '\n';
    show(7);
    // owner 在外层块中默认初始化为空；它是局部的拥有者，与动态 Record 对象是两个不同的对象。
    std::unique_ptr<Record> owner;
    {
        // local 是内层块的自动对象，离开这个块时执行其析构函数。
        Record local{"local"};
        // new 创建无名动态对象，reset 接管它；外层 owner 的寿命覆盖内层块。
        owner.reset(new Record{"dynamic"});
        assert(local.name == "local");
    }
    // new 创建的对象仍然存在；离开内层块只销毁 local。
    std::cout << "after block: " << owner->name << '\n';
    // 无参数 reset 释放当前对象并置空；这里调用 delete，触发 dynamic 的析构。
    owner.reset();
}
```

实际输出：

```text
namespace version = 1
local argument = 7, motto = Who dares win
construct local
construct dynamic
destroy local
after block: dynamic
destroy dynamic
```

示例：[01_06_scopes_and_object_lifetimes.cpp](../examples/01_basics/01_06_scopes_and_object_lifetimes.cpp)。最低标准：C++11。

## 1.7 常量（Constants）

来源：原书第 8–9 页，PDF 第 19–20 页。

C++ 用 `const` 和 `constexpr` 表达两种相关要求。

| 记法 | 主要含义 | 原文用途 |
|---|---|---|
| `const` | 不允许通过这个对象或接口修改值 | 表达接口约束，保护传入的数据 |
| `constexpr`（C++11） | 满足常量表达式的要求 | 编译期常量、常量表达式中的函数计算 |

`const` 的初始化器可以在运行时求值。
`constexpr` 变量的初始化器必须是常量表达式。

原书讨论只读存储和减少运行时计算的益处。
具体存储位置由实现决定，声明不保证物理内存一定只读。

原例的 `const int dmv = 17` 是用常量表达式初始化的整型常量。
因此可以在常量表达式中读取它。
普通变量 `var = 17` 不满足此要求，即使当前值相同。

| 初始化表达式 | 能保存结果的变量 |
|---|---|
| `1.4 * square(dmv)` | `constexpr double` 或 `const double` |
| `1.4 * square(var)` | `const double`；不能用于 `constexpr double` 的初始化 |

函数要参与常量表达式求值，需要声明为 `constexpr` 并满足相应规则。
本书基于 C++11，计算函数体只用一条 `return` 语句计算并返回结果。
构造函数等情形另有规则。

**C++14 以后补充：** 函数体限制逐步放宽。
可以使用局部变量、分支与循环等。

同一个 `constexpr` 函数也能接收非常量实参，在运行时求值。
同一个算法可以同时用于编译期和运行期。
若上下文要求常量表达式，调用必须满足常量表达式的全部条件。

本书列出的常量表达式使用场合：

- 内置数组边界。
- `case` 标签。
- 模板非类型实参。
- `constexpr` 变量初始化器。

即使不追求性能，不可变状态也是程序设计的重要约束。

`sum` 通过向量常量引用读取元素，不复制、不修改向量。
原书的该函数未声明 `constexpr`；C++11 向量计算在运行时进行。
结果可保存到 `const double`，不能初始化 `constexpr double`。

原书的常量对照如下。需要 `<vector>`、前文的 `constexpr square()`，以及普通 `sum()` 的定义。

```cpp
// 编译错误：max2 和 s2 的初始化器不满足常量表达式要求。
const int dmv = 17;
int var = 17;
constexpr double max1 = 1.4 * square(dmv);
constexpr double max2 = 1.4 * square(var);
const double max3 = 1.4 * square(var);
std::vector<double> v{1.2, 3.4, 4.5};
const double s1 = sum(v);
constexpr double s2 = sum(v);
```

下面同时展示编译期确定的数组边界和运行期计算的只读结果。

```cpp
// 对应《A Tour of C++》§1.7，原书第 8–9 页。
// 来源说明：原例补全：保留 const/constexpr 与运行期求和区别，增加数组和输出验证。
// 教学重点：const 表达只读要求，constexpr 表达常量表达式要求，两者不能混同。

#include <cassert>
#include <iostream>
#include <vector>

// C++11 的这种计算函数体只用 return；constexpr 允许符合条件的调用参与常量表达式。
constexpr double square(double value)
{
    return value * value;
}

// const 引用保证接口只读且不复制容器；该普通函数不能用于要求常量表达式的求值。
double sum(const std::vector<double>& values)
{
    double result{0};
    for (double value : values) {
        result += value;
    }
    return result;
}

int main()
{
    // 用常量表达式初始化的 const 整数也可在常量表达式中读取，不必一律写 constexpr。
    const int dmv{17};
    // constexpr 变量必须用常量表达式初始化；这里的参数和 square 都满足该要求。
    constexpr double max_value{1.4 * square(dmv)};
    constexpr int extent{3};
    // 内置数组边界需要常量表达式，extent 满足要求；空列表把三个 int 元素初始化为零。
    int buffer[extent]{};
    // sizeof 对这个数组得到总大小，除以单元素大小得到长度；在编译期验证边界。
    static_assert(sizeof(buffer) / sizeof(buffer[0]) == 3, "constant bound");
    int variable{17};
    // 普通 variable 不满足此处常量表达式的要求；constexpr 函数仍可被普通表达式调用。
    // const 只禁止后续改值，不强制编译期求值；优化器是否提前计算是另一回事。
    const double runtime_value{1.4 * square(variable)};
    const std::vector<double> values{1.2, 3.4, 4.5};
    // const double 能保存普通函数结果；若把此声明改成 constexpr，其初始化就无法满足常量表达式的要求。
    const double total{sum(values)};
    // 运行时检查求和值落在预期范围，避免把浮点舍入误当精确相等。
    assert(total > 9.09 && total < 9.11);
    std::cout << "constexpr = " << max_value << '\n';
    std::cout << "const at run time = " << runtime_value << '\n';
    std::cout << "sum = " << total << ", extent = " << extent << '\n';
}
```

实际输出：

```text
constexpr = 404.6
const at run time = 404.6
sum = 9.1, extent = 3
```

示例：[01_07_const_and_constexpr_values.cpp](../examples/01_basics/01_07_const_and_constexpr_values.cpp)。最低标准：C++11。

## 1.8 指针、数组与引用（Pointers, Arrays, and References）

来源：原书第 9–12 页，PDF 第 20–23 页。

内置数组保存固定数量、相同类型的元素。
声明中的 `[]` 表示数组，`*` 表示指针。
数组边界必须满足常量表达式要求。

`char v[6]` 有六个元素，下标为 `0` 到 `5`。
使用初始化列表时，可以省略边界，由元素数量推导长度。

指针（pointer）保存对象地址。
`&v[3]` 取得第四个元素的地址，前缀 `*p` 访问所指对象。
声明中的 `*` 和表达式中的 `*` 用途不同。

地址可能随运行变化，本例只输出内容。

原书用循环复制十个数组元素：索引从零开始，
只要索引不等于十，就复制对应元素，再用 `++` 递增索引。
普通 `for` 有初始化、条件、步进三部分；不需要的部分可以省略。

C++11 的范围 `for`（range-for）从头到尾遍历序列。
原例遍历十元素数组，也遍历 `{10,21,32,43,54,65}` 初始化列表。

| 循环变量 | 行为 |
|---|---|
| `auto x` | 复制元素；修改 `x` 不影响原元素 |
| `auto& x` | 引用元素；`++x` 修改原数组 |

适用的序列和迭代器规则见第 10.1 节。

引用（reference）在声明中用 `&` 表示。
访问引用所指对象不需要额外解引用，初始化后不能重新绑定到另一个对象。
给引用赋值是在修改它绑定的对象。

`sort` 接收向量非常量引用，直接排序调用者的向量。
按值传入会复制向量，修改的只是副本。

只读且不想复制时，使用常量引用参数，例如求和函数。
这在库接口中很常见。

| 声明形式 | 所表达的类型 |
|---|---|
| `T a[n]` | 含有 `n` 个 `T` 的数组 |
| `T* p` | 指向 `T` 的指针 |
| `T& r` | 对 `T` 的引用 |
| `T f(A)` | 接收 `A`、返回 `T` 的函数 |

这些记法在声明中称为声明符运算符（declarator operators）。
指针应指向有效对象，才能解引用。

C++11 的 `nullptr` 表达“没有对象”，例如链表结束。
它能转换成各种空指针，包括 `double*` 和链表节点指针。
它不能像整数值那样初始化 `int`。

`nullptr` 是类型为 `std::nullptr_t` 的空指针字面量。
它不属于某一个特定指针类型。

旧代码常用 `0` 或 `NULL` 表示空指针。
`nullptr` 消除整数零与空指针之间的混淆，也改善重载选择。

指针条件 `p` 与 `p != nullptr` 等价。
非空不保证地址有效；对象必须仍存在，访问也必须符合数组边界。

原书的 `count_x()` 统计 C 风格字符串中特定字符的次数。
前提是指针为空，或者指向以零字符 `\0` 结束的有效字符数组。
对指针执行 `++` 会移到下一元素，不会使它自动变成空指针。

**原书勘误（已核对 PDF 第 22、23 页）：**

| 原书写法 | 问题 |
|---|---|
| `for (; p != nullptr; ++p)` | 没有检查 `\0`，遍历会越过字符串边界 |
| `while (p)` | 同样只检查指针，未检查字符串终止字符 |
| 后文的 `count_if` | 函数名误写；此处恢复为 `count_x` |

原书两个函数的错误性质相同。下面保留首个函数的原始循环，仅供阅读；第二个版本将循环写成 `while (p)`，同样不能检测字符串终止符。

```cpp
// 未定义行为：非空零终止数组上的循环不检查终止符，最终越界读取。
int count_x(char* p, char x)
{
    if (p == nullptr) return 0;
    int count = 0;
    for (; p != nullptr; ++p)
        if (*p == x) ++count;
    return count;
}
```

原书第二个 `count_x` 将 `for` 改为 `while`，但没有补上字符终止条件；这也是需要单独识别的错误。

```cpp
// 未定义行为：非空输入下只检查指针，无法在终止字符处停止，最终越界。
int count_x(char* p, char x)
{
    int count = 0;
    while (p) {
        if (*p == x) ++count;
        ++p;
    }
    return count;
}
```

两个原版本独立阅读，不应在同一翻译单元重复定义同名函数。

原书另有两个范围循环：第一个遍历数组，第二个遍历初始化列表。需要 `<iostream>`；本片段将换行输出保留为原形式。

```cpp
int v[] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9};
for (auto x : v) std::cout << x << '\n';
for (auto x : {10, 21, 32, 43, 54, 65}) std::cout << x << '\n';
```

可运行示例先检查空指针，再用 `*text != '\0'` 控制循环。
参数改成 `const char*`，表明不修改字符串。

`while` 在条件为假时停止。
检查指针是否为空与检查字符串是否结束，是两个独立条件。
本例覆盖有效字符串、空字符串和空指针；不执行原书越界版本。

```cpp
// 对应《A Tour of C++》§1.8，原书第 9–12 页。
// 来源说明：勘误补全：修正原书 count_x 的终止条件，增加固定数据和标准排序。
// 教学重点：数组、指针、引用与范围循环；字符串遍历保留原书意图并修正终止条件。

#include <algorithm>
#include <cassert>
#include <iostream>
#include <vector>

// 借用零终止字符数组，允许空指针；const 限制所指字符，局部指针本身仍可前移。
int count_x(const char* text, char target)
{
    // 先处理没有对象的情形，避免在检查字符串内容时解引用空指针。
    if (text == nullptr) {
        return 0;
    }
    int count{0};
    // 指针自增不会自动变成空指针；必须检查字符串终止字符。
    while (*text != '\0') {
        if (*text == target) {
            ++count;
        }
        // 指针递增移到数组中的下一个字符；调用者必须保证终止字符在有效数组内。
        ++text;
    }
    return count;
}

// 非常量引用使算法修改调用者的 vector；按值传入则只会排序副本。
void sort_values(std::vector<double>& values)
{
    // 迭代器表示半开区间 [begin, end)；end 指向尾后位置，不是最后一个元素。
    std::sort(values.begin(), values.end());
}

// 只读借用向量；求和不需要复制或修改原容器。
double sum(const std::vector<double>& values)
{
    double result{0};
    for (double value : values) {
        result += value;
    }
    return result;
}

int main()
{
    // 这是六元素字符数组，下标范围为 0 到 5；没有终止零，不能当作 C 风格字符串遍历。
    char letters[6]{'a', 'b', 'a', 'c', 'd', 'e'};
    // & 取得第四个元素地址；pointer 只观察数组元素，不拥有数组。
    char* pointer{&letters[3]};
    // 引用绑定到同一元素，之后不可改绑；对 reference 赋值就是改该元素。
    char& reference{letters[3]};
    std::cout << "fourth = " << *pointer << '\n';
    reference = 'x';
    // 指针与引用指向同一元素，因此通过引用改写后，解引用指针也读到新值。
    assert(*pointer == 'x');
    // 省略数组边界，由十个初始化器推导长度；这不是可变长度数组。
    const int source[]{0, 1, 2, 3, 4, 5, 6, 7, 8, 9};
    int destination[10]{};
    // 两个数组都含十个元素；循环逐个复制，内置数组没有自动越界检查。
    for (int index{0}; index != 10; ++index) {
        destination[index] = source[index];
    }
    // auto& 绑定原元素，递增直接改变 destination 的内容。
    for (auto& value : destination) {
        ++value;
    }
    std::cout << "incremented:";
    // 这里按值取得整数副本，只用于显示；不会再次改变数组。
    for (auto value : destination) {
        std::cout << ' ' << value;
    }
    std::cout << '\n';
    std::vector<double> values{3, 1, 2};
    sort_values(values);
    assert(values.front() < values.back());
    std::cout << "sorted endpoints = " << values.front() << ',' << values.back()
              << ", sum = " << sum(values) << '\n';
    // 字符串字面量自带终止零；三个断言分别核对普通字符串、空指针与空字符串。
    assert(count_x("banana", 'a') == 3);
    assert(count_x(nullptr, 'a') == 0);
    assert(count_x("", 'a') == 0);
    std::cout << "a count = " << count_x("banana", 'a')
              << ", null count = " << count_x(nullptr, 'a') << '\n';
}
```

实际输出：

```text
fourth = c
incremented: 1 2 3 4 5 6 7 8 9 10
sorted endpoints = 1,3, sum = 6
a count = 3, null count = 0
```

内置数组不会自动进行运行时下标检查。
本节保留数组与指针，以说明语言规则。

日常代码中，管理可变长度序列优先使用 `std::vector`。
固定长度标准容器可用 C++11 的 `std::array`。

示例：[01_08_arrays_pointers_and_references.cpp](../examples/01_basics/01_08_arrays_pointers_and_references.cpp)。最低标准：C++11。

## 1.9 条件测试（Tests）

来源：原书第 12–14 页，PDF 第 23–25 页。

C++ 提供选择与循环语句。本节的 `Tests` 指条件测试。
原书先提示用户输入 `y` 或 `n`，读取字符，再用 `if` 判断。
只有 `y` 返回 `true`，其余值返回 `false`。

`>>` 把输入放入右操作数，`std::cin` 是标准输入流。
右操作数的类型决定提取方式：字符变量接收字符，字符串变量接收单词。
它与输出流的 `<<` 配对；字符串中的 `\n` 仍表示换行。

变量可在需要的位置声明，不必集中放在函数开头。
普通声明可出现在许多允许语句的位置；应先取得合适初值，再声明变量。

原书先用标准输入和提示语展示 `accept()`，再把判断改为 `accept2()` 的三分支选择。需要 `<iostream>`。

```cpp
bool accept()
{
    std::cout << "Do you want to proceed (y or n)?\n";
    char answer = 0;
    std::cin >> answer;
    if (answer == 'y') return true;
    return false;
}

bool accept2()
{
    std::cout << "Do you want to proceed (y or n)?\n";
    char answer = 0;
    std::cin >> answer;
    switch (answer) {
    case 'y': return true;
    case 'n': return false;
    default:
        std::cout << "I'll take that for a no.\n";
        return false;
    }
}
```

本例用 `std::istringstream` 提供固定输入，复用流提取操作。
运行时无需交互输入。

第二种写法用 `switch` 分别处理 `y`、`n` 和其他输入。
`case` 标签须为互不重复的常量表达式。

没有匹配值时执行 `default`。
若未提供 `default`，没有匹配时就跳过整个 `switch`。

| 分支结尾 | 执行结果 |
|---|---|
| `return` | 退出包含 `switch` 的函数 |
| `break` | 退出 `switch`，继续执行后面的语句 |
| 无跳转 | 继续进入后面的分支；相邻 `case` 可共享操作 |

原书用文字指令演示一个小型游戏解析器。
程序用无限 `while` 循环读取字符串，再用范围 `for` 遍历其中的字符。
每处理一个字符，就调用移动和更新显示操作。

| 字符 | 操作 |
|---|---|
| `u`、`n` | 增加纵坐标 |
| `r`、`e` | 增加横坐标 |
| 其他 | 输出 `I freeze!` |

原书未实现 `Point`、当前位置、缩放、`move()` 和显示函数。
下面补齐 `Point`，保留分组 `case`、`break`、`default` 和逐字符解析。

原书 `action()` 的关键区别是移动和刷新放在字符循环内。下面保留这个时机；需要 `<iostream>`、`<string>`，以及 `Point`、`current`、`scale`、坐标运算和显示接口的定义。无限输入循环只作接口片段，不直接运行。

```cpp
void action()
{
    while (true) {
        std::cout << "enter action:\n";
        std::string act;
        std::cin >> act;
        Point delta{0, 0};
        for (char ch : act) {
            switch (ch) {
            case 'u':
            case 'n': ++delta.y; break;
            case 'r':
            case 'e': ++delta.x; break;
            default: std::cout << "I freeze!\n";
            }
            move(current + delta * scale);
            update_display();
        }
    }
}
```

**补充示例：** 下方将输入固定，返回整条命令的累计位移，便于单独运行。

本例返回整条命令的累计位移，由调用者决定如何应用该位移。
这与原片段逐字移动的执行时机不同，但保留相同的选择规则。
另用有次数上限的 `while` 核对三个输入分支。

```cpp
// 对应《A Tour of C++》§1.9，原书第 12–14 页。
// 来源说明：解析对照：固定输入并返回累计位移；原书逐字符 move/update 的片段见文档。
// 教学重点：if、switch、break、while 与范围循环；固定输入核对选择和命令解析。

#include <cassert>
#include <iostream>
#include <sstream>
#include <string>

// 以流引用接收输入源；同一读取逻辑既能处理 cin，也能处理固定的字符串流。
bool accept(std::istream& input)
{
    // 值初始化为零，避免读取失败后使用未初始化字符；本例失败时也不会误判为 y。
    char answer{};
    // 格式化字符提取默认跳过空白；右操作数是 char，因此这里只取一个字符。
    input >> answer;
    // if 只在相等条件成立时进入分支；return 直接结束 accept。
    if (answer == 'y') {
        return true;
    }
    return false;
}

bool accept_choice(std::istream& input)
{
    char answer{};
    input >> answer;
    // case 标签必须是互不重复的常量；没有匹配项时执行 default。
    switch (answer) {
    case 'y':
        return true;
    case 'n':
        return false;
    default:
        std::cout << "I'll take that for a no.\n";
        return false;
    }
}

// 结构体把两个坐标合成一个值；这里的成员默认公开。
struct Point {
    int x;
    int y;
};

// 常量引用读取整条命令；返回值是累计位移，函数不依赖原书未给出的显示系统。
Point parse_action(const std::string& action)
{
    // 从零位移开始，两个成员都显式初始化，避免累计时读取无效初值。
    Point delta{0, 0};
    for (char command : action) {
        switch (command) {
        // u 与 n 共享纵向操作，连续 case 标签用于表达同一含义。
        case 'u':
        case 'n':
            ++delta.y;
            // break 只退出当前 switch，随后范围循环继续处理下一个字符。
            break;
        case 'r':
        case 'e':
            ++delta.x;
            break;
        // 未知命令只报告，不改累计位移；switch 后仍继续遍历整条命令。
        default:
            std::cout << "I freeze!\n";
        }
    }
    return delta;
}

int main()
{
    std::istringstream yes{"y"};
    std::cout << std::boolalpha << "if accepts y = " << accept(yes) << '\n';
    // 固定数据覆盖接受、拒绝、默认三个分支，保留流读取而无需交互。
    std::istringstream choices{"y n ?"};
    int index{0};
    // 循环有明确上限；每轮从同一个流读取下一项，再递增计数。
    while (index < 3) {
        const bool result{accept_choice(choices)};
        std::cout << "choice " << index << " = " << result << '\n';
        ++index;
    }
    const Point delta{parse_action("uner?")};
    // 两个方向分别累计两次，未知字符不产生位移；整数断言核对解析语义。
    assert(delta.x == 2 && delta.y == 2);
    std::cout << "delta = " << delta.x << ',' << delta.y << '\n';
}
```

实际输出：

```text
if accepts y = true
choice 0 = true
choice 1 = false
I'll take that for a no.
choice 2 = false
I freeze!
delta = 2,2
```

示例：[01_09_conditions_and_command_parsing.cpp](../examples/01_basics/01_09_conditions_and_command_parsing.cpp)。最低标准：C++11。

## 1.10 建议（Advice）

来源：原书第 14 页，PDF 第 25 页。

本章内容在 [Stroustrup,2013] 的第 5–6、9–10、12 章有更详细说明。
以下保留原书 27 条建议的顺序。

1. 本章对应上述章节；需要细节时继续查阅。
2. 不要慌张；相关机制会在后续逐步说明（第 1.1 节）。
3. 写好程序不要求掌握 C++ 的每一项细节。
4. 关注编程技术，不要只罗列语言特性。
5. 语言定义问题以 ISO C++ 标准为最终依据（第 14.1.3 节）。
6. 把有意义的操作组织成命名准确的函数（第 1.4 节）。
7. 一个函数执行一个逻辑操作（第 1.4 节）。
8. 保持函数短小（第 1.4 节）。
9. 对不同类型执行同一概念操作时使用重载（第 1.4 节）。
10. 函数可能需要在编译期求值时，将其声明为 `constexpr`（第 1.7 节）。
11. 避免含义不明的数字常量，使用命名常量（第 1.7 节）。
12. 每个声明只声明一个名字。
13. 常见名字和局部名字可以短些；少见名字和非局部名字应更明确、更长些。
14. 避免外观相似、容易混淆的名字。
15. 避免全大写名字。
16. 声明显式类型的变量时，优先用 `{}` 初始化（第 1.5 节）。
17. 用 `auto` 声明时，优先采用 `=` 初始化（第 1.5 节）。
18. 避免未初始化的变量（第 1.5 节）。
19. 保持作用域较小（第 1.6 节）。
20. 指针用法应直接、清楚（第 1.8 节）。
21. 用 `nullptr` 替代 `0` 和 `NULL`（第 1.8 节）。
22. 有合适的初值后，再声明变量（第 1.8、1.9 节）。
23. 注释不要重复代码已经清楚表达的内容。
24. 注释说明意图。
25. 缩进风格保持一致。
26. 避免复杂表达式。
27. 避免窄化转换（第 1.5 节）。

[Stroustrup,2013]：Bjarne Stroustrup，*The C++ Programming Language*，第 4 版，
Addison-Wesley，2013。完整参考文献见第 14.4 节。

**补充示例：** 原书 Advice 没有分数程序。
下面用命名常量表达边界，用两个短函数区分计算与判断。
示例中的变量都已初始化，声明限定在局部作用域，注释只说明设计意图。

```cpp
// 对应《A Tour of C++》§1.10，原书第 14 页。
// 来源说明：补充示例：原书 Advice 没有分数程序，代码应用命名常量和短函数建议。
// 教学重点：实践原书建议：命名常量、短函数、就地初始化和明确的逻辑操作。

#include <cassert>
#include <iostream>

// 给范围上限命名，避免在判断函数中散落含义不明的数字；constexpr 可用于编译期上下文。
constexpr int maximum_score{100};

// 函数只负责加倍这一逻辑操作；既可用于常量表达式，也可接收普通实参。
constexpr int doubled(int value)
{
    return 2 * value;
}

// 把有效范围判断独立命名；&& 将下界和上界约束组合为一个 bool。
bool valid_score(int value)
{
    return value >= 0 && value <= maximum_score;
}

int main()
{
    // 常量说明边界；函数名说明判断意图。
    // 显式类型用列表初始化，局部常量不允许随后改写。
    const int score{42};
    // 按原书建议，auto 采用 = 初始化；从函数返回类型推导为 int。
    auto bonus = doubled(score);
    // 先检查结果是否满足范围约束，再显示结果；主函数只组合已有操作。
    assert(valid_score(bonus));
    std::cout << std::boolalpha;
    std::cout << "bonus = " << bonus << ", valid = " << valid_score(bonus) << '\n';
    std::cout << "limit = " << maximum_score << '\n';
}
```

实际输出：

```text
bonus = 84, valid = true
limit = 100
```

示例：[01_10_named_constants_and_small_functions.cpp](../examples/01_basics/01_10_named_constants_and_small_functions.cpp)。最低标准：C++11。

验证方式（在 `a-tour-of-cpp-1st-edition/` 中执行，以本章首节为例）：

```bash
clang++ -std=c++23 -Wall -Wextra -Wpedantic -Wshadow -Werror -pthread examples/01_basics/01_01_array_sum_with_function.cpp -o /tmp/tour_01_01
/tmp/tour_01_01
```

本章全部 10 个示例均按上述警告选项，在 C++11 与 C++23 下分别编译并运行。
每次运行检查退出状态，设置 5 秒上限；两种标准下的输出一致。
原书未定义行为版本没有执行；涉及的编译错误另用完整上下文核对。
