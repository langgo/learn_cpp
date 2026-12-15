# C++ 函数声明尾部：完整参考与边界

先阅读[入门讲解](function-suffixes.md)，本页按语法分类保留完整规则、组合和边界，适合按问题查阅。

函数参数列表之后可以出现多种语法：对象限定、异常规范、返回类型、约束和虚函数检查等。
它们不是同一种“修饰符”，不能任意排列，也不都适用于普通函数。

本文是独立专题。默认按 C++23 验证，各程序标明最低标准。
示例中的函数分别独立编译；标为声明或错误的片段按所述上下文检查。

## 1. 先看位置与顺序

| 尾部语法 | 名称与作用 | 适用范围 |
|---|---|---|
| `const`、`volatile` | cv 限定符，约束隐式对象参数 | 普通非静态、隐式对象成员函数 |
| `&`、`&&` | 引用限定符，按对象表达式的值类别约束调用 | 同上 |
| `noexcept`、`noexcept(条件)` | 异常规范，约束异常是否能逃出函数 | 普通函数和成员函数等 |
| `-> T` | 尾置返回类型 | 以 auto 开头的相应函数声明 |
| `requires 约束` | 尾部约束子句 | 满足规则的模板化函数；不能用于虚函数 |
| `override` | 要求确实覆盖基类虚函数 | 类内的成员声明或定义 |
| `final` | 禁止进一步覆盖这个虚函数 | 类内的虚成员声明或定义 |
| `= 0` | 纯虚说明符 | 虚成员函数 |
| `= default` | 显式请求默认定义 | 合适的特殊成员函数，以及 C++20 默认比较 |
| `= delete` | 删除定义，禁止相应调用 | 函数的一般声明规则 |
| `[[属性]]` | 各属性有自己的适用位置 | 不能把任意属性都放在尾部 |

常见普通成员函数的相对顺序：

```text
auto 名称(参数)
    const/volatile
    & 或 &&
    noexcept 或 noexcept(条件)
    -> 返回类型
    requires 约束
    { 函数体 }
```

常见虚成员函数的相对顺序：

```text
auto 名称(参数)
    const/volatile
    & 或 &&
    noexcept 或 noexcept(条件)
    -> 返回类型
    override final
    { 函数体 } 或 = 0;
```

这些是位置说明，各项可省略，并非所有组合都有意义。
第二种不加 requires，因为虚函数不能带这样的约束。
不用尾置返回类型时，把返回类型写在名称之前。
const、volatile 可以一起使用；一个函数至多选择一个引用限定符。
override 与 final 两者的顺序可以互换，通常写成 `override final`。

### 一个完整组合

```cpp
// 完整程序；最低标准 C++17（nodiscard）。
#include <iostream>

struct Reader {
    [[nodiscard]] virtual auto read() const & noexcept -> int = 0;
    virtual ~Reader() = default;
};

struct FixedReader : Reader {
    [[nodiscard]] auto read() const & noexcept -> int override final
    {
        return 7;
    }
};

int main()
{
    FixedReader reader;
    const Reader& view = reader;
    std::cout << view.read() << '\n';
}
```

实际输出：

```text
7
```

read 既是 const 成员函数，又有引用资格和不抛出规范。
它按值返回 int；override 检查覆盖关系，final 禁止进一步覆盖。
基类的 `= 0` 表示纯虚接口，不表示返回整数零。

## 2. const：限定对象访问，不限定返回值

末尾 const 声明一个 const 成员函数。
概念上，函数体中的 this 指向 const 对象，不能通过它修改普通成员。
有普通和 const 两个重载时，普通对象通常选择普通重载，const 对象使用 const 重载。

返回类型中的 const 与末尾 const 是两件事：

| 声明 | 含义 |
|---|---|
| `int read() const` | 函数可用于 const 对象，返回一个 int 值 |
| `const int& read()` | 返回只读引用，但函数自身仍是非 const 成员 |
| `const int& read() const` | 函数可用于 const 对象，并返回只读引用 |
| `auto read() const -> const int&` | 上一行的尾置返回类型写法 |

不要把箭头后返回类型的 const 当作成员函数的 const。
例如 `auto read() -> const int&` 仍然不是 const 成员函数。

实际接口可对照 [samples.hpp](../a-tour-of-cpp-3rd-edition/examples/03_modularity/header_units/samples.hpp)。
其中 `operator[]` 的 const 与非 const 版本分别返回只读和可写引用。

### const 不等于完全没有副作用

mutable 成员可在 const 成员函数中修改。
const 也不自动冻结指针所指对象或全局状态。

```cpp
// 完整程序；最低标准 C++11。
#include <cstddef>
#include <iostream>

class Counter {
public:
    int read() const
    {
        ++reads_;
        return value_;
    }
    std::size_t reads() const noexcept { return reads_; }

private:
    int value_{7};
    mutable std::size_t reads_{0};
};

int main()
{
    const Counter counter;
    const int first{counter.read()};
    const int second{counter.read()};
    std::cout << first << ' ' << second << ", reads = " << counter.reads() << '\n';
}
```

实际输出：

```text
7 7, reads = 2
```

这里 mutable 是数据成员的声明说明符，不是函数尾部语法。
const 成员函数可用于只读接口，但不保证无副作用或线程安全。

## 3. volatile：允许通过 volatile 对象调用

volatile 与 const 都是 cv 限定符，可以组合成 `const volatile`。
普通对象可以按规则增加这些限定，volatile 对象不能直接调用缺少相应资格的普通成员函数。

```cpp
// 完整程序；最低标准 C++11。
#include <iostream>

struct Register {
    int value{7};
    int read() const volatile noexcept { return value; }
};

int main()
{
    volatile Register device;
    std::cout << device.read() << '\n';
}
```

实际输出：

```text
7
```

volatile 常见于与外部可变存储或硬件相关的代码，实际效果需要结合实现与平台。
它不提供线程同步，也不保证原子性；并发控制应使用相应锁或原子类型。
C++20 起，一些 volatile 运算和按值限定形式被弃用，不能据此把所有 volatile 用法都判为错误。

## 4. &、&&：限定调用对象的表达式类别

尾部 `&`、`&&` 是引用限定符（ref-qualifier），不是返回引用。
下表暂不考虑 volatile，只说明 const 与表达式类别；完整调用仍需匹配相应 cv 资格。

| 声明形式 | 对象调用条件 |
|---|---|
| `read()` | 无引用限定，普通成员也可能通过右值调用 |
| `read() &` | 非 const 左值对象 |
| `read() &&` | 非 const 右值对象 |
| `read() const &` | 只读左值引用可绑定的对象，也可以是右值 |
| `read() const &&` | 可绑定到相应 const 右值引用的对象 |

不能笼统地说“所有末尾 & 的函数都禁止临时对象”。
`const &` 的对象参数可以绑定右值，这是引用绑定规则的一部分。

### 左值借用内部对象，右值返回独立值

```cpp
// 完整程序；最低标准 C++11。
#include <iostream>
#include <string>
#include <utility>

class Buffer {
public:
    explicit Buffer(std::string text) : text_{std::move(text)} {}
    std::string& value() & noexcept { return text_; }
    const std::string& value() const & noexcept { return text_; }
    std::string value() && { return std::move(text_); }
    std::string value() const && = delete;

private:
    std::string text_;
};

int main()
{
    Buffer buffer{"left"};
    const Buffer& read_only = buffer;
    std::cout << buffer.value() << ' ' << read_only.value() << '\n';
    std::string owned = Buffer{"temporary"}.value();
    std::cout << owned << '\n';

    Buffer&& named = Buffer{"named"};
    named.value() = "changed";
    std::cout << named.value() << '\n';
}
```

实际输出：

```text
left left
temporary
changed
```

`named` 的声明类型是右值引用，但变量名表达式本身是左值，调用 value 的 `&` 版本。
`std::move(named)` 才把这个表达式转换为右值，选择 `&&` 版本。
std::move 本身不搬运数据，实际操作取决于之后选择的函数或构造函数。

### 明确禁止从右值取得借用

```cpp
// 编译错误：右值调用选中被删除的 const && 重载。
// 完整错误示例；最低标准 C++11。
#include <string>

struct View {
    std::string text{"demo"};
    const std::string& read() const & { return text; }
    const std::string& read() const && = delete;
};

int main()
{
    (void)View{}.read();
}
```

删除的重载仍参与选择，选中它就产生编译错误。
引用限定符检查的是表达式类别，不是完整生命周期。
即使通过左值取得引用，也必须保证原对象在引用使用期间仍然存活。

## 5. noexcept：约束异常能否逃出函数

| 写法 | 含义 |
|---|---|
| 无异常规范 | 普通函数通常允许异常传播 |
| `noexcept`、`noexcept(true)` | 异常不能逃出函数边界 |
| `noexcept(false)` | 允许异常传播 |
| `noexcept(常量条件)` | 由编译期条件决定 |

异常逃出 noexcept 函数会调用 std::terminate，调用方的普通 catch 不能恢复。
函数内部仍可捕获并处理异常，不要求函数体中完全没有 throw。
详细传播行为见 [异常处理专题](exception-handling.md)。

### noexcept 规范与 noexcept 运算符

`noexcept(表达式)` 还可以作为运算符，检查表达式是否被认为可能抛异常。
它不执行表达式，结果是编译期 bool。

```cpp
// 完整程序；最低标准 C++11。
#include <iostream>
#include <utility>

void stable() noexcept {}
void possible() {}

template<class T>
void swap_values(T& left, T& right) noexcept(noexcept(std::swap(left, right)))
{
    std::swap(left, right);
}

int main()
{
    static_assert(noexcept(stable()), "non-throwing declaration");
    static_assert(!noexcept(possible()), "potentially throwing declaration");
    int left{1};
    int right{2};
    static_assert(noexcept(swap_values(left, right)), "int swap is non-throwing");
    swap_values(left, right);
    std::cout << left << ' ' << right << '\n';
}
```

实际输出：

```text
2 1
```

外层 noexcept 声明函数的异常规范，内层 noexcept 运算符检查 std::swap 的调用表达式。
possible 的函数体虽然为空，但没有不抛出规范，所以运算符检查仍为 false。
模板的条件规范应与实际调用一致；这个例子的检查和函数体都使用 std::swap。

### noexcept 不能单独区分重载

```cpp
// 编译错误：同一函数的两次声明具有不一致的异常规范。
// 声明片段：放在命名空间作用域；最低标准 C++11。
void work() noexcept;
void work();
```

不能为了提供两种实现而只改变 noexcept。
判断声明合法与否还需检查函数实现，例如有范围检查并可能抛异常的 at 不应盲目加 noexcept。
项目 [samples.cpp](../a-tour-of-cpp-3rd-edition/examples/03_modularity/header_units/samples.cpp) 的下标调用 array::at，因而没有这种不抛出承诺。

## 6. noexcept 与函数类型、成员函数指针

C++17 起，不抛出与可抛出的函数类型能够在类型系统中区分。
不抛出的函数指针可以转换为相应可抛出的指针，反向转换不成立。
这与“能否只凭 noexcept 重载”是不同问题。

```cpp
// 完整程序；最低标准 C++17。
#include <iostream>
#include <type_traits>

int stable() noexcept { return 7; }
using NoThrow = int (*)() noexcept;
using MayThrow = int (*)();

struct Reader {
    int read() const & noexcept { return 9; }
};
using Getter = int (Reader::*)() const & noexcept;

int main()
{
    static_assert(std::is_convertible<NoThrow, MayThrow>::value, "can relax promise");
    static_assert(!std::is_convertible<MayThrow, NoThrow>::value, "cannot strengthen promise");
    static_assert(std::is_same<decltype(&Reader::read), Getter>::value, "member qualifiers");
    NoThrow strict = &stable;
    MayThrow relaxed = strict;
    Getter member = &Reader::read;
    Reader reader;
    std::cout << relaxed() << ' ' << (reader.*member)() << '\n';
}
```

实际输出：

```text
7 9
```

成员函数指针类型中的 const、& 和 noexcept 要与目标成员相匹配。
noexcept 不自动提高执行速度；它首先是异常传播契约，也能影响泛型代码选择移动或复制的策略。

## 7. override 与 final：检查虚函数关系

override 要求成员确实覆盖某个基类虚函数。
没有 override 时，符合规则的函数仍然会覆盖；关键字增加的是编译检查。
它不能把一个无对应基类虚函数的普通成员自动变成覆盖函数。

| 覆盖相关项目 | 要求 |
|---|---|
| 名称与参数类型 | 满足覆盖规则 |
| 对象 cv 与引用资格 | 与被覆盖函数匹配 |
| 返回类型 | 相同，或满足类指针/引用的协变规则 |
| 异常规范 | 不能比基类更宽松 |
| 默认参数 | 不参与覆盖关系判断，按调用处的静态声明处理 |

返回类型协变只允许符合条件的类指针或引用，不表示可以任意把 int 改为 double。
private 虚函数也可以被覆盖，覆盖关系与基类成员能否直接按名字访问不是一回事。

### const 不匹配，不是同一个覆盖函数

```cpp
// 编译错误：read 缺少末尾 const，没有覆盖基类的 const 虚函数。
// 声明片段：放在命名空间作用域；最低标准 C++11。
struct Base {
    virtual void read() const;
};
struct Derived : Base {
    void read() override;
};
```

把基类的 `&` 改成派生类的 `&&` 也不能构成相应覆盖。
不写 override 可能只是引入一个同名函数并隐藏基类名字，因此派生实现通常应写 override。

### 不得放宽异常规范

```cpp
// 编译错误：基类不允许异常逃出，派生覆盖却允许异常传播。
// 声明片段：放在命名空间作用域；最低标准 C++11。
struct Base {
    virtual void read() noexcept;
};
struct Derived : Base {
    void read() override;
};
```

反过来，基类允许抛出，派生函数加强为 noexcept 是允许的。

### final 禁止进一步覆盖

```cpp
// 编译错误：不能覆盖被 final 标记的虚函数。
// 声明片段：放在命名空间作用域；最低标准 C++11。
struct Base {
    virtual void read() final;
};
struct Derived : Base {
    void read() override;
};
```

函数 final 限制这个虚函数，`struct Type final` 则限制整个类不能再作为基类。
二者的标记位置和作用不同。
override、final 是有特定语法位置含义的标识符，不是每种上下文中的普通保留关键字。

## 8. 尾置返回类型与类外定义

`auto read() -> T` 的返回类型是明确写出的 T，不是根据函数体推导。
普通函数体推导的 `auto read() { ... }` 是 C++14 的另一种形式。

```cpp
// 完整程序；最低标准 C++11。
#include <iostream>

class Meter {
public:
    auto read() const & noexcept -> int;

private:
    int value_{7};
};

auto Meter::read() const & noexcept -> int
{
    return value_;
}

int main()
{
    const Meter meter;
    std::cout << meter.read() << '\n';
}
```

实际输出：

```text
7
```

声明和定义的返回类型、cv、引用资格、异常规范和约束等必须符合对应规则。
返回类型前置或尾置的写法可以不同，只要表示同一个类型并满足语法。
override、final 和 virtual 不在类外定义中重复，它们属于类内的相应声明位置。

尾置返回类型写在 cv、引用资格和异常规范之后。
如果使用 `decltype(auto)` 根据返回表达式推导，不再附加这种箭头返回类型：

```cpp
// 编译错误：使用尾置返回类型时，前面应写 auto，而不是 decltype(auto)。
// 声明片段：放在命名空间作用域；最低标准 C++14。
decltype(auto) read() -> int;
```

## 9. requires：编译期约束

requires 子句限制函数的可用条件，不是函数执行时的 if。
它可以出现在函数模板，也可出现在类模板的合适成员上。
普通非模板化函数不能随意加 requires 子句。

```cpp
// 完整程序；最低标准 C++20。
#include <concepts>
#include <iostream>

template<class T>
struct Sample {
    T value{};
    auto read() const & noexcept -> T requires std::integral<T>
    {
        return value;
    }
};

int main()
{
    const Sample<int> sample{7};
    std::cout << sample.read() << '\n';
}
```

实际输出：

```text
7
```

read 要求 T 是整型；它仍然有 const、&、noexcept 和尾置返回类型。
这里整型复制不会抛异常，因而 noexcept 与实现相符。
约束检查类型条件，不替代运行时的下标、长度或数据校验。

### requires 子句与 requires 表达式

可以用 requires 表达式检查操作是否有效，再把它作为子句条件：

```cpp
// 完整程序；最低标准 C++20。
#include <iostream>
#include <string>

template<class T>
auto count_items(const T& value) noexcept(noexcept(value.size())) -> decltype(value.size())
    requires requires { value.size(); }
{
    return value.size();
}

int main()
{
    const std::string text{"abc"};
    static_assert(noexcept(count_items(text)), "string size is non-throwing");
    std::cout << count_items(text) << '\n';
}
```

实际输出：

```text
3
```

第一个 requires 引入约束子句，第二个引入一个返回 bool 的 requires 表达式。
表达式检查操作是否满足语法要求，不在检查时执行 size。
这个例子的返回类型也由 size 的表达式类型确定。

### 虚函数不能带这种约束

```cpp
// 编译错误：虚函数不能具有 requires 子句，即使它位于类模板中。
// 声明片段：放在命名空间作用域；最低标准 C++20。
#include <concepts>
template<class T>
struct Reader {
    virtual int read() requires std::integral<T>;
};
```

所以“const + & + noexcept + -> T + requires”可用于合适的非虚模板化成员，
而“const + & + noexcept + -> T + override final”用于合适的虚函数覆盖。
不能把两组完整拼在一个虚函数上。

## 10. = 0、= default、= delete

三者的含义和适用范围不同，不是函数返回值的赋值。

### = 0：纯虚函数

第 1 节的纯虚 read 要求具体派生类提供实现。
纯虚函数可以有类外定义，但整体仍是纯虚函数。
纯虚析构函数尤其需要提供定义，因为派生对象销毁会调用它：

```cpp
// 完整程序；最低标准 C++11。
#include <iostream>

struct Interface {
    virtual int read() const = 0;
    virtual ~Interface() = 0;
};
Interface::~Interface() = default;

struct Concrete : Interface {
    int read() const override { return 7; }
};

int main()
{
    Concrete object;
    const Interface& view = object;
    std::cout << view.read() << '\n';
}
```

实际输出：

```text
7
```

### = default：请求默认定义

常见于默认、拷贝、移动构造，析构和赋值运算符。
默认定义仍需满足成员与基类的规则，不表示无条件可用。

```cpp
// 完整程序；最低标准 C++11。
#include <iostream>
#include <type_traits>
#include <utility>

class Token {
public:
    Token() = default;
    Token(const Token&) = delete;
    Token& operator=(const Token&) = delete;
    Token(Token&&) noexcept = default;
    Token& operator=(Token&&) noexcept = default;
    int value() const noexcept { return value_; }

private:
    int value_{7};
};

int main()
{
    static_assert(!std::is_copy_constructible<Token>::value, "copy disabled");
    static_assert(std::is_nothrow_move_constructible<Token>::value, "nothrow move");
    Token first;
    Token second{std::move(first)};
    std::cout << second.value() << '\n';
}
```

实际输出：

```text
7
```

默认比较运算符是 C++20 的扩展：

```cpp
// 完整程序；最低标准 C++20。
#include <iostream>

struct Point {
    int x;
    int y;
    bool operator==(const Point&) const = default;
};

int main()
{
    std::cout << std::boolalpha << (Point{1, 2} == Point{1, 2}) << '\n';
}
```

实际输出：

```text
true
```

普通任意函数不能 default：

```cpp
// 编译错误：普通 work 不是允许默认定义的特殊成员或比较函数。
// 声明片段：放在命名空间作用域；最低标准 C++11。
void work() = default;
```

### = delete：选中这个函数就报错

删除函数仍参与重载决议，不是从候选集合中消失。
它可用于一般函数，也可用于禁止特定类型的调用：

```cpp
// 编译错误：double 的精确匹配选中删除函数，不退回 int 转换。
// 完整错误示例；最低标准 C++11。
void consume(int) {}
void consume(double) = delete;

int main()
{
    consume(3.0);
}
```

C++23 中应在首次声明上指定删除定义：

```cpp
// 编译错误：删除定义不是该函数的首次声明。
// 声明片段：放在命名空间作用域；最低标准 C++11。
void work();
void work() = delete;
```

这些结束形式不能在同一个声明中随意叠加。
普通函数体、默认定义、删除定义和纯虚说明各有自己的语法规则。

## 11. 属性：不能把任意 [[...]] 都放在末尾

属性有特定适用对象和位置。
参数列表后面的属性位置可能作用于函数类型，而不是函数实体。
nodiscard 等常见接口属性通常放在整个声明前面：

```cpp
// 完整程序；最低标准 C++17。
#include <iostream>

struct Reader {
    [[nodiscard]] auto read() const & noexcept -> int { return 7; }
};

int main()
{
    Reader reader;
    std::cout << reader.read() << '\n';
}
```

实际输出：

```text
7
```

```cpp
// 编译错误：nodiscard 不能用于这里的函数类型属性位置。
// 声明片段：放在命名空间作用域；最低标准 C++17。
struct Reader {
    int read() const [[nodiscard]];
};
```

`[[nodiscard]]` 提醒不要忽略返回值；`[[deprecated]]` 可标记旧接口。
它们不改变对象 const 资格，也不代替 noexcept。
编译器专有属性另按实现文档使用，不把它们当作通用 C++ 尾部符号。

## 12. lambda 尾部有自己的语法

lambda 的参数列表后还可出现 mutable 等说明符。
这不表示普通成员函数也能写 `read() mutable`。

```cpp
// 完整程序；最低标准 C++11。
#include <iostream>

int main()
{
    int start{1};
    auto next = [start]() mutable noexcept -> int {
        return ++start;
    };
    const int first{next()};
    const int second{next()};
    std::cout << first << ' ' << second << ' ' << start << '\n';
}
```

实际输出：

```text
2 3 1
```

mutable 使按值捕获的副本可在调用中修改，外部 start 仍为 1。
这类 lambda 的调用运算符不再是默认的 const 调用运算符。

| lambda 说明符 | 版本与含义 |
|---|---|
| mutable | C++11；允许修改按值捕获的副本 |
| constexpr | C++17；声明可按规则进行常量求值 |
| consteval | C++20；立即函数调用规则 |
| static | C++23；静态调用运算符，要求无捕获等条件 |

说明符在异常规范、箭头返回类型之前。
constexpr 与 consteval 不能同时使用；static 不能与捕获或 mutable 等不兼容形式组合。
generic lambda 的 requires 子句有自己的前置、尾部约束位置，需要遵守 lambda 语法。

```cpp
// 完整程序；最低标准 C++23。
#include <iostream>

int main()
{
    constexpr auto read = []() static constexpr noexcept -> int { return 7; };
    static_assert(read() == 7, "constant call");
    std::cout << read() << '\n';
}
```

实际输出：

```text
7
```

普通函数的 static、constexpr、consteval 是声明前缀，不能照抄 lambda 的尾部写法。

## 13. C++23 显式对象参数：另一种对象限定方式

C++23 可以把对象参数明确写出来。
这类成员函数不再用末尾 const、volatile 或引用限定符描述隐式对象参数，也没有隐式 this。

```cpp
// 完整程序；最低标准 C++23，需要显式对象参数支持。
#include <iostream>
#include <type_traits>

struct Counter {
    int value{7};
    auto read(this const Counter& self) noexcept -> int { return self.value; }
};

int main()
{
    const Counter counter;
    static_assert(std::is_same<decltype(&Counter::read), int (*)(const Counter&) noexcept>::value,
                  "explicit object function pointer");
    auto function = &Counter::read;
    std::cout << counter.read() << ' ' << function(counter) << '\n';
}
```

实际输出：

```text
7 7
```

const 在这里修饰参数中的 Counter，对象通过 self 访问。
noexcept 和尾置返回类型仍可使用。
显式对象成员不能是 static 或 virtual；相应的模板约束仍需满足约束规则。
这不是要求所有已有成员函数都改写成这种形式。

```cpp
// 编译错误：显式对象参数成员不能再附加末尾 const。
// 声明片段：放在命名空间作用域；最低标准 C++23。
struct Counter {
    void read(this const Counter& self) const;
};
```

## 14. 普通函数、静态成员与错误顺序

普通非成员函数没有隐式 this，不能声明对象 cv 或引用资格。
静态成员函数也是如此；构造和析构函数不能附加这种 cv 或引用资格，但可按规则使用 noexcept。

```cpp
// 编译错误：非成员函数不能附加末尾 const。
// 声明片段：放在命名空间作用域；最低标准 C++11。
void read() const;
```

```cpp
// 编译错误：静态成员函数没有隐式 this，不能附加末尾 const。
// 声明片段：放在命名空间作用域；最低标准 C++11。
struct Reader {
    static void read() const;
};
```

对象资格和异常规范有固定位置：

```cpp
// 编译错误：const 应当位于 noexcept 之前，不能这样颠倒顺序。
// 声明片段：放在命名空间作用域；最低标准 C++11。
struct Reader {
    int read() noexcept const;
};
```

### 声明前面的常见关键字

| 前置写法 | 作用 |
|---|---|
| `static`，类内 | 静态成员函数，没有隐式 this |
| `virtual` | 声明虚成员；覆盖与 final 依赖虚函数关系 |
| `constexpr` | 允许满足条件的常量求值，普通调用仍可运行时执行 |
| `consteval` | C++20 的立即函数规则 |
| `explicit` | 构造或转换函数的显式转换约束 |

这些不是可以任意移动到普通函数末尾的关键字。
constexpr 与 const 是不同维度；函数返回类型前面的 const 也不是 constexpr。

## 15. 版本、旧写法与组合建议

| 语法 | 标准背景 |
|---|---|
| const、volatile 成员函数 | C++98 已支持 |
| &、&& 引用资格 | C++11 |
| noexcept、条件 noexcept | C++11；不抛出规范进入函数类型系统为 C++17 |
| 尾置返回类型 -> T | C++11 |
| override、final | C++11 |
| = 0 | C++98 已支持 |
| = default、= delete | C++11；默认比较为 C++20 |
| 普通函数返回类型推导、decltype(auto) | C++14 |
| nodiscard | C++17；带说明文本的形式为 C++20 |
| requires 子句与表达式 | C++20 |
| 显式对象参数、静态 lambda | C++23 |

旧动态异常规范 `throw(Type...)` 在 C++11 弃用、C++17 移除。
空的 `throw()` 有旧式不抛出语义，C++17 起按相应 noexcept 规范处理，C++20 移除。
编译器可能保留兼容支持，现代代码使用 noexcept，不把旧形式当作可移植 C++23。

| 需求 | 常见写法 | 检查重点 |
|---|---|---|
| 只读取对象并返回数值 | `int read() const` | 返回值与对象资格分别理解 |
| 只读且实现不抛出 | `int read() const noexcept` | 不抛出承诺是否符合函数体 |
| 左值借用内部数据 | `T& value() &` | 原对象生命周期 |
| 只读借用并限制右值 | `const T& value() const &`，另处理或删除 `const &&` | const & 单独仍可接受右值 |
| 从右值对象取得独立结果 | `T value() &&` | 是否移动，返回值是否拥有所需数据 |
| 虚只读接口 | `virtual int read() const = 0` | 派生覆盖 cv 与参数是否匹配 |
| 禁止再覆盖的实现 | `int read() const noexcept override final` | 异常规范不比基类宽松 |
| 模板条件不抛出 | `noexcept(noexcept(实际操作))` | 检查表达式与实现一致 |
| 编译期限制类型 | `auto read() const & noexcept -> T requires Constraint` | 仅用于合适的非虚模板化函数 |
| 生成或禁止特定操作 | `= default`、`= delete` | 是否符合对应函数与首次声明规则 |

对于相同 cv 和参数列表，不能把有引用资格与无引用资格的版本作为这种重载配对；按完整的 &、&& 组设计接口。
引用资格、noexcept、约束或属性都不自动保证接口的业务语义，需结合实现和调用对象判断。

## 16. 编译与验证

把第 1 节完整程序保存为 `demo.cpp`，在该文件所在目录执行：

```bash
mkdir -p .agents/function-suffixes/build
clang++ -std=c++23 -Wall -Wextra -Wpedantic -Wshadow -Werror \
  demo.cpp -o .agents/function-suffixes/build/demo
./.agents/function-suffixes/build/demo
```

完整程序各自独立编译，不需要第三方库。
验证日期：2026-12-07。有效示例按 C++23 与所标最低标准编译运行，输出逐项核对。
错误组合按对应标准检查编译器拒绝；没有执行 noexcept 违规、悬空引用等危险行为。
本机编译器支持本文的 C++23 显式对象参数和静态 lambda，相关分支实际编译运行。

## 参考资料

- [成员函数与引用资格](https://en.cppreference.com/w/cpp/language/member_functions.html)
- [函数声明与尾置返回类型](https://en.cppreference.com/w/cpp/language/function.html)
- [noexcept 规范](https://en.cppreference.com/w/cpp/language/noexcept_spec.html)
- [override](https://en.cppreference.com/w/cpp/language/override.html)
- [final](https://en.cppreference.com/w/cpp/language/final.html)
- [约束与 concepts](https://en.cppreference.com/w/cpp/language/constraints.html)
- [默认比较](https://en.cppreference.com/w/cpp/language/default_comparisons.html)
- [属性](https://en.cppreference.com/w/cpp/language/attributes.html)
- [lambda](https://en.cppreference.com/w/cpp/language/lambda.html)
