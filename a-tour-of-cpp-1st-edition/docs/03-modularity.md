# 第 3 章 模块化（Modularity）

> 原书题辞：“我打断你时，别打断我。”——Winston S. Churchill。

本章以《A Tour of C++》（2014）的 C++11 背景为主。后续标准变化和原例修正单独说明。
所有主示例最低支持 C++11，已按 C++11 与 C++23 编译运行；输出来自实际运行。

从项目根目录可单独运行任一示例，例如：

```bash
clang++ -std=c++23 -Wall -Wextra -Wpedantic -Wshadow -Werror -pthread a-tour-of-cpp-1st-edition/examples/03_modularity/03_01_interface_declarations_and_member_definitions.cpp -o /tmp/cpp-tour-03
/tmp/cpp-tour-03
```

## 3.1 引言（Introduction）

来源：书内第 23—24 页；PDF 第 34—35 页。

C++ 程序由分别开发的函数、用户定义类型、类层次和模板组成。
组织这些部分时，首先要明确它们如何交互，并区分接口与实现。

| 形式 | 职责 |
|---|---|
| 声明（declaration） | 给出使用函数或类型所需的信息 |
| 定义（definition） | 提供实现；类定义还给出成员及布局 |

函数体可以放在别处。
成员函数在类外定义时，用 `类名::成员名` 指明所属类。

原书接口和类外定义仍使用 `double* elem` 与 `int sz`。下面是原书的 `Vector` 主线；不同章节的同名类表示不同阶段，不能同时定义在同一个作用域。

```cpp
// 资源泄漏：这一阶段尚未提供释放数组的析构；只展示声明与定义的边界。
class Vector {
public:
    Vector(int s);
    double& operator[](int i);
    int size();
private:
    double* elem;
    int sz;
};
Vector::Vector(int s) : elem{new double[s]}, sz{s} {}
double& Vector::operator[](int i) { return elem[i]; }
int Vector::size() { return sz; }
```

原书另用 `double sqrt(double);` 与省略算法的函数定义说明声明／定义区别；数值平方根直接使用 `<cmath>` 的实现即可。

**对照补全：** 下方用 `std::vector` 持有数组，增加 `explicit`、常量查询和检查式访问。

下面的类定义声明成员函数，并保留私有表示。
成员函数体在类定义之后给出。完全隐藏表示的抽象类型见 §4.3。

`std::sqrt` 由标准库实现，用户包含 `<cmath>` 取得接口。
标准库与用户代码使用相同的语言机制。

示例：[03_01_interface_declarations_and_member_definitions.cpp](../examples/03_modularity/03_01_interface_declarations_and_member_definitions.cpp)。

```cpp
// 对应《A Tour of C++》§3.1，引言；原书第 23 页。
// 来源说明：存储对照：使用标准 vector、检查访问与常量查询；原书 elem/sz 类外定义见文档。
// 把接口声明和成员定义分开；具体类的私有表示仍是类定义的一部分。
// 最低所需标准：C++11。
#include <cstddef>
#include <cassert>
#include <cmath>
#include <iostream>
#include <vector>

// 使用者根据这些声明调用成员函数，不必在此处看到函数体。
class Vector {
public:
    // explicit 防止整数意外隐式转换为 Vector；本例约定大小非负。
    explicit Vector(int size);
    double& operator[](int index);
    int size() const;
private:
    // 私有成员禁止外部直接访问，但编译器仍能看到布局；成员容器自动管理内存。
    std::vector<double> elements_;
};

// 类名限定符把类外定义关联到先前声明；成员在进入构造函数体前初始化。
// static_cast 只转换类型，不检查负数；本例调用方传入可表示的非负大小。
Vector::Vector(int size) : elements_(static_cast<std::size_t>(size)) {}
double& Vector::operator[](int index) {
    // 返回元素引用，使 values[index] 可以作为赋值目标；at 检查有效范围，失败时抛出异常。
    return elements_.at(static_cast<std::size_t>(index));
}
int Vector::size() const { return static_cast<int>(elements_.size()); }

int main() {
    Vector values(2);
    values[0] = 4;
    values[1] = 9;
    // 标准库 sqrt 的接口来自 <cmath>，实现由库提供；本例输入满足非负实数的要求。
    const double result = std::sqrt(values[0]) + std::sqrt(values[1]);
    // 核对平方根之和，用误差范围而非浮点精确相等。
    assert(std::abs(result - 5) < 1e-10);
    std::cout << "size=" << values.size() << ", sqrt_sum=" << result << '\n';
}
```

输出：

```text
size=2, sqrt_sum=5
```

本例只传入非负、可表示的大小。
一般构造接口应检查参数，见 §3.4.2。
标准容器管理内存，补足原书早期 `Vector` 略去的析构机制。

## 3.2 分离编译（Separate Compilation）

来源：书内第 24—26 页；PDF 第 35—37 页。

分离编译（separate compilation）允许分别编译程序的各个部分。
用户代码依赖接口声明，函数实现可放在其他源文件。
库通常是这些已编译部分的集合。

分离编译可以减少重复编译，使逻辑边界更清楚，并减少各部分之间的干扰。
具体类按值使用时需要布局信息，完整类定义通常仍放在头文件中。
接口与函数体分离，不代表布局信息也已隐藏。

| 原书文件 | 内容 |
|---|---|
| `Vector.h` | `Vector` 接口 |
| `user.cpp` | 包含接口和 `<cmath>`，计算元素平方根之和 |
| `Vector.cpp` | 包含同一接口，定义构造函数、下标和 `size()` |

实现文件也包含接口头文件，这样编译器就能检查声明与定义是否一致。
两个 `.cpp` 共享接口，各自编译。

源文件及其包含的头文件经预处理后，构成翻译单元（translation unit）。
编译器将各翻译单元编译为目标文件，再由链接器解析跨单元引用，组合成程序。

原书 `user.cpp` 的计算保持 `Vector&` 与整数下标。`Vector.h` 放上节的类定义，`Vector.cpp` 包含同一头文件并放上节三个成员定义。

```cpp
// 文件片段 user.cpp：需要原书的 Vector.h；不直接使用本笔记的对照头文件。
#include "Vector.h"
#include <cmath>
using namespace std;
double sqrt_sum(Vector& v)
{
    double sum = 0;
    for (int i = 0; i != v.size(); ++i) sum += sqrt(v[i]);
    return sum;
}
```

**可运行对照：** 下方同名接口改用标准容器表示、`size_t` 和常量重载。真实多文件版本展示相同的编译／链接边界。

下面先用单文件展示声明与定义分开的写法。
逻辑接口与实际文件边界需要分别设计。
应先明确模块结构，再安排文件，以便分别编译各部分。

本节的“模块”指程序组织单元。
C++20 的 `module` 是后续加入的语言设施。

示例：[03_02_separate_compilation_interfaces.cpp](../examples/03_modularity/03_02_separate_compilation_interfaces.cpp)。

```cpp
// 对应《A Tour of C++》§3.2，分离编译；原书第 24 页。
// 来源说明：文件边界对照：采用标准容器与只读接口；原书 Vector.h/user.cpp 片段见文档。
// 单文件展示声明与定义分离；实际多翻译单元版本见 multi_translation_unit_vector 子目录。
// 最低所需标准：C++11。
#include <cstddef>
#include <cassert>
#include <cmath>
#include <iostream>
#include <vector>

// 真实项目可把完整类定义放入头文件，让两个翻译单元共享同一接口和布局。
class Vector {
public:
    explicit Vector(std::size_t size);
    // 非 const 对象返回可修改引用；const 重载返回值，保证只读调用不修改对象。
    double& operator[](std::size_t index);
    double operator[](std::size_t index) const;
    std::size_t size() const;
private:
    std::vector<double> elements_;
};

// 声明足以让调用者编译调用；最终链接必须找到对应定义。
// const 引用借用容器，不复制数据，也不转移所有权。
double sqrt_sum(const Vector& values);

// 以下定义在实际项目中可以放入另一个翻译单元。
// 同一文件中的声明和定义还不构成分离编译；实现文件也应包含接口头文件以核对类型。
Vector::Vector(std::size_t size) : elements_(size) {}
double& Vector::operator[](std::size_t index) { return elements_.at(index); }
double Vector::operator[](std::size_t index) const { return elements_.at(index); }
std::size_t Vector::size() const { return elements_.size(); }

// 算法依赖 size 和下标接口；输入元素应适合实数平方根运算。
double sqrt_sum(const Vector& values) {
    double sum = 0;
    // 只访问 [0, size())；size 本身是尾后位置，不是有效下标。
    for (std::size_t index = 0; index != values.size(); ++index) {
        sum += std::sqrt(values[index]);
    }
    return sum;
}

int main() {
    Vector values(2);
    values[0] = 4;
    values[1] = 9;
    const double result = sqrt_sum(values);
    // 此结果与真实两翻译单元程序一致；计算行为不应因文件拆分改变。
    assert(std::abs(result - 5) < 1e-10);
    std::cout << "sqrt_sum=" << result << '\n';
}
```

输出：

```text
sqrt_sum=5
```

同目录的 [multi_translation_unit_vector](../examples/03_modularity/multi_translation_unit_vector/) 提供实际的多文件版本：

| 文件 | 职责 |
|---|---|
| [vector_interface.hpp](../examples/03_modularity/multi_translation_unit_vector/vector_interface.hpp) | 带头文件保护的类接口和函数声明 |
| [vector_implementation.cpp](../examples/03_modularity/multi_translation_unit_vector/vector_implementation.cpp) | 包含接口头文件，定义类成员 |
| [vector_client.cpp](../examples/03_modularity/multi_translation_unit_vector/vector_client.cpp) | 包含接口头文件，定义使用函数和 `main()` |

在项目根目录执行：

```bash
clang++ -std=c++23 -Wall -Wextra -Wpedantic -Wshadow -Werror -pthread -c a-tour-of-cpp-1st-edition/examples/03_modularity/multi_translation_unit_vector/vector_implementation.cpp -o /tmp/cpp-tour-vector.o
clang++ -std=c++23 -Wall -Wextra -Wpedantic -Wshadow -Werror -pthread -c a-tour-of-cpp-1st-edition/examples/03_modularity/multi_translation_unit_vector/vector_client.cpp -o /tmp/cpp-tour-user.o
clang++ /tmp/cpp-tour-vector.o /tmp/cpp-tour-user.o -o /tmp/cpp-tour-separate
/tmp/cpp-tour-separate
```

该多文件程序已分别编译、链接并运行，输出同上。

| 头文件中的内容 | C++11 的规则 |
|---|---|
| 非 `inline` 普通函数 | 通常只放声明，定义放到一个源文件中 |
| 类内定义的成员函数 | 隐式 `inline` |
| 内联函数定义 | 可出现在多个翻译单元中，但必须满足单一定义规则（ODR） |

头文件保护防止同一翻译单元内重复包含。
它不能解决跨翻译单元的非内联函数重复定义。

## 3.3 命名空间（Namespaces）

来源：书内第 26—27 页；PDF 第 37—38 页。

命名空间组织相关声明，避免独立开发的代码发生名字冲突。
函数、类和枚举也能组织名字。
命名空间更适合库等较大的组成部分。

原书在 `My_code` 中定义自己的复数类型及 `sqrt`。
它们与 `std` 的复数运算共存。
用 `std::cout`、`My_code::main` 这类限定名访问成员。

宿主程序的入口 `main()` 位于全局命名空间。
它可以调用自定义命名空间中的入口函数。

`using namespace std;` 是 using 指令（using-directive）。
它让指定命名空间的名字参与非限定名字查找。
因此，在指令所在的作用域内可以直接写 `cout`。

原书的“写 cout 而不是 std::std”有排版错误。
这里应为 `std::cout`。

| using 指令的位置 | 建议 |
|---|---|
| 迁移代码、基础库的使用处 | 可以按需使用 |
| 局部作用域 | 将查找影响限制在局部 |
| 公共头文件 | 避免使用，以免改变包含者的名字查找环境 |

原书的调用数据是 `complex z{1,2}`，然后求这个复数的平方根；不是只对纯实数调用平方根。

```cpp
// 接口片段：My_code 内的 complex、sqrt、real()/imag() 需另行定义。
namespace My_code {
    class complex;
    complex sqrt(complex);
    int main();
}
int My_code::main()
{
    complex z{1, 2};
    auto z2 = sqrt(z);
    std::cout << '{' << z2.real() << ',' << z2.imag() << "}\n";
    return 0; // 独立程序补全：原书省略返回语句。
}
int main() { return My_code::main(); }
```

**可运行补全：** 下面使用 `MyCode::Complex` 保持原来的两个分量，平方根算法委托给 `std::complex<double>`。命名和算法实现是补全，原例的数据与调用关系保留。

示例：[03_03_namespaces_and_qualified_lookup.cpp](../examples/03_modularity/03_03_namespaces_and_qualified_lookup.cpp)。

```cpp
// 对应《A Tour of C++》§3.3，命名空间；原书第 26 页。
// 来源说明：原例补全：保留原书 1+2i 数据；复数平方根算法委托给标准库，名称作了调整。
// 用命名空间隔离自定义复数和 sqrt，区分限定名与局部 using 指令。
// 最低所需标准：C++11。
#include <cassert>
#include <cmath>
#include <complex>
#include <iostream>

// 该作用域中的名字属于 MyCode，与 std 中的同名类型和函数分开。
namespace MyCode {
class Complex {
public:
    Complex(double real, double imaginary) : real_{real}, imaginary_{imaginary} {}
    double real() const { return real_; }
    double imaginary() const { return imaginary_; }
private:
    double real_;
    double imaginary_;
};

// 按值传入自己的类型；此函数不是标准库针对 double 的 sqrt。
Complex sqrt(Complex value) {
    // 原书没有给出复数算法；委托给标准库，保留非零虚部的原调用数据。
    const auto result = std::sqrt(std::complex<double>{value.real(), value.imaginary()});
    // 平方根平方后应近似得到原输入，检查算法补全而不依赖浮点精确相等。
    assert(std::abs(result * result - std::complex<double>{value.real(), value.imaginary()}) < 1e-10);
    return {result.real(), result.imag()};
}

int run() {
    // 当前命名空间中的非限定调用找到 MyCode::sqrt，参数类型也属于 MyCode。
    const auto result = sqrt(Complex{1, 2});
    // using 指令仅影响 run 的局部名字查找，所以这里可写 cout。
    // 公共头文件不应放这种指令，以免改变所有包含者的名字查找环境。
    using namespace std;
    cout << '{' << result.real() << ',' << result.imaginary() << "}\n";
    return 0;
}
}

// 真正程序入口位于全局命名空间；限定名把工作交给自己的命名空间入口。
int main() { return MyCode::run(); }
```

输出：

```text
{1.27202,0.786151}
```

## 3.4 错误处理（Error Handling）

来源：书内第 27 页；PDF 第 38—38 页。

错误处理涉及语言机制、编程方法和工具。
C++ 首先依靠类型系统，用应用所需的类型和算法表达任务。

| 高层设施 | 原书举例 |
|---|---|
| 类型 | `string`、`map`、`regex` |
| 算法 | `sort()`、`find_if()`、`draw_all()` |

这些抽象可以减少直接组合内建类型和控制语句时的错误。
合适的类型也让误用更容易被编译器发现。
例如树遍历操作不应接受对话框对象。

模块化和库可以把错误检测与恢复决策分开。
库能检测哪里出了错，调用者则知道错误对应用意味着什么。
程序越大，越需要统一约定；应在设计早期确定错误处理策略。

**补充示例：** 原书 §3.4 没有账户程序。
下面用专门的异常类型报告账户操作失败。
调用者决定如何处理错误；操作失败时，余额保持原值。

示例：[03_04_error_contracts_and_typed_exceptions.cpp](../examples/03_modularity/03_04_error_contracts_and_typed_exceptions.cpp)。

```cpp
// 对应《A Tour of C++》§3.4，错误处理；原书第 27 页。
// 来源说明：补充示例：原书错误处理引言没有账户程序，本代码展示专用异常契约。
// 用账户类型约束合法状态，在检测点抛出专用异常，由调用者决定处理。
// 最低所需标准：C++11。
#include <cassert>
#include <iostream>
#include <stdexcept>

// 专用异常类型表示业务失败类别，调用者可按类型处理，无需解析消息文字。
class InsufficientFunds : public std::runtime_error {
public:
    InsufficientFunds() : std::runtime_error{"insufficient funds"} {}
};

class Account {
public:
    // 构造函数保证余额非负；失败时对象构造不完成，不能作为有效账户使用。
    explicit Account(int balance) : balance_{balance} {
        if (balance < 0) { throw std::invalid_argument{"negative balance"}; }
    }
    // 函数同时检查输入前置条件和账户状态；不把余额修改和检查交错进行。
    void withdraw(int amount) {
        if (amount < 0) { throw std::invalid_argument{"negative amount"}; }
        if (amount > balance_) { throw InsufficientFunds{}; }
        // 只有全部检查通过才修改状态；本例的拒绝路径保持原余额。
        balance_ -= amount;
    }
    // 读取不修改状态，也不让异常逃出；noexcept 不是忽略异常的机制。
    int balance() const noexcept { return balance_; }
private:
    int balance_;
};

int main() {
    Account account{20};
    try {
        account.withdraw(30);
    } catch (const InsufficientFunds& error) {
        // 错误在账户内发现，恢复策略留给调用层；按 const 引用捕获避免额外复制。
        std::cout << error.what() << '\n';
    }
    // 验证失败操作没有部分扣款，账户不变式和原状态均得到保持。
    assert(account.balance() == 20);
    std::cout << "balance=" << account.balance() << '\n';
}
```

输出：

```text
insufficient funds
balance=20
```

### 3.4.1 异常（Exceptions）

来源：书内第 27—29 页；PDF 第 38—40 页。

容器作者通常不知道调用者希望如何处理越界。
调用者也未必能始终提前发现错误。

| 位置 | 职责 |
|---|---|
| 容器内部 | 检查边界，失败时用 `throw` 报告 |
| 合适的调用层 | 在 `try` 块外用匹配的 `catch` 处理 |

`std::out_of_range` 定义于 `<stdexcept>`。
标准库的一些检查式访问接口也使用该异常。

异常沿直接或间接调用链寻找匹配的处理器。
栈展开（stack unwinding）退出沿途作用域。
已完成构造的局部对象在此过程中析构。

原书在 `Vector` 内检查下标，并在调用层处理异常。需要 `<stdexcept>`、`<iostream>` 以及前文 `Vector` 的声明；这里是成员实现片段。

```cpp
double& Vector::operator[](int i)
{
    if (i < 0 || size() <= i)
        throw std::out_of_range{"Vector::operator[]"};
    return elem[i];
}
void f(Vector& v)
{
    try { v[v.size()] = 7; }
    catch (std::out_of_range) {
        // 调用者在此处理范围错误。
    }
}
```

原书 `noexcept` 对照的完整表达式如下。由于先前下标已检查范围，求取 `&v[sz]` 时会抛出异常；异常逃出 `user()` 将终止程序。对照片段不运行。

```cpp
// 运行时终止：checked operator[] 拒绝 sz 下标，异常逃出 noexcept 后调用 terminate。
void user(int sz) noexcept
{
    Vector v(sz);
    std::iota(&v[0], &v[sz], 1); // 需要 <numeric>。
}
```

下面访问 `values[values.size()]`，边界检查会在访问内存前抛出异常。
局部 `ScopeTrace` 先析构，再进入处理器。
本例执行检查式失败路径，不执行越界内存访问。

用 RAII 清理局部资源，由合适的调用层决定如何恢复。
不必在每个函数中写 `try`，见 §4.2.2。

`noexcept` 承诺异常不会逃出函数边界。
一旦异常逃出，便调用 `std::terminate()` 终止程序。
它不会自动捕获或忽略错误。

原书用 `iota(&v[0], &v[sz], 1)` 填充容器。
检查式下标在取得 `&v[sz]` 时就会拒绝尾后下标。
空容器的 `v[0]` 也无效。

应使用容器迭代器表示填充范围。
若构造可能失败，整段操作是否声明为 `noexcept`，需根据错误处理策略决定。

示例：[03_04_01_bounds_checks_and_stack_unwinding.cpp](../examples/03_modularity/03_04_01_bounds_checks_and_stack_unwinding.cpp)。

```cpp
// 对应《A Tour of C++》§3.4.1，异常；原书第 27 页。
// 来源说明：原例补全：保留拒绝尾后下标与调用层处理，存储和清理跟踪为补充。
// 边界检查先于内存访问；用局部析构观察异常栈展开的顺序。
// 最低所需标准：C++11。
#include <cstddef>
#include <iostream>
#include <stdexcept>
#include <vector>

class ScopeTrace {
public:
    // 离开已完成构造的局部对象作用域时会析构；这里的输出用来观察栈展开。
    ~ScopeTrace() { std::cout << "scope cleaned\n"; }
};

class Vector {
public:
    // 本例调用方传入非负大小；一般接口应像 §3.4.2 那样先检查再转换。
    explicit Vector(int size) : elements_(static_cast<std::size_t>(size)) {}
    double& operator[](int index) {
        // 先拒绝负索引，再检查半开区间上界；抛出异常后不会执行数组访问。
        if (index < 0 || static_cast<std::size_t>(index) >= elements_.size()) {
            throw std::out_of_range{"Vector::operator[]"};
        }
        return elements_[static_cast<std::size_t>(index)];
    }
    // size 只报告元素数量；它承诺异常不会逃出，但其他成员仍可能失败。
    int size() const noexcept { return static_cast<int>(elements_.size()); }
private:
    std::vector<double> elements_;
};

void write_past_end(Vector& values) {
    // 先完成 trace 构造；后续异常展开到调用者时，先调用它的析构函数。
    ScopeTrace trace;
    // 尾后下标不满足 [0, size())；这里运行的是检查式抛异常路径，不是越界内存访问。
    values[values.size()] = 7;
}

int main() {
    Vector values(2);
    try {
        write_past_end(values);
    } catch (const std::out_of_range& error) {
        // 处理器在调用层匹配异常类型；进入此处之前，write_past_end 的局部作用域已退出。
        std::cout << "caught: " << error.what() << '\n';
    }
    std::cout << "size=" << values.size() << '\n';
}
```

输出：

```text
scope cleaned
caught: Vector::operator[]
size=2
```

### 3.4.2 不变式（Invariants）

来源：书内第 29—30 页；PDF 第 40—41 页。

| 约束 | 含义 | `Vector` 的例子 |
|---|---|---|
| 前置条件（precondition） | 调用前必须满足的条件 | 下标位于 `[0, size())` |
| 类不变式（class invariant） | 有效对象始终满足的关系 | 大小非负，并与所拥有的元素存储对应 |

半开区间包含左端，不包含右端。
设计函数时应明确前置条件，并在可行时检查这些条件。

构造函数建立不变式，成员函数退出时应保证它仍然成立。
代码必须实际保证这些关系，注释只负责说明。

原书早期构造函数没有拒绝 `Vector(-27)`。
改进版本先检查负数，再申请内存。
无法建立不变式就抛出异常，对象不会构造完成。

| 原例的限制或勘误 | 完整例子的处理 |
|---|---|
| `std::length_error{}` 缺少消息参数 | 提供错误消息 |
| 原文称“non-positive”，检查却是 `s < 0` | 拒绝负数，允许零长度 |
| `new` 分配失败 | 通常抛出 `std::bad_alloc` |
| 容器请求超过长度限制 | 也可能抛出 `std::length_error` |

自定义异常类可以携带所需信息。
这样便能把检测点的信息传到处理点。

某个调用层无法恢复时，可以先清理，再用不带操作数的 `throw;` 重抛当前异常。
原书也列出在 `bad_alloc` 处理器中调用 `std::terminate()` 的策略。
是否采用这一策略，由应用决定。

不变式明确对象必须满足的要求，有助于理解、调试和测试。
它也是通过构造和析构管理资源的基础。
原书先检查 `s < 0`，再分配；其 `length_error{}` 缺少必需的消息实参。下面只补这个实参，保留原始成员和操作顺序。

```cpp
// 成员实现片段：沿用前文 Vector，析构释放仍由后续章节补足。
Vector::Vector(int s)
{
    if (s < 0) throw std::length_error{"negative size"};
    elem = new double[s];
    sz = s;
}
```

```cpp
// 处理片段：需要 <iostream>、<stdexcept>、<new>、<exception>。
void test()
{
    try { Vector v(-27); }
    catch (std::length_error) {
        std::cout << "test failed: length error\n";
        throw;
    }
    catch (std::bad_alloc) { std::terminate(); }
}
```

原书还给出分别处理 `length_error` 与 `bad_alloc` 的版本，两个处理器仅有注释。重抛版把前者交回调用层，后者终止，体现不同的处理策略。

下面展示如何拒绝负大小、重抛异常，并检查有效对象的大小。

示例：[03_04_02_constructor_invariants_and_rethrow.cpp](../examples/03_modularity/03_04_02_constructor_invariants_and_rethrow.cpp)。

```cpp
// 对应《A Tour of C++》§3.4.2，不变式；原书第 29 页。
// 来源说明：存储对照：保留负大小拒绝和重抛，标准容器代替原书裸数组。
// 构造函数建立大小不变式；不能恢复的中间层记录后重新抛出异常。
// 最低所需标准：C++11。
#include <cstddef>
#include <cassert>
#include <iostream>
#include <stdexcept>
#include <vector>

class Vector {
public:
    // 先调用 checked_size，再构造成员；无效参数在分配存储之前被拒绝。
    explicit Vector(int size) : elements_(checked_size(size)) {}
    std::size_t size() const noexcept { return elements_.size(); }
private:
    static std::size_t checked_size(int size) {
        // 本例拒绝负数、允许零；异常消息补足原书省略的标准异常构造实参。
        if (size < 0) { throw std::length_error{"negative Vector size"}; }
        // 非负条件已经验证，才把有符号大小转成容器使用的无符号类型。
        return static_cast<std::size_t>(size);
    }
    // 有效对象由标准容器拥有与大小一致的存储；若分配失败，构造也不会完成。
    std::vector<double> elements_;
};

void build_vector(int size) {
    try {
        Vector values(size);
        std::cout << "size=" << values.size() << '\n';
    } catch (const std::length_error&) {
        std::cout << "local: length error\n";
        // 重新抛出当前正在处理的异常，保持原异常对象和类型，交给更外层决定恢复。
        throw;
    }
}

int main() {
    try {
        build_vector(-27);
    } catch (const std::length_error& error) {
        // 调用层处理重抛的异常；中间层只记录错误，不继续执行未完成的构造任务。
        std::cout << "caller: " << error.what() << '\n';
    }
    const Vector empty(0);
    // 检查零长度对象有效，避免把“非负”误解为“严格为正”。
    assert(empty.size() == 0);
    build_vector(3);
}
```

输出：

```text
local: length error
caller: negative Vector size
size=3
```

### 3.4.3 静态断言（Static Assertions）

来源：书内第 30—31 页；PDF 第 41—42 页。

异常报告运行时错误。
能在编译时发现的问题，通常应在编译时检查。
类型系统和接口声明已经承担大量此类检查。

C++11 的 `static_assert(条件, 消息)` 检查常量表达式。
条件为假时，编译器会给出包含该消息的诊断。

原书检查 `4 <= sizeof(int)`，要求 `int` 至少占四个 C++ 字节。
这是程序对实现的要求，标准没有统一保证该大小。
一个 C++ 字节也不必固定为八位。

原书光速常量为 `299792.458` km/s。
局部最高速度为 `160.0 / (60 * 60)` km/s，即 160 km/h。

| 静态断言中的值 | 能否参与该常量表达式 |
|---|---|
| 原书的 `const double local_max` | 不能；只有 `const` 不足以支持读取该浮点变量 |
| 本例的 `constexpr double local_max` | 可以；已实际编译验证 |
| 普通参数 `speed` | 不能；即使调用实参是常量也不改变参数性质 |

运行时输入应使用普通检查，失败时通过异常报告。
泛型编程中的类型参数要求也是静态断言的重要用途。
相关内容见 §5.4、§11.6。

原书静态断言原例有两个独立错误：普通参数不可作常量表达式，`const double` 也不足以让浮点变量在常量表达式中被读取。

```cpp
// 编译错误：speed 和 const double local_max 都不能用于此静态断言。
constexpr double C = 299792.458;
void f(double speed)
{
    const double local_max = 160.0 / (60 * 60);
    static_assert(speed < C, "can't go that fast");
    static_assert(local_max < C, "can't go that fast"); // 原书误标为 OK。
}
```

下方把 `local_max` 修正为 `constexpr`，另用运行时检查处理输入速度。

示例：[03_04_03_static_assertions_and_runtime_checks.cpp](../examples/03_modularity/03_04_03_static_assertions_and_runtime_checks.cpp)。

```cpp
// 对应《A Tour of C++》§3.4.3，静态断言；原书第 30 页。
// 来源说明：勘误补全：原书 const double 静态断言修为 constexpr，运行期检查另行增加。
// 区分编译时断言与运行时检查，明确 constexpr 浮点常量的用途。
// 最低所需标准：C++11。
#include <cassert>
#include <iostream>
#include <stdexcept>
#include <type_traits>

constexpr double light_speed = 299792.458;
// 这是本程序对实现的额外要求，不是所有 C++ 实现都保证 int 至少四字节。
static_assert(sizeof(int) >= 4, "integers are too small");
// 类型特征在编译时求值；这种类型条件常用于泛型接口要求。
static_assert(std::is_integral<int>::value, "integral type required");

void check_speed(double speed) {
    // 单位是 km/s；constexpr 使该浮点变量可用于常量表达式。
    // 原书只写 const double 并将下一断言标为正确，此例已修正为 constexpr。
    constexpr double local_max = 160.0 / (60 * 60);
    // 此比较可在编译时决定；普通函数参数 speed 不能用于同样的静态断言。
    static_assert(local_max < light_speed, "can't go that fast");
    // 输入只在运行时已知，失败通过异常报告；否定“小于”也会拒绝 NaN。
    if (speed < 0 || !(speed < light_speed)) {
        throw std::out_of_range{"invalid speed"};
    }
}

int main() {
    check_speed(0.04);
    bool rejected = false;
    try {
        check_speed(light_speed);
    } catch (const std::out_of_range&) {
        rejected = true;
    }
    // 验证与光速相等的输入被运行时契约拒绝，并非验证编译器错误。
    assert(rejected);
    std::cout << "compile-time checks passed\n";
    std::cout << "runtime speed rejected=" << std::boolalpha << rejected << '\n';
}
```

输出：

```text
compile-time checks passed
runtime speed rejected=true
```

原书以普通参数参与静态断言的错误用法，已补齐上下文单独编译。
编译器确认拒绝该用法：参数不是常量表达式。
错误片段只用于验证，不保存为可构建示例。

## 3.5 建议（Advice）

来源：书内第 31—32 页；PDF 第 42—43 页。

以下保留原书全部 17 条建议及编号：

1. 本章内容详见 [Stroustrup, 2013] 第 13—15 章。
2. 区分作为接口的声明和作为实现的定义；§3.1。
3. 用头文件表示接口，突出逻辑结构；§3.2。
4. 实现函数的源文件也应包含声明它的头文件；§3.2。
5. 避免在头文件中定义非 `inline` 函数；§3.2。
6. 用命名空间表达逻辑结构；§3.3。
7. using 指令可用于迁移、基础库（如 `std`）或局部作用域；§3.3。
8. 不要在头文件中放 using 指令；§3.3。
9. 无法完成所承担的任务时，抛出异常；§3.4。
10. 使用异常进行错误处理；§3.4。
11. 在设计早期确定错误处理策略；§3.4。
12. 使用专门设计的用户定义类型作为异常，不用内建类型；§3.4.1。
13. 不要试图在每个函数里捕获每种异常；§3.4。
14. 函数不得让异常逃出时，将它声明为 `noexcept`；§3.4。
15. 让构造函数建立不变式；建立失败时抛出异常；§3.4.2。
16. 围绕不变式设计错误处理策略；§3.4.2。
17. 可以在编译时检查的内容，通常用 `static_assert` 在编译时检查；§3.4.3。

**补充示例：** 原书 Advice 没有 `Count` 程序。
下面的示例结合接口、命名空间、不变式、专用异常和分层处理。
调用者捕获异常，读取接口用 `noexcept` 承诺异常不会逃出。

示例：[03_05_nonnegative_count_and_noexcept_contracts.cpp](../examples/03_modularity/03_05_nonnegative_count_and_noexcept_contracts.cpp)。

```cpp
// 对应《A Tour of C++》§3.5，建议；原书第 31 页。
// 来源说明：补充示例：原书 Advice 没有 Count 程序，本代码应用接口与不变式建议。
// 组合本章建议：命名空间组织接口、构造建立不变式、调用层捕获专用异常。
// 最低所需标准：C++11。
#include <cassert>
#include <iostream>
#include <stdexcept>

// 将相关类型放在同一逻辑作用域内，避免把自定义 Count 的名字引入全局。
namespace Quantities {
// 专用异常让调用者明确区分数量不合法与其他失败。
class InvalidCount : public std::invalid_argument {
public:
    InvalidCount() : std::invalid_argument{"count must be nonnegative"} {}
};

class Count {
public:
    // 声明表示接口；explicit 禁止从 int 进行不期望的隐式类型转换。
    explicit Count(int value);
    int value() const noexcept;
private:
    int value_;
};

// 类外定义提供实现；只有通过非负检查，Count 对象才能构造完成。
Count::Count(int value) : value_{value} {
    if (value < 0) { throw InvalidCount{}; }
}
// 读取保持不变式并承诺不抛出；若 noexcept 函数有异常逃出，会终止程序。
int Count::value() const noexcept { return value_; }
}

int main() {
    // noexcept 运算符不实际构造对象；整个表达式仍包含可抛的构造函数，因此结果为 false。
    // 即使 value() 自身 noexcept、实参为 1，也不能据此把整个表达式视为不抛异常。
    static_assert(noexcept(Quantities::Count{1}.value()) == false,
                  "construction can fail");
    const Quantities::Count count{3};
    assert(count.value() == 3);
    std::cout << "count=" << count.value() << '\n';
    try {
        const Quantities::Count invalid{-1};
        (void)invalid;
    } catch (const Quantities::InvalidCount& error) {
        // 只在能决定如何处理的调用层捕获，不要求每个函数都设置处理器。
        std::cout << error.what() << '\n';
    }
}
```

输出：

```text
count=3
count must be nonnegative
```

