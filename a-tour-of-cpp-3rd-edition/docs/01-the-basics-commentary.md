# 第 1 章《基础》评注

配套正文：[01-the-basics.md](01-the-basics.md)。
本页解释正文中的九个问题，每个二级标题回答一个问题。
每节先指出所讨论的代码，并分别说明原书页码和教程新增内容。

示例默认按 C++23 验证，另标最低标准。
本页的独立补充程序使用标准头文件；正文和正式示例仍保留原有模块入口。
标为“片段”的代码需放入所述上下文。

## 1. `const int (&values)[3]` 是什么类型，为什么需要括号？

**引用位置：**正文 [§1.1 引言](01-the-basics.md#11-引言introduction) 的运行补充，
以及 [01_01_procedural_array_sum.cpp](../examples/01_basics/01_01_procedural_array_sum.cpp) 的 `sum` 参数：

```cpp
int sum(const int (&values)[3]);
```

正文 §1.1 对应原书第 1–2 页、PDF 第 14–15 页。
原书该节只有引言文字，没有这个求和函数；此声明是本教程为说明过程式编程增加的运行补充。
数组、引用及声明符的原书说明见 §1.7，第 11–13 页、PDF 第 24–26 页。

**规则参考：**[引用声明](https://en.cppreference.com/w/cpp/language/reference.html)、
[数组声明与数组到指针转换](https://en.cppreference.com/w/cpp/language/array.html)。

### 从参数名向外读

`values` 是对整个数组的引用。被引用的数组含 3 个 `int`，通过该引用只能读取元素。
这里同时使用了数组、引用和 `const` 的规则；这些写法在 C++98 中已经可用。

| 声明部分 | 含义 |
|---|---|
| `values` | 参数名 |
| `(&values)` | `values` 是引用 |
| `[3]` | 被引用的数组长度为 3；长度属于类型 |
| `const int` | 通过此引用访问的元素不可修改 |

普通变量也可以这样声明：

```cpp
// 片段：放在函数体内；最低标准 C++98。
int data[3] = {1, 2, 3};
const int (&values)[3] = data;

int first = values[0]; // 读取原数组的 data[0]，不复制数组。
data[0] = 9;          // 修改原数组后，通过 values[0] 也会读到 9。
```

不能通过 `values` 修改元素，但可修改的原数组仍能通过 `data` 改动。
这个引用可以绑定 `int[3]` 或 `const int[3]`。
绑定后不能改为引用另一个数组；使用引用时，原数组必须仍然存在。

```cpp
// 编译错误：不能通过 const 数组引用修改元素。
// 片段：放在函数体内。
int data[3] = {1, 2, 3};
const int (&values)[3] = data;
values[0] = 9;
```

### 括号改变声明的组合方式

| 声明 | 含义 |
|---|---|
| `const int (&values)[3]` | 对长度为 3 的数组的引用 |
| `const int (*values)[3]` | 指向长度为 3 的数组的指针 |
| `const int* values[3]` | 含 3 个指针的数组，每个指针指向 `const int` |

去掉引用声明中的括号，会试图声明一个“引用数组”：

```cpp
// 编译错误：数组元素不能是引用类型。
const int &values[3];
```

如果声明较难读，可以先给数组类型起一个别名，再声明引用：

```cpp
// 片段：放在函数体内；using 类型别名最低标准 C++11。
using ThreeInts = const int[3];
int data[3] = {1, 2, 3};
ThreeInts& values = data; // 与 const int (&values)[3] 相同。
```

### 为什么不写成 `const int values[3]`

函数参数即使写成数组形式，实际参数类型也会调整成指针：

```cpp
// 数组参数会调整为指针，所以这两个声明声明的是同一个函数；最低标准 C++98。
int sum_pointer(const int values[3]);
int sum_pointer(const int* values);
```

这里的 `[3]` 不要求调用方一定传入 3 个元素。
函数只收到指针，不能仅凭这个指针知道有多少元素。
长度为 2 或 4 的数组都可以传入；函数实际访问的下标决定是否越界。

使用数组引用时，长度仍是参数类型的一部分，编译器会检查传入数组的长度：

```cpp
// 完整程序；最低标准 C++11。数组引用本身最低标准 C++98。
#include <iostream>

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
    std::cout << "sum = " << sum(values) << '\n';
}
```

实际输出：

```text
sum = 6
```

```cpp
// 编译错误：长度为 4 的数组不能绑定到长度为 3 的数组引用。
// 片段：sum 按上例声明；调用放在函数体内。
int values[4] = {1, 2, 3, 4};
sum(values);
```

这个程序里的范围 `for` 和直接花括号初始化需要 C++11。
数组引用本身从 C++98 起可用，而正式示例的 `import std;` 需要 C++23；各项要求要分开判断。

## 2. 范围 `for` 如何遍历，循环变量应该用值还是引用？

**引用位置：**正文 [§1.1 引言](01-the-basics.md#11-引言introduction) 的 `for (int value : values)`，
以及 [§1.7 指针、数组与引用](01-the-basics.md#17-指针数组与引用pointers-arrays-and-references) 的 `print2()`、`increment()`。
后者对应原书第 12–13 页、PDF 第 25–26 页。
对应运行补充为 [01_07_arrays_pointers_and_reference_iteration.cpp](../examples/01_basics/01_07_arrays_pointers_and_reference_iteration.cpp)。

**规则参考：**[范围 for](https://en.cppreference.com/w/cpp/language/range-for.html)、
[`std::span`](https://en.cppreference.com/w/cpp/container/span.html)。

### 基本形式与执行过程

范围 `for`（range-based for）从 C++11 起可用，用来依次访问范围中的元素。
访问顺序由范围决定；数组和 `vector` 都是从第一个元素到最后一个元素。

```cpp
// 完整程序；最低标准 C++11。
#include <iostream>

int main()
{
    const int values[]{1, 2, 3};
    for (int value : values) {
        std::cout << value << '\n';
    }
}
```

实际输出：

```text
1
2
3
```

每轮循环都会用当前元素初始化循环变量。
上面的数组长度已知，可以用下面的代码说明遍历步骤：

```cpp
// 片段：放在函数体内；逐步说明上例怎样遍历。
const int values[]{1, 2, 3};
auto&& range = values;
auto begin = range;
auto end = range + 3;

for (; begin != end; ++begin) {
    int value = *begin;
    // 每轮在这里使用当前元素的副本。
}
```

这段代码只说明上面这个数组的遍历过程。
对于其他范围，编译器会按语言规则查找 `begin` 和 `end`；内置数组则直接用起点和已知长度确定终点。
循环开始前只计算一次范围表达式，不会复制整个范围。

### 值、引用与只读引用

| 循环变量 | 对普通 `int`、`string` 等元素的行为 | 常见用途 |
|---|---|---|
| `int value` / `auto value` | 用当前元素初始化一个副本 | 小对象，只需读取值 |
| `auto& value` | 引用当前元素 | 修改元素；元素为 `const` 时只能读取 |
| `const auto& value` | 通过只读引用访问元素 | 只读且避免复制较大的对象 |
| `auto&& value` | 可以接收不同类别的引用或代理对象 | 常用于泛型代码，仍要检查访问元素时得到什么类型 |

```cpp
// 完整程序；最低标准 C++11。
#include <iostream>

int main()
{
    int values[]{1, 2, 3};

    std::cout << "copy:";
    for (auto value : values) {
        ++value; // 只改本次迭代的副本。
        std::cout << ' ' << value;
    }
    std::cout << '\n';
    std::cout << "original:";
    for (const auto& value : values) {
        std::cout << ' ' << value;
    }
    std::cout << '\n';

    for (auto& value : values) {
        ++value; // 改原数组中的元素。
    }
    std::cout << "changed:";
    for (const auto& value : values) {
        std::cout << ' ' << value;
    }
    std::cout << '\n';
}
```

实际输出：

```text
copy: 2 3 4
original: 1 2 3
changed: 2 3 4
```

表中的“副本”说明适用于普通元素。
`vector<bool>` 等容器在范围 `for` 中访问元素时，可能返回代理对象（proxy）；通过这个对象仍可能修改原元素。
因此，看到 `auto value` 不能一概认定改它只会改副本；本章先讨论普通数组和容器元素。

### 指针为什么不能直接用于范围 `for`

下面的 `values` 是函数参数，已被调整为 `const int*`。
指针只说明从哪里访问，没有说明在哪里停止。

```cpp
// 编译错误：数组形式的函数参数实际是指针，不能直接作为范围。
void print(const int values[3])
{
    for (int value : values) {
        (void)value;
    }
}
```

若接口接收指针，应同时接收长度，使用普通循环：

```cpp
// 函数片段：提供头文件后可编译；最低标准 C++98。
#include <cstddef>

int sum_pointer(const int* values, std::size_t count)
{
    int result = 0;
    for (std::size_t i = 0; i < count; ++i) {
        result += values[i];
    }
    return result;
}
```

调用方必须保证从 `values` 开始有 `count` 个可访问元素。
只接收固定长度数组时，可以用上一节的数组引用。
要接收不同长度的实际数组，可以用模板让编译器从数组类型确定长度：

```cpp
// 函数片段：提供头文件后可编译；最低标准 C++11。
#include <cstddef>

template<std::size_t N>
int sum_array(const int (&values)[N])
{
    int result{0};
    for (int value : values) {
        result += value;
    }
    return result;
}
```

`sum_array` 接收的是数组；只传一个指针，编译器无法推导 `N`。
从 C++20 起，要接收连续数据，还可以用 `std::span` 一起传入起点和长度：

```cpp
// 完整程序；最低标准 C++20。
#include <iostream>
#include <span>

int sum_span(std::span<const int> values)
{
    int result{0};
    for (int value : values) {
        result += value;
    }
    return result;
}

int main()
{
    int values[]{1, 2, 3};
    std::cout << sum_span(values) << '\n';

    const int* data = values;
    std::cout << sum_span(std::span<const int>{data, 3}) << '\n';
}
```

实际输出：

```text
6
6
```

`span` 只使用已有元素，不复制元素，也不负责释放它们。
它不会检查指针后面实际有多少元素。
用指针和长度创建它时，调用方必须保证范围可访问，且遍历期间原对象一直存在。

### 版本变化与使用边界

| 版本 | 变化 |
|---|---|
| C++11 | 引入范围 `for` |
| C++17 | 起点迭代器和用来标记终点的哨兵可以是不同类型，但必须支持比较等所需操作 |
| C++20 | 可以先写初始化语句，再声明循环变量和范围 |
| C++23 | 让范围初始化表达式中的某些临时对象多存在一段时间；已经悬空的引用仍不能使用 |

C++20 可以在循环开头创建范围对象，让对象在整个循环期间存在，并在循环结束后销毁：

```cpp
// 片段：放在函数体内，需 <vector> 和 <iostream>；最低标准 C++20。
for (std::vector<int> values{1, 2, 3}; int value : values) {
    std::cout << value << '\n';
}
```

`break`、`continue` 的含义与普通 `for` 相同。
范围循环没有自动提供下标；需要下标时可以使用普通循环。
遍历时，不要执行会使迭代器、终点或元素引用失效的操作，例如向 `vector` 追加元素。
范围循环在开始时就取得起点和终点，不会每轮重新检查容器大小。

## 3. `()`、`=`、`{}`、`={}` 分别怎样初始化，规则如何演进？

**引用位置：**正文 [§1.1 引言](01-the-basics.md#11-引言introduction) 的 `int result{0}`、`const int values[]{1, 2, 3}`，
以及 [§1.4.2 初始化](01-the-basics.md#142-初始化initialization) 的 `double d1 = 2.3`、`double d2{2.3}`、`double d3 = {2.3}`。
§1.4.2 对应原书第 8–9 页、PDF 第 21–22 页。
初始化与赋值的区别还见 [§1.9.2 初始化](01-the-basics.md#192-初始化initialization)，原书第 18–19 页、PDF 第 31–32 页。
对应运行补充为 [01_04_02_list_initialization_and_auto.cpp](../examples/01_basics/01_04_02_list_initialization_and_auto.cpp)。

**规则参考：**[初始化分类](https://en.cppreference.com/w/cpp/language/initialization.html)、
[列表初始化](https://en.cppreference.com/w/cpp/language/list_initialization.html)、
[值初始化](https://en.cppreference.com/w/cpp/language/value_initialization.html)、
[`auto` 推导](https://en.cppreference.com/w/cpp/language/auto.html)、
[聚合初始化](https://en.cppreference.com/w/cpp/language/aggregate_initialization.html)。

### 先区分写法与初始化类别

定义普通整数时，通常可以写 `int count{0};`，直接给出初值，并检查窄化转换。
让编译器推导类型时，通常写 `auto count = 0;`，这里推导出的类型是 `int`。

| 声明 | 名称 | 对这个 `int` 的结果 |
|---|---|---|
| `int n;` | 默认初始化（default-initialization） | 普通局部变量没有确定初值 |
| `int n(0);` | 直接初始化（direct-initialization） | `0` |
| `int n = 0;` | 复制初始化（copy-initialization） | `0` |
| `int n{0};` | 直接列表初始化（direct-list-initialization） | `0` |
| `int n = {0};` | 复制列表初始化（copy-list-initialization） | `0` |
| `int n{};` | 空列表初始化；`int` 按值初始化规则得到零值 | `0` |
| `int n = {};` | 空列表初始化；`int` 按值初始化规则得到零值 | `0` |

这些写法遵循不同的初始化规则，不能对所有类型直接互换。
“复制初始化”是规则名称；使用它不一定会多创建一个副本，也不一定调用复制构造函数。

```cpp
// 完整程序；最低标准 C++11。
#include <iostream>

int main()
{
    int a(42);
    int b = 42;
    int c{42};
    int d = {42};
    int e{};
    int f = {};
    std::cout << a << ' ' << b << ' ' << c << ' ' << d << '\n';
    std::cout << e << ' ' << f << '\n';
}
```

实际输出：

```text
42 42 42 42
0 0
```

### `= 0` 什么时候是初始化，什么时候是赋值

```cpp
// 片段：放在函数体内；最低标准 C++98。
int count = 0; // 创建变量，并把初值设为 0。
count = 7;     // 给已经存在的对象赋值。
```

要判断是初始化还是赋值，先看 `=` 是否写在对象的声明中。
类对象初始化时会选择怎样构造，后续赋值通常调用赋值运算符。
传参也按初始化规则处理：值参数创建一个新对象，引用参数绑定已有对象。

### `int n;`、`int n{};` 与 `int n();`

普通局部基础类型变量没有显式初值时，默认初始化不会给它确定的值。
全局变量和 `static` 变量等具有静态存储期，会先进行零初始化。
类对象默认初始化时，则可以调用默认构造函数。

```cpp
// 完整程序；最低标准 C++11。
#include <iostream>
#include <string>

int global_count; // 静态存储期，零初始化为 0。

int main()
{
    int count;              // 没有确定初值，先不读取。
    count = 7;              // 直接写入是合法的；之后可以读取。
    int zero{};             // int 经过值初始化，初值为 0。
    static int saved_count; // 静态存储期，零初始化为 0。
    std::string text;       // 默认构造为空字符串。
    std::cout << count << ' ' << zero << ' ' << global_count << ' '
              << saved_count << ' ' << text.empty() << '\n';
}
```

实际输出：

```text
7 0 0 0 1
```

```cpp
// 未定义行为：C++23 下读取未初始化的普通局部 int；不执行此片段。
// 片段：放在函数体内，需 <iostream>。
int count;
std::cout << count;
```

类对象用空花括号初始化，不保证所有成员都变成零。
如果调用了用户编写的默认构造函数，成员会按这个函数的代码初始化：

```cpp
// 片段：类放在命名空间作用域，变量放在函数体内；最低标准 C++11。
struct Counter {
    int value;
    Counter() : value(7) {}
};

Counter counter{}; // 调用构造函数，value 为 7。
```

`int n();` 则是函数声明：声明无参数、返回 `int` 的函数 `n`。
它没有定义一个值为零的整数变量。

```cpp
// 声明片段：放在命名空间作用域；最低标准 C++11。
int n();       // 函数声明，C++98 已支持。
int zero{};    // 对象定义，初始化为 0。
```

类对象的声明也可能被解析成函数声明；这类问题常称为 most vexing parse。
需要默认构造对象时，使用 `Type object;` 或 `Type object{};`，不要写成 `Type object();`。

### 花括号拒绝窄化转换

普通 `=` 和 `()` 可以执行允许的隐式转换。
下面的转换会舍弃浮点数的小数部分。舍弃后的整数必须在目标类型的范围内。

```cpp
// 片段：放在函数体内；最低标准 C++98。
double value = 7.8;
int a = value; // a 为 7。
int b(value); // b 为 7。
```

两种列表写法都会拒绝这种转换，即使小数部分恰好为零也一样：

```cpp
// 编译错误：列表初始化禁止浮点到整数的窄化转换。
// 片段：放在函数体内；最低标准 C++11。
int a{7.8};
```

```cpp
// 编译错误：复制列表初始化同样禁止浮点到整数的窄化转换。
// 片段：放在函数体内；最低标准 C++11。
int b = {7.0};
```

确实要舍弃小数部分时，可以明确写出转换：

```cpp
// 片段：放在函数体内；最低标准 C++11。
double value = 7.8;
int count{static_cast<int>(value)};
```

`static_cast` 不会检查结果是否超出范围；舍弃小数部分后得到的整数，不能超出目标类型的范围。
不同类型之间的转换不一定窄化，例如 `int count{short{7}};` 就允许从 `short` 转成 `int`。

### 对容器，`()` 和 `{}` 可以表示不同任务

类如果提供接收 `std::initializer_list` 的构造函数，用非空花括号初始化时会先考虑这个函数。
`vector<int>` 是常见例子：

```cpp
// 完整程序；最低标准 C++11。
#include <iostream>
#include <vector>

int main()
{
    std::vector<int> repeated(3, 7); // 3 个元素，每个都是 7。
    std::vector<int> listed{3, 7};   // 2 个元素，分别是 3 和 7。
    std::vector<int> zeros(3);       // 3 个值初始化的 int，均为 0。
    std::vector<int> single{3};      // 1 个元素，值为 3。
    std::vector<int> empty{};        // 空容器。

    std::cout << repeated.size() << ' ' << repeated[0] << '\n';
    std::cout << listed.size() << ' ' << listed[0] << ' ' << listed[1] << '\n';
    std::cout << zeros.size() << ' ' << zeros[0] << '\n';
    std::cout << single.size() << ' ' << single[0] << '\n';
    std::cout << empty.size() << '\n';
}
```

实际输出：

```text
3 7
2 3 7
3 0
1 3
0
```

所以，要先看构造函数的含义，再决定是否把 `()` 改成 `{}`。
给出容器中的各个元素时用 `{}`；给出元素数量和重复值等构造参数时用 `()`。
空列表要单独判断：有默认构造函数的非聚合类用 `Type{}` 时，会执行值初始化并选择默认构造函数。
这时不会直接把空列表传给 `initializer_list` 构造函数。

### `T x{...}` 与 `T x = {...}` 对 `explicit` 的处理不同

`explicit` 构造函数要求调用者明确构造对象，不能用于相应的隐式转换。
直接初始化和直接列表初始化可以调用它。
复制初始化不能调用它；复制列表初始化如果最终选中它，也会编译失败。

```cpp
// 片段：类放在命名空间作用域，变量放在函数体内；最低标准 C++11。
struct Count {
    int value;
    explicit Count(int initial) : value(initial) {}
};

Count a(3); // 直接初始化，允许调用 explicit 构造函数。
Count b{3}; // 直接列表初始化，也允许调用 explicit 构造函数。
```

```cpp
// 编译错误：复制初始化不能通过 explicit 构造函数把 int 转成 Count。
// 片段：Count 使用上例定义；变量放在函数体内。
Count c = 3;
```

```cpp
// 编译错误：复制列表初始化不允许使用最终选中的 explicit 构造函数。
// 片段：Count 使用上例定义；变量放在函数体内。
Count d = {3};
```

原书的 `double` 和 `complex<double>` 例子中，去掉 `=` 后仍得到相同结果。
其他类可能提供不同的构造函数，不能因此认为两种写法总是等价。

### `auto` 与花括号的类型推导

```cpp
// 完整程序；最低标准 C++11，采用已修正的 auto 推导规则。
#include <initializer_list>
#include <iostream>
#include <type_traits>

int main()
{
    auto a = 1;
    auto b{1};
    auto c = {1};
    auto d = {1, 2, 3};

    static_assert(std::is_same<decltype(a), int>::value, "a is int");
    static_assert(std::is_same<decltype(b), int>::value, "b is int");
    static_assert(std::is_same<decltype(c), std::initializer_list<int>>::value,
                  "c is initializer_list<int>");
    std::cout << a << ' ' << b << ' ' << c.size() << ' ' << d.size() << '\n';
}
```

实际输出：

```text
1 1 1 3
```

```cpp
// 编译错误：auto 的直接列表初始化只能有一个元素。
// 片段：放在函数体内；需 <initializer_list>。
auto values{1, 2, 3};
```

`auto b{1}` 的规则有历史修正。
C++11 最初发布时，该形式推导为 `std::initializer_list<int>`。
后续的 [N3922 修正](https://wg21.link/N3922) 改为：直接列表初始化只允许一个元素，并从该元素推导类型。
该修正适用于 C++11；现代编译器通常也在 C++11 模式中采用它。
所以，即使用 C++11 编译选项，现代编译器也可能采用修正后的规则。
阅读旧书时要检查它使用的是哪套规则，不能简单写成“C++17 才支持”。

### 从旧写法到现代写法

| 阶段 | 已有或新增规则 | 阅读旧代码时的注意点 |
|---|---|---|
| C++98 | 已有 `T x = value`、`T x(value)`；数组和聚合可用花括号初值列表 | 花括号并非 C++11 才首次出现 |
| C++03 | 引入值初始化类别，例如 `int()` 产生零值 | 不等于 `int n();`；后者仍是函数声明 |
| C++11 | 列表初始化扩展到普通对象，新增 `T x{...}`、`T x = {...}` 的通用规则；引入 `initializer_list` 和 `auto` 类型推导 | 检查是否窄化、是否优先选择列表构造函数，以及能否调用 `explicit` 构造函数 |
| 后续缺陷修正 | N3922 修正 `auto` 的直接列表推导，适用于 C++11 | 区分标准发布时的规则和后来修正的规则 |
| C++17 | 同类型纯右值直接构造目标对象，无需先复制或移动，通常称为保证的复制消除 | `T x = T{...}` 不必调用复制或移动构造函数 |
| C++20 | 聚合可以使用圆括号初始化；增加指定成员初始化 | 聚合的 `()` 仍不等于 `{}`，例如窄化规则不同 |
| C++23 | 本页按此版本验证 | 前面的初始化形式继续存在，没有全部统一成一种写法 |

C++98 已可这样初始化数组和简单聚合：

```cpp
// 片段：类型放在命名空间作用域，变量放在函数体内；最低标准 C++98。
struct Point {
    int x;
    int y;
};

int values[3] = {1, 2, 3};
Point point = {1, 2};
```

C++03 的值初始化可以用一个临时整数初始化变量：

```cpp
// 片段：放在函数体内；按 C++03 的值初始化规则说明。
int zero = int(); // zero 为 0。
```

C++03 的变化包括新增“值初始化”这一规则分类；`int()` 并不是到 C++03 才能写。
早期标准也已有某些空初始化产生零值的规则。

C++17 的同类型纯右值直接构造，说明“复制初始化”未必发生复制：

```cpp
// 完整程序；最低标准 C++17。
struct Token {
    Token() = default;
    Token(const Token&) = delete;
    Token(Token&&) = delete;
};

int main()
{
    Token token = Token{}; // 直接构造 token，不需要复制或移动。
    (void)token;
}
```

C++20 扩展了聚合初始化；下面的 `Point` 没有用户声明的构造函数：

```cpp
// 片段：类型放在命名空间作用域，变量放在函数体内；最低标准 C++20。
struct Point {
    int x;
    int y;
};

Point a(1, 2);          // 按成员顺序用圆括号初始化。
Point b{1, 2};          // 按成员顺序用花括号初始化。
Point c{.x = 1, .y = 2}; // 指定成员，顺序必须与成员声明顺序一致。
```

只有符合聚合规则的类型才能使用指定成员初始化，不能任意设置私有成员或绕过构造函数。
它与 C 的规则不同：这里必须按成员声明顺序写，不能把 `.y` 写在 `.x` 前面。

### 本章的选择方式

- 已知类型和初值：通常用 `T value{initial}`，同时检查是否会调用列表构造函数，以及它是否完成预期任务。
- 让编译器推导普通值的类型：通常用 `auto value = expression`。
- 按元素列表构造容器：用 `{}`；按数量、重复值等参数构造容器：用 `()`。
- 需要零值或默认状态：基础类型可用 `T value{}`；类类型要检查默认构造函数做了什么。
- 阅读旧代码：先看对象类型和代码位置，再判断适用的初始化规则，避免直接替换标点。

## 4. `static_assert(std::is_same<decltype(total), int>::value, "static type")` 如何检查类型？

**引用位置：**正文 [§1.2 程序](01-the-basics.md#12-程序programs) 的运行补充，
以及 [01_02_static_types_and_compilation.cpp](../examples/01_basics/01_02_static_types_and_compilation.cpp) 中的语句：

```cpp
// 片段：total 已声明为 int，使用头文件方式时需 <type_traits>；最低标准 C++11。
static_assert(std::is_same<decltype(total), int>::value, "static type");
```

正文 §1.2 对应原书第 2 页、PDF 第 15 页。
原书说明 C++ 的静态类型；这条断言是教程增加的类型检查，不是原书该页的代码。

**规则参考：**[static_assert 声明](https://en.cppreference.com/w/cpp/language/static_assert.html)、
[`std::is_same`](https://en.cppreference.com/w/cpp/types/is_same.html)、
[`decltype`](https://en.cppreference.com/w/cpp/language/decltype.html)。

### 整条语句的含义

这条语句要求：`total` 的类型必须与 `int` 完全相同，否则编译失败。

| 部分 | 作用 | 在原例中的结果 |
|---|---|---|
| `decltype(total)` | 取得 `total` 的声明类型 | `int` |
| `std::is_same<decltype(total), int>` | 把这两个类型传给 `is_same` 模板，生成用于比较它们的类型 | `std::is_same<int, int>` |
| `::value` | 取得该类型中记录比较结果的静态布尔常量 | `true` |
| `static_assert(...)` | 在编译阶段检查条件 | 检查通过 |
| `"static type"` | 检查失败时的诊断消息 | 成功时不输出 |

下面保留原例的求和数据，补充头文件与行内注释：

```cpp
// 完整补充程序；最低标准 C++11。
#include <iostream>
#include <type_traits>
#include <vector>

int main()
{
    const std::vector<int> values{2, 3, 4};
    int total{0};
    for (int value : values) {
        total += value;
    }

    // decltype 取得 total 的类型，is_same 比较它和 int，value 保存比较结果。
    // static_assert 要求编译时的比较结果为 true，否则报错。
    static_assert(std::is_same<decltype(total), int>::value, "static type");
    std::cout << "statically typed total = " << total << '\n';
}
```

实际输出：

```text
statically typed total = 9
```

`total` 的数值在运行时累加，类型检查在编译时完成。
把断言写在循环之后，不表示编译器先运行循环再检查类型。

### `static_assert`：编译阶段的断言

`static_assert` 是语言关键字，不需要包含头文件。
条件必须能在编译期计算，并按规则转换成 `bool`。
这个条件称为常量表达式；如果结果为 `false`，编译器会报错，编译不能通过。

```cpp
// 声明片段：可放在命名空间或函数体内；此块最低标准 C++17。
static_assert(1 + 2 == 3, "integer arithmetic"); // C++11：带诊断消息。
static_assert(1 + 2 == 3);                       // C++17：可以省略消息。
```

`"static type"` 是供人阅读的消息，不参与类型比较，也不是运行时输出。
它可以换成更具体的消息，例如 `"total must be int"`。

```cpp
// 编译错误：total 是 int，is_same<int, double>::value 为 false。
// 片段：放在函数体内，需 <type_traits>；最低标准 C++11。
int total{0};
static_assert(std::is_same<decltype(total), double>::value, "total must be double");
```

普通运行时变量的值不能直接作为这种条件：

```cpp
// 编译错误：这里不能用普通变量 total 的运行期值作为常量表达式。
// 片段：放在函数体内；最低标准 C++11。
int total{9};
static_assert(total == 9, "total must be nine");
```

`decltype(total)` 取得的是类型，不读取 `total` 的运行时值，所以原例合法。
运行时条件应使用 `assert` 或普通判断。
`assert` 需要 `<cassert>`，并且定义 `NDEBUG` 时会被禁用；`static_assert` 不受 `NDEBUG` 影响。

### `std::is_same<...>::value`：比较类型并读取结果

`std::is_same` 接收两个类型，判断它们是否完全相同。
它是 `<type_traits>` 中的类模板，属于用于查询类型性质的类型特征（type traits）。
尖括号中要写类型；它不比较变量值，也不比较类型大小或能否相互转换。

| 比较 | 结果 | 原因 |
|---|---|---|
| `std::is_same<int, int>::value` | `true` | 同一类型 |
| `std::is_same<int, signed int>::value` | `true` | 两种写法表示同一类型 |
| `std::is_same<int, double>::value` | `false` | 不同类型，即使可以转换 |
| `std::is_same<const int, int>::value` | `false` | `const` 不同 |
| `std::is_same<int&, int>::value` | `false` | 引用类型与对象类型不同 |

例如某个实现上的 `int` 和 `long` 大小相同，它们仍是不同类型。
`std::is_same` 不是函数；尖括号中传类型，不用函数调用括号传变量。

```cpp
// 声明片段：可放在命名空间或函数体内，需 <type_traits>；最低标准 C++11。
using Integer = int;

constexpr bool same = std::is_same<Integer, int>::value; // true：Integer 只是 int 的别名，类型相同。
constexpr bool different_const = std::is_same<const int, int>::value; // false。
constexpr bool different_reference = std::is_same<int&, int>::value; // false。

static_assert(same, "alias is the same type");
static_assert(!different_const, "const is part of the type");
static_assert(!different_reference, "reference is a different type");
```

`std::is_same<T, U>` 是一个类型，`std::is_same<T, U>::value` 才是布尔值。
`value` 保存 `true` 或 `false`，是从 `std::integral_constant` 继承的静态常量成员。
读取静态成员不需要创建对象，这个常量也能直接用于 `static_assert`。

`::` 是作用域解析运算符（scope resolution operator）：

- `std::is_same`：在 `std` 命名空间中寻找 `is_same`。
- `std::is_same<T, U>::value`：在这个模板实例对应的类型中寻找静态成员 `value`。

C++17 可以直接写 `std::is_same_v<T, U>`，得到相同的布尔结果；这是一个变量模板：

```cpp
// 片段：放在函数体内，需 <type_traits>；最低标准 C++17。
int total{0};
static_assert(std::is_same_v<decltype(total), int>, "static type");
```

原例采用 `::value`，核心语法可以在 C++11 中使用。

### `decltype`：取得类型，不计算表达式的值

`decltype` 用来取得表达式的类型，可以据此声明变量、定义别名或向模板传入类型。
它是 C++11 引入的语言关键字，不需要头文件。

```cpp
// 片段：放在函数体内；最低标准 C++11。
int total{0};
decltype(total) another{7}; // 等价于 int another{7}。
using Total = decltype(total); // Total 是 int 的别名。
```

这里的 `total` 是未加额外括号的变量名，所以 `decltype(total)` 取得声明时的类型。
它会保留 `const` 和引用；普通 `auto` 值推导通常会去掉顶层 `const` 和引用。

如果给变量名加额外括号，就会改用普通表达式的规则。
这时除了类型，还要判断表达式属于左值、将亡值还是纯右值，这称为值类别：

| 写法或表达式类别 | `decltype` 的结果 |
|---|---|
| 未加括号的变量名，如 `total` | 该变量的声明类型 |
| 未加括号的成员访问，如 `object.member` | 该成员的声明类型 |
| 类型为 `T` 的左值表达式 | `T&` |
| 类型为 `T` 的将亡值表达式 | `T&&` |
| 类型为 `T` 的纯右值表达式 | `T` |

`total` 在表达式中是左值，因此 `decltype((total))` 为 `int&`。
下面同时验证类型和“不求值”的行为：

```cpp
// 完整程序；最低标准 C++11。
#include <iostream>
#include <type_traits>

int& increment(int& value)
{
    return ++value;
}

int main()
{
    int total{0};
    const int limit{3};
    int& reference = total;

    static_assert(std::is_same<decltype(total), int>::value, "declared type");
    static_assert(std::is_same<decltype((total)), int&>::value, "lvalue expression");
    static_assert(std::is_same<decltype(limit), const int>::value, "const preserved");
    static_assert(std::is_same<decltype(reference), int&>::value, "reference preserved");
    static_assert(std::is_same<decltype(total + 1), int>::value, "prvalue expression");

    using IncrementResult = decltype(increment(total)); // 编译器只确定返回类型，不执行这个调用。
    static_assert(std::is_same<IncrementResult, int&>::value, "function returns lvalue");
    std::cout << "total = " << total << '\n';
}
```

实际输出：

```text
total = 0
```

编译器会检查 `decltype` 中的表达式是否合法，并确定它的类型，但不会执行它。
这里不会调用 `increment`，也不会递增 `total`。这样的表达式位置称为不求值操作数（unevaluated operand）。

```cpp
// 编译错误：额外括号使 decltype((total)) 得到 int&，与 int 不相同。
// 片段：放在函数体内，需 <type_traits>；最低标准 C++11。
int total{0};
static_assert(std::is_same<decltype((total)), int>::value, "must be int");
```

### 版本与依赖

| 写法 | 引入版本 | 依赖 |
|---|---|---|
| `static_assert(condition, "message")` | C++11 | 语言关键字，无需头文件 |
| `decltype(expression)` | C++11 | 语言关键字，无需头文件 |
| `std::is_same<T, U>::value` | C++11 | `<type_traits>` |
| `static_assert(condition)` | C++17 | 语言关键字，无需头文件 |
| `std::is_same_v<T, U>` | C++17 | `<type_traits>` |

这些核心规则的版本与正式示例的 `import std;` 入口分开判断。
标准库模块入口需要 C++23，不表示这条类型断言也到 C++23 才可用。

### 普通 `auto`、`decltype` 与 `decltype(auto)` 的对照

写成 `auto value = expression` 时，通常会得到一个新的值对象，推导类型时去掉引用和顶层 `const`。
`decltype` 对未加括号的变量名则保留声明类型。
C++14 的 `decltype(auto)` 用初值表达式按 `decltype` 规则确定类型，所以可能得到值，也可能得到引用。

```cpp
// 完整程序；最低标准 C++14。
#include <iostream>
#include <type_traits>
#include <utility>

int main()
{
    int x{10};
    int& ref = x;
    auto copied = ref;          // int，保存一个独立副本。
    decltype(ref) bound = ref;  // int&，直接引用 x。
    decltype(auto) value = x;   // 按 decltype(x) 推导为 int，创建新的整数对象。
    decltype(auto) alias = (x); // 按 decltype((x)) 推导为 int&，引用原来的 x。

    static_assert(std::is_same<decltype(copied), int>::value, "auto copies value");
    static_assert(std::is_same<decltype(bound), int&>::value, "reference preserved");
    static_assert(std::is_same<decltype(value), int>::value, "unparenthesized name");
    static_assert(std::is_same<decltype(alias), int&>::value, "lvalue expression");
    static_assert(std::is_same<decltype(std::move(x)), int&&>::value, "xvalue expression");
    static_assert(std::is_same<int, signed int>::value, "same type");
    static_assert(!std::is_same<int, double>::value, "different types");

    bound = 20;
    std::cout << x << ' ' << copied << ' ' << value << '\n';
    alias = 30;
    std::cout << x << '\n';
}
```

实际输出：

```text
20 10 10
30
```

使用 `decltype(auto)` 时，`x` 推导为 `int`，`(x)` 推导为 `int&`；后者声明的是引用。
所以这两种写法不能直接互换。
这里的 `std::move(x)` 只用于分析类型，没有执行移动操作。

## 5. C++ 的字符串参数是传值还是传引用，应该怎样选择？

**引用位置：**正文 [§1.3 函数](01-the-basics.md#13-函数functions) 的字符串重载，
以及 [01_03_function_signatures_and_overloads.cpp](../examples/01_basics/01_03_function_signatures_and_overloads.cpp) 中的声明和 `print("Barcelona")` 调用：

```cpp
// 声明片段：需 <string>；最低标准 C++98。
void print(std::string value);
```

正文 §1.3 对应原书第 4–5 页、PDF 第 17–18 页。
原书使用 `void print(string)` 展示重载，字符串参数按值接收。
下面的引用、字符指针与视图示例是独立补充，保留原例以便比较。
引用传参还可对照正文 [§1.7](01-the-basics.md#17-指针数组与引用pointers-arrays-and-references)，原书第 12–13 页、PDF 第 25–26 页。

**规则参考：**[函数参数](https://en.cppreference.com/w/cpp/language/function.html)、
[`std::basic_string`](https://en.cppreference.com/w/cpp/string/basic_string.html)、
[`std::basic_string_view`](https://en.cppreference.com/w/cpp/string/basic_string_view.html)。

### 由参数声明决定，不由字符串类型自动决定

`std::string` 用来保存字符序列，并负责管理所需内存。
它可以按值传递，也可以按引用传递；没有 `&` 的普通对象参数就是传值。

| 参数声明 | 传递方式 | 对调用方字符串的影响 |
|---|---|---|
| `std::string text` | 创建独立的字符串参数对象 | 修改参数不修改原字符串 |
| `const std::string text` | 仍然传值，参数自身不可修改 | 不修改原字符串 |
| `std::string& text` | 引用调用方的字符串 | 可以修改原字符串 |
| `const std::string& text` | 通过只读引用访问字符串 | 不能通过该引用修改原字符串 |

`&` 表示引用，`const` 限制修改。
只写 `const` 不会把传值改为传引用。

### 传值修改副本，传引用修改原对象

```cpp
// 完整程序；最低标准 C++98。
#include <iostream>
#include <string>

void by_value(std::string text)
{
    text += '!'; // 修改参数自己的字符串。
}

void by_reference(std::string& text)
{
    text += '!'; // 修改调用方的字符串。
}

int main()
{
    std::string text = "cpp";
    by_value(text);
    std::cout << "after value = " << text << '\n';
    by_reference(text);
    std::cout << "after reference = " << text << '\n';
}
```

实际输出：

```text
after value = cpp
after reference = cpp!
```

传入已有的 `std::string` 左值时，会复制构造一个独立的字符串参数。
参数自己管理内容，但是否分配堆内存、分配几次，由实现决定。
传入临时对象或可移动的值时，则可以直接构造或移动参数，不一定复制字符。
C++11 引入移动操作，C++17 的同类型纯右值直接构造规则见前面的初始化评注。

### 只读 `std::string` 可以使用常量引用

```cpp
// 函数片段：提供头文件后可编译；最低标准 C++98。
#include <iostream>
#include <string>

void print_reference(const std::string& text)
{
    std::cout << text << '\n';
}
```

传入已有的 `std::string` 时，引用直接绑定它，不复制字符串。
`const` 表示函数不能通过这个参数修改字符串内容。

```cpp
// 编译错误：不能通过 const std::string& 调用修改字符串的操作。
// 函数片段：需 <string>；最低标准 C++98。
void modify(const std::string& text)
{
    text += '!';
}
```

常量引用也能绑定临时 `std::string`。
调用 `print_reference("Barcelona")` 时，先从字符数组构造临时字符串，再把引用绑定到它。
临时字符串在该调用期间有效，通常在包含调用的完整表达式结束时销毁。
所以，常量引用可以避免复制已有字符串；传入字面量等其他类型时，仍可能先构造临时字符串。

普通的非常量左值引用则不能这样接收临时字符串：

```cpp
// 编译错误：字符串字面量转换出的临时 std::string 不能绑定到 std::string&。
// 片段：modify 的声明放在命名空间作用域，调用放在函数体内；需 <string>。
void modify(std::string& text);
modify("Barcelona");
```

原例的 `print(std::string value)` 同样从 `"Barcelona"` 构造字符串参数。
函数签名仍是传值；调用处写的是字面量，不会使它自动变成引用参数。

### C++17 的 `std::string_view`：视图传值，字符不复制

只读取一段字符串内容，同时希望接受 `std::string`、字符串字面量和字符缓冲区时，
可以使用 `std::string_view`。
它只记录要读取的字符范围，使用已有字符，不负责释放它们。
按值复制视图时，不会复制字符内容。

```cpp
// 完整程序；最低标准 C++17。
#include <iostream>
#include <string>
#include <string_view>

void print_view(std::string_view text)
{
    std::cout << text << '\n';
}

int main()
{
    std::string text = "cpp";
    print_view(text);
    print_view("Barcelona");

    const char letters[]{'a', 'b', 'c'}; // 没有结尾的 '\0'。
    print_view(std::string_view{letters, 3});
}
```

实际输出：

```text
cpp
Barcelona
abc
```

`print_view` 的参数仍然是传值，传递的是视图对象。
视图记录范围长度，所以字符范围不必以 `\0` 结尾。
用指针和长度创建视图时，调用方必须保证这一段字符都可访问。

使用视图时，原字符必须一直有效。
不要返回指向局部 `std::string` 的视图；局部字符串销毁后，视图就不能再读取。
字符串的某些修改也会使原缓冲区失效，旧视图随后不能继续使用。
按值传递 `string_view` 不会延长原字符串的生命周期。
它的 `data()` 不保证末尾有 `\0`，传给 C 字符串接口前必须检查该接口的要求。

### 字符指针参数也是传值，但不复制字符数组

`const char* text` 接收一个指针值，通常用于以 `\0` 结尾的 C 风格字符串接口。
它不复制整个字符数组；函数拿到的指针与调用方的指针指向相同字符。

```cpp
// 完整程序；最低标准 C++98。
#include <iostream>

void redirect(const char* text)
{
    text = "changed"; // 只让函数内的指针改为指向另一个字符串。
    std::cout << "inside = " << text << '\n';
}

int main()
{
    const char* text = "cpp";
    redirect(text);
    std::cout << "outside = " << text << '\n';
}
```

实际输出：

```text
inside = changed
outside = cpp
```

`const char*` 的 `const` 限制通过指针修改字符，指针参数本身仍可重新赋值。
若接收 `char*` 并传入可修改的字符数组，函数可以通过指针修改数组中的字符。
这时函数通过指针修改了原数组，但参数本身仍是按值传入的指针。

字符串字面量是字符数组，通常转换为指向首字符的 `const char*`；它本身不是 `std::string`。
修改字符串字面量属于未定义行为，不能用强制转换去掉 `const` 后写入。

### 根据函数任务选择接口

| 函数任务 | 常见参数 | 说明 |
|---|---|---|
| 读取已有 `std::string` | `const std::string&` | 直接引用，不复制已有字符串 |
| 读取不同来源的字符范围 | `std::string_view` | C++17；只访问原字符，不负责释放，使用时原字符必须有效 |
| 修改调用方的字符串 | `std::string&` | 要求可修改的字符串对象 |
| 需要自己的字符串，或接收后保存内容 | `std::string` | 参数自己管理内容，可通过复制或移动接收 |
| 对接 C 风格字符串接口 | `const char*` | 检查是否以 `\0` 结尾、是否允许空指针，以及字符何时有效 |

`std::string` 的传值及左值引用接口在 C++98 中已支持。
`std::string_view` 从 C++17 起可用；这些版本与正式示例的 C++23 模块入口分别判断。

## 6. `std::boolalpha` 为什么让布尔值显示为 `true` 和 `false`？

**引用位置：**正文 [§1.4 类型、变量与算术](01-the-basics.md#14-类型变量与算术types-variables-and-arithmetic) 的布尔输出，
以及 [01_04_fundamental_types_and_literals.cpp](../examples/01_basics/01_04_fundamental_types_and_literals.cpp) 中的 `std::cout << std::boolalpha << ready`。
正文该节对应原书第 5–7 页、PDF 第 18–20 页；这里评论教程的输出补充。

**规则参考：**[`std::boolalpha` 与 `std::noboolalpha`](https://en.cppreference.com/w/cpp/io/manip/boolalpha.html)。

`std::boolalpha` 让当前流按文字输出布尔值。
使用默认的经典区域设置（locale）时，显示为 `true` 和 `false`；未启用时通常显示为 `1` 和 `0`。
这种用于设置流格式的工具称为流操纵器（stream manipulator）。

```cpp
// 完整程序；最低标准 C++98。
#include <iostream>

int main()
{
    std::cout << true << ' ' << false << '\n';
    std::cout << std::boolalpha << true << ' ' << false << '\n';
    std::cout << (3 > 2) << '\n';
    std::cout << std::noboolalpha << true << ' ' << false << '\n';
}
```

实际输出：

```text
1 0
true false
true
1 0
```

`std::boolalpha` 本身不输出字符，只改变这个流后续怎样显示布尔值。
换行不会恢复原设置；要恢复数字形式，可以使用 `std::noboolalpha`。
这个设置不会把整数、字符串等其他类型变成布尔文本，也不影响其他流。
具体文字由流的 locale 决定，不保证所有区域设置都使用英语拼写。

## 7. `#include <cassert>` 按什么顺序查找，怎样查询标准库头文件目录？

**引用位置：**正文 [§1.1 引言](01-the-basics.md#11-引言introduction) 的运行补充，
以及 [01_01_procedural_array_sum.cpp](../examples/01_basics/01_01_procedural_array_sum.cpp) 中 `#include <cassert>` 上方的评注。
正文该节对应原书第 1–2 页、PDF 第 14–15 页；本问题补充工具链的实际查找行为。

**规则参考：**[include 指令](https://en.cppreference.com/w/cpp/preprocessor/include.html)、
[Clang 驱动参数](https://clang.llvm.org/docs/ClangCommandLineReference.html)。

### 文件名与目录列表

`cassert` 是标准库头文件名，不需要 `.h` 后缀。
预处理器按配置顺序，到各个普通头文件目录中查找 `cassert`，通常使用第一个找到的文件。
它只尝试相应路径，不会逐个扫描目录下的全部子目录。

C++ 标准把具体搜索方式交给实现。
对常见的 GCC、Clang，下面是不含特殊配置时的简化顺序：

| 顺序 | `#include "file.hpp"` | `#include <file.hpp>` |
|---|---|---|
| 1 | 包含这条指令的文件所在目录 | 普通 `-I` 目录 |
| 2 | `-iquote` 指定的目录 | 用户指定的 `-isystem` 目录 |
| 3 | 再按尖括号形式的路径搜索 | 工具链默认的标准库与系统头文件目录 |

双引号优先搜索的是包含指令的源文件或头文件所在目录，不一定是编译命令的工作目录。
尖括号也会搜索 `-I` 指定的项目目录。
多个普通 `-I` 目录通常按参数出现的顺序搜索，但不同类别的目录有自己的优先级。
还可有 `-idirafter`、环境变量、SDK 和 macOS framework 等配置；具体结果以实际编译命令为准。

### 谁规定和执行搜索

使用 Clang 时，`clang++` 根据安装位置、所用标准库、SDK 和编译选项，准备头文件目录列表。
随后预处理器按 Clang 的规则处理 `#include`。
CMake 可以生成 `-I`、`-isystem` 等参数，但查找文件的是编译器。

### 查询实际目录

```bash
clang++ -E -x c++ -v /dev/null
```

| 参数 | 作用 |
|---|---|
| `-E` | 只执行预处理 |
| `-x c++` | 按 C++ 处理输入 |
| `-v` | 输出详细配置，包括搜索路径 |
| `/dev/null` | 在当前 macOS 环境提供空输入 |

查看输出中 `#include <...> search starts here:` 与 `End of search list.` 之间的目录。
libc++ 的头文件目录通常以 `include/c++/v1` 结尾，列表中还会有其他系统头文件目录。

本项目第三版使用 Homebrew LLVM 20，应查询同一个编译器：

```bash
/opt/homebrew/opt/llvm@20/bin/clang++ -E -x c++ -v /dev/null
```

本机 LLVM 20 输出中的标准库目录为：

```text
/opt/homebrew/Cellar/llvm@20/20.1.8/bin/../include/c++/v1
```

这是当前安装的实际结果，不是跨系统固定路径。
查询某次构建时，保留它使用的 `-I`、`-isystem`、SDK 等选项。

### 查询一个头文件最终来自哪里

把下面的补充程序保存为 `probe.cpp`：

```cpp
// 完整补充程序：probe.cpp；最低标准 C++98。
#include <cassert>

int main()
{
    assert(1 + 2 == 3);
}
```

```bash
/opt/homebrew/opt/llvm@20/bin/clang++ -H -fsyntax-only probe.cpp
```

`-H` 显示实际包含了哪些头文件，以及它们又包含了哪些文件；`-fsyntax-only` 只检查语法，不生成可执行程序。
本机查到的 `cassert` 位于：

```text
/opt/homebrew/Cellar/llvm@20/20.1.8/include/c++/v1/cassert
```

头文件搜索目录与库文件的链接目录是两类配置；`-I` 不等于 `-L`。

## 8. `import std;` 怎样找到标准库模块，自定义模块又怎样查找？

**引用位置：**正文 [§1.1](01-the-basics.md#11-引言introduction) 的 `import std;`，
以及 [§3.2.2 模块](03-modularity.md#322-模块modules) 和 [附录 A](20-module-std.md) 的模块构建说明。
标准库接口构建见 [CMakeLists.txt](../CMakeLists.txt)，自定义模块见
[tour_samples.cppm](../examples/03_modularity/named_module/tour_samples.cppm) 与 [user.cpp](../examples/03_modularity/named_module/user.cpp)。
本问题说明当前项目使用 Clang 时怎样查找模块；这些编译选项由 Clang 提供，不是 C++ 标准规定的通用命令。

**规则参考：**[Clang 标准 C++ 模块](https://clang.llvm.org/docs/StandardCPlusPlusModules.html)。

### 模块名对应编译好的接口

导入模块时，当前 Clang 通常要读取事先编译好的接口文件；这称为 BMI（Built Module Interface），文件后缀常为 `.pcm`。
具名模块（named module）从 C++20 起可用，标准库模块 `std` 从 C++23 起标准化。
模块名需要由模块声明指定，既不是头文件名，也不会按目录层级自动确定。

```cpp
// 完整补充程序：std_user.cpp；最低标准 C++23，需要配置已有的标准库 BMI。
import std;

int main()
{
    std::cout << "std module" << '\n';
}
```

实际输出：

```text
std module
```

本项目明确指定官方模块源码：

```text
/opt/homebrew/opt/llvm@20/share/libc++/v1/std.cppm
```

该文件声明 `export module std;`。
CMake 先把它编译为 `build/modules/std.pcm`，再告诉编译器：使用 `std` 的源码应读取这个文件。
下面是关键参数，以第三版目录为相对路径起点，完整工具链选项见附录 A：

```text
-fmodule-file=std=build/modules/std.pcm
```

它明确指定“模块 `std` 对应哪个文件”。
另一个方式是指定预构建模块目录，让 Clang 按约定文件名查找：

```text
-fprebuilt-module-path=build/modules
```

在该目录中，`import std;` 对应 `std.pcm`，`import tour_samples;` 对应 `tour_samples.pcm`。
两种方式都要求接口已经构建，单独添加 `-I` 不会把这个目录变成具名模块搜索目录。
当前项目直接指定模块名对应的文件。构建工具会先编译所需模块，再编译使用这些模块的源码。

### 自定义模块使用相同的映射方式

以下是独立补充示例，两个源码文件放在同一演示目录。
模块接口 `my_math.cppm`：

```cpp
// 模块接口：my_math.cppm；最低标准 C++20。
export module my_math;

export int add(int a, int b)
{
    return a + b;
}
```

使用者 `main.cpp`：

```cpp
// 模块使用者：main.cpp；最低标准 C++20。
#include <iostream>
import my_math;

int main()
{
    std::cout << add(1, 2) << '\n';
}
```

在演示目录执行：

```bash
module_cxx=/opt/homebrew/opt/llvm@20/bin/clang++
mkdir -p build

# 生成接口，供编译 main.cpp 时读取。
"$module_cxx" -std=c++20 --precompile my_math.cppm -o build/my_math.pcm

# 生成模块目标文件，提供 add 的机器码。
"$module_cxx" -std=c++20 -c build/my_math.pcm -o build/my_math.o

# 显式指定模块映射，并链接目标文件。
"$module_cxx" -std=c++20 -fmodule-file=my_math=build/my_math.pcm \
  main.cpp build/my_math.o -o build/demo
./build/demo
```

实际输出：

```text
3
```

最后的编译命令也可以改为按目录搜索：

```bash
"$module_cxx" -std=c++20 -fprebuilt-module-path=build \
  main.cpp build/my_math.o -o build/demo
./build/demo
```

这样会按模块名找到 `build/my_math.pcm`；链接时仍要提供目标文件。

### 接口查找与库文件链接分别配置

| 文件或对象 | 用途 | 当前 Clang 的相关配置 |
|---|---|---|
| `.hpp`、`cassert` 等头文件 | `#include` 时读取 | `-I`、`-isystem` 等 |
| `.pcm` 模块接口 | `import` 时读取声明与类型信息 | `-fmodule-file`、`-fprebuilt-module-path` |
| `.o`、`.a`、共享库 | 链接需要的机器码 | 直接传文件，或使用 `-L`、`-l` 等 |

只有 `mylib.hpp` 或 `libmylib.a`，不会自动形成名为 `mylib` 的模块。
库需要提供对应的具名模块接口，才能按这种方式使用 `import mylib;`。
读取 BMI 的编译器版本、目标平台和相关选项必须与 BMI 兼容，所以通常用当前工具链生成它。
模块中如果有需要链接的函数等定义，还要提供对应的目标文件或库；本项目也会链接标准库模块的 `std.o` 和 libc++。
`import std;` 不提供宏，因此使用 `assert` 仍要包含 `<cassert>`。

## 9. `import my_math;`、`my_math::add` 和 `using namespace my_math;` 有什么关系？

**引用位置：**前一评注的 `my_math` 补充示例，以及正文 [§3.3 命名空间](03-modularity.md#33-命名空间namespaces)。
项目中 [tour_samples.cppm](../examples/03_modularity/named_module/tour_samples.cppm) 直接导出全局名字，
而 [tour_facilities.cppm](../examples/20_standard_library_modules/tour_facilities.cppm) 的模块名为 `tour_facilities`，导出的命名空间名为 `tour`。
从这些声明可以看出，模块名和命名空间名要分别指定。

**规则参考：**[模块](https://en.cppreference.com/w/cpp/language/modules.html)、
[命名空间与 using 指令](https://en.cppreference.com/w/cpp/language/namespace.html)。

### 模块不会自动建立同名命名空间

前例的 `add` 定义在全局命名空间中。
`export module my_math;` 指定模块名；函数前的 `export` 让使用该模块的源码能够看到函数声明。
因为 `add` 在全局命名空间，导入后可以直接写 `add(1, 2)`，无需加模块名。

```cpp
// 编译错误：前例模块只导出全局 add，没有声明 my_math 命名空间。
// 使用前例的 my_math.pcm 编译此使用者；最低标准 C++20。
import my_math;

int main()
{
    return my_math::add(1, 2);
}
```

写 `my_math::add` 时，`my_math` 必须是能包含 `add` 的作用域名，例如命名空间名。
只声明一个同名模块，不会得到这个命名空间。

### 要使用限定名，显式定义命名空间

用下面的模块接口替换前例 `my_math.cppm`，再按前例步骤重新生成 BMI 和目标文件：

```cpp
// 模块接口：my_math.cppm，命名空间版本；最低标准 C++20。
export module my_math;

export namespace my_math {
    int add(int a, int b)
    {
        return a + b;
    }
}
```

使用模块的源码可以写完整的 `my_math::add`，也可以在函数内加入 `using namespace`，随后直接写 `add`：

```cpp
// 模块使用者：main.cpp，命名空间版本；最低标准 C++20。
#include <iostream>
import my_math;

int main()
{
    std::cout << my_math::add(1, 2) << '\n';
    using namespace my_math;
    std::cout << add(1, 2) << '\n';
}
```

实际输出：

```text
3
3
```

### 导入与名字查找可以配合，但各自独立

| 写法 | 名称指什么 | 作用 |
|---|---|---|
| `import my_math;` | 模块名 | 让该模块导出的声明可见 |
| `my_math::add` | 命名空间与其中的函数名 | 明确从 `my_math` 命名空间中查找 `add`，这种写法称为限定名 |
| `using namespace my_math;` | 命名空间名 | 在适用的代码位置，查找不带前缀的名字时，也考虑这个命名空间中的名字 |

`using namespace` 不改变函数原本所属的命名空间，也不负责导入模块。
它要求命名空间已声明，声明可以来自 `import`、`#include` 或当前代码。

```cpp
// 编译错误：my_math 命名空间尚未声明，using namespace 不会自动导入模块。
// 声明片段：单独编译，不包含其他声明；最低标准 C++98。
using namespace my_math;
```

模块名和命名空间名可以相同，也可以不同。
例如项目中的 `import tour_facilities;` 对应 `tour::array`、`tour::cout` 等名字。
同样，`import std;` 让模块导出的声明可用，`using namespace std;` 让不带前缀的名字查找也考虑 `std`。
导入模块不会自动加入 `using namespace`；写出 `std::` 可以直接看出名字来自标准库。

---

**验证记录（2026-12-07）：**普通示例使用 Apple Clang 21.0.0，模块示例使用 Homebrew Clang 20.1.8，启用
`-Wall -Wextra -Wpedantic -Wshadow`；有效代码同时启用 `-Werror`。
完整程序按 C++23 及所标最低标准编译运行，输出与本页一致；模块接口和使用者按依赖顺序构建。
代码片段补齐所述上下文后验证，声明片段只检查语法；编译错误逐项核对拒绝原因。
另核对数组参数调整、聚合圆括号的版本限制等 6 项规则。
头文件目录查询、`-H` 来源查询，以及标准库和自定义模块的显式映射、目录搜索均实际验证。
未定义行为示例只检查语法，不执行。输出对应本页补充程序，不冒充原书输出。
