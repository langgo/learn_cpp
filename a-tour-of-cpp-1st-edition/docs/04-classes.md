# 第 4 章 类（Classes）

“这些类型并不抽象；它们和 int、float 一样实在。”——Doug McIlroy。

本章以《A Tour of C++》（2014）的 C++11 背景为主。
后续标准变化和原例修正单独说明。
所有主示例最低支持 C++11，已按 C++11 与 C++23 编译运行；输出来自实际运行。

从项目根目录可单独运行任一示例，例如：

```bash
clang++ -std=c++23 -Wall -Wextra -Wpedantic -Wshadow -Werror -pthread a-tour-of-cpp-1st-edition/examples/04_classes/04_01_temperature_type_and_constructor_invariants.cpp -o /tmp/cpp-tour-04
/tmp/cpp-tour-04
```

## 4.1 引言（Introduction）

来源：书内第 33—34 页；PDF 第 44—45 页。

本章介绍用户定义类型的基本性质、实现方法和语言支持，重点是具体类、抽象类和类层次。
下一章用模板将类型与算法参数化。
函数表达用户定义类型和内建类型上的运算，也可以进一步写成函数模板和函数对象。

这些机制支持面向对象编程和泛型编程；第 6—13 章再介绍标准库的应用。

类（class）把设计中有意义的概念、实体或规则直接表示为程序中的类型。
在代码中表达概念，比只在文档和注释中描述它更容易检查。
选取合适的类，通常比仅用内建类型表达全部状态更易理解和维护。

库也常以类提供接口。
这里“概念”是设计概念，不是后来 C++20 的语言特性 `concept`。

除基础类型、运算符和语句外，C++ 的许多语言设施用于帮助定义和使用类。
设计类时应兼顾正确性、维护成本、效率、可读性，以及是否便于推理和使用。
本章介绍的三种设计方式并不互斥；实际的类常是它们的变体，或结合了相关技术。

**补充示例：** 原书 §4.1 只介绍类的设计目标，没有温度程序。
下面让温度类型约束状态，并把转换规则放入接口。

示例：[04_01_temperature_type_and_constructor_invariants.cpp](../examples/04_classes/04_01_temperature_type_and_constructor_invariants.cpp)。

```cpp
// 对应《A Tour of C++》§4.1，引言；原书第 33 页。
// 来源说明：补充示例：原书引言没有温度程序，本代码以类表达状态约束。
// 用类把温度概念、初始化约束和转换规则表示在代码中。
// 最低所需标准：C++11。
#include <cassert>
#include <cmath>
#include <iostream>
#include <stdexcept>

// 对象状态由类接口控制；这里的“概念”指设计意图，不是 C++20 的 concept 语法。
class Temperature {
public:
    // 先初始化成员，再检查允许的最低温度；失败抛异常，不产生完整的 Temperature 对象。
    // explicit 要求调用者明确创建温度对象，避免任意 double 被隐式当作温度。
    explicit Temperature(double celsius) : celsius_{celsius} {
        // 此条件拒绝低于绝对零度的值，也拒绝无法满足大于等于下界这一条件的 NaN。
        if (!(celsius >= -273.15)) { throw std::out_of_range{"below absolute zero"}; }
    }
    double celsius() const noexcept { return celsius_; }
    // const 读取不修改对象，noexcept 表示异常不能逃出；换算规则由成员接口统一提供。
    double fahrenheit() const noexcept { return celsius_ * 1.8 + 32; }
private:
    double celsius_;
};

int main() {
    const Temperature freezing{0};
    // 以冰点这个确定输入核对换算，用误差界避免依赖浮点精确相等。
    assert(std::abs(freezing.fahrenheit() - 32) < 1e-10);
    std::cout << "celsius=" << freezing.celsius()
              << ", fahrenheit=" << freezing.fahrenheit() << '\n';
    try {
        // 构造阶段验证约束，让无效状态不能进入正常使用路径。
        const Temperature invalid{-300};
        (void)invalid;
    } catch (const std::out_of_range& error) {
        std::cout << error.what() << '\n';
    }
}
```

输出：

```text
celsius=0, fahrenheit=32
below absolute zero
```

## 4.2 具体类型（Concrete Types）

来源：书内第 34—35 页；PDF 第 45—46 页。

具体类（concrete class）提供类似内建类型的使用方式，但拥有自己的语义和操作。
例如复数、大整数、`vector` 和 `string`。

具体类的特征是数据表示出现在类定义中，每个对象都保存这部分状态。
表示可以是私有的，也可以只是指向其他存储区的指针。
编译器知道大小和布局，能直接处理对象，提高时间与空间效率。

具体类型可作为自动对象、静态存储期对象或其他对象的成员。
这些对象可以直接通过名字访问，由构造函数立即完整初始化；语义允许时还可复制。
表示改变后，依赖布局的用户代码通常需要重新编译，这是直接使用具体类型的代价。

类型的表示较稳定、使用局部对象便于表达，且需要较高效率时，这种取舍较合适。

为了支持可变大小的数据，具体类也可以只保留句柄，把主要存储放到自由存储区（free store，通常称堆）。
标准 `vector` 和 `string` 可按资源句柄理解；标准并不强制其全部内部布局。

**补充示例：** 原书 §4.2 没有坐标程序。
下面用一个小型具体类型，同时展示自动对象、静态对象、成员对象和按值复制。

示例：[04_02_concrete_points_and_value_semantics.cpp](../examples/04_classes/04_02_concrete_points_and_value_semantics.cpp)。

```cpp
// 对应《A Tour of C++》§4.2，具体类型；原书第 34 页。
// 来源说明：补充示例：原书具体类型节没有坐标程序，本代码展示直接存储与复制。
// 具体类型的表示出现在类定义中，可直接创建、组合和按值复制。
// 最低所需标准：C++11。
#include <cassert>
#include <iostream>

// 两个整数就是对象自身的表示；private 限制直接访问，不隐藏编译器需要知道的布局。
class Point {
public:
    // 成员初始化列表立即建立完整坐标；实际初始化顺序依成员声明顺序。
    Point(int x, int y) : x_{x}, y_{y} {}
    int x() const noexcept { return x_; }
    int y() const noexcept { return y_; }
    // 操作只改变当前对象；本例偏移及结果在 int 可表示范围内，不演示有符号整数溢出。
    void shift(int dx, int dy) noexcept { x_ += dx; y_ += dy; }
private:
    int x_;
    int y_;
};

// 具体 Point 可以直接作为另一个对象的成员，无需以指针间接保存。
struct Line {
    Point start;
    Point end;
};

int main() {
    // origin 有静态存储期，local 和 copied 则有自动存储期；具体类型支持这些用法。
    static const Point origin{0, 0};
    Point local{1, 2};
    // 默认逐成员复制两个坐标，得到独立的值对象，不是原对象的别名。
    Point copied = local;
    copied.shift(3, 0);
    const Line line{origin, copied};
    // 验证修改副本没有改变 local，Line 成员也保存独立的坐标值。
    assert(local.x() == 1 && line.end.x() == 4);
    std::cout << "local=" << local.x() << ',' << local.y() << '\n';
    std::cout << "line=" << line.start.x() << ',' << line.start.y()
              << " -> " << line.end.x() << ',' << line.end.y() << '\n';
}
```

输出：

```text
local=1,2
line=0,0 -> 4,2
```

### 4.2.1 算术类型（An Arithmetic Type）

来源：书内第 35—36 页；PDF 第 46—47 页。

复数是典型的用户定义算术类型。原书的 `complex` 用两个 `double` 表示实部与虚部。它提供三种构造函数：接收两个实数、接收一个实数，以及无实参构造。
另有读取和修改分量的接口。这种表示沿用长期形成的数值计算惯例，并要兼顾与 Fortran 的互操作需求。

标准库 `std::complex` 的完整实现见 §12.4。
默认构造函数（default constructor）可不提供实参调用。
这里把分量初始化为 `{0,0}`，避免未初始化状态。

读取分量的成员函数加 `const`，表示不修改调用对象。

需要直接访问表示的操作，如 `+=`、`-=`、`*=`、`/=`，放在成员中。`*this` 表示当前对象，返回其引用便于继续使用结果。
对称的二元运算写成非成员函数，先复制左操作数，再执行复合赋值。修改按值传入的参数，不会影响调用者的对象。

一元负号取两个分量的相反数，`==` 比较两个分量，`!=` 对相等比较的结果取反。
复数平方根可另外声明和实现。

接收单个实数的构造函数允许隐式转换。因此，`1 / value` 可以先把 `1` 转为复数，再调用除法；`2 * value` 也能工作。运算符重载应遵循惯常含义。
语言规定了运算符的语法和操作数数量，不能增加一元 `/`，也不能改变两个内建 `int` 的加法含义。

小型算术操作需要避免不必要的调用开销。
类内定义的成员函数隐式 `inline`，也可以显式写 `inline`。
原书把它描述为近似“要求机器码内联”。

`inline` 实际上主要影响单一定义规则（ODR），不强制展开调用。编译器也可以展开没有该关键字的函数。下面的教学用复数实现了四则运算。
除法会检查零分母，但没有处理实际工程实现中的全部溢出、下溢和数值稳定性问题。

原书的 `complex` 保持两个 `double` 成员，以及三个构造、分量读写、四个复合赋值接口。下方完整实现将类型名改为 `Complex`，`imag()` 改为 `imaginary()`；乘除公式和错误处理是补全。

```cpp
// 类定义片段：operator*= 与 operator/= 需在类外提供定义。
class complex {
    double re;
    double im;
public:
    complex(double r, double i) : re{r}, im{i} {}
    complex(double r) : re{r}, im{0} {}
    complex() : re{0}, im{0} {}
    double real() const { return re; }
    void real(double d) { re = d; }
    double imag() const { return im; }
    void imag(double d) { im = d; }
    complex& operator+=(complex z) { re += z.re; im += z.im; return *this; }
    complex& operator-=(complex z) { re -= z.re; im -= z.im; return *this; }
    complex& operator*=(complex);
    complex& operator/=(complex);
};
```

非成员运算符通过公开接口与成员复合赋值实现。原书还声明 `complex sqrt(complex);`，算法在别处。

```cpp
complex operator+(complex a, complex b) { return a += b; }
complex operator-(complex a, complex b) { return a -= b; }
complex operator-(complex a) { return {-a.real(), -a.imag()}; }
complex operator*(complex a, complex b) { return a *= b; }
complex operator/(complex a, complex b) { return a /= b; }
bool operator==(complex a, complex b)
{
    return a.real() == b.real() && a.imag() == b.imag();
}
bool operator!=(complex a, complex b) { return !(a == b); }
```

原书实际调用保留 `2.3`、`1/a`、`complex{1,2.3}`、比较和分支后赋值；完整程序也执行同样的计算路径，再用补充数据展示各运算的输出。

```cpp
void f(complex z)
{
    complex a{2.3};
    complex b{1 / a};
    complex c{a + z * complex{1, 2.3}};
    if (c != b) c = -(b / a) + 2 * b;
}
```

示例：[04_02_01_complex_arithmetic_and_operator_overloading.cpp](../examples/04_classes/04_02_01_complex_arithmetic_and_operator_overloading.cpp)。

```cpp
// 对应《A Tour of C++》§4.2.1，算术类型；原书第 35 页。
// 来源说明：原例补全：保留复数接口和 f 的原始运算数据，乘除算法与集中输出为补充。
// 把复数实现为具体算术类型：成员复合赋值与非成员对称运算配合。
// 最低所需标准：C++11。
#include <cassert>
#include <cmath>
#include <iostream>
#include <stdexcept>

class Complex {
public:
    // 默认构造初始化两个分量为零，避免未初始化的数值状态。
    Complex() : real_{0}, imaginary_{0} {}
    // 允许从实数隐式转为复数，使 2 * left 这类混合算术符合通常含义。
    Complex(double real) : real_{real}, imaginary_{0} {}
    Complex(double real, double imaginary) : real_{real}, imaginary_{imaginary} {}
    // const 读取适用于只读复数；类内定义隐式 inline，但不强制机器码展开调用。
    double real() const noexcept { return real_; }
    double imaginary() const noexcept { return imaginary_; }
    void real(double value) noexcept { real_ = value; }
    void imaginary(double value) noexcept { imaginary_ = value; }
    // 复合赋值需要访问内部表示，作为成员；返回当前对象引用，支持常规运算符使用。
    Complex& operator+=(Complex other) noexcept {
        real_ += other.real_; imaginary_ += other.imaginary_; return *this;
    }
    Complex& operator-=(Complex other) noexcept {
        real_ -= other.real_; imaginary_ -= other.imaginary_; return *this;
    }
    Complex& operator*=(Complex other) noexcept {
        // 先保存新实部，计算新虚部时仍使用旧的两个分量，避免更新顺序破坏公式。
        const double next_real = real_ * other.real_ - imaginary_ * other.imaginary_;
        imaginary_ = real_ * other.imaginary_ + imaginary_ * other.real_;
        real_ = next_real;
        return *this;
    }
    Complex& operator/=(Complex other) {
        // 按复数除法公式计算模的平方；教学实现适用于这些小数值，未覆盖数值极限处理。
        const double denominator = other.real_ * other.real_ + other.imaginary_ * other.imaginary_;
        // 先检查分母再修改对象；失败时被除对象保持原值，不能声明为 noexcept。
        if (denominator == 0) { throw std::domain_error{"zero complex divisor"}; }
        const double next_real = (real_ * other.real_ + imaginary_ * other.imaginary_) / denominator;
        imaginary_ = (imaginary_ * other.real_ - real_ * other.imaginary_) / denominator;
        real_ = next_real;
        return *this;
    }
private:
    double real_;
    double imaginary_;
};

// 非成员对称运算允许两侧使用同样的隐式转换；按值传入的 left 是副本，修改它不影响调用者。
Complex operator+(Complex left, Complex right) { return left += right; }
Complex operator-(Complex left, Complex right) { return left -= right; }
Complex operator*(Complex left, Complex right) { return left *= right; }
Complex operator/(Complex left, Complex right) { return left /= right; }
// 一元负号只依赖公开读取接口，因此不需要成为成员或友元。
Complex operator-(Complex value) { return {-value.real(), -value.imaginary()}; }
bool operator==(Complex left, Complex right) {
    // 相等运算保留两个分量的精确比较语义；数值计算的近似验证另用误差范围。
    return left.real() == right.real() && left.imaginary() == right.imaginary();
}
bool operator!=(Complex left, Complex right) { return !(left == right); }

void print(const char* label, Complex value) {
    std::cout << label << '=' << value.real() << ',' << value.imaginary() << '\n';
}

// 保留原书 f 的数据和运算次序；类型及分量接口采用本文件的命名。
void f(Complex z) {
    Complex a{2.3};
    Complex b{1 / a};
    Complex c{a + z * Complex{1, 2.3}};
    if (c != b) { c = -(b / a) + 2 * b; }
    // 原书未输出此中间结果；这里只验证补全算法得到有限分量。
    assert(std::isfinite(c.real()) && std::isfinite(c.imaginary()));
}

int main() {
    f(Complex{1, 2});
    const Complex left{1, 2};
    const Complex right{3, -1};
    print("sum", left + right);
    print("difference", left - right);
    print("product", left * right);
    print("quotient", (left * right) / right);
    print("negative", -left);
    // 整数 2 可经标准转换和单实数构造成为 Complex，再选择非成员乘法。
    print("scaled", 2 * left);
    const Complex round_trip = (left * right) / right;
    // 乘除往返可能产生舍入差异；只检查合理误差界，不断言浮点精确相等。
    assert(std::abs(round_trip.real() - left.real()) < 1e-10);
    assert(std::abs(round_trip.imaginary() - left.imaginary()) < 1e-10);
    std::cout << "different=" << std::boolalpha << (left != right) << '\n';
}
```

输出：

```text
sum=4,1
difference=-2,3
product=5,5
quotient=1,2
negative=-1,-2
scaled=2,4
different=true
```

`operator==` 保留复数分量精确比较的常规语义；本例没有用浮点精确相等作为断言。

### 4.2.2 容器（A Container）

来源：书内第 36—38 页；PDF 第 47—49 页。

容器（container）保存一组元素。
早期 `Vector` 已有大小、访问和基本不变式，却用 `new` 申请内存而从不释放，存在资源泄漏。
C++11 提供过垃圾收集接口，但不保证存在垃圾收集器；有些环境不能使用它，有些程序需要更明确的销毁时机。

析构函数（destructor）负责释放资源。
其名字是 `~` 加类名，没有返回类型。

构造函数申请元素存储、初始化成员和元素；析构函数用匹配的 `delete[]` 释放数组。
使用者像使用内建对象一样定义局部 `Vector`，无需显式释放。
嵌套作用域中的对象在离开该作用域时先销毁，外层对象稍后销毁；异常展开时也遵循相关析构规则。

RAII 是资源获取即初始化（Resource Acquisition Is Initialization）。
构造时取得资源，析构时释放资源。

将 `new`、`delete` 封装进维护不变式的资源句柄，可以减少应用代码中需要手动释放资源的路径，避免泄漏。
原书图示的句柄保存元素指针和长度，实际的元素数组位于对象之外。这种结构适合表示可变大小数据。

原书在这一阶段为 `Vector` 引入匹配的析构，并用循环将数组清零。

```cpp
// 类定义片段：本例 s 非负；下标、size 在别处定义，复制语义见 §4.6.1。
class Vector {
    double* elem;
    int sz;
public:
    Vector(int s) : elem{new double[s]}, sz{s}
    {
        for (int i = 0; i != s; ++i) elem[i] = 0;
    }
    ~Vector() { delete[] elem; }
    double& operator[](int i);
    int size() const;
};
void fct(int n)
{
    Vector v(n);
    { Vector v2(2 * n); } // 先销毁 v2。
} // 再销毁 v。
```

**可运行补全：** 下方用 `size_t`、数组值初始化和范围检查；具体观察大小是 3、2，原片段以 `n`、`2*n` 表示嵌套生命周期。

下面保留类内部的原始数组管理，以展示析构。
暂时禁用复制，避免浅复制造成重复释放；深复制见 §4.6.1。

示例：[04_02_02_raii_array_ownership_and_scope_lifetime.cpp](../examples/04_classes/04_02_02_raii_array_ownership_and_scope_lifetime.cpp)。

```cpp
// 对应《A Tour of C++》§4.2.2，容器；原书第 36 页。
// 来源说明：RAII 对照：原书以 int 大小和循环清零；本代码用 size_t、值初始化与范围检查。
// 构造获取数组、析构释放数组，观察嵌套作用域中 RAII 的清理时机。
// 最低所需标准：C++11。
#include <cassert>
#include <cstddef>
#include <iostream>
#include <stdexcept>

class Vector {
public:
    // 申请的数组由此对象独占；花括号值初始化让全部 double 元素开始为零。
    explicit Vector(std::size_t size) : elements_{new double[size]{}}, size_{size} {
        std::cout << "acquire " << size_ << '\n';
    }
    // 构造与析构配套：离开作用域自动清理，调用者不必手动安排 delete。
    ~Vector() {
        // 数组 new 必须匹配数组 delete[]，释放的是元素存储，不是自动对象 Vector 本身。
        delete[] elements_;
        std::cout << "release " << size_ << '\n';
    }
    // 暂时禁用复制，避免默认复制原始指针后两个析构函数重复释放同一数组。
    // 用户声明析构和复制操作也会影响隐式移动生成；完整复制、移动见 §4.6。
    Vector(const Vector&) = delete;
    Vector& operator=(const Vector&) = delete;
    double& operator[](std::size_t index) {
        // 只在 [0, size()) 内返回元素引用；越界通过异常拒绝，不执行无效访问。
        if (index >= size_) { throw std::out_of_range{"Vector index"}; }
        return elements_[index];
    }
    std::size_t size() const noexcept { return size_; }
private:
    // 这是拥有型指针，其职责来自类的构造和析构契约，原始指针本身不会自动释放资源。
    double* elements_;
    std::size_t size_;
};

int main() {
    Vector outer(3);
    {
        // inner 的作用域比 outer 短；先析构 inner，外层对象仍可继续使用。
        Vector inner(2);
        inner[0] = 7;
        assert(inner.size() == 2);
        std::cout << "inner[0]=" << inner[0] << '\n';
    }
    // 此输出发生在 inner 已释放之后；main 结束时 outer 再释放自己的数组。
    std::cout << "outer alive: " << outer.size() << '\n';
}
```

输出：

```text
acquire 3
acquire 2
inner[0]=7
release 2
outer alive: 3
release 3
```

析构中的输出仅用于观察顺序。
实际资源类的析构通常不输出，也不应让异常逃出；标准输出流默认不启用抛异常。
C++23 已移除早期垃圾收集支持接口，这不改变本节 RAII 规则。

### 4.2.3 初始化容器（Initializing Containers）

来源：书内第 38—39 页；PDF 第 49—50 页。

容器可以先创建指定数量的元素，再逐一赋值。
更常用的方式是通过初始化列表构造，或用 `push_back()` 向序列尾部添加元素。

C++11 的 `std::initializer_list<T>` 是编译器认识的标准库类型：花括号列表可以生成该类型的对象并传给相应构造函数。

原书用 `{1,2,3,4,5}` 和 `{1.23,3.45,6.7,8}` 初始化 `Vector`，构造函数分配存储，再用 `std::copy` 复制列表元素。

`push_back()` 适合不知道输入数量的情况。
`for (double value; input >> value;)` 每次成功读入后追加，遇到文件结束或格式错误停止；写成 `for` 让临时变量只存在于循环作用域。

返回容器时可以依赖移动和拷贝省略，见 §4.6.2。

原书把 `initializer_list::size()` 的无符号长度用 `static_cast<int>` 转为 `int`。
即使手写列表通常很小，类型系统仍要考虑类型的全部可能范围。

原书列出两种位宽下的有符号整数上界；这并不表示当前实现的 `int` 一定采用其中某种位宽。

| 位数 | 最大值 |
|---|---|
| 16 | 32,767 |
| 32 | 2,147,483,647 |

`static_cast` 不做值域检查；需要时先检查，尽量用类型一致的接口避免转换。
下面直接使用 `std::size_t` 长度，由标准 `vector` 管理追加与存储。

原书的两个初始化列表保持原值。需要前文 `Vector` 的初始化列表构造。

```cpp
Vector v1 = {1, 2, 3, 4, 5};
Vector v2 = {1.23, 3.45, 6.7, 8};
```

原始成员实现使用 `std::copy` 和有符号大小；这里只展示构造片段，需 `<initializer_list>`、`<algorithm>`，并假定列表长度能用 `int` 表示。

```cpp
Vector::Vector(std::initializer_list<double> lst)
    : elem{new double[lst.size()]}, sz{static_cast<int>(lst.size())}
{
    std::copy(lst.begin(), lst.end(), elem);
}
```

读入过程保留“成功读取再追加”的原循环；实际 `Vector` 还需默认构造、`push_back` 与正确的复制／移动语义。

```cpp
Vector read(std::istream& is)
{
    Vector v;
    for (double d; is >> d;) v.push_back(d);
    return v;
}
```

**存储对照：** 下面用标准容器实现相同接口，两个原列表都保留；额外的格式失败数据用于说明读取终止。

示例：[04_02_03_initializer_lists_and_stream_append.cpp](../examples/04_classes/04_02_03_initializer_lists_and_stream_append.cpp)。

```cpp
// 对应《A Tour of C++》§4.2.3，初始化容器；原书第 38 页。
// 来源说明：存储对照：保留两个原始初始化列表与读取循环，std::vector 管理存储。
// 初始化列表创建容器，push_back 接收未知数量的输入，输入提取失败时结束读取。
// 最低所需标准：C++11。
#include <cstddef>
#include <cassert>
#include <initializer_list>
#include <iostream>
#include <sstream>
#include <vector>

class Vector {
public:
    // 让成员 vector 默认构造为空容器，为逐次追加准备有效对象。
    Vector() = default;
    // 花括号元素列表传入 C++11 的 initializer_list；成员 vector 复制元素并拥有独立存储。
    Vector(std::initializer_list<double> values) : elements_{values} {}
    // 每次追加实际创建一个元素并增加 size；重新分配时先前元素引用可能失效。
    void push_back(double value) { elements_.push_back(value); }
    std::size_t size() const noexcept { return elements_.size(); }
    double operator[](std::size_t index) const { return elements_.at(index); }
private:
    std::vector<double> elements_;
};

Vector read(std::istream& input) {
    Vector result;
    // 只有提取成功才追加；value 的作用域限定在循环，EOF 或格式错误都会结束循环。
    for (double value; input >> value;) { result.push_back(value); }
    // 按值返回局部容器，允许 NRVO；未省略时可使用成员支持的移动，不返回局部引用。
    return result;
}

void print(const Vector& values) {
    for (std::size_t index = 0; index != values.size(); ++index) {
        if (index != 0) { std::cout << ' '; }
        std::cout << values[index];
    }
    std::cout << '\n';
}

int main() {
    const Vector listed{1, 2, 3, 4, 5};
    print(listed);
    // 原书第二个列表保留混合浮点与整数初始化器。
    const Vector listed_fractions{1.23, 3.45, 6.7, 8};
    print(listed_fractions);
    std::istringstream input{"6 7 8 stop 9"};
    // stop 不是 double，读取在此失败，后面的 9 不会被追加；失败流状态保持。
    const Vector parsed = read(input);
    // 同时验证成功读取的元素数和格式失败状态，不把输入终止误判为所有文本都已解析。
    assert(parsed.size() == 3 && input.fail());
    print(parsed);
    std::cout << "format error=" << std::boolalpha << input.fail() << '\n';
}
```

输出：

```text
1 2 3 4 5
1.23 3.45 6.7 8
6 7 8
format error=true
```

## 4.3 抽象类型（Abstract Types）

来源：书内第 39—42 页；PDF 第 50—53 页。

具体类型把表示放进类定义。
抽象类型（abstract type）分离调用接口和具体表示。
调用者通过指针或引用访问实际对象，无需知道派生对象的大小和布局。

原书据此认为对象必须在自由存储区分配。
这一限制并不成立：抽象类本身不能实例化，但具体派生对象可以是自动对象，再绑定到基类引用。

原书 `Container` 提供纯虚函数 `operator[]`、`size() const` 和虚析构函数。
`virtual` 表示可由派生类覆盖，`= 0` 表示纯虚函数（pure virtual function）。

仍有纯虚函数未得到实现时，类是抽象类，不能实例化。具体派生类必须提供所需覆盖才能创建对象。`use(Container&)` 只依赖接口，运行时调用实际对象的实现。
为多种实现提供公共接口的类型称为多态类型（polymorphic type）。

`Vector_container : public Container` 表示公开派生；也可称派生类／基类或子类／超类。
派生类继承基类成员，相应成员函数覆盖（override）基类虚函数。

向量版本把具体 `Vector` 作为成员，通过转发实现接口。
其析构函数体结束后，成员 `Vector` 会自动析构。
接收大小的构造函数把所需元素数转发给成员；本例另支持初始化列表构造。

链表版本可以用 `std::list<double>` 实现同一接口，逐个前进查找下标，找不到就抛出 `out_of_range`。
链表下标访问通常具有线性复杂度，明显慢于向量的常数时间访问。
这里用它展示不同表示，并不建议为链表设计下标接口。

链表版本可默认构造为空容器，也可用初始化列表给定元素。

无数据的抽象接口通常不需要用户定义的构造函数；它仍有隐式默认构造函数，并非完全“没有构造函数”。
通过基类指针销毁对象时，需要虚析构函数，让最派生对象及其成员、基类的清理完整执行。
增加新的实现或改变链表表示时，依赖稳定接口的使用函数不需要重新编译。

代价是通过指针／引用间接操作。
下面实现两种容器，并补上原书向量示例所需的初始化列表构造函数。

原书接口使用 `int` 大小和下标；向量实现转发给前文的具体 `Vector`，链表实现逐个减少索引。

```cpp
// 接口片段：需要前文的 Vector，以及 <list>、<initializer_list>、<stdexcept>。
class Container {
public:
    virtual double& operator[](int) = 0;
    virtual int size() const = 0;
    virtual ~Container() {}
};
class Vector_container : public Container {
    Vector v;
public:
    Vector_container(int s) : v(s) {}
    Vector_container(std::initializer_list<double> il) : v(il) {} // 补足原 g() 所需构造。
    ~Vector_container() {}
    double& operator[](int i) { return v[i]; }
    int size() const { return v.size(); }
};
class List_container : public Container {
    std::list<double> ld;
public:
    List_container() {}
    List_container(std::initializer_list<double> il) : ld{il} {}
    ~List_container() {}
    double& operator[](int i)
    {
        for (auto& x : ld) {
            if (i == 0) return x;
            --i;
        }
        throw std::out_of_range{"List container"};
    }
    int size() const { return static_cast<int>(ld.size()); } // 原书隐式转换，例中长度可表示。
};
```

原书 `use()` 逐元素输出。两个对象分别有 11 和 9 个元素，原始顺序如下。

```cpp
// 使用片段：需 <iostream>；前面的类型实现完整后可调用。
void use(Container& c)
{
    const int sz = c.size();
    for (int i = 0; i != sz; ++i) std::cout << c[i] << '\n';
}
void g()
{
    Vector_container vc{10, 9, 8, 7, 6, 5, 4, 3, 2, 1, 0};
    use(vc);
}
void h()
{
    List_container lc = {1, 2, 3, 4, 5, 6, 7, 8, 9};
    use(lc);
}
```

**可运行对照：** 下方将接口大小改为 `size_t`，向量表示交给标准 `vector`，并把每个容器的一组元素输出在同一行；原始元素数量和顺序保留。

示例：[04_03_abstract_container_and_multiple_implementations.cpp](../examples/04_classes/04_03_abstract_container_and_multiple_implementations.cpp)。

```cpp
// 对应《A Tour of C++》§4.3，抽象类型；原书第 39 页。
// 来源说明：接口对照：保留原书十一项向量与九项链表数据，大小类型和输出排版作了调整。
// 抽象接口屏蔽具体表示，同一使用函数对向量与链表实现进行虚调用。
// 最低所需标准：C++11。
#include <cstddef>
#include <cassert>
#include <initializer_list>
#include <iostream>
#include <list>
#include <stdexcept>
#include <vector>

// 纯虚函数使 Container 成为抽象类；不能创建它本身的完整对象。
class Container {
public:
    // 派生类要提供有效元素访问；返回引用使抽象接口仍可支持修改元素。
    virtual double& operator[](std::size_t index) = 0;
    virtual std::size_t size() const = 0;
    // 经基类指针删除派生对象时，需要虚析构让最派生类及其成员完整清理。
    virtual ~Container() = default;
};

// 公开派生表达接口继承，成员 vector 提供具体存储和常数时间下标访问。
class VectorContainer : public Container {
public:
    // 大小构造转发给存储成员；标准 vector 在此把 double 元素值初始化为零。
    explicit VectorContainer(std::size_t size) : elements_(size) {}
    VectorContainer(std::initializer_list<double> values) : elements_{values} {}
    double& operator[](std::size_t index) override { return elements_.at(index); }
    std::size_t size() const override { return elements_.size(); }
private:
    std::vector<double> elements_;
};

// 另一具体表示实现同一接口；链表只能逐步前进，随机下标访问是线性复杂度。
class ListContainer : public Container {
public:
    // 无实参创建空链表；初始化列表构造则直接提供元素。
    ListContainer() = default;
    ListContainer(std::initializer_list<double> values) : elements_{values} {}
    double& operator[](std::size_t index) override {
        // 找到原元素并返回其引用，而不是返回局部副本的引用；遍历完仍找不到就抛异常。
        for (double& value : elements_) {
            if (index == 0) { return value; }
            --index;
        }
        throw std::out_of_range{"ListContainer index"};
    }
    std::size_t size() const override { return elements_.size(); }
private:
    std::list<double> elements_;
};

// 按基类引用借用对象，既不复制也不切片；size 和下标调用由实际派生类型提供。
void use(Container& container) {
    for (std::size_t index = 0; index != container.size(); ++index) {
        if (index != 0) { std::cout << ' '; }
        std::cout << container[index];
    }
    std::cout << '\n';
}

int main() {
    // 具体派生对象可以是局部对象，再交给基类引用；抽象接口不要求对象必须堆分配。
    VectorContainer vector{10, 9, 8, 7, 6, 5, 4, 3, 2, 1, 0};
    ListContainer list{1, 2, 3, 4, 5, 6, 7, 8, 9};
    use(vector);
    use(list);
    // 原书两组数据大小不同；同一 use 只依赖各自 size 和下标接口。
    assert(vector.size() == 11 && list.size() == 9);
    VectorContainer sized(2);
    ListContainer empty;
    assert(sized.size() == 2 && empty.size() == 0);
}
```

输出：

```text
10 9 8 7 6 5 4 3 2 1 0
1 2 3 4 5 6 7 8 9
```

## 4.4 虚函数（Virtual Functions）

来源：书内第 42 页；PDF 第 53—53 页。

经 `Container&` 调用下标函数，必须根据实际对象选择向量或链表实现。
虚函数调用提供运行时派发（dynamic dispatch）；调用者不必知道对象的具体布局。

常见实现把虚函数对应到虚函数表（virtual function table，vtbl）中的索引。
表保存相应函数地址，对象中通常有指向表的指针。
不同派生类的表分别指向自己的下标、大小和析构实现，所以同一调用表达式可以选择不同函数。

原书用图展示这两张表，并估算每个多态对象多一个指针、每个类多一张表。
原书还估计，相比普通调用，虚调用增加的开销约在 25% 内。
这些是常见实现和当时的经验估计，不是标准保证。

多重继承、ABI 和编译器优化都可能改变布局与成本；编译器知道实际类型时，也可能去虚化调用。
标准保证的是虚函数调用选择最终覆盖者，不保证存在某种固定结构的 vtbl。

原书在这里再次使用 §4.3 的 `use(Container&)`。同样的 `c[i]` 调用，在 `g()` 中派发到向量实现，在 `h()` 中派发到链表实现。图中两张表的项目保留如下；这是原书说明的常见实现模型。

| 对象的动态类型 | 表中的三个函数 |
|---|---|
| `Vector_container` | `operator[]`、`size`、`~Vector_container` |
| `List_container` | `operator[]`、`size`、`~List_container` |

**补充示例：** 下方 `Operation`、`Double`、`Increment` 用更小的整数接口演示同一派发机制，不是原书的容器代码。

示例：[04_04_virtual_dispatch_through_base_references.cpp](../examples/04_classes/04_04_virtual_dispatch_through_base_references.cpp)。

```cpp
// 对应《A Tour of C++》§4.4，虚函数；原书第 42 页。
// 来源说明：补充示例：原书本节再次使用 Container，Operation 是同一派发机制的整数对照。
// 通过同一个基类引用调用不同最终覆盖者，展示虚函数运行时派发。
// 最低所需标准：C++11。
#include <cassert>
#include <iostream>

class Operation {
public:
    // 接口只有操作约定，派生实现决定如何计算；纯虚函数要求具体派生类补足实现。
    virtual int apply(int value) const = 0;
    // 公共虚析构函数保证经基类指针删除对象时，能完整清理派生对象。
    virtual ~Operation() = default;
};

// override 检查签名匹配，Double 与 Increment 分别提供不同的最终覆盖函数。
class Double : public Operation {
public:
    int apply(int value) const override { return value * 2; }
};

class Increment : public Operation {
public:
    int apply(int value) const override { return value + 1; }
};

// 只读基类引用保留动态类型，调用根据实际对象派发，不是按基类值复制。
// 虚表是常见实现方式，标准不规定固定表布局或某个确定的调用开销。
int calculate(const Operation& operation, int value) { return operation.apply(value); }

int main() {
    const Double twice;
    const Increment plus_one;
    // 同一调用表达式得到两种结果，核对的是覆盖实现的选择与计算规则。
    assert(calculate(twice, 3) == 6 && calculate(plus_one, 3) == 4);
    std::cout << "double=" << calculate(twice, 3) << '\n';
    std::cout << "increment=" << calculate(plus_one, 3) << '\n';
}
```

输出：

```text
double=6
increment=4
```

## 4.5 类层次（Class Hierarchies）

来源：书内第 42—45 页；PDF 第 53—56 页。

类层次（class hierarchy）用派生关系组织类，表达本来就有层次的概念。
例如消防车属于卡车，卡车属于车辆；笑脸属于圆，圆属于形状。

原书的形状层次为 `Shape` 下有 `Circle`、`Triangle`，`Smiley` 再派生自 `Circle`。
层次可以有多层、多条分支，既增加灵活性，也可能让设计更混乱。
因此，应将它用于关系明确的概念。

`Shape` 接口定义中心、移动、绘制、旋转和虚析构函数。
通用函数通过 `Shape*` 集合操作所有形状，例如逐一调用 `rotate(angle)`。
`Circle` 保存中心与半径，使用这些状态实现接口。

圆绕自身中心旋转后几何形状不变，因此其旋转可以为空操作。
`Smiley` 重用圆的表示和行为，再保存眼睛集合、嘴巴，并增加 `add_eye`、`set_mouth` 和 `wink` 等操作。

笑脸绘制先显式调用 `Circle::draw()` 绘制轮廓，再调用各眼睛和嘴巴的虚函数。
原书用拥有型原始指针，析构时逐一 `delete` 眼睛和嘴巴。

本例改用 C++11 已有的 `unique_ptr`，让成员自动释放；这也是 §4.5.4 的推荐方向。
原书 `Smiley::draw` 的定义遗漏了声明中的 `const`，这一点已核对 PDF 原页；本例统一保留 `const`。

构造时嘴巴为空，因此绘制前检查它，避免空指针调用。

通过基类指针销毁派生对象，虚析构保证调用最派生类的析构函数，再自动清理成员和基类。
没有正确的虚析构，经基类指针删除派生对象会导致未定义行为。
原书把眼睛与嘴巴的具体摆放留给使用者；下面的移动操作把所有子形状平移相同偏移，保持相对位置。

任意角度旋转和更完整图形系统不在本例范围内。

原书 `Shape` 的完整接口是中心、移动、绘制、旋转与虚析构；`Circle` 保存 `Point x`、`int r`，提供空旋转实现。原书的 `Smiley` 则拥有裸指针眼睛和嘴巴：

```cpp
// 类定义片段：需要前文 Shape、Circle、Point 和 <vector>；省略的函数需另行定义。
class Smiley : public Circle {
public:
    Smiley(Point p, int r) : Circle{p, r}, mouth{nullptr} {}
    ~Smiley()
    {
        delete mouth;
        for (auto p : eyes) delete p;
    }
    void move(Point to);
    void draw() const;
    void rotate(int);
    void add_eye(Shape* s) { eyes.push_back(s); }
    void set_mouth(Shape* s);
    virtual void wink(int i);
private:
    std::vector<Shape*> eyes;
    Shape* mouth;
};
```

析构要求每个子形状由笑脸唯一拥有，不能把同一对象同时作为两个子形状，也不能在其他地方重复释放；绘制前必须已经安装有效嘴巴。此类阶段尚需禁止浅复制。

```cpp
// 编译错误：原书类声明是 draw() const，但此类外定义遗漏 const。
void Smiley::draw()
{
    Circle::draw();
    for (auto p : eyes) p->draw();
    mouth->draw();
}
```

补齐 `const` 才与声明一致；若未安装嘴巴而运行最后一行，另会触发空指针解引用的未定义行为。这里只展示原页错误，不执行。

**所有权对照：** 下方保留相同形状接口及组合关系，使用 `unique_ptr`、检查空嘴巴，图形画布改为文字输出。

示例：[04_05_shape_hierarchy_and_composite_ownership.cpp](../examples/04_classes/04_05_shape_hierarchy_and_composite_ownership.cpp)。

```cpp
// 对应《A Tour of C++》§4.5，类层次；原书第 42 页。
// 来源说明：所有权对照：原书使用裸拥有指针；本代码改为 unique_ptr，补 const、空值检查和文字画布。
// 形状层次结合接口继承、实现继承和拥有子形状的组合，明确观察指针与所有权。
// 最低所需标准：C++11。
#include <cstddef>
#include <cassert>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <utility>
#include <vector>

struct Point { int x; int y; };

// Shape 给出公共多态接口；中心、移动、绘制和旋转由具体派生类实现。
class Shape {
public:
    virtual Point center() const = 0;
    virtual void move(Point to) = 0;
    virtual void draw() const = 0;
    virtual void rotate(int angle) = 0;
    // unique_ptr<Shape> 删除派生对象时依赖虚析构，随后派生类成员也自动析构。
    virtual ~Shape() = default;
};

class Circle : public Shape {
public:
    // 圆的表示由中心与半径构成，构造检查半径非负；本例坐标计算保持 int 范围。
    Circle(Point center, int radius) : center_{center}, radius_{radius} {
        if (radius < 0) { throw std::invalid_argument{"negative radius"}; }
    }
    Point center() const override { return center_; }
    void move(Point to) override { center_ = to; }
    void draw() const override {
        std::cout << "circle " << center_.x << ',' << center_.y << " r=" << radius_ << '\n';
    }
    // 圆绕自己的中心旋转不改变轮廓，因此该实现为空操作。
    void rotate(int) override {}
private:
    Point center_;
    int radius_;
};

class Smiley : public Circle {
public:
    // 实现继承复用圆的初始化；unique_ptr 嘴巴默认为空，眼睛 vector 默认为空。
    Smiley(Point center, int radius) : Circle{center, radius} {}
    // 按值参数取得眼睛所有权；拒绝空眼睛，维持后续绘制可安全解引用的约束。
    void add_eye(std::unique_ptr<Shape> eye) {
        if (!eye) { throw std::invalid_argument{"null eye"}; }
        // std::move 不自行释放或转移资源，真正转移在 unique_ptr 移动构造中。
        // 插入失败时局部 eye 仍负责清理；成功后 eyes_ 里的元素拥有对象。
        eyes_.push_back(std::move(eye));
    }
    // 移动赋值释放旧嘴巴，并让成员拥有新对象；空指针允许表示尚未安装嘴巴。
    void set_mouth(std::unique_ptr<Shape> mouth) { mouth_ = std::move(mouth); }
    void move(Point to) override {
        // 将全部子形状平移相同偏移量，再更新圆中心，保持原来的相对位置。
        const Point from = center();
        for (auto& eye : eyes_) { translate(*eye, to.x - from.x, to.y - from.y); }
        if (mouth_) { translate(*mouth_, to.x - from.x, to.y - from.y); }
        Circle::move(to);
    }
    void draw() const override {
        // 限定调用圆的实现绘制脸部轮廓；子形状的 draw 仍通过虚函数选择自己的实现。
        Circle::draw();
        for (const auto& eye : eyes_) { eye->draw(); }
        // 嘴巴允许为空，解引用之前必须检查；原书简化绘制代码省去了这一边界。
        if (mouth_) { mouth_->draw(); }
    }
    void rotate(int angle) override {
        // 本教学实现只接受整圈旋转，未实现任意角度的子形状坐标变换。
        if (angle % 360 != 0) {
            throw std::invalid_argument{"this example supports whole-turn rotations"};
        }
    }
    // wink 是 Smiley 新引入的虚操作，基类不存在相同接口，因此不能标 override。
    virtual void wink(std::size_t index) {
        if (index >= eyes_.size()) { throw std::out_of_range{"eye index"}; }
        std::cout << "wink " << index << '\n';
    }
private:
    static void translate(Shape& shape, int dx, int dy) {
        const Point current = shape.center();
        shape.move({current.x + dx, current.y + dy});
    }
    // 成员容器持有子形状唯一所有权；face 析构会自动销毁眼睛与嘴巴。
    std::vector<std::unique_ptr<Shape>> eyes_;
    std::unique_ptr<Shape> mouth_;
};

// 这里的原始指针只是观察已有对象，不拥有也不删除；调用者保证它们非空且仍存活。
void rotate_all(const std::vector<Shape*>& shapes, int angle) {
    for (Shape* shape : shapes) { shape->rotate(angle); }
}

int main() {
    Smiley face{{0, 0}, 5};
    face.add_eye(std::unique_ptr<Shape>{new Circle{{-1, 1}, 1}});
    face.add_eye(std::unique_ptr<Shape>{new Circle{{1, 1}, 1}});
    face.set_mouth(std::unique_ptr<Shape>{new Circle{{0, -1}, 1}});
    // 基类引用保留 Smiley 动态类型；移动和绘制经公共接口调用，不发生切片。
    Shape& shape = face;
    shape.move({2, 3});
    rotate_all({&shape}, 360);
    shape.draw();
    face.wink(0);
    assert(shape.center().x == 2 && shape.center().y == 3);
}
```

输出：

```text
circle 2,3 r=5
circle 1,4 r=1
circle 3,4 r=1
circle 2,2 r=1
wink 0
```

本例用文字输出代替图形画布，保留接口派发和组合关系。
`Shape*` 集合不拥有对象；真正所有权由局部对象与 `unique_ptr` 成员持有。

### 4.5.1 显式覆盖（Explicit Overriding）

来源：书内第 45—46 页；PDF 第 56—57 页。

派生类函数以符合覆盖规则的名字、参数及限定符覆盖基类虚函数。
大型层次中，拼写错误或类型差异可能使本想覆盖虚函数的声明变成另一个函数，且没有明显诊断。
C++11 的 `override` 明确声明覆盖意图；不存在可覆盖的基类虚函数时，编译器必须拒绝该声明。

原书给 `Smiley::move`、`draw() const`、`rotate` 加 `override`；把 `move` 误写成 `mve`，或给新增的 `wink` 加 `override`，都会出错，因为基类没有对应虚函数。

成员函数上的 `const` 也是匹配的一部分，忘记它不会覆盖 `const` 版本。
参数、cv/ref 限定等必须满足覆盖规则；某些返回类型允许协变。
因此，不能简单理解为声明中的所有文本都必须完全相同。

已是虚函数的覆盖函数无需再次写 `virtual`，写 `override` 更直接。

原书是在上一节完整 `Smiley` 类中将三项声明改为：

```cpp
// 成员声明片段：位于派生自 Circle 的 Smiley 内。
void move(Point to) override;
void draw() const override;
void rotate(int) override;
virtual void wink(int i); // 新增操作，不是覆盖。
```

原书 `mve(Point) override` 是函数名拼错的错误，`wink(int) override` 则没有基类候选；下方只保留绘制继承链作补充演示。

示例：[04_05_01_explicit_overrides_and_base_calls.cpp](../examples/04_classes/04_05_01_explicit_overrides_and_base_calls.cpp)。

```cpp
// 对应《A Tour of C++》§4.5.1，显式覆盖；原书第 45 页。
// 来源说明：覆盖补充：原书完整 Smiley 有 move/draw/rotate；本代码缩为绘制继承链。
// 用 override 明确覆盖意图；区分调用基类实现与新增虚操作。
// 最低所需标准：C++11。
#include <cassert>
#include <iostream>

class Shape {
public:
    // const 是覆盖签名的一部分；派生函数漏写 const 就不会覆盖这一函数。
    virtual void draw() const = 0;
    virtual ~Shape() = default;
};

class Circle : public Shape {
public:
    // override 要求存在匹配的基类虚函数；函数名拼错或参数不匹配时，编译器会拒绝声明。
    void draw() const override { std::cout << "circle\n"; }
};

class Smiley : public Circle {
public:
    void draw() const override {
        // 限定名直接复用基类绘制，再加笑脸行为；此处不是重新经虚调用选择 Smiley。
        Circle::draw();
        std::cout << "smile\n";
    }
    // wink 首次引入虚接口，基类没有可供覆盖的对应函数，使用 virtual 而不是 override。
    virtual void wink(int eye) {
        // 本例眼编号前置条件只由调试断言检查；不在此实现完整眼睛集合和边界管理。
        assert(eye >= 0);
        std::cout << "wink " << eye << '\n';
    }
};

int main() {
    Smiley smiley;
    // 经只读 Shape 引用调用，仍选择 Smiley 的 const draw 覆盖实现。
    const Shape& shape = smiley;
    shape.draw();
    smiley.wink(1);
}
```

输出：

```text
circle
smile
wink 1
```

已单独验证缺少 `const` 的 `draw() override` 和 `wink(int) override`：编译器均拒绝其“未覆盖任何基类虚函数”。
错误版本不作为可构建示例保存。

### 4.5.2 层次的两种收益（Benefits from Hierarchies）

来源：书内第 46—47 页；PDF 第 57—58 页。

类层次主要有两种作用：

| 方式 | 作用 | 原书示例 |
|---|---|---|
| 接口继承（interface inheritance） | 派生对象可经基类接口使用；基类常是抽象类 | `Container`、`Shape` |
| 实现继承（implementation inheritance） | 基类提供数据和函数，减少派生类实现工作 | `Smiley` 使用 `Circle` 的构造和绘制 |

具体类常用于创建局部对象，通过名字访问，并按值复制。
多态层次对象则常通过指针或引用使用，需要动态选择具体类型时可在自由存储区创建。

原书 `read_shape(istream&)` 从输入识别 `Kind`，用 `switch` 创建圆、三角形或笑脸；笑脸还安装眼睛与嘴巴。
用户把结果放入形状集合，统一绘制和旋转，无需知道每个元素是哪种派生类。

使用这些对象的函数可以复用，新类型也能通过公共接口加入。

创建对象的工厂需要了解具体类型，但通用绘制逻辑不需要。
改变类型清单往往需要修改工厂，不需要修改稳定的使用逻辑。
原书把原始指针所有权交给 `user()`，由它循环删除，并依赖 `Shape` 的虚析构释放派生类资源。

原书简化了输入循环和错误处理。输入失败时，仍必须避免创建无效对象或遗漏资源释放。
下面保留类型枚举、工厂与统一使用，改用 RAII 返回所有权。圆、三角形的坐标及笑脸子形状关系见 §4.5。

原书工厂返回 `Shape*`，而不是智能指针。三个分支的形状数据分别为：圆 `{Point,int}`、三角形 `{Point,Point,Point}`、笑脸 `{Point,int,Shape,Shape,Shape}`。原书省略读取细节，下面保留工厂的所有创建操作，注释中的变量必须先从输入取得。

```cpp
// 接口片段：需 <iostream> 和前文 Shape/Circle/Triangle/Smiley；读取过程由应用提供。
enum class Kind { circle, triangle, smiley };
Shape* read_shape(std::istream& is)
{
    // 读取头部，得到 Kind k；读取各分支所需的 p、r、p1、p2、p3、e1、e2、m。
    switch (k) {
    case Kind::circle: return new Circle{p, r};
    case Kind::triangle: return new Triangle{p1, p2, p3};
    case Kind::smiley: {
        Smiley* ps = new Smiley{p, r};
        ps->add_eye(e1);
        ps->add_eye(e2);
        ps->set_mouth(m);
        return ps;
    }
    }
}
```

这是原书的未补全接口草图，不是可独立编译的定义；实际代码还须定义所有读取变量、处理输入失败与未识别种类，避免走到非 `void` 函数末尾。

```cpp
// 资源泄漏：若读取、绘制或旋转抛异常，原书末尾的 delete 循环可能被跳过。
void user()
{
    std::vector<Shape*> v;
    while (std::cin) v.push_back(read_shape(std::cin));
    draw_all(v);
    rotate_all(v, 45);
    for (auto p : v) delete p;
}
```

**工厂对照：** 下方提前采用 §4.5.4 的唯一所有权，并简化几何输入为半径或方向角；保留三种形状与 45 度旋转。完整眼睛、嘴巴的组合另见 §4.5。

示例：[04_05_02_shape_factory_and_inheritance_roles.cpp](../examples/04_classes/04_05_02_shape_factory_and_inheritance_roles.cpp)。

```cpp
// 对应《A Tour of C++》§4.5.2，层次的两种收益；原书第 46 页。
// 来源说明：工厂对照：保留三种形状与45度旋转，几何读取被简化，提前使用唯一所有权。
// 区分形状公共接口与圆的实现复用；工厂选择具体类型，使用层保持统一。
// 最低所需标准：C++11。
#include <cassert>
#include <iostream>
#include <memory>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

// 工厂把输入名字映射为作用域枚举 Kind 的枚举项；类型清单属于创建逻辑，而非通用绘制逻辑。
enum class Kind { circle, triangle, smiley };

// 接口继承让不同形状能统一存放并调用；虚析构保证基类智能指针删除派生对象。
class Shape {
public:
    virtual void draw() const = 0;
    virtual void rotate(int angle) = 0;
    virtual ~Shape() = default;
};

class Circle : public Shape {
public:
    // 圆的具体表示和约束由构造建立，拒绝负半径；构造失败不产生有效对象。
    explicit Circle(int radius) : radius_{radius} {
        if (radius < 0) { throw std::invalid_argument{"negative radius"}; }
    }
    void draw() const override { std::cout << "circle r=" << radius_ << '\n'; }
    void rotate(int) override {}
private:
    int radius_;
};

class Triangle : public Shape {
public:
    void draw() const override { std::cout << "triangle angle=" << angle_ << '\n'; }
    // 文字画布只保存方向角，演示旋转接口的不同实现；本例相加不会溢出 int。
    void rotate(int angle) override { angle_ = (angle_ + angle) % 360; }
private:
    int angle_ = 0;
};

class Smiley : public Circle {
public:
    // 实现继承复用圆的表示和构造；这个工厂示例省去眼睛、嘴巴，完整组合见 §4.5。
    explicit Smiley(int radius) : Circle{radius} {}
    void draw() const override {
        // 显式复用圆的轮廓绘制，再补笑脸行为；与 Shape 公共接口的虚派发职责不同。
        Circle::draw();
        std::cout << "smile\n";
    }
};

// 工厂可知道具体类型，返回值则通过基类接口表达对象，并传递唯一所有权。
std::unique_ptr<Shape> read_shape(std::istream& input) {
    std::string name;
    if (!(input >> name)) {
        // 本例输入结束以空智能指针表示；缺失必要数据、未知名字则通过异常报告。
        if (input.eof()) { return {}; }
        throw std::runtime_error{"cannot read shape"};
    }
    Kind kind;
    if (name == "circle") { kind = Kind::circle; }
    else if (name == "triangle") { kind = Kind::triangle; }
    else if (name == "smiley") { kind = Kind::smiley; }
    else { throw std::invalid_argument{"unknown shape"}; }
    switch (kind) {
    case Kind::circle:
    case Kind::smiley: {
        int radius = 0;
        // 先完整读取必要数据，再创建对象，避免把失败输入当成有效形状。
        if (!(input >> radius)) { throw std::runtime_error{"missing radius"}; }
        // C++11 将新对象立即交给 unique_ptr 管理；C++14 可用 make_unique 替代这种创建写法。
        if (kind == Kind::circle) { return std::unique_ptr<Shape>{new Circle{radius}}; }
        return std::unique_ptr<Shape>{new Smiley{radius}};
    }
    case Kind::triangle:
        return std::unique_ptr<Shape>{new Triangle{}};
    }
    throw std::logic_error{"unhandled shape kind"};
}

// 只读集合引用不复制也不接管指针；无需知道每个元素实际属于哪种形状。
void draw_all(const std::vector<std::unique_ptr<Shape>>& shapes) {
    for (const auto& shape : shapes) { shape->draw(); }
}

int main() {
    std::istringstream input{"circle 2 triangle smiley 3"};
    std::vector<std::unique_ptr<Shape>> shapes;
    // 成功读取才移动所有权入容器；读取或插入失败时，已有拥有者仍负责释放对象。
    while (auto shape = read_shape(input)) { shapes.push_back(std::move(shape)); }
    assert(shapes.size() == 3);
    // 通过统一接口选择各自覆盖函数，main 结束时容器销毁全部拥有的形状。
    for (auto& shape : shapes) { shape->rotate(45); }
    draw_all(shapes);
}
```

输出：

```text
circle r=2
triangle angle=45
circle r=3
smile
```

文字画布只展示旋转状态。
`Triangle` 用角度表示方向，本例的 `Smiley` 省去了眼睛和嘴巴。
完整组合关系已在 §4.5 的独立示例中实现。

### 4.5.3 层次导航（Hierarchy Navigation）

来源：书内第 47 页；PDF 第 58—58 页。

工厂返回 `Shape*` 让所有形状统一使用，但 `wink()` 只存在于 `Smiley`。
必要时可用 `dynamic_cast` 恢复更具体的类型信息。

对多态基类指针做 `dynamic_cast<Smiley*>`，若实际对象是 `Smiley` 或其派生类，返回相应指针；不匹配时返回 `nullptr`。
其他类型也属于正常输入时，可以使用指针转换并检查结果。
在条件中声明变量，有助于限制其作用域。

如果“不匹配”表示失败，使用 `dynamic_cast<Smiley&>`；失败抛出 `<typeinfo>` 中的 `std::bad_cast`，调用者在合适层次处理。
转换前仍要保证所解引用的原指针有效；引用转换不能把空指针解引用变安全。

尽量通过公共虚接口完成工作，谨慎使用运行时类型信息。
将对象交给只接受基类接口的系统后，取回对象时有时必须恢复原类型。
这类查询也常称“is kind of”或“is instance of”。

原书的两个查询形式如下。需要 `<typeinfo>`，以及前文多态 `Shape`、`Smiley` 与工厂；第二种写法要求 `ps` 非空且指向有效对象。

```cpp
// 指针查询片段：不匹配属于可处理的另一种输入。
Shape* ps{read_shape(std::cin)};
if (Smiley* p = dynamic_cast<Smiley*>(ps)) {
    // p 指向笑脸，可以使用 p->wink(...)。
} else {
    // 不是笑脸，尝试其他操作。
}
```

```cpp
// 引用查询片段：转换失败抛 std::bad_cast，交给调用层处理。
Smiley& r{dynamic_cast<Smiley&>(*ps)};
```

本例同时验证成功、指针失败和引用失败。

示例：[04_05_03_dynamic_cast_pointer_and_reference_failures.cpp](../examples/04_classes/04_05_03_dynamic_cast_pointer_and_reference_failures.cpp)。

```cpp
// 对应《A Tour of C++》§4.5.3，层次导航；原书第 47 页。
// 来源说明：查询补全：保留指针失败与引用异常，工厂数据替换为存活的局部对象。
// 层次导航用 dynamic_cast 查询派生类型，区分指针失败与引用失败。
// 最低所需标准：C++11。
#include <cassert>
#include <iostream>
#include <typeinfo>

class Shape {
public:
    // 虚析构使 Shape 成为多态基类，为这类运行时向下转换提供类型信息。
    virtual ~Shape() = default;
};
class Circle : public Shape {};
class Smiley : public Circle {
public:
    void wink() const { std::cout << "wink\n"; }
};

int main() {
    Smiley smiley;
    Circle circle;
    // 原始指针只借用局部对象，既不转移所有权也不负责删除；两对象在循环期间存活。
    Shape* shapes[] = {&smiley, &circle};
    for (Shape* shape : shapes) {
        // 指针转换成功才调用专有操作；不匹配返回 nullptr，是本循环允许的正常分支。
        if (auto* face = dynamic_cast<Smiley*>(shape)) { face->wink(); }
        else { std::cout << "not a smiley\n"; }
    }
    bool rejected = false;
    try {
        // 引用转换要求对象属于所需类型；实际对象是 Circle，转换失败将抛出 bad_cast。
        (void)dynamic_cast<Smiley&>(circle);
    } catch (const std::bad_cast&) {
        // 在能处理失败的位置捕获引用转换异常；转换并不会把 Circle 改造成 Smiley。
        rejected = true;
        std::cout << "reference cast failed\n";
    }
    // 核对引用转换的失败契约，而不是根据对象地址或实现的虚表布局判断类型。
    assert(rejected);
}
```

输出：

```text
wink
not a smiley
reference cast failed
```

### 4.5.4 避免资源泄漏（Avoiding Resource Leaks）

来源：书内第 47—48 页；PDF 第 58—59 页。

返回原始指针的工厂有两处明显风险：调用者忘记删除返回对象；容器只销毁指针，调用者忘记删除所指对象。
工厂若返回指向自由存储区对象的拥有型原始指针，就需要额外约定谁负责释放，容易遗漏这一职责。

改为返回 `std::unique_ptr<Shape>`，并用 `vector<unique_ptr<Shape>>` 保存对象。
唯一所有权随移动传递，拥有者离开作用域就删除对象；容器销毁时会销毁每个智能指针。

原书 C++11 写法是 `unique_ptr<Shape>{new Circle{...}}`；C++14 可用 `std::make_unique`，本例保留最低 C++11 支持。

使用集合的绘制和旋转函数要相应接受智能指针容器，仍通过 `->` 调用虚函数。
类似 `_all` 函数很多时，可用 §5.5 的泛型方式减少重复。
异常发生时，同样依靠 RAII 清理已经创建的对象，而非只在正常路径执行末尾的 `delete` 循环。

原书把相同工厂改为 `unique_ptr<Shape>`。圆分支仍传入原来的中心与半径，其余读取过程省略。

```cpp
// 工厂返回片段：位于 circle 分支，p/r 已成功读取。
return std::unique_ptr<Shape>{new Circle{p, r}};
```

原书使用端保留绘制和 45 度旋转，末尾无需 `delete` 循环。

```cpp
// 使用片段：read_shape 在此是智能指针版本；各 _all 接受同类容器。
void user()
{
    std::vector<std::unique_ptr<Shape>> v;
    while (std::cin) v.push_back(read_shape(std::cin));
    draw_all(v);
    rotate_all(v, 45);
}
```

智能指针解决对象释放，但输入结束后不能盲目插入空指针再解引用；实际读取版见上一节。下方对象计数与布尔失败输入是补充验证。

本例通过对象计数展示：成功创建对象后，即使抛出异常，
所有已存入容器的对象仍会释放。

示例：[04_05_04_unique_ownership_and_exception_cleanup.cpp](../examples/04_classes/04_05_04_unique_ownership_and_exception_cleanup.cpp)。

```cpp
// 对应《A Tour of C++》§4.5.4，避免资源泄漏；原书第 47 页。
// 来源说明：补充验证：原书智能指针工厂读取流；本代码用布尔失败输入与对象计数验证清理。
// 用唯一拥有者替代裸拥有指针，并验证异常栈展开仍销毁容器中的派生对象。
// 最低所需标准：C++11。
#include <cassert>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <vector>

class Shape {
public:
    virtual void draw() const = 0;
    // 基类析构函数必须是虚函数，unique_ptr<Shape> 才能正确调用 Circle 析构减少存活数。
    virtual ~Shape() = default;
};

class Circle : public Shape {
public:
    // 统计本例已经完整创建的对象；计数只在单线程使用，不代表共享对象自动线程安全。
    Circle() { ++live_; }
    // 每个 Circle 销毁时将存活计数减一；用它观察实际释放，无需打印对象地址。
    ~Circle() override { --live_; }
    void draw() const override { std::cout << "circle\n"; }
    static int live() noexcept { return live_; }
private:
    static int live_;
};
int Circle::live_ = 0;

// 返回值明确把唯一所有权交给调用者；创建完成后立即封装，避免遗漏手动 delete。
std::unique_ptr<Shape> read_shape(bool valid) {
    if (!valid) { throw std::invalid_argument{"invalid shape input"}; }
    return std::unique_ptr<Shape>{new Circle{}};
}

void draw_all(const std::vector<std::unique_ptr<Shape>>& shapes) {
    for (const auto& shape : shapes) { shape->draw(); }
}

int main() {
    try {
        // 容器拥有每个智能指针，智能指针再拥有派生对象，形成明确清理链。
        std::vector<std::unique_ptr<Shape>> shapes;
        shapes.push_back(read_shape(true));
        shapes.push_back(read_shape(true));
        draw_all(shapes);
        // 在失败前确认两个对象确实仍存活，而不是仅凭异常发生推断已有资源。
        assert(Circle::live() == 2);
        // 工厂先抛异常，插入不会发生；展开 try 作用域时 shapes 自动销毁已有对象。
        shapes.push_back(read_shape(false));
    } catch (const std::invalid_argument& error) {
        std::cout << error.what() << '\n';
    }
    // 核对异常路径也完成清理；原始指针容器析构不会自动提供这种对象删除。
    assert(Circle::live() == 0);
    std::cout << "live=" << Circle::live() << '\n';
}
```

输出：

```text
circle
circle
invalid shape input
live=0
```

## 4.6 复制与移动（Copy and Move）

来源：书内第 48—49 页；PDF 第 59—60 页。

内建类型和许多用户定义类型默认可复制。
默认复制采用逐成员复制（memberwise copy）：分别复制每个基类和成员。
原书复数由两个 `double` 组成，复制构造和复制赋值得到相同数值，逐成员语义正合适。

类设计必须确定对象是否可以复制，以及复制应该得到什么结果。
对小型具体值类型，默认行为往往正确。
对于管理外部资源的 `Vector`，复制成员指针会让两个对象共享原本独占的存储，通常不符合要求。

多态抽象接口的按值复制也通常不符合语义。
移动则在合适条件下传递已有资源，避免昂贵复制，后续小节分别展开。
默认可复制也有条件：若成员不能复制，或已声明某些特殊成员，编译器可能删除或不生成相应操作。

原书的复制示例不修改分量，三者在复制后数值相同。

```cpp
// 使用片段：complex 是 §4.2.1 的具体复数类型。
void test(complex z1)
{
    complex z2{z1};
    complex z3;
    z3 = z2;
}
```

**补充验证：** 下方在复制后修改原对象的实部，以进一步显示副本彼此独立。

示例：[04_06_memberwise_copy_and_value_independence.cpp](../examples/04_classes/04_06_memberwise_copy_and_value_independence.cpp)。

```cpp
// 对应《A Tour of C++》§4.6，复制与移动；原书第 48 页。
// 来源说明：原例补全：保留复数逐成员构造与赋值，增加修改原对象后的独立性验证。
// 具体复数值类型可使用默认逐成员复制，区分初始化新对象与给已有对象赋值。
// 最低所需标准：C++11。
#include <cassert>
#include <cmath>
#include <iostream>

class Complex {
public:
    // 默认实参让这个构造函数也可无参调用，并初始化两个分量，避免未初始化状态。
    Complex(double real = 0, double imaginary = 0) : real_{real}, imaginary_{imaginary} {}
    double real() const noexcept { return real_; }
    double imaginary() const noexcept { return imaginary_; }
    void real(double value) noexcept { real_ = value; }
private:
    // 表示只有两个数值成员，不拥有外部资源，默认复制各成员符合独立值语义。
    double real_;
    double imaginary_;
};

int main() {
    Complex original{1, 2};
    // 从已有对象初始化新对象，使用隐式复制构造函数，不是复制赋值。
    Complex initialized{original};
    // 先默认构造一个已有对象；后续 assigned = initialized 调用复制赋值运算符。
    Complex assigned;
    assigned = initialized;
    // 只修改原对象的成员；副本已经存有自己的分量，不借用原对象存储。
    original.real(9);
    // 验证副本值保持原来的实部；用误差界，不用浮点精确相等做断言。
    assert(std::abs(initialized.real() - 1) < 1e-10);
    assert(std::abs(assigned.imaginary() - 2) < 1e-10);
    std::cout << "original=" << original.real() << ',' << original.imaginary() << '\n';
    std::cout << "initialized=" << initialized.real() << ',' << initialized.imaginary() << '\n';
    std::cout << "assigned=" << assigned.real() << ',' << assigned.imaginary() << '\n';
}
```

输出：

```text
original=9,2
initialized=1,2
assigned=1,2
```

### 4.6.1 复制容器（Copying Containers）

来源：书内第 49—50 页；PDF 第 60—61 页。

资源句柄通过指针管理其他对象，默认逐成员复制通常会破坏独占所有权的不变式。
原书浅复制两个 `Vector` 后，两者指向同一数组：修改一个也会改变另一个。

如果两者析构时都释放数组，还会重复释放，导致未定义行为。
运行这个错误版本无法证明语言规则，因此本例不执行它。
自定义析构函数通常意味着需要重新考虑复制语义，但不应依赖编译器一定诊断所有危险浅复制。

复制构造函数（copy constructor）形如 `Vector(const Vector&)`，为新对象申请独立存储，再复制元素。

复制赋值（copy assignment）形如 `Vector& operator=(const Vector&)`，替换已存在对象的内容，返回 `*this` 以支持常规的赋值用法。
`this` 是成员函数中指向当前调用对象的指针。

赋值前先分配并复制新数组，成功后才释放旧数组、提交新状态。
这样分配失败时目标仍保持原值，满足强异常保证。
本例的 `double` 元素复制不抛异常。

泛型元素若可能在复制时抛异常，应使用临时 RAII 存储或复制后交换，避免临时数组泄漏。
读取只读对象时，使用 `const` 下标重载。
下面验证复制后存储独立、赋值到不同大小的对象，以及通过别名进行自赋值。

原书先展示浅复制怎样破坏独占数组的语义。假定 `v1` 至少有两个已初始化元素。

```cpp
// 未定义行为：若 Vector 仍使用默认浅复制和 delete[] 析构，两对象最终重复释放同一数组。
void bad_copy(Vector v1)
{
    Vector v2 = v1;
    v1[0] = 2; // v2[0] 也变为 2。
    v2[1] = 3; // v1[1] 也变为 3。
}
```

正确的原书深复制按下面的顺序申请与复制；需要 `Vector` 的相应声明，`elem` 与 `sz` 是其私有成员。

```cpp
Vector::Vector(const Vector& a) : elem{new double[a.sz]}, sz{a.sz}
{
    for (int i = 0; i != sz; ++i) elem[i] = a.elem[i];
}
Vector& Vector::operator=(const Vector& a)
{
    double* p = new double[a.sz];
    for (int i = 0; i != a.sz; ++i) p[i] = a.elem[i];
    delete[] elem;
    elem = p;
    sz = a.sz;
    return *this;
}
```

**可运行补全：** 下方保留相同分配／复制／提交顺序，增加列表构造、范围检查、观察接口和自赋值验证。

示例：[04_06_01_deep_copy_and_self_assignment.cpp](../examples/04_classes/04_06_01_deep_copy_and_self_assignment.cpp)。

```cpp
// 对应《A Tour of C++》§4.6.1，复制容器；原书第 49 页。
// 来源说明：原例补全：保留深复制申请、复制、提交次序，增加 size_t、列表和自赋值验证。
// 资源句柄通过深复制保持独立存储，赋值先准备新资源再提交。
// 最低所需标准：C++11。
#include <cassert>
#include <cmath>
#include <cstddef>
#include <initializer_list>
#include <iostream>
#include <stdexcept>

class Vector {
public:
    // 不变式是拥有恰好 size 个元素的数组；花括号把初始 double 元素清零。
    explicit Vector(std::size_t size) : elements_{new double[size]{}}, size_{size} {}
    // 委托构造复用数组获取，再把列表值复制进自己的存储，不保存列表中的引用。
    Vector(std::initializer_list<double> values) : Vector(values.size()) {
        std::size_t index = 0;
        for (double value : values) { elements_[index++] = value; }
    }
    // 数组由当前对象独占，析构释放它；默认复制裸指针会导致重复释放，因此必须重新定义复制操作。
    ~Vector() { delete[] elements_; }
    // 复制构造先分配独立数组，再复制每个 double；不共享源对象拥有的存储。
    Vector(const Vector& other) : Vector(other.size_) {
        for (std::size_t index = 0; index != size_; ++index) { elements_[index] = other.elements_[index]; }
    }
    Vector& operator=(const Vector& other) {
        // 赋值先申请临时新数组；如果分配失败，目标仍保持旧资源和原值。
        double* next = new double[other.size_];
        for (std::size_t index = 0; index != other.size_; ++index) { next[index] = other.elements_[index]; }
        // 到此，新元素已复制成功，才释放旧数组并提交指针和大小。
        // double 复制不会抛异常；若推广到可抛的元素类型，临时存储也必须由 RAII 管理。
        delete[] elements_;
        elements_ = next;
        size_ = other.size_;
        // this 指向已有目标对象，返回其引用符合赋值运算符语义；此处不构造新目标。
        return *this;
    }
    double& operator[](std::size_t index) {
        if (index >= size_) { throw std::out_of_range{"Vector index"}; }
        return elements_[index];
    }
    // const 重载允许读取只读容器，返回的引用不能修改元素，且依赖容器仍存活。
    const double& operator[](std::size_t index) const {
        if (index >= size_) { throw std::out_of_range{"Vector index"}; }
        return elements_[index];
    }
    std::size_t size() const noexcept { return size_; }
    // 返回观察指针，不转移所有权；数组被释放或赋值替换后，旧指针不可继续使用。
    const double* data() const noexcept { return elements_; }
private:
    double* elements_;
    std::size_t size_;
};

int main() {
    Vector original{1, 2, 3};
    Vector copied = original;
    original[0] = 9;
    Vector assigned(1);
    assigned = copied;
    const Vector& alias = assigned;
    // alias 与目标是同一对象；先复制完再删除旧存储的顺序使自赋值仍正确。
    assigned = alias;
    // 比较的是独立存储身份，不依赖某个具体地址值；配合元素检查验证深复制语义。
    assert(original.data() != copied.data() && copied.data() != assigned.data());
    assert(std::abs(copied[0] - 1) < 1e-10 && assigned.size() == 3);
    std::cout << "original[0]=" << original[0] << '\n';
    std::cout << "copied[0]=" << copied[0] << '\n';
    std::cout << "assigned size=" << assigned.size() << ", first=" << assigned[0] << '\n';
}
```

输出：

```text
original[0]=9
copied[0]=1
assigned size=3, first=1
```

### 4.6.2 移动容器（Moving Containers）

来源：书内第 50—52 页；PDF 第 61—63 页。

复制大容器可能成本很高，输入参数可用 `const` 引用避免复制。
函数却不能返回局部对象的引用，因为局部对象离开作用域后就会销毁。
原书向量加法先检查大小是否相等，再创建结果并逐元素相加，按值返回。

`x + y + z` 中间结果随后不再需要，适合转移其资源，避免深复制。

移动构造函数（move constructor）接收 `Vector&&`，接管源指针与长度，再把源恢复为可销毁的状态。
移动赋值（move assignment）还要释放目标原有资源。
本例约定移动后源对象为空、大小为零；源对象仍可销毁或重新赋值。

该约定只属于此 `Vector`，不能推广成所有移动后的标准容器都为空。

`&&` 是右值引用（rvalue reference）。右值涵盖一组值类别，不能只按“能否写在赋值左侧”判断。
右值引用也可能绑定到仍有名字、仍可被其他代码访问的对象。移动构造通常不能接收 `const` 源，因为它需要修改源的资源状态。

具名的右值引用变量作为表达式仍是左值。
`std::move(value)` 本身不移动资源，它把表达式转换成适合选择移动操作的右值形式；真正的转移发生在移动构造或移动赋值中。
源对象是 `const`，或类型没有可用的移动操作时，可能选择复制。

原书把返回局部结果描述成复制或移动，但 C++11 已允许具名返回值优化（NRVO），并不保证一定发生这些操作。
C++17 起，一些纯右值初始化还保证直接构造；NRVO 对具名局部对象仍是允许的优化。

因此，不应断言返回时的移动次数，也不能认为局部结果在销毁前一定已被移空。
发生拷贝省略时，局部结果就是调用者的结果对象。
按值返回，允许编译器省略复制；通常不要写 `return std::move(local)`，以免妨碍 NRVO。

下面显式验证移动构造、移动赋值、自移动保护、复用源对象，以及按值向量加法。

原书的向量加法和移动构造如下。需要完整 `Vector`、自定义 `Vector_size_mismatch` 异常；下标均在有效范围内。

```cpp
Vector operator+(const Vector& a, const Vector& b)
{
    if (a.size() != b.size()) throw Vector_size_mismatch{};
    Vector res(a.size());
    for (int i = 0; i != a.size(); ++i) res[i] = a[i] + b[i];
    return res;
}
Vector::Vector(Vector&& a) : elem{a.elem}, sz{a.sz}
{
    a.elem = nullptr;
    a.sz = 0;
}
```

原书另用 1000 元素对象明确区分复制与移动；这里的元素应在后续读取前初始化，原片段未读取元素。

```cpp
Vector f()
{
    Vector x(1000);
    Vector y(1000);
    Vector z(1000);
    z = x;
    y = std::move(x);
    return z;
}
```

原书 `r = x + y + z` 含两次向量加法，提到 10,000 个 `double` 时的复制成本。大小和成本只是示例，不能据此断言复制／移动次数。

**补充验证：** 下方用两个元素显示资源身份、源对象复用、自移动和大小不匹配错误，算法与原来的加法主线一致。

示例：[04_06_02_move_ownership_and_return_value_elision.cpp](../examples/04_classes/04_06_02_move_ownership_and_return_value_elision.cpp)。

```cpp
// 对应《A Tour of C++》§4.6.2，移动容器；原书第 50 页。
// 来源说明：移动补全：保留资源接管与逐元素加法；两元素、自移动和错误数据是补充。
// 控制深复制与资源转移，明确自定义的移动后状态及返回值的拷贝省略。
// 最低所需标准：C++11。
#include <cassert>
#include <cmath>
#include <cstddef>
#include <initializer_list>
#include <iostream>
#include <stdexcept>
#include <utility>

class Vector {
public:
    // 默认空对象无数组资源；后续析构和重新赋值均可正常执行。
    Vector() noexcept : elements_{nullptr}, size_{0} {}
    explicit Vector(std::size_t size) : elements_{new double[size]{}}, size_{size} {}
    Vector(std::initializer_list<double> values) : Vector(values.size()) {
        std::size_t index = 0;
        for (double value : values) { elements_[index++] = value; }
    }
    ~Vector() { delete[] elements_; }
    // 复制构造取得独立存储并复制元素，与仅接管指针的移动语义区分。
    Vector(const Vector& other) : Vector(other.size_) {
        for (std::size_t index = 0; index != size_; ++index) { elements_[index] = other.elements_[index]; }
    }
    Vector& operator=(const Vector& other) {
        // 复制赋值先构造临时副本；失败不改变目标，成功后通过不抛异常的交换提交。
        Vector temporary(other);
        // 交换后 temporary 持有目标旧资源，离开函数时自动释放；同样支持自复制赋值。
        swap(temporary);
        return *this;
    }
    // 右值引用允许修改源状态；只接管已有数组，不逐元素复制，也不重新分配。
    Vector(Vector&& other) noexcept : elements_{other.elements_}, size_{other.size_} {
        // 移动完成后把源设为空，避免源析构再次释放同一数组。
        // “大小为零”是本自定义 Vector 的明确契约，不能推广为所有标准容器在移动后的保证。
        other.elements_ = nullptr;
        other.size_ = 0;
    }
    Vector& operator=(Vector&& other) noexcept {
        // 移动赋值先检查自移动，避免先删除自己仍要接管的数组。
        if (this != &other) {
            delete[] elements_;
            elements_ = other.elements_;
            size_ = other.size_;
            other.elements_ = nullptr;
            other.size_ = 0;
        }
        return *this;
    }
    // 只交换指针与大小，保持每个拥有者的表示一致，不分配存储、不复制元素。
    void swap(Vector& other) noexcept {
        std::swap(elements_, other.elements_);
        std::swap(size_, other.size_);
    }
    double& operator[](std::size_t index) {
        if (index >= size_) { throw std::out_of_range{"Vector index"}; }
        return elements_[index];
    }
    const double& operator[](std::size_t index) const {
        if (index >= size_) { throw std::out_of_range{"Vector index"}; }
        return elements_[index];
    }
    std::size_t size() const noexcept { return size_; }
    // 观察指针用于验证资源身份，使用者不负责 delete；所有权转移后要跟随新拥有者生命周期。
    const double* data() const noexcept { return elements_; }
private:
    double* elements_;
    std::size_t size_;
};

class VectorSizeMismatch : public std::invalid_argument {
public:
    VectorSizeMismatch() : std::invalid_argument{"Vector size mismatch"} {}
};

// 输入按 const 引用借用，避免复制大操作数；大小不匹配时用专用异常拒绝计算。
Vector operator+(const Vector& left, const Vector& right) {
    if (left.size() != right.size()) { throw VectorSizeMismatch{}; }
    Vector result(left.size());
    for (std::size_t index = 0; index != left.size(); ++index) { result[index] = left[index] + right[index]; }
    // 按值返回局部对象：允许 NRVO，未省略时可选择移动；不能返回局部引用。
    // 不要改成 return std::move(result)，它可能妨碍 NRVO；也不应断言固定移动次数。
    return result;
}

int main() {
    Vector source{1, 2};
    const double* storage = source.data();
    // std::move 只改变表达式的值类别，真正转移由移动构造完成；具名 source 本身仍是对象。
    Vector moved{std::move(source)};
    // 核对自定义源对象的空状态和同一数组被目标接管，不打印或假定地址数值。
    assert(source.size() == 0 && moved.data() == storage);
    Vector destination{9};
    // 对已有目标使用移动赋值，须先清理目标原来的数组，不能只复制源指针覆盖它。
    destination = std::move(moved);
    assert(moved.size() == 0 && destination.data() == storage);
    Vector& alias = destination;
    // 经别名触发自移动，检查上面的保护确实维持此 Vector 的有效状态。
    destination = std::move(alias);
    assert(destination.size() == 2);
    // 移动后的源仍可重新赋值，这里从临时容器接管新数组。
    source = Vector{3, 4};
    const Vector third{5, 6};
    // 两次加法生成中间结果；返回值可能被直接构造，结果只验证数值，不验证移动次数。
    const Vector result = destination + source + third;
    assert(std::abs(result[0] - 9) < 1e-10 && std::abs(result[1] - 12) < 1e-10);
    std::cout << "moved-from size=" << moved.size() << '\n';
    std::cout << "reused source=" << source[0] << ',' << source[1] << '\n';
    std::cout << "sum=" << result[0] << ',' << result[1] << '\n';
    try {
        (void)(result + Vector{1});
    } catch (const VectorSizeMismatch& error) {
        std::cout << error.what() << '\n';
    }
}
```

输出：

```text
moved-from size=0
reused source=3,4
sum=9,12
Vector size mismatch
```

### 4.6.3 必需操作（Essential Operations）

来源：书内第 52—54 页；PDF 第 63—65 页。

构造、复制、移动和析构需要作为一组协调设计。
析构释放内存或锁等资源时，通常必须自定义或禁用相关复制、移动操作，不能孤立地决定每项操作。
原书列出的操作如下：

| 操作 | 作用 |
|---|---|
| 普通构造函数 `X(args)` | 建立对象状态，取得所需资源 |
| 默认构造函数 `X()` | 无实参创建对象 |
| 复制构造 `X(const X&)` | 从已有对象创建独立新对象 |
| 移动构造 `X(X&&)` | 从源对象转移资源创建新对象 |
| 复制赋值 `operator=(const X&)` | 保留目标身份，替换为源的副本 |
| 移动赋值 `operator=(X&&)` | 清理目标旧资源，接管源资源 |
| 析构函数 `~X()` | 释放当前持有的资源 |

原书列出五种复制或移动场景。
初始化使用构造函数，修改已有对象使用赋值运算符；部分构造过程可以省略。

| 场景 | 对应操作 |
|---|---|
| 赋值的来源 | 复制或移动赋值 |
| 对象初始化 | 复制或移动构造 |
| 按值函数实参 | 构造参数对象 |
| 函数返回值 | 构造结果对象 |
| 异常 | 构造异常对象；按值捕获还可能复制 |
构造函数还用于临时对象和显式类型转换。

编译器会在规则允许时生成特殊成员函数；`= default` 可明确要求默认实现，适当时让编译器处理，不要手写重复的逐成员操作。
用户声明构造函数会阻止隐式默认构造。
声明析构、复制或移动操作，也会影响其余操作的生成或删除。

编译器不会无条件生成全套操作。
成员本身不支持某操作时，对应默认操作可能被定义为删除。
有指针或引用成员时，明确其拥有或借用语义，决定能否复制；借用指针不应自行释放，拥有指针不能盲目浅复制。

| 用户声明 | 对隐式生成的主要影响（C++11） |
|---|---|
| 任意构造函数 | 不再隐式声明默认构造函数 |
| 析构函数、任一复制或移动操作 | 不再隐式声明移动构造与移动赋值 |
| 任一移动操作 | 隐式复制构造与复制赋值被定义为删除 |
| `= default` | 仍是用户声明；默认实现受基类、成员及访问规则限制 |

隐式移动没有生成时，右值仍可能使用 `const&` 复制。
默认实现被定义为删除的移动操作，与显式 `= delete` 的移动操作，在重载处理中有区别。
前者可被忽略以回退复制；后者参与重载，选中后报错。

单参数构造函数可以定义隐式转换。
复数从 `double` 转换符合算术习惯，`Vector` 从 `int` 隐式转换通常不符合使用意图。

C++11 用 `explicit` 阻止不期望的隐式转换，直接初始化 `Vector(7)` 仍允许，`Vector value = 7` 则拒绝。
默认给单参数构造加 `explicit`，有充分理由时才允许隐式转换。

原书的 `X` 操作集合与前表一致，普通构造参数写成占位类型 `Sometype`。

```cpp
// 声明片段：Sometype 由应用定义，所有成员体另行提供。
class X {
public:
    X(Sometype);
    X();
    X(const X&);
    X(X&&);
    X& operator=(const X&);
    X& operator=(X&&);
    ~X();
};
```

原书 `Y` 片段将 `public` 印为 `Public`，并把 `Y(Y&&)` 注释误称为复制构造；下面修正这两处文字，保留默认复制和默认移动的区别。

```cpp
// 声明片段：Sometype 需先定义；= default 的可用性仍受成员与基类限制。
class Y {
public:
    Y(Sometype);
    Y(const Y&) = default;
    Y(Y&&) = default;
};
```

原书转换对照保留具体数据：

```cpp
// 用法片段：complex 的单实数构造允许隐式转换。
complex z1 = 3.14;
complex z2 = z1 * 2;
```

```cpp
// 编译错误：当 Vector(int) 声明为 explicit，第二行不能隐式构造。
Vector v1(7);
Vector v2 = 7;
```

将构造函数加 `explicit` 之前，原书的 `Vector v1 = 7;` 则允许隐式创建七元素容器。

下面的容器用标准 `vector` 管理资源，显式声明默认特殊成员函数，
并在编译时检查 `int` 不能隐式转换为该容器类型。

示例：[04_06_03_defaulted_special_members_and_explicit_construction.cpp](../examples/04_classes/04_06_03_defaulted_special_members_and_explicit_construction.cpp)。

```cpp
// 对应《A Tour of C++》§4.6.3，必需操作；原书第 52 页。
// 来源说明：特殊成员对照：标准容器管理资源，原书 X/Y 与转换数据见文档。
// 协调特殊成员操作，用默认实现复用成员资源语义，并用 explicit 限制转换。
// 最低所需标准：C++11。
#include <cstddef>
#include <cassert>
#include <iostream>
#include <stdexcept>
#include <type_traits>
#include <utility>
#include <vector>

class Vector {
public:
    // 显式声明其他构造后仍需要这项，才能无实参创建空对象。
    Vector() = default;
    // 大小构造不作为隐式 int 到 Vector 转换；直接初始化 Vector(7) 仍允许。
    explicit Vector(int size) : elements_(checked_size(size)) {}
    // 默认逐成员复制调用 vector 的深复制；拥有资源的标准成员已经提供正确语义。
    Vector(const Vector&) = default;
    // 默认移动转移成员 vector 的资源；为便于教学，这里显式写出配套的特殊成员声明。
    Vector(Vector&&) noexcept = default;
    Vector& operator=(const Vector&) = default;
    Vector& operator=(Vector&&) noexcept = default;
    // 成员 vector 自动释放元素；可省去手写的复制、移动和析构声明，采用零规则。
    ~Vector() = default;
    std::size_t size() const noexcept { return elements_.size(); }
private:
    static std::size_t checked_size(int size) {
        // 先检查构造参数，再转为无符号长度，以建立不变式；失败不会留下完整的外层对象。
        if (size < 0) { throw std::length_error{"negative size"}; }
        return static_cast<std::size_t>(size);
    }
    std::vector<double> elements_;
};

int main() {
    // 编译时确认禁止隐式转换，同时保留明确的直接构造用法。
    static_assert(!std::is_convertible<int, Vector>::value, "explicit conversion required");
    static_assert(std::is_copy_constructible<Vector>::value, "copy expected");
    // 核对类型公开的移动异常契约，不是观察某次运行恰好没有异常。
    static_assert(std::is_nothrow_move_constructible<Vector>::value, "nonthrowing move expected");
    Vector direct(7);
    Vector copied{direct};
    // 初始化新对象选移动构造；下方对 assigned 的操作则是已有对象的复制赋值。
    Vector moved{std::move(copied)};
    Vector assigned;
    assigned = direct;
    // 验证接收者内容；不假定默认移动后成员 vector 的源对象一定为空。
    assert(moved.size() == 7 && assigned.size() == 7);
    std::cout << "direct=" << direct.size() << ", moved=" << moved.size()
              << ", assigned=" << assigned.size() << '\n';
    std::cout << "implicit int conversion=false\n";
}
```

输出：

```text
direct=7, moved=7, assigned=7
implicit int conversion=false
```

成员已完整管理资源时，通常可省去这些显式 `= default`，采用零规则（Rule of Zero）。
这里逐项写出，便于理解整组操作的关系。
未检查移动后标准 `vector` 的具体大小。

### 4.6.4 资源管理（Resource Management）

来源：书内第 54—55 页；PDF 第 65—66 页。

构造、复制、移动和析构让类控制所拥有资源的完整生命周期。
不能复制的资源（如 `std::thread`），或复制成本过高的资源（如大型向量），
可以通过移动转移到另一个作用域。

原书启动心跳线程，把具名线程经 `std::move` 放入 `vector<thread>`，初始化向量元素为 `777`，再按值返回向量。
这里 `Vector` 还没有类型参数，因此用标准 `vector` 保存线程，类型参数化见下一章。

许多使用裸指针的地方可以改用资源句柄，智能指针本身也是资源句柄。应用代码把分配、释放和指针细节封装起来，仍可以不增加额外的运行成本。
资源安全也包括内存之外的资源管理。内存、锁、套接字、文件、线程句柄等资源，都需要先取得，并在使用后释放。

资源泄漏会影响长期运行的系统；过久持有资源也有成本，例如持有时间加倍可能要求准备更多资源。

原书建议在考虑垃圾收集前，系统地使用局部拥有者和 RAII。垃圾收集主要处理全局内存回收，难以直接处理文件、锁等其他资源，也不保证及时释放。
多核、缓存和分布式系统还需要考虑局部性。这是原书的设计观点。

C++11 曾提供可接入收集器的接口，C++23 已移除这些支持接口。
标准始终没有要求必须实现垃圾收集器。

默认让资源在拥有者作用域结束时释放，异常展开也执行同样清理；通过移动或智能指针转移所有权，需要共享时使用 `shared_ptr`。

标准库广泛使用这套模式：`string/vector/map/unordered_map` 管理内存，`ifstream/ofstream` 管理文件，`lock_guard/unique_lock` 管理锁，智能指针管理对象。

`std::thread` 有一项特别要求：析构时若仍可连接（joinable），会调用 `terminate`，不会自动 `join`。
原书线程片段省略了连接，下面用 RAII 线程组补上正常及异常路径的连接。

工作线程只修改自己的计数槽，主线程连接后读结果并输出，不依赖调度顺序。
线程组还处理把线程加入容器时分配失败的情形，避免临时可连接线程析构导致终止。

原书把线程移入全局线程集合，保留 777 的初始化值与 `init(10000)` 调用。`heartbeat` 由应用定义；`Vector` 是前文的资源类。

```cpp
// 运行时终止：若 my_threads 销毁时仍有 joinable 线程，thread 析构会调用 terminate。
std::vector<std::thread> my_threads;
Vector init(int n)
{
    std::thread t{heartbeat};
    my_threads.push_back(std::move(t));
    Vector vec(n);
    for (int i = 0; i < vec.size(); ++i) vec[i] = 777;
    return vec;
}
// 调用片段：auto v = init(10000);
```

原片段省略停止与连接策略，不能直接作为完整运行程序。若插入线程容器时分配失败，也须避免仍可连接的局部线程直接析构。

**安全补全：** 下方用局部线程组、单次心跳和三个元素展示正常及异常清理；原书的数据规模与全局集合保留在上方，不冒充该补全为原书实现。

示例：[04_06_04_raii_thread_ownership_and_join.cpp](../examples/04_classes/04_06_04_raii_thread_ownership_and_join.cpp)。

```cpp
// 对应《A Tour of C++》§4.6.4，资源管理；原书第 54 页。
// 来源说明：线程安全补全：原书用全局线程集合与一万元素；本代码以局部线程组补连接与异常清理。
// RAII 线程组接管不可复制的线程资源，通过连接保证异常清理与结果可见。
// 最低所需标准：C++11。
#include <cassert>
#include <iostream>
#include <thread>
#include <utility>
#include <vector>

class ThreadGroup {
public:
    ThreadGroup() = default;
    // 线程资源不能被逐成员复制；明确禁止复制也避免多个拥有者尝试连接同一线程。
    ThreadGroup(const ThreadGroup&) = delete;
    ThreadGroup& operator=(const ThreadGroup&) = delete;
    // 作用域结束或异常展开都连接已接管的线程；std::thread 自身不会自动 join。
    // 本例线程组在创建者主线程中销毁，线程只由它连接，避免重复连接或自己连接自己。
    ~ThreadGroup() {
        for (auto& worker : workers_) {
            // 可连接线程析构会 terminate，所以先 join；成功连接后，工作线程的完成与调用线程建立同步关系。
            if (worker.joinable()) { worker.join(); }
        }
    }
    // 按值参数通过移动取得线程句柄，不复制并发活动；具名参数表达式仍是左值。
    void add(std::thread worker) {
        try {
            // 再移动句柄进容器。vector 分配可能失败，所以加入过程也需要清理策略。
            workers_.push_back(std::move(worker));
        } catch (...) {
            // 插入失败时由仍持有句柄的局部 worker 连接，避免它以 joinable 状态析构。
            if (worker.joinable()) { worker.join(); }
            // 完成局部清理后重抛原异常，调用者仍能获知加入线程失败。
            throw;
        }
    }
private:
    std::vector<std::thread> workers_;
};

std::vector<double> initialize(int& completed) {
    ThreadGroup workers;
    // 捕获计数槽引用，主线程在连接之前不读写它；该槽在整个线程活动期间存活。
    std::thread heartbeat{[&completed] { ++completed; }};
    // 将线程资源转入作用域拥有者；成功后局部 heartbeat 不再拥有这个执行线程。
    workers.add(std::move(heartbeat));
    // 元素分配若失败，线程组仍在栈展开时连接已启动线程，资源管理覆盖异常路径。
    std::vector<double> values(3, 777);
    // 按值返回允许拷贝省略或移动；离开函数时线程组析构会在调用者继续之前完成连接。
    return values;
}

int main() {
    int completed = 0;
    const auto values = initialize(completed);
    // 连接已经完成，此时读取计数得到同步后的结果；输出不依赖调度顺序。
    assert(completed == 1 && values.size() == 3);
    std::cout << "completed=" << completed << '\n';
    std::cout << "values=";
    for (double value : values) { std::cout << ' ' << value; }
    std::cout << '\n';
}
```

输出：

```text
completed=1
values= 777 777 777
```

线程组只能在主线程中销毁，保存的线程均有效且只由它连接；此使用条件下不会发生自己连接自己的错误。
C++20 的 `std::jthread` 提供自动请求停止和连接机制，可减少这种封装。

### 4.6.5 禁止操作（Suppressing Operations）

来源：书内第 55—56 页；PDF 第 66—67 页。

基类部分不包含派生类全部状态。
按值复制基类部分可能产生对象切片（object slicing），通常不符合多态层次的语义。
默认移动同样不会提供“按实际派生类型移动整个对象”的虚派发。

通常在基类明确删除复制和移动操作，防止误用。
C++11 的 `= delete` 表示禁止操作，使用该函数会产生编译错误；它不限于特殊成员函数，也可以禁止其他重载。

需要复制多态对象时，提供虚 `clone()`，由每个派生类根据自己的完整状态创建新对象。
下面返回 `unique_ptr<Shape>`，同时表达新对象的所有权。
因为声明复制／移动构造函数会影响默认构造，本例明确提供默认构造函数。

删除基类复制后，派生克隆不能直接依赖默认复制，而要按语义重建派生状态。

原书说用户声明析构函数阻止隐式移动，因此移动必然报错。它确实阻止隐式移动，但右值仍可绑定可用的 `const&` 复制构造，转而完成复制。
用户声明析构函数后，隐式生成复制操作属于不推荐的情形，但并不保证所有编译器都会发出警告。

需要禁止操作时，应明确写出 `= delete`，不要依赖偶然的生成规则或诊断。
资源句柄同样应定义正确复制，或明确禁止复制。

原书明确删除四项操作，随后建议需要复制时提供虚 `clone`。这里的析构声明只说明操作集合；作为实际多态删除接口时应保留前文的虚析构。

```cpp
// 声明片段：实际派生对象创建还需默认构造，析构定义另行提供。
class Shape {
public:
    Shape(const Shape&) = delete;
    Shape& operator=(const Shape&) = delete;
    Shape(Shape&&) = delete;
    Shape& operator=(Shape&&) = delete;
    ~Shape();
};
```

**补充实现：** 下方补默认构造与虚析构，并完整实现虚 `clone()`；原书没有给出克隆函数体。

示例：[04_06_05_deleted_operations_and_polymorphic_clone.cpp](../examples/04_classes/04_06_05_deleted_operations_and_polymorphic_clone.cpp)。

```cpp
// 对应《A Tour of C++》§4.6.5，禁止操作；原书第 55 页。
// 来源说明：克隆补充：原书删除操作并建议虚 clone，本代码补全默认构造、虚析构与克隆实现。
// 显式禁止多态基类的复制和移动，需要复制时经虚 clone 重建完整派生对象。
// 最低所需标准：C++11。
#include <cassert>
#include <iostream>
#include <memory>
#include <type_traits>

class Shape {
public:
    // 声明复制、移动构造会影响默认构造生成，因此明确保留派生类初始化基类所需的默认构造。
    Shape() = default;
    // 禁止按值复制基类部分，避免切片和不完整的派生状态复制。
    Shape(const Shape&) = delete;
    Shape& operator=(const Shape&) = delete;
    // 同样明确禁止移动；不能只依赖用户声明析构阻止隐式移动，因为右值仍可能选择复制。
    Shape(Shape&&) = delete;
    Shape& operator=(Shape&&) = delete;
    // clone 返回基类唯一拥有指针；最终销毁须经虚析构清理实际派生类型。
    virtual ~Shape() = default;
    // 克隆是多态操作，由派生类决定完整复制语义；返回值同时声明新对象所有权。
    virtual std::unique_ptr<Shape> clone() const = 0;
    virtual int radius() const = 0;
};

class Circle : public Shape {
public:
    // 构造函数要求半径非负；这里仅用调试断言检查，本例传入合法值 5。
    explicit Circle(int radius) : radius_{radius} { assert(radius >= 0); }
    int radius() const override { return radius_; }
    std::unique_ptr<Shape> clone() const override {
        // 基类复制已删除，不能直接默认复制 Circle；用自身状态重新构造一个完整派生对象。
        return std::unique_ptr<Shape>{new Circle{radius_}};
    }
private:
    int radius_;
};

int main() {
    static_assert(!std::is_copy_constructible<Circle>::value, "copy disabled");
    // 编译时核对删除的基类操作确实使派生类不可按值移动；clone 仍可独立提供复制能力。
    static_assert(!std::is_move_constructible<Circle>::value, "move disabled");
    Circle original{5};
    const auto copied = original.clone();
    // get 只是观察指针；确认不同对象身份和相同状态，资源仍由 copied 自动释放。
    assert(copied.get() != &original && copied->radius() == original.radius());
    std::cout << "original radius=" << original.radius() << '\n';
    std::cout << "clone radius=" << copied->radius() << '\n';
    std::cout << "distinct objects=true\n";
}
```

输出：

```text
original radius=5
clone radius=5
distinct objects=true
```

## 4.7 建议（Advice）

来源：书内第 56—58 页；PDF 第 67—69 页。

以下保留原书全部 35 条建议及编号：

1. 本章内容详见 [Stroustrup, 2013] 第 16—22 章。
2. 在代码中直接表达设计意图；§4.1。
3. 具体类型是最基础的类；适用时优先选它，而非更复杂的类或仅有裸数据的结构；§4.2。
4. 用具体类表示简单概念和对性能敏感的组成部分；§4.2。
5. 用构造函数初始化对象；§4.2.1、§4.6.3。
6. 只有需要直接访问类表示的函数，才做成成员函数；§4.2.1。
7. 运算符定义应主要遵循惯常用法；§4.2.1。
8. 对称运算符使用非成员函数；§4.2.1。
9. 不修改对象状态的成员函数声明为 `const`；§4.2.1。
10. 构造函数获取资源时，类必须用析构函数释放资源；§4.2.2。
11. 避免应用代码中直接使用裸 `new`、`delete`；§4.2.2。
12. 用资源句柄和 RAII 管理资源；§4.2.2。
13. 容器类提供初始化列表构造函数；§4.2.3。
14. 需要彻底分离接口和实现时，用抽象类作为接口；§4.3。
15. 通过指针和引用访问多态对象；§4.3。
16. 抽象类通常无需用户定义的构造函数；§4.3。
17. 用类层次表达本来就具有层次关系的概念；§4.5。
18. 有虚函数的类应有虚析构函数；§4.5。
19. 在大型类层次中使用 `override` 明确覆盖意图；§4.5.1。
20. 设计层次时，区分接口继承和实现继承；§4.5.2。
21. 无法避免层次导航时，使用 `dynamic_cast`；§4.5.3。
22. 找不到所需派生类型应视为失败时，转换为引用类型；§4.5.3。
23. 找不到所需派生类型也属于正常情况时，转换为指针类型；§4.5.3。
24. 用 `unique_ptr` 或 `shared_ptr`，避免忘记删除 `new` 创建的对象；§4.5.4。
25. 默认复制不合适时，重新定义或禁止复制；§4.6.1、§4.6.5。
26. 按值返回容器，利用移动提高效率；§4.6.2。
27. 较大的操作数使用 `const` 引用参数；§4.6.2。
28. 有析构函数的类，通常需要自定义或删除复制和移动操作；§4.6.5。
29. 控制对象的构造、复制、移动和析构；§4.6.3。
30. 构造、赋值和析构作为配套的一组操作设计；§4.6.3。
31. 默认的构造、赋值或析构行为合适时，让编译器生成，无需自行重写；§4.6.3。
32. 默认把单参数构造函数声明为 `explicit`；§4.6.3。
33. 有指针或引用成员的类，通常需要析构和非默认复制操作；§4.6.3。
34. 保证资源安全：任何被视为资源的对象或设施都不应泄漏；§4.6.4。
35. 资源句柄需要构造函数、析构函数和非默认复制操作；§4.6.4。

补充边界：第 26 条还应允许拷贝省略；第 33 条要区分指针的拥有与借用。
资源职责已由成员类承担时，可以采用零规则，不必手写这些操作。

[Stroustrup, 2013] 的书目信息：

| 项目 | 内容 |
|---|---|
| 作者 | Bjarne Stroustrup |
| 书名 | *The C++ Programming Language* |
| 版本 | 4th Edition |
| 出版社 | Addison-Wesley |
| 年份 | 2013 |

**补充示例：** 原书 Advice 没有 `Scores` 程序。
下面的示例结合具体值类型、初始化列表、`const` 接口、
非成员对称运算和标准容器的资源管理，展示这些建议的用法。

示例：[04_07_score_container_and_nonmember_addition.cpp](../examples/04_classes/04_07_score_container_and_nonmember_addition.cpp)。

```cpp
// 对应《A Tour of C++》§4.7，建议；原书第 56 页。
// 来源说明：补充示例：原书 Advice 没有 Scores 程序，本代码应用具体容器和非成员运算建议。
// 组合本章建议：容器封装资源、只读接口、非成员运算与默认值语义。
// 最低所需标准：C++11。
#include <cassert>
#include <initializer_list>
#include <iostream>
#include <numeric>
#include <vector>

class Scores {
public:
    // C++11 初始化列表提供元素式构造，成员 vector 复制列表并独立拥有存储。
    Scores(std::initializer_list<int> values) : values_{values} {}
    // 只读接口从整数初值开始累加；本例分数及累计结果保持在 int 可表示范围内。
    int total() const { return std::accumulate(values_.begin(), values_.end(), 0); }
    Scores& operator+=(const Scores& other) {
        // 自追加时来源与目标是同一容器；不能直接把本容器迭代器区间交给自己的 insert。
        if (this == &other) {
            // 先复制出独立来源，再追加，避免来源迭代器随目标修改失效或违反 insert 的要求。
            const auto duplicate = values_;
            values_.insert(values_.end(), duplicate.begin(), duplicate.end());
        } else {
            values_.insert(values_.end(), other.values_.begin(), other.values_.end());
        }
        // 成员复合赋值需要直接改表示，返回当前对象引用，供非成员加法复用。
        return *this;
    }
private:
    // 资源完全由成员管理；默认析构、复制、移动符合此值类型语义，不需要手写一整组。
    std::vector<int> values_;
};

// 非成员对称运算按值取得可修改的左副本，右侧只借用；结果不改变原操作数。
Scores operator+(Scores left, const Scores& right) { return left += right; }

int main() {
    const Scores first{1, 2};
    const Scores second{3, 4};
    const Scores combined = first + second;
    // 验证原对象保持原值，合并结果包含两侧分数；不依赖表示或某次分配策略。
    assert(first.total() == 3 && combined.total() == 10);
    std::cout << "first=" << first.total() << '\n';
    std::cout << "second=" << second.total() << '\n';
    std::cout << "combined=" << combined.total() << '\n';
}
```

输出：

```text
first=3
second=7
combined=10
```

本例的成员 `vector` 已正确管理资源，因此 `Scores` 无需自定义析构、复制或移动；默认逐成员操作就是所需语义。

