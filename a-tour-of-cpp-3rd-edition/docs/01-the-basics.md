# 第 1 章 基础（The Basics）

| 项目 | 说明 |
|---|---|
| 原书 | *A Tour of C++*, 3rd Edition，Bjarne Stroustrup |
| 来源 | 原书第 1–20 页；PDF 第 14–33 页 |
| 标准背景 | 2022 年出版，以 C++20 为主，并介绍部分预期的 C++23 内容 |
| 本教程 | 以 C++23 验证；各示例标明最低所需标准 |

配套[评注文档](01-the-basics-commentary.md)进一步解释声明怎么读、类型怎么检查、字符串怎么传参，以及布尔输出、头文件查找、模块查找和命名空间。

本章保留原书的 `import std;` 入口。
标准库模块按 C++23 编译；`assert` 等宏仍需对应头文件。
头文件兼容构建单独启用，见附录 A.3 和项目 README。

原书题辞：“The first thing we do, let’s kill all the language lawyers.”
—— Shakespeare，*Henry VI, Part II*。这是原书引用。

## 1.1 引言（Introduction）

来源：原书第 1–2 页；PDF 第 14–15 页。

本章先介绍怎样声明数据、执行计算和调用函数，再说明对象怎样存放在内存中。

用函数一步步处理数据，称为过程式编程（procedural programming）。
C 程序也常这样写。

过程式代码把操作写在函数中，用类型说明数据能保存什么值、能做什么操作。
下面把求和写成函数，再从 `main()` 调用它。
其余章节逐步说明数组、函数、初始化和循环。

示例：[01_01_procedural_array_sum.cpp](../examples/01_basics/01_01_procedural_array_sum.cpp)。
本运行补充使用 C++23 标准库模块；不含模块导入时的最低标准为 C++11。

```cpp
// 对应《A Tour of C++》第 3 版 §1.1，原书第 1–2 页。
// 运行补充：本例补齐可执行程序和结果检查；原书片段、原数据和必要修正见对应文档。
// 最低标准：C++23（标准库模块）；不使用模块导入时，本运行补充最低需要 C++11；具体规则见本节文档。

// 评注：<cassert> 提供 assert 宏；预处理器会按配置的目录查找这个头文件。
// 对 Clang，<...> 搜索 -I、-isystem 和工具链默认目录；"..." 会先搜索包含它的文件所在目录。
// 具体怎样搜索由实现决定；Clang 根据工具链、SDK 和编译选项确定目录列表。
// 查询默认头文件搜索路径：clang++ -E -x c++ -v /dev/null
// -E 只预处理，-x c++ 指定语言，-v 显示详细配置；/dev/null 提供空输入。
// 查看 "#include <...> search starts here:" 与 "End of search list." 之间的目录。
// libc++ 的标准库头文件通常位于 include/c++/v1。
// 本项目第 3 版使用 LLVM 20：/opt/homebrew/opt/llvm@20/bin/clang++ -E -x c++ -v /dev/null
// 检查某次构建时，要使用同一个编译器，保留它的 -I、-isystem、SDK 等选项。
// 这条命令只查询头文件目录；链接标准库文件时使用的路径要另外配置。
#include <cassert>
import std;

// 返回三个整数的总和，不修改数组；参数是整个数组的引用，长度必须为 3。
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

来源：原书第 2 页；PDF 第 15 页。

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

编译器配套的标准库主要也用 C++ 编写。
线程切换等底层操作可能另用少量机器代码。
因此，C++ 也能用来编写标准库和其他系统程序。

编译器在编译时就要确定名字和表达式的类型，这称为静态类型。
类型决定允许做什么操作，也决定对象在内存中怎样存放。
运行时数据改变，不会让一个 `int` 变量自动变成 `double`。

示例：[01_02_static_types_and_compilation.cpp](../examples/01_basics/01_02_static_types_and_compilation.cpp)。
本运行补充使用 C++23 标准库模块；不含模块导入时的最低标准为 C++11。

```cpp
// 对应《A Tour of C++》第 3 版 §1.2，原书第 2 页。
// 运行补充：本例补齐可执行程序和结果检查；原书片段、原数据和必要修正见对应文档。
// 最低标准：C++23（标准库模块）；不使用模块导入时，本运行补充最低需要 C++11；具体规则见本节文档。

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
    // 编译器在编译时检查 total 的类型是否为 int，不需要先运行循环。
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

后面的原例用 `square(double x)` 计算平方，用 `print_square(double x)` 输出结果。
`main()` 调用 `print_square(1.234)`。
下面把两次演示放进同一个程序，仍使用原书的数据和输出文本。

在通常由操作系统启动的环境中，最小程序可写成 `int main() { }`。
这类环境称为宿主环境（hosted environment），程序需要定义全局 `main()`，从它开始执行。
花括号内是函数体，`//` 后是行注释。

独立环境（freestanding environment），例如某些嵌入式环境，怎样启动由实现规定，不一定需要 `main()`。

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

原书常用 `using namespace std`，随后可以省略 `std::`。
本教程保留 `std::` 前缀，便于看出哪些名字来自标准库。

原书的 `import std;` 在出版时尚不是标准库模块。
C++20 引入模块语法；C++23 标准化标准库命名模块。

头文件方式自 C++98 起可用；具体依赖见代码的 `#include`。
模块及头文件对照见 §3.2 和附录 A.3。

程序通常通过 `main()` 调用其他函数，再由这些函数执行操作。
`square()` 把平方作为返回值交给调用者；`print_square()` 输出结果。
返回类型写成 `void`，就表示函数不返回值。

示例：[01_02_01_hello_world_and_function_call.cpp](../examples/01_basics/01_02_01_hello_world_and_function_call.cpp)。
本运行补充使用 C++23 标准库模块；不含模块导入时的最低标准为 C++11。

```cpp
// 对应《A Tour of C++》第 3 版 §1.2.1，原书第 2–4 页。
// 运行补充：本例补齐可执行程序和结果检查；原书片段、原数据和必要修正见对应文档。
// 最低标准：C++23（标准库模块）；不使用模块导入时，本运行补充最低需要 C++11；具体规则见本节文档。

import std;

// 计算并返回平方，调用者可以继续使用结果；本函数不输出。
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
    // import std 提供 cout 的声明；这里用 << 把字符串写到标准输出。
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

平方结果最后几位怎样显示，取决于浮点实现和输出流的精度设置。

## 1.3 函数（Functions）

来源：原书第 4–5 页；PDF 第 17–18 页。

把一项任务写成函数后，其他代码就可以调用它。
声明给出函数名、参数和返回类型；定义还给出执行步骤。
编译器处理调用时，必须已经看到函数声明。

原书定义了多个同名 `print` 函数，分别接收不同类型。
其中一个按值接收 `string`；传入字符串字面量时，会先构造字符串参数：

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

| 声明 | 约定 |
|---|---|
| `Elem* next_elem();` | 无参数，返回指针 |
| `void exit(int);` | 接收整数，不返回值 |
| `double sqrt(double);` | 接收并返回 `double` |
| `double get(const vector<double>&, int);` | 依次接收只读 `vector` 引用和整数，返回 `double` |
| `char& String::operator[](int);` | `String` 的成员函数，接收整数，返回字符引用 |

`Elem*` 只需要先声明 Elem 类型，例如 `struct Elem;`，不要求完整定义。声明 `String::operator[]` 则需要先有相应的类和成员声明。
返回类型写在函数名前，参数类型写在括号内。

调用函数时，用实参初始化参数；编译器会检查类型，并执行允许的转换。
例如 `std::sqrt(2)` 会把整数转换成浮点数来计算，字符串则不能传给它。

声明可以写参数名，帮助读者看懂用途；省略参数名仍能调用。
返回类型、各参数的类型和顺序等信息决定函数类型。
成员函数指针的类型还要说明属于哪个类，以及相关的 `const` 等限定符。

把计算分成几个职责清楚的函数和类，并给数据和操作起明确的名字。
标准算法 `find` 负责查找，`sort` 负责排序，`iota` 负责填入递增的值。
调用这些算法和自己写的函数，可以完成更复杂的任务。

代码越长、步骤越复杂，越容易出错。
把重复步骤提取成短函数，函数名应说明它做什么。
如果一个函数很难起名，检查它是否同时做了几项无关的事。

多个函数同名但参数类型不同，称为重载（overloading）。
编译器根据实参类型和所需转换，选出匹配最好的可调用函数。
如果多个候选都不能优于其他候选，调用就有歧义，编译器会报错。

同名重载应完成同一种任务，例如都用于输出，只是接收的类型不同。
泛型代码也会按类型选择重载，见 §8.2。

| 错误调用 | 原因 |
|---|---|
| `std::sqrt("three")` | 字符串不能作为算术实参 |
| `print(0, 0)`，已有 `(int,double)` 与 `(double,int)` | 两个候选各有一个参数匹配得更好，调用有歧义 |

两种编译错误均已用完整上下文验证。

示例：[01_03_function_signatures_and_overloads.cpp](../examples/01_basics/01_03_function_signatures_and_overloads.cpp)。
本运行补充使用 C++23 标准库模块；不含模块导入时的最低标准为 C++11。

```cpp
// 对应《A Tour of C++》第 3 版 §1.3，原书第 4–5 页。
// 运行补充：本例补齐可执行程序和结果检查；原书片段、原数据和必要修正见对应文档。
// 最低标准：C++23（标准库模块）；不使用模块导入时，本运行补充最低需要 C++11；具体规则见本节文档。

#include <cassert>
import std;

double square(double value);
void print(int value);
void print(double value);
void print(std::string value);

int main()
{
    // 前面已有声明，因此这里可以调用函数；函数体可以写在后面。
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
// 这些同名函数都负责输出，分别接收 int、double 和 std::string。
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

名字和表达式都有类型，类型决定允许做什么操作。
例如 `int inch;` 声明一个名为 `inch` 的整数变量。
如果它是普通局部变量，还要先给它一个确定的值，才能读取。

原书给出的十进制 π 字面量完整写法是
`3.14159'26535'89793'23846'26433'83279'50288`。
它和表中的十六进制写法都用于写出浮点数。
写出的数字再多，`double` 也不一定能保存每一位。

| 术语 | 定义 |
|---|---|
| 类型（type） | 规定可以保存哪些值、可以执行哪些操作 |
| 对象（object） | 用来存放某种类型的值的一块内存 |
| 值（value） | 按类型解释内存中的位后得到的数据 |
| 变量（variable） | 有名字的对象 |

| 基础类型 | 原书示值或用途 |
|---|---|
| `bool` | `true`、`false` |
| `char` | `'a'`、`'z'`、`'9'` |
| `int` | `-273`、`42`、`1066` |
| `double` | `-273.15`、`3.14`、`6.626e-34` |
| `unsigned` | `0`、`1`、`999`；此处是 `unsigned int`，用于位操作 |

基础类型用来处理硬件常见的数据，例如整数和浮点数。
在同一实现中，一个类型的大小固定，能保存的数值范围也有限。
原书用内存图说明：不同类型会占用不同大小的连续内存。

```text
bool、char、int、double、unsigned
        └── 各自占据 sizeof(T) 个 C++ 字节
            宽度随实现而定，不是统一的位数
```

`sizeof(char)` 保证为 `1`，一个字节不保证恰好八位。
其他对象大小以 `char` 的大小为单位。

`sizeof(int)` 常为 `4`；具体大小由实现决定。
需要固定的位数时，可以查看 `<cstdint>` 是否提供 `int32_t` 等类型别名。
实现能提供对应位数的整数类型时，这些别名才会存在，见 §17.8。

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

下面显示的是本机的类型大小和浮点文本，换一种实现可能不同。
断言只检查标准保证的 `sizeof(char)==1` 和确定的整数值。

示例：[01_04_fundamental_types_and_literals.cpp](../examples/01_basics/01_04_fundamental_types_and_literals.cpp)。
本运行补充使用 C++23 标准库模块；不含模块导入时的最低标准为 C++17。

```cpp
// 对应《A Tour of C++》第 3 版 §1.4，原书第 5–7 页。
// 运行补充：本例补齐可执行程序和结果检查；原书片段、原数据和必要修正见对应文档。
// 最低标准：C++23（标准库模块）；不使用模块导入时，本运行补充最低需要 C++17；具体规则见本节文档。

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
    // sizeof 计算占多少个 C++ 字节；CHAR_BIT 给出一个字节有多少位。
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

原书把浮点结果直接赋给整数，说明赋值时会舍弃小数部分：

```cpp
void some_function()
{
    double d = 2.2;
    int i = 7;
    d = d + i;
    i = d * i; // 去掉小数部分后的结果在 int 范围内；i 变为 64。
}
```

下面的程序用 `static_cast<int>` 明确写出同一转换。
它还补充位运算、复合赋值和短路求值的例子；这些操作是教程新增的。

基础类型可以进行算术、比较、位运算和逻辑判断。
每种操作都有类型要求，例如 `%` 只能对整数求余数。

| 类别 | 运算符与意义 |
|---|---|
| 算术 | `x+y`、`+x`、`x-y`、`-x`、`x*y`、`x/y`、`x%y` |
| 比较 | `==`、`!=`、`<`、`>`、`<=`、`>=` |
| 位操作 | `&` 按位与、`\|` 按位或、`^` 按位异或、`~` 按位取反 |
| 逻辑 | `&&` 与、`\|\|` 或、`!` 非；结果是 `bool` |
| 修改 | `+=`、`-=`、`*=`、`/=`、`%=`、`++`、`--` |

`+x` 是一元正号，`-x` 是一元负号；它们各接收一个操作数。
如果 `x` 是 `char` 等较小整数类型，还会先转换成 `int` 或 `unsigned int`，这称为整数提升。

位运算逐位处理整数；整数提升可能使结果类型与原类型不同。
逻辑运算判断真假。`&&` 的左侧为假时、`||` 的左侧为真时，都不计算右侧，这称为短路求值。

`=` 用来赋值，`==` 用来比较是否相等。
`+=` 等复合赋值只计算左侧一次。
如果左侧包含递增或函数调用，直接展开成普通赋值可能多执行一次，改变结果。

不同算术类型一起运算时，会先按规则转换成共同类型，再计算。
这组规则称为通常算术转换。

| 中文术语 | 英文术语 |
|---|---|
| 通常算术转换 | usual arithmetic conversions |

例如 `double + int` 按 `double` 计算。

原例先将 `2.2` 与 `7` 相加得到 `9.2`，再把乘积截断成 `64`。
本例使用显式转换，说明浮点数转为整数会丢失小数部分。

原书用“最高精度”概括转换目的。
该说法不覆盖所有有符号、无符号及整数提升组合。

例如把有符号负数转成无符号数后，比较结果可能改变。
要分别检查怎样转换、结果是否超出范围，以及超出范围时会发生什么。

| 原书列举的求值规则 | C++17 起的精确边界 |
|---|---|
| `x.y`、`x->y` | 先确定对象，再访问成员 |
| `x(y)`、`x[y]`、`x<<y`、`x>>y` | 使用内置操作或运算符写法时，先计算左侧，再计算右侧 |
| `x&&y`、`x\|\|y` | 左侧先求值，必要时才求右侧 |
| `x=y`、`x+=y` 等 | 右操作数先于左操作数 |
| `f(x)+g(y)` | 两侧先后未指定 |
| `h(f(x),g(y))` | 未指定先算哪个实参；C++17 起，一个实参算完再算另一个 |

调用函数时，先计算用于确定函数的表达式，再计算实参。
多个实参没有固定的从左到右顺序。
在内置成员访问 `x.y` 中，`y` 是成员名，不是另一个需要单独计算的表达式。

原书的简写不表示所有子表达式都从左到右计算。
本例只检查短路是否跳过右侧，不依赖标准未指定的计算顺序。

示例：[01_04_01_arithmetic_conversion_and_sequencing.cpp](../examples/01_basics/01_04_01_arithmetic_conversion_and_sequencing.cpp)。
本运行补充使用 C++23 标准库模块；不含模块导入时的最低标准为 C++11。

```cpp
// 对应《A Tour of C++》第 3 版 §1.4.1，原书第 7–8 页。
// 运行补充：本例补齐可执行程序和结果检查；原书片段、原数据和必要修正见对应文档。
// 最低标准：C++23（标准库模块）；不使用模块导入时，本运行补充最低需要 C++11；具体规则见本节文档。

#include <cassert>
import std;

int main()
{
    double value{2.2};
    int count{7};
    value = value + count;
    // 转换会舍弃小数部分；舍弃后的整数必须在 int 的范围内，否则是未定义行为。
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
    // ++ 和 -- 无论写在前面还是后面都会修改变量；这里把各次修改分开写。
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

定义对象时，尽量直接给它一个合适的初值。
传统的 `=` 初始化写法来自 C；用 `{}` 给出初值的写法称为列表初始化（list-initialization）。

| 写法 | 含义 |
|---|---|
| `double d1 = 2.3;` | 复制初始化 |
| `double d2{2.3};` | 直接列表初始化 |
| `double d3 = {2.3};` | 复制列表初始化 |
| `complex<double> z = 1;` | 从实数构造复数 |
| `complex<double> z2{d1,d2};` | 实部和虚部 |
| `complex<double> z3 = {d1,d2};` | 同样给出实部和虚部 |
| `vector<int> v{1,2,3,4,5,6};` | 用六个值初始化序列 |

写出变量类型时，通常优先用 `{}` 初始化。
它会拒绝可能丢失数值信息的窄化转换。
例如 `int i1 = 7.8;` 会舍弃小数部分，而 `int i2{7.8};` 会编译失败。

把整数转成 `char` 等范围更小的类型，也可能窄化；常量值能由目标类型保存时有例外。
`T x{...}` 和 `T x = {...}` 对 `explicit` 构造函数的处理仍有区别，见 §5.2.1。

常量需要在定义时完成必要的初始化。
普通变量也应等到有合适的初值时再声明。

自己定义的类型可以用构造函数给对象设置有效初值。
原书举了 `string`、`vector`、矩阵和控制器等例子。

`auto` 让编译器根据初值确定类型，通常写成 `auto x = expression`。
类型名很长、难以写出，或会随模板参数变化时，这样可以少写重复的类型名。
按当前规则，`auto b{true}` 也会得到 `bool`。

| 推导形式 | 类型 |
|---|---|
| `auto b = true;` | `bool` |
| `auto ch = 'x';` | `char` |
| `auto i = 123;` | `int` |
| `auto d = 1.2;` | `double` |
| `auto z = sqrt(y);` | 编译器选中的 `sqrt` 函数的返回类型 |
| `auto bb{true};` | `bool` |

| 应显式写类型的情况 | 理由 |
|---|---|
| 声明位于较大作用域 | 让读者直接看到类型 |
| 初值的类型不明显 | 让读者不用查找其他定义就能知道类型 |
| 要指定范围或精度 | 例如明确使用 `double` 而非 `float` |

还应区分 `auto x{1}` 的单个值与 `auto x = {1}` 的列表。
后者推导为 `std::initializer_list<int>`，不是整数。

示例：[01_04_02_list_initialization_and_auto.cpp](../examples/01_basics/01_04_02_list_initialization_and_auto.cpp)。
本运行补充使用 C++23 标准库模块；不含模块导入时的最低标准为 C++17。

```cpp
// 对应《A Tour of C++》第 3 版 §1.4.2，原书第 8–9 页。
// 运行补充：本例补齐可执行程序和结果检查；原书片段、原数据和必要修正见对应文档。
// 最低标准：C++23（标准库模块）；不使用模块导入时，本运行补充最低需要 C++17；具体规则见本节文档。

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
    // auto 根据初值确定类型；单个直接列表值和带 = 的列表会按不同规则推导。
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

声明一个名字后，只能在规定的代码范围内使用它；这个范围称为作用域（scope）。
生命周期（lifetime）则说明对象从何时创建到何时销毁。
名字可见的范围和对象存在的时间要分别判断；对象也可以没有名字。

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

下面补充现代写法：用 `make_unique` 创建动态对象，由返回的 `unique_ptr` 负责删除。
构造和析构时的输出可以显示对象何时创建、何时销毁。

| 作用域 | 原书规则及边界 |
|---|---|
| 局部 | 函数或 lambda 中的局部名字；通常从声明到所在块结束 |
| 参数 | 参数名用于函数体；lambda 参数也属于局部名字 |
| 类 | 类的数据、函数和类型成员；在成员函数体等完整类上下文中，可以使用后面才声明的成员 |
| 命名空间 | 从声明点开始，在该命名空间后续的相关位置可见；同一命名空间可以分多处定义 |
| 全局 | 直接在类、函数和其他命名空间之外声明的名字，属于全局命名空间 |

`{}` 围成一个块；函数即使写在类或命名空间内，函数体仍有自己的局部作用域。
原书把类成员的作用域概括为整个类定义。
实际能否找到某个成员，还要看代码位置是否属于完整类上下文，见后续类章节。

原例声明了全局 `vector<int> vec` 和函数 `fct(int arg)`。
`arg` 和字符串 `motto` 是局部名字，`Record::name` 是成员。
`new Record{"Hume"}` 创建无名动态对象；指针 `p` 有名字。

| 对象类别 | 通常何时结束生命周期 |
|---|---|
| 自动局部对象 | 离开所在作用域 |
| 静态存储期对象 | 正常程序终止时 |
| 成员子对象 | 随其所属对象销毁 |
| 动态对象 | 执行匹配的 `delete`，或由负责管理它的对象销毁它时 |
| 临时对象 | 通常在完整表达式结束时；某些引用绑定会延长其生命周期 |

原书片段使用 `new` 创建对象，却没有用 `delete` 释放它。
本例改用 C++14 的 `make_unique`，让局部 `unique_ptr` 负责销毁动态对象。
只离开调用 `new` 的代码块，不会自动销毁 `new` 创建的对象。

示例：[01_05_scope_and_owned_object_lifetime.cpp](../examples/01_basics/01_05_scope_and_owned_object_lifetime.cpp)。
本运行补充使用 C++23 标准库模块；不含模块导入时的最低标准为 C++14。

```cpp
// 对应《A Tour of C++》第 3 版 §1.5，原书第 9–10 页。
// 运行补充：本例补齐可执行程序和结果检查；原书片段、原数据和必要修正见对应文档。
// 最低标准：C++23（标准库模块）；不使用模块导入时，本运行补充最低需要 C++14；具体规则见本节文档。

#include <cassert>
import std;

std::vector<int> values{1, 2};

// struct 定义一个类，成员默认可从类外访问（public）；也可以定义构造和析构函数。
struct Record {
    std::string name;
    // 创建 Record 时调用这个构造函数；它与类型同名，没有返回类型。
    // explicit 禁止用这个构造函数把 std::string 隐式转成 Record，但仍允许直接初始化。
    // 冒号后的成员初始化列表先构造 name，随后才执行函数体。
    // std::move 让 name 可以从参数 text 移动构造，接管 text 管理的字符串内容。
    explicit Record(std::string text) : name{std::move(text)}
    {
        std::cout << "construct " << name << '\n';
    }
    // 销毁 Record 时调用析构函数；名字是 ~ 加类型名，没有返回类型和参数。
    // 本例中，局部 unique_ptr 在 inspect 结束时销毁，并负责删除它管理的 Record。
    // 执行这个函数体时仍可读取 name；函数体结束后，name 自动销毁。
    ~Record()
    {
        std::cout << "destroy " << name << '\n';
    }
};

void inspect(int argument)
{
    const std::string motto{"Who dares wins"};
    // owner 是局部 unique_ptr，负责删除另行创建的动态 Record；这个 Record 没有单独的变量名。
    const auto owner = std::make_unique<Record>("Hume");
    assert(argument == 2 && owner->name == "Hume");
    std::cout << "local: " << motto << ", argument = " << argument << '\n';
}

int main()
{
    inspect(static_cast<int>(values.size()));
    // inspect 返回前，owner 已删除它管理的 Record。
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

本例中，局部 `unique_ptr` 在 `inspect()` 返回前销毁，所以它管理的 `Record` 也在返回前销毁。

## 1.6 常量（Constants）

来源：原书第 10–11 页；PDF 第 23–24 页。

`const` 限制修改：不能直接给 `const` 对象赋新值，通过指向 `const` 的指针或引用也不能直接修改对象。
`const` 对象的初值可以在运行时计算。

如果初值必须在编译期算出，可以定义 `constexpr` 对象。
它必须用常量表达式初始化，适合命名常量和编译期数据。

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

原书用 `square` 说明函数可以在编译期计算，用 `square2` 说明调用必须满足常量求值要求。
下面两段要分别使用，不能把两个同名 `max1` 放在同一作用域：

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

下面的补充实现会检查负指数，并用 `bump` 说明 `constexpr` 函数仍可能修改传入对象。
原书的 `while` 算法和 `square2` 名称仍在前面的片段中保留。

只读引用不一定说明原对象本身是常量。
如果原对象可修改，其他可写指针或引用仍能修改它。
实现是否把数据放进物理只读内存、是否省去运行期指令，要另行判断。

| 原书例子 | 是否成立 |
|---|---|
| `constexpr int dmv = 17;` | 编译期常量 |
| `int var = 17;` | 可修改变量 |
| `const double sqv = sqrt(var);` | 初值可在运行期算出，之后不能修改 `sqv` |
| `double sum(const vector<double>&);` | 函数不能通过这个参数修改向量 |
| `const double s1 = sum(v);` | 允许运行期调用 |
| `constexpr double s2 = sum(v);` | 非 `constexpr` 调用不是常量表达式 |

`constexpr` 函数既可在编译期计算，也可接收运行期参数。
但在需要常量表达式的位置，实参和函数执行的操作都必须符合常量求值规则。
`consteval`（C++20）声明立即函数（immediate function）；通常对它的调用必须得到常量表达式。

| 调用 | 结果 |
|---|---|
| `constexpr double a = 1.4*square(17);` | 可在编译期计算 |
| `constexpr double b = 1.4*square(var);` | `var` 非常量表达式，编译错误 |
| `const double c = 1.4*square(var);` | 允许运行期求值 |
| `constexpr double a = 1.4*square2(17);` | `consteval` 调用合法 |
| `const double c = 1.4*square2(var);` | `var` 不是常量表达式，不能这样调用立即函数 |

原书把 `constexpr` 和 `consteval` 函数概括为“纯函数”。
**规则澄清：加上 `constexpr` 或 `consteval`，不保证函数没有副作用。**
本例的 `bump()` 可以在运行期修改传入的原对象。

在常量求值中，可以修改本次求值期间创建的局部对象，也可以读取符合规则的非局部常量。
不能任意修改本次求值之外的对象。
同一个 `constexpr` 函数在运行期执行时，则可以修改传入的对象等外部状态。

原例 `nth(x,n)` 用局部变量和循环计算非负整数次幂。
前提为 `n>=0`；本例对负指数明确报错。

需要常量表达式的位置包括数组界限、`case` 标签、模板非类型实参，以及 `constexpr` 对象初值。

数据按设计不应改变时，就应把它写成常量；使用常量不只是为了性能。
本节列出的编译错误，以及 `constexpr`、`consteval` 的限制，都已验证。

示例：[01_06_constexpr_consteval_and_runtime_effects.cpp](../examples/01_basics/01_06_constexpr_consteval_and_runtime_effects.cpp)。
本运行补充使用 C++23 标准库模块；不含模块导入时的最低标准为 C++20。

```cpp
// 对应《A Tour of C++》第 3 版 §1.6，原书第 10–11 页。
// 运行补充：本例补齐可执行程序和结果检查；原书片段、原数据和必要修正见对应文档。
// 最低标准：C++23（标准库模块）；不使用模块导入时，本运行补充最低需要 C++20；具体规则见本节文档。

#include <cassert>
import std;

constexpr double square(double value) { return value * value; }
consteval double compile_square(double value) { return value * value; }

constexpr double nth(double value, int exponent)
{
    // 负指数会抛异常；需要常量表达式时，求值不能进入这个分支。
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
    // 这个运行期调用会修改调用者的整数；constexpr 不保证函数没有副作用。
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

数组（array）把若干个同类型元素连续放在内存中。
这是 C++ 语言直接提供的一种数据组织方式。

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

`char v[6]` 含六个元素，下标为 `0` 到 `5`。
普通数组变量声明 `T a[N]` 中，写出的长度 `N` 必须是常量表达式。`new T[n]` 的第一维长度则可以在运行时决定。

声明中的 `[]` 表示数组，`*` 表示指针。
表达式中 `&v[3]` 取第四个元素地址，`*p` 访问所指对象。
通过 `*p` 访问对象称为解引用。对象必须仍然存在，指针也必须满足访问范围等要求。

```text
p ───────────────────────┐
v: [0] [1] [2] [3] [4] [5]
                ↑────────┘
```

普通 `for` 用初值、条件和递增控制遍历。
原例从 `i=0` 开始，至 `i==10` 时停止。

原书的打印片段声明 `v1`，却访问 `v[i]`。
该拼写已核对 PDF 第 25 页；本例统一了数组名。

范围 `for`（C++11）依次访问序列中的元素。
声明数组时可以省略长度，让编译器按初值个数确定；范围循环也可以直接遍历一个初值列表。

原例遍历十元素数组及 `{10,21,32,43,54,65}`。
适用范围详见 §13.1。

| 循环变量 | 行为 |
|---|---|
| `auto value` | 取得副本，改副本不影响元素 |
| `auto& value` | 引用原元素，可直接修改它 |

引用（reference）初始化时绑定一个对象。随后用引用名就能访问这个对象，无需写 `*`。
引用不能改为绑定另一个对象；给引用赋值，修改的是已绑定的对象。

`sort(vector<double>&)` 接收可写引用，因此排序会修改调用者的容器。
如果按值接收，函数只会修改自己的副本。
只需读取已有容器、又想避免复制时，可以使用常量引用；原书的 `sum(const vector<double>&)` 就是这样求和的。

| 声明符 | 类型及含义 |
|---|---|
| `T a[n]` | `T[n]`：`n` 个 `T` 的数组 |
| `T* p` | `T*`：指向 `T` 的指针 |
| `T& r` | `T&`：对 `T` 的引用 |
| `T f(A)` | `T(A)`：接收 `A`、返回 `T` 的函数 |

本节用数组说明语言规则；日常可变长序列优先用 `vector`。
固定长度标准容器可用 `array`，见后续容器章节。

示例：[01_07_arrays_pointers_and_reference_iteration.cpp](../examples/01_basics/01_07_arrays_pointers_and_reference_iteration.cpp)。
本运行补充使用 C++23 标准库模块；不含模块导入时的最低标准为 C++11。

```cpp
// 对应《A Tour of C++》第 3 版 §1.7，原书第 11–13 页。
// 运行补充：本例补齐可执行程序和结果检查；原书片段、原数据和必要修正见对应文档。
// 最低标准：C++23（标准库模块）；不使用模块导入时，本运行补充最低需要 C++11；具体规则见本节文档。

#include <cassert>
import std;

void sort_values(std::vector<double>& values)
{
    // 参数直接引用原容器，不复制；排序会修改调用者的序列。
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
    // value 引用当前数组元素，++ 会直接修改原数组。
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

指针不指向任何对象时，可以给它赋 `nullptr`，例如用来标记链表结尾或没有传入可选对象。
`nullptr` 能转换成不同指针类型的空指针值。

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
这段代码可以替换前面的定义；两者的函数名和参数类型相同，不能在同一作用域定义两次：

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

`nullptr` 是 `std::nullptr_t` 类型的字面量，不是整数。
`double* pd = nullptr;` 合法，`int x = nullptr;` 编译错误。
指针非空，也可能指向已销毁的对象，这称为悬空指针。
因此只检查非空，还不能证明所指对象可访问。

原书的 `count_x` 接受空指针或有效零终止字符数组。
先检查空指针，再检查字符是否为 `\0`。
指针递增移动到下一个数组元素，不会自动变成空指针。

参数是 `const char*`，函数只能通过它读取字符，因此可以接收字符串字面量。
字符串字面量末尾带有零字符，可以按这个条件停止遍历。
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
引用没有合法的“空引用”状态。使用引用时，它绑定的对象必须有效。

示例：[01_07_01_nullptr_and_zero_terminated_strings.cpp](../examples/01_basics/01_07_01_nullptr_and_zero_terminated_strings.cpp)。
本运行补充使用 C++23 标准库模块；不含模块导入时的最低标准为 C++11。

```cpp
// 对应《A Tour of C++》第 3 版 §1.7.1，原书第 13–14 页。
// 运行补充：本例补齐可执行程序和结果检查；原书片段、原数据和必要修正见对应文档。
// 最低标准：C++23（标准库模块）；不使用模块导入时，本运行补充最低需要 C++11；具体规则见本节文档。

#include <cassert>
import std;

int count_for(const char* text, char target)
{
    if (text == nullptr) { return 0; }
    int count{0};
    // text 必须指向有效且以零字符结尾的数组；这里读到零字符停止，不检查指针值。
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

`if`、`switch` 用来选择执行哪个分支，`while`、`for` 用来重复执行。
本节标题中的 Tests 指条件判断。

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
// 片段：已 import std; 并引入 std 名字；上面列出的游戏类型、变量和函数需由游戏环境定义。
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

原片段读取失败后仍会循环，所以不用于自动运行。
下面的补充实现通过参数接收输入流，补齐坐标操作，并在读取失败时退出。

原例提示输入 `y` 或 `n`，再用 `cin >> answer` 读取字符。
`>>` 从左侧的流读取数据，按右侧变量的类型决定怎样读取。

`<<` 向流写入；`\n` 结束提示行。
字符初值为零，读取失败时不会误判为 `y`。

变量可在需要的语句位置声明，不必集中到函数开头。
应等到有合适初值时再声明变量，尽量缩小作用域。
本例用固定字符串流保留读取操作，运行无需交互。

`switch` 根据条件值选择匹配的 `case` 标签；各标签值必须是互不重复的常量。
没有匹配标签时，执行 `default`；如果也没有 `default`，就跳过这个 `switch`。

| 分支行为 | 结果 |
|---|---|
| `return` | 退出包含它的函数 |
| `break` | 退出 `switch`，随后继续执行 |
| 无跳转 | 继续执行后面的语句，也会进入后续分支；多个标签可以共用同一操作 |

原游戏解析器用 `while(true)` 连续读取动作字符串。
范围循环逐个处理字符，每次都更新位移、移动对象并刷新显示。

| 字符 | 动作 |
|---|---|
| `u`、`n` | 增加纵向位移 |
| `r`、`e` | 增加横向位移 |
| 其他 | 输出 `I freeze!`，随后仍移动对象并刷新显示 |

本例补齐坐标、缩放、移动和显示操作。
每处理一个字符，都会把当前累计的 `delta` 加到坐标上，保持原例的执行顺序；输入结束后停止。
读取失败后继续读同一个流，循环仍可能一直执行，所以要检查读取是否成功。

C++17 可在 `if` 中用初始化语句限制名字作用域。
`if (auto n=v.size(); n!=0)` 中的 `n` 在两个分支内都可见，离开整个 `if` 后便不可见。

只需与零比较时，可用条件声明 `if (auto n=v.size())`。
条件是指针时，非空为真、空指针为假，也可省略显式比较。
只需判断是否为零或空指针时，原书建议使用这种较短的写法。

示例：[01_08_selection_scopes_and_game_commands.cpp](../examples/01_basics/01_08_selection_scopes_and_game_commands.cpp)。
本运行补充使用 C++23 标准库模块；不含模块导入时的最低标准为 C++17。

```cpp
// 对应《A Tour of C++》第 3 版 §1.8，原书第 14–16 页。
// 运行补充：本例补齐可执行程序和结果检查；原书片段、原数据和必要修正见对应文档。
// 最低标准：C++23（标准库模块）；不使用模块导入时，本运行补充最低需要 C++17；具体规则见本节文档。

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
    // 输入结束或读取失败就停止；每个字符仍按原例顺序处理。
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
    // count 为零时条件为假，非零时为真；count 只在这个 if 内可见。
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

C++ 的许多基础操作可以直接用硬件指令完成。
例如整数加法通常可以编译成整数加法指令，因此这类操作的额外开销较少。

“通常一条机器操作”是模型说明，不是指令数保证。
编译器可以提前算出常量结果，也可以合并或删除不必要的操作。
另一些硬件可能需要多条指令才能完成同一操作。

按原书介绍的实现模型，内存中的位置有地址，用来存放不同类型的对象。
指针记录要访问哪个对象，数组把同类型对象连续存放。

```text
示意地址: 100 101 102 103 104 105 ...
                     ↑
p 的示意目标:       103
```

原图的 `103` 是示意地址，不是任何本机地址。
实现通常用机器地址保存指针，但标准不保证指针就是一个简单的整数地址。
指针加减按元素个数移动，不能任意跨到其他对象中。

C/C++ 的这个模型来自实际硬件，数值范围和内存大小都有上限。
本例只比较同一数组中的位置，不输出每次可能变化的地址。

示例：[01_09_contiguous_storage_and_pointer_offsets.cpp](../examples/01_basics/01_09_contiguous_storage_and_pointer_offsets.cpp)。
本运行补充使用 C++23 标准库模块；不含模块导入时的最低标准为 C++11。

```cpp
// 对应《A Tour of C++》第 3 版 §1.9，原书第 16–17 页。
// 运行补充：本例补齐可执行程序和结果检查；原书片段、原数据和必要修正见对应文档。
// 最低标准：C++23（标准库模块）；不使用模块导入时，本运行补充最低需要 C++11；具体规则见本节文档。

#include <cassert>
import std;

int main()
{
    const int values[]{10, 20, 30, 40, 50, 60};
    const int* pointer{&values[3]};
    const std::ptrdiff_t offset{pointer - values};
    // 同一数组内的指针可以相减，也可包含尾后位置；差值还须在 ptrdiff_t 范围内。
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

数组占多少字节取决于 `sizeof(int)`；指针差计算的是相隔几个元素。

### 1.9.1 赋值（Assignment）

来源：原书第 17–18 页；PDF 第 30–31 页。

对基础类型赋值时，复制的是值。
`x=y` 后两个整数相等，但仍是独立对象。
之后修改一个不会自动修改另一个。

```text
x:2  y:3 ── x=y ──> x:3  y:3
                     x=99 只改 x
```

要让两处代码访问同一个对象，可以使用指针或引用。
给指针赋值时，复制的是指针值，不会复制所指对象。
`p=q` 后，`p`、`q` 仍是两个独立的指针，但指向同一对象。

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
`r=r2` 读取 `r2` 绑定的对象的值，再写入 `r` 绑定的对象。

```text
r ──> x:2   r2 ──> y:3
       r=r2
r ──> x:3   r2 ──> y:3   绑定关系不变
```

原书把指针、引用都画成地址。
实现常这样处理引用，但标准不要求另外分配内存来保存引用。
指针用 `*` 访问目标，引用自动访问绑定对象。

对于普通基础类型值和通常的值类型，赋值后两边的值一般相等。
但浮点 NaN 连与自身比较都不相等，因此这条说明有例外。
自己定义的类型还可以让多个对象共享资源，见第 5、6 章。

示例：[01_09_01_value_pointer_and_reference_assignment.cpp](../examples/01_basics/01_09_01_value_pointer_and_reference_assignment.cpp)。
本运行补充使用 C++23 标准库模块；不含模块导入时的最低标准为 C++11。

```cpp
// 对应《A Tour of C++》第 3 版 §1.9.1，原书第 17–18 页。
// 运行补充：本例补齐可执行程序和结果检查；原书片段、原数据和必要修正见对应文档。
// 最低标准：C++23（标准库模块）；不使用模块导入时，本运行补充最低需要 C++11；具体规则见本节文档。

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
    // 把 other 的指针值复制到 pointer 后，两者都指向 y；两个指针仍可分别赋值。
    pointer = other;
    assert(pointer == other);
    *pointer = 8;
    std::cout << "shared target = " << *pointer << ',' << *other << '\n';
    pointer = &x;
    assert(other == &y);
    int& reference{x};
    int& other_reference{y};
    // reference 仍绑定 x；这里读取 y 的当前值，写入 x。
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

初始化给新对象设置初值；赋值修改已经存在的对象。
两者都可能使用 `=`，要结合声明判断，不能只看符号。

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

`int& r{x}` 和 `int& r=x` 都把引用绑定到 `x`。
随后 `r=7` 是给 `x` 赋值，不改变引用的绑定。
引用必须初始化；`int& r2;` 是编译错误，已验证。

原书说，对未初始化变量的读写几乎都属于未定义行为。
**规则澄清：未初始化的局部 `int` 可以直接赋值。**

`int n; n=99;` 不读取旧值，执行后可读取 `n`。
C++23 下读取不确定的普通 `int` 值会导致未定义行为。
本节不执行这种读取。

给类对象赋值时，可能需要先读取旧内容或释放旧资源。
例如 `string`、`vector` 会按各自规则处理已管理的内存。
给普通整数直接赋值则不需要读取旧值。

传入参数和接收函数返回值时，也要按初始化规则处理，见 §3.4。
引用参数绑定已有对象，值参数创建自己的新对象。
本例分别显示传值、传引用和返回值会怎样影响数据。

示例：[01_09_02_binding_and_assignment_semantics.cpp](../examples/01_basics/01_09_02_binding_and_assignment_semantics.cpp)。
本运行补充使用 C++23 标准库模块；不含模块导入时的最低标准为 C++11。

```cpp
// 对应《A Tour of C++》第 3 版 §1.9.2，原书第 18–19 页。
// 运行补充：本例补齐可执行程序和结果检查；原书片段、原数据和必要修正见对应文档。
// 最低标准：C++23（标准库模块）；不使用模块导入时，本运行补充最低需要 C++11；具体规则见本节文档。

#include <cassert>
import std;

int increment_copy(int value)
{
    // value 是传入整数的副本；加 1 不会改变调用者的原整数。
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
    // 这个局部 int 尚未初始化；直接赋值不读取旧值，所以合法。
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
| 1 | 不必一次理解所有内容，后面会逐步解释（§1.1；In.0）。 |
| 2 | 不要只靠语言内置功能完成所有操作，优先使用标准库等现成库（第 9–18 章；P.13）。 |
| 3 | 用 `#include`，或在支持时优先用 `import`，使用所需库（§1.2.1；支持条件见附录 A.3）。 |
| 4 | 写好程序不必掌握 C++ 的每项细节。 |
| 5 | 学习怎样组织数据和解决问题，同时学习语言特性。 |
| 6 | ISO C++ 标准是语言定义的最终依据（§19.1.3；P.2）。 |
| 7 | 把一项有明确用途的操作写成函数，函数名要准确（§1.3；F.1）。 |
| 8 | 一个函数只完成一项职责清楚的操作（§1.3；F.2）。 |
| 9 | 保持函数短小（§1.3；F.3）。 |
| 10 | 多个函数完成同一任务、接收不同类型时，可以使用重载（§1.3）。 |
| 11 | 函数可能需要在编译期计算时，声明为 `constexpr`（§1.6；F.4）。 |
| 12 | 函数调用必须在编译期算出结果时，声明为 `consteval`（§1.6）。 |
| 13 | 原书建议无副作用函数用 `constexpr` 或 `consteval`（§1.6；F.4）。 |
| 14 | 理解基础类型、数组、指针等怎样对应硬件操作（§1.4、§1.7、§1.9、§2.3、§5.2.2、§5.4）。 |
| 15 | 用数字分隔符把长数字分组，便于阅读（§1.4；NL.11）。 |
| 16 | 避免复杂表达式（ES.40）。 |
| 17 | 避免可能丢失数值信息的窄化转换（§1.4.2；ES.46）。 |
| 18 | 尽量缩小变量作用域（§1.5、§1.8）。 |
| 19 | 保持作用域小（§1.5；ES.5）。 |
| 20 | 给有用途的数字常量起名，避免在代码中直接重复写数字（§1.6；ES.45）。 |
| 21 | 数据无需修改时，优先把它定义为常量（§1.6；P.10）。 |
| 22 | 每个声明只声明一个名字（ES.10）。 |
| 23 | 常见名字和局部名字可以短些；少见名字和在较大范围使用的名字应更完整（ES.7）。 |
| 24 | 名字不要写得太相似，以免读错（ES.8）。 |
| 25 | 避免全大写名字（ES.9）。 |
| 26 | 自己写出变量类型时，优先用 `{}` 初始化（§1.4；ES.23）。 |
| 27 | 用 `auto` 避免重复类型名（§1.4.2；ES.11）。 |
| 28 | 给变量确定的初值，避免读取未初始化的值（§1.4；ES.20）。 |
| 29 | 有合适初值后再声明变量（§1.7、§1.8；ES.21）。 |
| 30 | `if` 条件声明只需判断零或空指针时，可省略显式比较（§1.8）。 |
| 31 | 遍历整个范围时优先用范围 `for`，减少手写下标（§1.7）。 |
| 32 | 只将 `unsigned` 用于位操作（§1.4；ES.101、ES.106）。 |
| 33 | 指针用法保持直接清楚（§1.7；ES.42）。 |
| 34 | 使用 `nullptr`，代替 `0` 或 `NULL`（§1.7；ES.47）。 |
| 35 | 注释不要重复代码已清楚表达的内容（NL.1）。 |
| 36 | 用注释说明代码为什么这样写（NL.2）。 |
| 37 | 保持一致的缩进风格（NL.4）。 |

第 13 条是原书建议；加上这些限定符，不会保证函数不修改外部对象。
具体规则见 §1.6，运行期 `constexpr` 调用也可以修改传入对象。
第 32 条是设计建议；标准库用于记录大小的类型仍常是无符号类型。

[Stroustrup,2015]：Bjarne Stroustrup、Herb Sutter 等，
[C++ Core Guidelines](https://isocpp.github.io/CppCoreGuidelines/CppCoreGuidelines)。

下面给上限起名，用短函数计算和检查结果，并在定义局部变量时初始化，演示这些建议。

示例：[01_10_named_constants_and_small_operations.cpp](../examples/01_basics/01_10_named_constants_and_small_operations.cpp)。
本运行补充使用 C++23 标准库模块；不含模块导入时的最低标准为 C++11。

```cpp
// 对应《A Tour of C++》第 3 版 §1.10，原书第 19–20 页。
// 运行补充：本例补齐可执行程序和结果检查；原书片段、原数据和必要修正见对应文档。
// 最低标准：C++23（标准库模块）；不使用模块导入时，本运行补充最低需要 C++11；具体规则见本节文档。

#include <cassert>
import std;

constexpr int kMaximumScore{100};
constexpr int doubled(int value) { return 2 * value; }

bool valid_score(int value)
{
    // 用 kMaximumScore 说明上限，其他函数也可直接使用同一常量。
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

每个补充程序都可以单独构建运行。CMake 会先准备标准库模块接口。
以本章首例为例，在本教程根目录执行：

```bash
cmake -B build
cmake --build build --target 01_01_procedural_array_sum
ctest --test-dir build --output-on-failure -R "^(01_01_procedural_array_sum)$"
```

本章 16 个示例均实际按 C++23 及各自最低标准编译运行。
启用上述警告和断言，检查退出状态，运行上限为 5 秒。
文中的编译错误用完整上下文核对；未定义行为不执行。
