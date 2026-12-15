# 第 6 章 基本操作（Essential Operations）

> 原书题辞：“When someone says I want a programming language in which I need only say what I wish done, give him a lollipop.”
> ——Alan Perlis。

本章以《A Tour of C++》第三版（2022）的 C++20 语境为依据。
后续标准变化与原例修正单独标明。
来源：书内第 71—86 页；PDF 第 84—99 页。

每节都提供完整的运行补充，标准库模块按 C++23 编译。
源码另标出不含模块导入时的最低标准。
文中输出来自实际运行，错误示例已做编译检查。

示例保留 `import std;`，宏所需头文件可以共存。
标准库模块与头文件兼容构建的条件见项目 README。

从本项目根目录运行，例如：

```bash
cmake -B build
cmake --build build --target 06_01_01_matched_special_members_default_and_delete
ctest --test-dir build --output-on-failure -R "^06_01_01_matched_special_members_default_and_delete$"
```

## 6.1 引言（Introduction）

来源：书内第 71—71 页；PDF 第 84—84 页。

创建对象时如何初始化、已有对象如何赋值，以及何时复制或移动，都有语言规则。
`==`、`<<` 等操作的含义则由程序员和库约定。
设计新类型时，两类操作都要符合使用者预期。

初始化创建新对象；赋值更新已经存在的对象。
这些操作要配合：复制后谁保存数据，移动后谁负责释放，都要说清楚。
下面让 `string` 和 `vector` 自己管理数据，`Record` 就不必重写这些操作。

示例：[06_01_value_initialization_assignment_and_return.cpp](../examples/06_essential_operations/06_01_value_initialization_assignment_and_return.cpp)。

```cpp
// 对应《A Tour of C++》第三版 §6.1；书内第 71 页。
// 教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11。
#include <cassert>

import std;

// string 和 vector 自己管理数据，Record 不必另写复制、移动和析构。
struct Record {
    std::string name;
    std::vector<int> values;
};

// 返回一个 Record 对象，字符串和数组数据由它的成员保存，不返回已经离开函数的局部对象引用。
Record make_record() { return {"sample", {1, 2, 3}}; }

int main() {
    Record original = make_record();
    Record copy = original; // 初始化新对象，逐个拷贝成员。
    copy.values[0] = 9;

    // 先创建一个空 Record，再把 copy 的成员移动赋给它；这里调用移动赋值，不是移动构造。
    Record target;
    target = std::move(copy); // 已有对象使用移动赋值。

    assert(original.values[0] == 1 && target.values[0] == 9);

    std::cout << original.name << ": original=" << original.values[0]
              << ", target=" << target.values[0] << '\n';

    copy = make_record(); // 移动后的标准容器仍可重新赋值。

    assert(copy.values.size() == 3);
}
```

实际输出：

```text
sample: original=1, target=9
```

### 6.1.1 基本操作（Essential Operations）

来源：书内第 71—73 页；PDF 第 84—86 页。

原书成套操作的类型名与接口为 `X(Sometype)`、`X()`、
`X(const X&)`、`X(X&&)`、两个对应赋值和 `~X()`；
`X make(Sometype); X x=make(value);` 用于说明结果直接构造。
显式默认化的原类型是 `Y`，声明 `Y(Sometype)`、
`Y(const Y&)=default` 和 `Y(Y&&)=default`。

原书 Rule of Zero 的组合值是：

```cpp
// 片段：Vector 已实现默认构造及正确复制；依赖 import std;。
struct Z { Vector v; std::string s; };
Z z1;
Z z2 = z1;
```

删除操作的原例是 `Shape(const Shape&)=delete` 与
`Shape& operator=(const Shape&)=delete`，`copy(Shape& s1,const Shape& s2)` 中
的 `s1=s2` 因而编译错误。
下面的 `ValueRecord` 与 `UniqueNumber` 是补充，不是原书 `X/Y/Z` 的定义。

构造负责准备对象，析构负责清理；复制和移动会改变数据由谁保存、由谁释放。
自己管理资源时，要一起设计这些操作，不能只写析构而忽略复制。

| 操作 | 典型声明 | 作用 |
|---|---|---|
| 普通构造 | `X(Value)` | 用传入参数创建对象 |
| 默认构造 | `X()` | 不传参数也能创建对象 |
| 拷贝构造 | `X(const X&)` | 用已有对象的值创建另一个对象 |
| 移动构造 | `X(X&&)` | 创建新对象，把源对象的可移动资源交给它 |
| 拷贝赋值 | `X& operator=(const X&)` | 替换已有对象的值 |
| 移动赋值 | `X& operator=(X&&)` | 处理目标原资源，再接收源对象的资源 |
| 析构 | `~X()` | 清理对象，释放它负责管理的资源 |

`this` 指向当前成员函数作用的对象。
赋值通常返回当前对象的引用 `*this`，这样可以连续写赋值表达式。

| 拷贝或移动发生的位置 | 使用的操作 |
|---|---|
| 赋值右侧 | 赋值运算符 |
| 对象初始化 | 构造函数 |
| 按值函数参数 | 构造函数 |
| 函数返回值 | 构造或直接构造结果对象 |
| 异常对象 | 构造异常对象；部分场景可以消除拷贝 |

构造也用于临时对象、动态对象和显式类型转换。
返回结果有时直接构造在目标位置，避免先复制再销毁。
消除拷贝的保证与可选情况见 §6.2.2。

即使没有写构造、复制、移动和析构，编译器也可能按规则自动声明它们，这些叫特殊成员。
自己声明其中一个，可能让编译器不再自动提供另一个；不能只看有没有写函数体来判断。

`= default` 让编译器按默认规则生成这个操作；`= delete` 明确禁止调用它。

| 常见声明 | 对隐式生成的影响 |
|---|---|
| 任意用户声明构造函数 | 不再自动提供无参数默认构造 |
| 用户声明析构、拷贝或移动 | 不再隐式声明其他移动操作；可显式默认化 |
| 用户声明移动构造或移动赋值 | 隐式拷贝操作被定义为删除 |
| 成员不能完成某项操作 | 默认化的对应操作也可能被删除 |

让 `vector`、`unique_ptr` 等成员负责申请和释放资源，外面的类就可以不写析构、复制和移动，这叫 Rule of Zero。
如果类自己管理裸资源，就要逐项决定哪些操作自己实现、哪些用 `= default`、哪些用 `= delete` 禁止。

裸指针可能负责释放所指资源，也可能只是使用已有数据。
如果负责释放，直接复制地址通常会造成重复释放；如果只是借用，就不能删除原数据，而且使用时原数据必须还在。
类型的说明要明确谁负责释放。

多态基类一般不公开逐成员复制：只复制基类部分会漏掉派生类数据，这就是对象切片。
`= delete` 也能用于普通函数，不限于特殊成员。

下面展示默认生成的值类型与明确禁止复制的独占类型。

示例：[06_01_01_matched_special_members_default_and_delete.cpp](../examples/06_essential_operations/06_01_01_matched_special_members_default_and_delete.cpp)。

```cpp
// 对应《A Tour of C++》第三版 §6.1.1；书内第 71 页。
// 教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11。
#include <cassert>

import std;

// string 和 vector 会各自复制、移动和释放数据；ValueRecord 不必再手写这些特殊成员。
struct ValueRecord {
    std::vector<int> values;
    std::string name;
};

// 只有一个 UniqueNumber 负责释放这个整数；不能复制，移动会把释放责任交给目标。默认构造和移动后的对象可以为空。
class UniqueNumber {
public:
    UniqueNumber() = default;
    explicit UniqueNumber(int value) : value_{new int{value}} {}

    UniqueNumber(const UniqueNumber&) = delete;
    UniqueNumber& operator=(const UniqueNumber&) = delete;

    // 已经声明了复制和析构，编译器不会自动补出移动操作，所以这里也明确声明移动构造和移动赋值。
    UniqueNumber(UniqueNumber&&) noexcept = default;
    UniqueNumber& operator=(UniqueNumber&&) noexcept = default;

    ~UniqueNumber() = default;

    // 前提：当前对象持有整数；默认构造或被移走资源后不能直接调用。
    int value() const { assert(value_); return *value_; }

private:
    std::unique_ptr<int> value_;
};

int main() {
    static_assert(!std::is_copy_constructible<UniqueNumber>::value, "unique ownership");
    static_assert(std::is_nothrow_move_constructible<UniqueNumber>::value, "safe transfer");

    const ValueRecord original{{1, 2}, "record"};
    auto copy = original;
    copy.values[0] = 9;

    UniqueNumber number{7};

    // std::move 让这次初始化可以选择移动构造；真正把整数交给 moved 的是 unique_ptr 的移动操作。
    UniqueNumber moved{std::move(number)};

    assert(original.values[0] == 1 && moved.value() == 7);

    std::cout << "independent copy=" << original.values[0] << ',' << copy.values[0] << '\n';
    std::cout << "unique value=" << moved.value() << '\n';
}
```

实际输出：

```text
independent copy=1,9
unique value=7
```

编译错误对照：删除的复制构造函数不能使用。
下面的完整反例会在编译时被拒绝，已做编译检查。

```cpp
// 编译错误：删除的复制构造函数不能使用。
class Shape { public: Shape() = default; Shape(const Shape&) = delete; };
int main() { Shape original; Shape copy{original}; }
```

### 6.1.2 转换（Conversions）

来源：书内第 73—74 页；PDF 第 86—87 页。

原书保留复数的混合乘法，与显式容器构造对照：

```cpp
// 片段：使用 §5.2.1 的教学 complex，单标量构造非 explicit。
complex z1 = 3.14;
complex z2 = z1 * 2; // 得到实部 6.28、虚部 0。
```

```cpp
// 片段：Vector 仅需声明接口；调用前再提供构造定义。
class Vector {
public:
    explicit Vector(int s);
};
```

直接初始化 `Vector v1(7)` 合法，复制初始化 `Vector v2=7` 编译错误。
下面 `Scalar` 与 `NumberBuffer` 仅作转换性质补充，`Scalar` 没有实现复数乘法。

能够用一个参数调用的构造函数，也能把这个参数转换成新类型的对象。
非 `explicit` 构造函数允许隐式转换。
算术类型有时需要这种便利。

| 写法 | 算术类型 | 容器大小构造 |
|---|---|---|
| `T value = scalar` | 可有意支持 | 通常应禁止 |
| `T value(scalar)` | 直接初始化 | 允许显式构造 |
| `T value{scalar}` | 直接列表初始化 | 允许显式构造 |

原书复数支持 `complex z = 3.14` 和 `z * 2`。
但把 `7` 自动当作“含七个元素的容器”容易误解。
标准 `vector` 的大小构造也是显式的。

设计单参数构造函数时，默认将其声明为 `explicit`。
只有使用者容易理解这次转换时，才允许自动转换。
下面用类型特征检查：数值能否自动变成 `Scalar`，大小能否自动变成 `NumberBuffer`。

示例：[06_01_02_explicit_container_and_arithmetic_conversion.cpp](../examples/06_essential_operations/06_01_02_explicit_container_and_arithmetic_conversion.cpp)。

```cpp
// 对应《A Tour of C++》第三版 §6.1.2；书内第 73 页。
// 教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11。
#include <cassert>

import std;

class Scalar {
public:
    // 允许把一个数自动转换成 Scalar，调用者不必显式写出构造。
    Scalar(double value) : value_{value} {}

    double value() const noexcept { return value_; }

private:
    double value_;
};

class NumberBuffer {
public:
    // elements_(size) 创建 size 个元素；传入 7 会得到七个元素，不是一个值为 7 的元素。
    explicit NumberBuffer(std::size_t size) : elements_(size) {}

    std::size_t size() const noexcept { return elements_.size(); }

private:
    std::vector<double> elements_;
};

int main() {
    static_assert(std::is_convertible<double, Scalar>::value, "arithmetic conversion");
    static_assert(!std::is_convertible<std::size_t, NumberBuffer>::value, "explicit size");

    // 3 先转成 double，再由构造函数创建 Scalar；这次转换不需要调用者显式写出来。
    const Scalar scalar = 3;
    const NumberBuffer buffer(7); // 直接初始化可以调用 explicit 构造函数。

    assert(buffer.size() == 7);

    std::cout << "scalar=" << scalar.value() << ", buffer size=" << buffer.size() << '\n';
}
```

实际输出：

```text
scalar=3, buffer size=7
```

编译错误对照：explicit 构造函数不提供该隐式转换。
下面的完整反例会在编译时被拒绝，已做编译检查。

```cpp
// 编译错误：explicit 构造函数不提供该隐式转换。
class NumberBuffer { public: explicit NumberBuffer(int) {} };
int main() { NumberBuffer value = 7; }
```

### 6.1.3 成员初始化器（Member Initializers）

来源：书内第 74—74 页；PDF 第 87—87 页。

原书默认成员初值的完整最小类为：

```cpp
class complex {
    double re = 0;
    double im = 0;
public:
    complex(double r, double i) : re{r}, im{i} {}
    complex(double r) : re{r} {}
    complex() {}
}; // PDF 第 87 页漏了分号，此处补齐。
```

单参数构造仍非 `explicit`；成员是否有默认初值，与是否允许自动类型转换，是两个独立问题。
下面运行程序增加访问函数与输出，采用项目命名 `Complex`。

可以直接在成员声明处写初值，例如 `double imag_ = 0`。
构造函数没有另写这个成员的初值时，就用这里的 0；构造函数写了初值，则用构造函数给出的值。

原书复数把实部和虚部默认设为零。
双参数构造函数覆盖两个默认值；单参数构造函数只覆盖实部。
默认构造直接采用两个默认值。

这能减少重复，并避免遗漏成员初始化。
成员仍按声明顺序初始化；调整构造函数初始化列表里的书写顺序，不会改变实际顺序。
默认构造行为合适时，可以直接写 `= default`。

示例：[06_01_03_default_member_initializers_and_overrides.cpp](../examples/06_essential_operations/06_01_03_default_member_initializers_and_overrides.cpp)。

```cpp
// 对应《A Tour of C++》第三版 §6.1.3；书内第 74 页。
// 教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11。
#include <cassert>

import std;

class Complex {
public:
    Complex() = default;

    // 这个构造函数只设置 real_；imag_ 继续使用声明处的 0，不必重复写一遍。
    Complex(double real) : real_{real} {}
    Complex(double real, double imag) : real_{real}, imag_{imag} {}

    double real() const noexcept { return real_; }
    double imag() const noexcept { return imag_; }

private:
    double real_ = 0;
    double imag_ = 0; // 构造函数未显式初始化该成员时，采用这个初值。
};

int main() {
    // 没有传构造参数；两个成员仍是零，因为成员声明写了初值，不是因为局部变量会自动清零。
    const Complex zero;
    const Complex real{3};
    const Complex pair{3, 4};

    assert(std::abs(zero.real()) < 1e-10 && std::abs(real.imag()) < 1e-10);

    std::cout << "default=" << zero.real() << ',' << zero.imag() << '\n';
    std::cout << "single=" << real.real() << ',' << real.imag() << '\n';
    std::cout << "pair=" << pair.real() << ',' << pair.imag() << '\n';
}
```

实际输出：

```text
default=0,0
single=3,0
pair=3,4
```

## 6.2 拷贝与移动（Copy and Move）

来源：书内第 74—75 页；PDF 第 87—88 页。

原书先用复数的两个数值成员说明逐成员复制：

```cpp
// 片段：complex 定义见 §5.2.1。
void test(complex z1)
{
    complex z2{z1};
    complex z3;
    z3 = z2;
}
```

此时 `z1`、`z2`、`z3` 同值。
下面的 `Coordinate` 与 `BorrowedNumber` 是补充对照，
分别观察数值副本独立和借用指针共享目标。

默认拷贝按成员逐个进行。
原书复数的两个数值成员可直接复制。
拷贝构造创建新对象，拷贝赋值修改已有对象。

像复数、坐标这样直接保存数值的类，逐个复制成员通常就够了。
如果类用裸指针保存自己负责释放的数组，复制地址并没有创建另一份数组。
抽象或多态类型通常也不适合公开按成员逐个复制的操作。

每个类都要说明能否复制；能复制时，是复制数据，还是只复制指向数据的地址。
下面对比独立的数值成员和共享目标的借用指针。
借用指针的副本指向同一对象，但不负责删除。

示例：[06_02_memberwise_values_and_borrowed_pointers.cpp](../examples/06_essential_operations/06_02_memberwise_values_and_borrowed_pointers.cpp)。

```cpp
// 对应《A Tour of C++》第三版 §6.2；书内第 74 页。
// 教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11。
#include <cassert>

import std;

struct Coordinate { int x; int y; };

// 使用已有整数，不负责删除；通过指针访问时，整数必须还在，指针也必须有效。
struct BorrowedNumber { int* value; };

int main() {
    Coordinate original{1, 2};

    // 两个 int 成员各自存储，修改 copy.x 不会修改 original.x。
    Coordinate copy{original};
    Coordinate assigned{0, 0};
    assigned = copy;
    copy.x = 9;

    assert(original.x == 1 && assigned.x == 1);

    std::cout << "values=" << original.x << ',' << copy.x << ',' << assigned.x << '\n';

    int number = 3;

    // number 先创建，并一直活到这些访问结束，所以两个指针都还能使用它。
    BorrowedNumber first{&number};
    auto second = first; // 默认复制指针值，不复制所指对象。
    *second.value = 7;

    assert(first.value == second.value && number == 7);

    std::cout << "borrowed target=" << *first.value << '\n';
}
```

实际输出：

```text
values=1,9,1
borrowed target=7
```

### 6.2.1 复制容器（Copying Containers）

来源：书内第 75—76 页；PDF 第 88—89 页。

错误的原书演示依赖尚未定义深复制的裸指针 `Vector`：

```cpp
// 未定义行为：共享同一数组的两个拥有者析构时会重复 delete[]；不运行。
// 调用前 v1 至少要有两个元素；原书图中有四个元素。
void bad_copy(Vector v1)
{
    Vector v2 = v1;
    v1[0] = 2; // v2[0] 也变为 2。
    v2[1] = 3; // v1[1] 也变为 3。
}
```

原书修正保留 `double* elem`、`int sz`，并给出复制构造与赋值：

```cpp
// 类外片段：Vector 已声明这些成员函数及 elem、sz。
Vector::Vector(const Vector& a) : elem{new double[a.sz]}, sz{a.sz}
{
    for (int i = 0; i != sz; ++i)
        elem[i] = a.elem[i];
}

Vector& Vector::operator=(const Vector& a)
{
    double* p = new double[a.sz];
    for (int i = 0; i != a.sz; ++i)
        p[i] = a.elem[i];
    delete[] elem;
    elem = p;
    sz = a.sz;
    return *this;
}
```

`double` 复制不抛出异常，所以原赋值也能在分配失败时保留原值，
并因先复制后释放而正确处理自赋值。
下面 `RawBuffer` 是补充：使用 `size_t`、局部 `unique_ptr`、显式自赋值检查。

原书 `Vector` 用裸指针拥有数组。
默认复制只会复制指针和大小，使两个对象共享数组。
改一个对象的元素会影响另一个；两个对象析构时又都会删除同一数组，造成重复释放。

| 复制方式 | 对象到元素的关系 |
|---|---|
| 浅拷贝 | 两个句柄 → 同一个数组 |
| 深拷贝 | 每个句柄 → 各自数组，元素值相同 |

如果析构会释放资源，就必须检查复制后谁负责释放；不能让两个对象都认为同一资源归自己。
编译器诊断并不保证发现所有错误。
该类应实现深拷贝，或明确禁止复制。

拷贝构造先申请新数组，再复制每个元素。
拷贝赋值先准备完整副本，再释放目标旧数组。
新副本准备完成前如果抛异常，目标原来的值不能改变，这叫强异常保证（strong exception guarantee）。
同时还要释放准备副本时申请的临时资源，不能只保住旧值却泄漏新资源。
原书元素为 `double`，复制本身不抛异常。

若推广为复制可能抛异常的元素，临时裸数组还可能泄漏。
本例先让局部 `unique_ptr<double[]>` 负责释放新数组；复制完成后，再把数组交给目标对象负责。
赋值前先检查是否为同一对象；返回目标引用，以支持连续赋值。

这里展示手写资源层，故明确禁止移动操作。
实际应用通常直接用 `std::vector` 成员，让它处理复制、移动和释放。
下一节补上资源转移操作。

示例：[06_02_01_deep_copy_and_allocate_before_commit.cpp](../examples/06_essential_operations/06_02_01_deep_copy_and_allocate_before_commit.cpp)。

```cpp
// 对应《A Tour of C++》第三版 §6.2.1；书内第 75 页。
// 教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11。
#include <cassert>

import std;

// 每个对象负责释放自己的 double 数组。空对象的 size_ 是 0、elements_ 是 nullptr；复制会新建另一份数组。
class RawBuffer {
public:
    RawBuffer() noexcept = default;
    RawBuffer(std::initializer_list<double> values) : size_{values.size()} {
        std::unique_ptr<double[]> fresh{size_ ? new double[size_] : nullptr};
        std::size_t index = 0;
        for (double value : values) { fresh[index++] = value; }
        elements_ = fresh.release(); // 完整初始化后才接管数组。
    }

    // 复制构造必须复制数组元素；直接复制 elements_ 会让两个对象重复释放同一数组。
    RawBuffer(const RawBuffer& other) : size_{other.size_} {
        std::unique_ptr<double[]> fresh{size_ ? new double[size_] : nullptr};
        for (std::size_t index = 0; index < size_; ++index) { fresh[index] = other.elements_[index]; }
        elements_ = fresh.release();
    }

    // 允许把对象赋给它自己；新数组申请失败时，目标原来的数据不变。返回 *this 便于连续赋值。
    RawBuffer& operator=(const RawBuffer& other) {
        if (this == &other) { return *this; }

        // 先让 fresh 负责释放新数组；所有元素复制完后，再把数组交给当前对象。
        std::unique_ptr<double[]> fresh{other.size_ ? new double[other.size_] : nullptr};
        for (std::size_t index = 0; index < other.size_; ++index) { fresh[index] = other.elements_[index]; }

        // 新数组已经准备好，现在才删除旧数组，再保存新地址和大小。
        delete[] elements_;
        elements_ = fresh.release();
        size_ = other.size_;
        return *this;
    }

    // 这里显式禁止移动；以右值直接初始化时，不能假定会退回到复制构造。
    RawBuffer(RawBuffer&&) = delete;
    RawBuffer& operator=(RawBuffer&&) = delete;

    // 释放本对象独占的数组，不影响深拷贝得到的其他对象。
    ~RawBuffer() { delete[] elements_; }

    // 两个下标重载都要求 index < size_；assert 是调试检查。
    double& operator[](std::size_t index) { assert(index < size_); return elements_[index]; }
    const double& operator[](std::size_t index) const { assert(index < size_); return elements_[index]; }
    std::size_t size() const noexcept { return size_; }

    // 可以用这个地址读取或比较数组，但不能负责删除它；对象析构或换掉数组后，旧地址不能再用。
    const double* data() const noexcept { return elements_; }

private:
    double* elements_ = nullptr;
    std::size_t size_ = 0;
};

int main() {
    RawBuffer original{1, 2, 3};
    RawBuffer copy{original};
    RawBuffer assigned{8};
    assigned = original;
    copy[0] = 9;
    const RawBuffer* alias = &assigned;
    assigned = *alias; // 通过别名验证自赋值，不能释放自己的源数组。

    assert(original.data() != copy.data() && assigned.data() != original.data());
    assert(std::abs(original[0] - 1) < 1e-10 && std::abs(copy[0] - 9) < 1e-10);
    assert(assigned.size() == 3);

    std::cout << "original=" << original[0] << ", copy=" << copy[0] << '\n';
    std::cout << "assigned size=" << assigned.size() << ", self assignment=" << assigned[0] << '\n';
}
```

实际输出：

```text
original=1, copy=9
assigned size=3, self assignment=1
```

### 6.2.2 移动容器（Moving Containers）

来源：书内第 76—78 页；PDF 第 89—91 页。

原书加法原例返回 `Vector`，大小不同抛 `Vector_size_mismatch{}`：

```cpp
// 片段：Vector 提供大小构造、元素访问、正确复制／移动；异常类型已定义。
Vector operator+(const Vector& a, const Vector& b)
{
    if (a.size() != b.size())
        throw Vector_size_mismatch{};
    Vector res(a.size());
    for (int i = 0; i != a.size(); ++i)
        res[i] = a[i] + b[i];
    return res;
}

Vector::Vector(Vector&& a) : elem{a.elem}, sz{a.sz}
{
    a.elem = nullptr;
    a.sz = 0;
}
```

原调用是 `f(const Vector& x,const Vector& y,const Vector& z)` 中
`Vector r; r=x+y+z;`。
另一个 `Vector f()` 创建 `x(1000)`、`y(2000)`、`z(3000)`，
执行 `z=x`、`y=std::move(x)`、`return z`。
返回前 `z` 与 `y` 各拥有 1000 元素，`x` 为空。
图中的元素 `1,2,...` 是示意，原代码没有提供这些填充值。

下面 `RawBuffer` 的小规模数据是补充验证，
不依赖原书所概括的复制／移动次数，并单独定义自移动行为。

复制大容器的全部元素可能成本很高。
输入参数可用 `const` 引用避免复制。
函数结束时局部对象会销毁，返回它的引用就会指向失效对象；不能用这种办法省掉复制。

原书 `Vector + Vector` 创建结果容器并按值返回。
连续相加可能产生多个中间结果。
本例移动时只复制数组地址和大小，再清空源对象；返回结果时不用重新复制所有元素。

`T&&` 是右值引用。
移动通常接收非 `const` 的右值引用，因为接收资源后还要修改源对象，例如清空源指针。
右值引用变量一旦有了名字，直接写这个名字仍是左值表达式；不能仅凭声明里的 `&&` 就判断会移动。

右值不表示“无人再访问”或“没有别名”。
`std::move(x)` 把 `x` 转成可以参与移动选择的右值表达式，这改变了值类别，本身没有搬走任何资源。
最后会移动还是复制，要看哪个重载被选中，以及这个类型提供了哪些操作。

资源移走后，源对象仍必须能正常析构，不能再释放已经交给目标的资源。
标准类型通常还允许重新赋值，但状态不保证为空。
本例约定：非自移动后，源指针为空且大小为零。

自移动赋值明确保留原值。
目标接管资源前先释放旧数组。
这里转交数组时不申请内存，也不会抛异常，因此可以声明 `noexcept`。

不要对一般标准容器断言移动后一定为空。

| 返回或初始化场景 | C++17 之后的规则 |
|---|---|
| 同类型纯右值直接初始化 | 直接创建结果对象，保证不调用中间对象的复制或移动构造 |
| 返回命名局部对象 | NRVO 可选；不能保证是否调用移动 |
| 目标已存在的赋值 | 通常仍要调用赋值操作 |

本例最低 C++11，返回值可通过移动实现。
C++23 下的检查不依赖 NRVO 是否发生，也不依赖移动次数。
返回命名局部对象时无需写 `return std::move(result)`。

示例：[06_02_02_move_transfer_self_move_and_value_return.cpp](../examples/06_essential_operations/06_02_02_move_transfer_self_move_and_value_return.cpp)。

```cpp
// 对应《A Tour of C++》第三版 §6.2.2；书内第 76 页。
// 教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11。
#include <cassert>

import std;

// 对象负责释放自己的 double 数组。空对象的 size_ 为 0，elements_ 为 nullptr。
// 把资源移动给另一个对象后，源对象变为空；自移动赋值则保留原值。
class RawBuffer {
public:
    RawBuffer() noexcept = default;
    explicit RawBuffer(std::size_t size) : elements_{size ? new double[size]{} : nullptr}, size_{size} {}
    RawBuffer(std::initializer_list<double> values) : RawBuffer(values.size()) {
        std::size_t index = 0;
        for (double value : values) { elements_[index++] = value; }
    }

    // 深拷贝数组，副本与源对象分别拥有存储。
    RawBuffer(const RawBuffer& other) : RawBuffer(other.size_) {
        for (std::size_t index = 0; index < size_; ++index) { elements_[index] = other.elements_[index]; }
    }

    // 先准备完整副本，失败时不改目标；成功后交换数组并返回 *this。把对象赋给自己也有效。
    RawBuffer& operator=(const RawBuffer& other) {
        RawBuffer fresh{other}; // 先构造副本，再通过交换提交。

        // 交换后，fresh 保存原数组，离开函数时删除它；副本创建失败时还没有交换，原数组不受影响。
        swap(fresh);
        return *this;
    }

    // 不申请新内存，也不抛异常；把原数组交给目标后，源指针清空、大小改成 0。
    RawBuffer(RawBuffer&& other) noexcept : elements_{other.elements_}, size_{other.size_} {
        other.elements_ = nullptr; other.size_ = 0;
    }

    // 删除目标原数组，再接收源数组，最后清空源对象；整个过程不抛异常。自移动时保留原值。
    RawBuffer& operator=(RawBuffer&& other) noexcept {
        if (this == &other) { return *this; }

        // 移动赋值要先释放目标已有数组，再接管源数组；移动构造则没有目标旧资源。
        delete[] elements_;
        elements_ = other.elements_; size_ = other.size_;
        other.elements_ = nullptr; other.size_ = 0;
        return *this;
    }

    ~RawBuffer() { delete[] elements_; }

    void swap(RawBuffer& other) noexcept {
        using std::swap;
        swap(elements_, other.elements_); swap(size_, other.size_);
    }

    // 两个下标重载都要求 index < size_；assert 是调试检查。
    double& operator[](std::size_t index) { assert(index < size_); return elements_[index]; }
    const double& operator[](std::size_t index) const { assert(index < size_); return elements_[index]; }
    std::size_t size() const noexcept { return size_; }

    // 这个地址只供使用，不把删除责任交给调用者；数组释放后不能再用，移动或交换可能改变谁负责释放它。
    const double* data() const noexcept { return elements_; }

private:
    double* elements_ = nullptr;
    std::size_t size_ = 0;
};

// 返回独立的逐元素和值，不修改输入；长度不同抛 invalid_argument。
RawBuffer operator+(const RawBuffer& left, const RawBuffer& right) {
    if (left.size() != right.size()) { throw std::invalid_argument{"size mismatch"}; }

    // 用圆括号选取大小构造函数；花括号可能优先匹配 initializer_list，改变数组含义。
    RawBuffer result(left.size());
    for (std::size_t index = 0; index < left.size(); ++index) { result[index] = left[index] + right[index]; }
    return result; // 编译器可以直接在结果位置创建对象（NRVO），否则用移动返回；不能返回局部对象的引用。
}

int main() {
    RawBuffer source{1, 2};
    const double* storage = source.data();

    // 地址相同验证这里转移了原数组，而不是重新分配后复制元素。
    RawBuffer moved{std::move(source)};

    assert(moved.data() == storage && source.size() == 0 && source.data() == nullptr);

    RawBuffer target{8, 9, 10};
    target = std::move(moved);
    RawBuffer* alias = &target;
    target = std::move(*alias); // 通过别名验证自移动约定。

    assert(target.data() == storage && moved.size() == 0);

    std::cout << "transferred=" << target[0] << ',' << target[1] << ", source size=" << source.size() << '\n';

    const RawBuffer increment{3, 4};
    RawBuffer result;
    result = target + increment + increment;

    assert(std::abs(result[0] - 7) < 1e-10 && std::abs(result[1] - 10) < 1e-10);

    source = increment; // 本类移动后的源对象可以重新赋值。

    std::cout << "sum=" << result[0] << ',' << result[1] << ", reused size=" << source.size() << '\n';

    bool rejected = false;
    try { const auto invalid = result + RawBuffer{1}; (void)invalid; }
    catch (const std::invalid_argument&) { rejected = true; }

    assert(rejected);

    std::cout << "size mismatch rejected=" << std::boolalpha << rejected << '\n';
}
```

实际输出：

```text
transferred=1,2, source size=0
sum=7,10, reused size=2
size mismatch rejected=true
```

## 6.3 资源管理（Resource Management）

来源：书内第 78—80 页；PDF 第 91—93 页。

原书同时移动线程句柄和百万元素的 `Vector`：

```cpp
// 片段：已 import std; 并引入 std 名字；Vector 有范围接口，heartbeat 是工作函数。
std::vector<thread> my_threads;

Vector init(int n)
{
    thread t{heartbeat};
    my_threads.push_back(std::move(t));
    Vector vec(n);
    for (auto& x : vec)
        x = 777;
    return vec;
}
```

原调用为 `auto v=init(1'000'000)`。
原片段省略线程收尾；退出前必须对每个仍可汇合的线程调用 `join()` 或安排有效的其他策略。
这段只编译接口，未运行带全局未汇合线程的程序。

下面是 C++20 现代补充：使用 `jthread` 自动汇合，
以四元素标准容器验证资源转移，并加锁与局部智能指针。

资源需要在使用前获取、使用后释放。
内存只是其中一种；锁、文件、套接字和线程也属于资源。
良好的资源管理应同时处理内存和非内存资源。

所有者属于某个作用域，通常在离开该作用域时释放资源。
通过移动和智能指针，可以把资源交给另一作用域里的对象负责释放。
抛异常离开函数时，已经构造好的局部资源对象也会析构并释放资源，这叫异常展开。

| 资源 | 常见 RAII 句柄 |
|---|---|
| 内存和元素 | `string`、`vector`、`map`、`unordered_map` |
| 文件 | `ifstream`、`ofstream` |
| 线程 | `thread`，或 C++20 的自动汇合 `jthread` |
| 锁 | `lock_guard`、`unique_lock` |
| 独占对象 | `unique_ptr` |
| 共享对象 | `shared_ptr` |

原书把 `thread` 移入容器，把大型 `Vector` 按值返回。
线程不能复制；容器转移所有权时，也应避免复制全部数据。
这些对象保存资源信息，并在构造、移动和析构中处理申请与释放，调用者不必到处手写清理代码。

`thread` 析构不会自动汇合仍可汇合的线程，而会终止程序。
原书片段省略了汇合步骤；本例改用 C++20 `jthread`。
退出作用域后才读取工作结果，避免数据竞争。

原书主张先系统使用 RAII，再考虑垃圾收集。
垃圾收集主要处理全局内存回收，不能统一处理各种非内存资源。
用完就释放，可以减少同时占用的资源，也有助于数据局部性。

过度保留资源也会造成压力，即使最终没有泄漏。
若持有时长翻倍，系统可能需要接近两倍的资源容量。
“强资源安全”要求不泄漏资源；“强异常保证”还要求失败时对象原值不变，两者不能混为一谈。

示例：[06_03_memory_thread_and_lock_resource_handles.cpp](../examples/06_essential_operations/06_03_memory_thread_and_lock_resource_handles.cpp)。

```cpp
// 对应《A Tour of C++》第三版 §6.3；书内第 78 页。
// 教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20。
#include <cassert>

import std;

// 让 workers 保存这个工作线程，再返回四个 777；函数返回不代表线程已经结束。
// 线程结束前，heartbeat 和 mutex 必须还在；读取 heartbeat 时要使用同一把锁，或先等待线程结束（汇合）。
std::vector<int> initialize(std::vector<std::jthread>& workers, int& heartbeat, std::mutex& mutex) {
    std::jthread worker{[&heartbeat, &mutex] {
        std::lock_guard<std::mutex> lock{mutex}; // 持有区间结束时自动解锁。
        heartbeat = 1;
    }};
    workers.push_back(std::move(worker)); // 线程句柄不能复制，转移给容器。
    return std::vector<int>(4, 777);
}

int main() {
    int heartbeat = 0;
    std::mutex mutex;

    // object 负责释放这个整数，离开 main 时会自动删除它，不必再写 delete。
    auto object = std::make_unique<int>(42);
    std::vector<int> values;
    {
        std::vector<std::jthread> workers;
        values = initialize(workers, heartbeat, mutex);
    } // jthread 析构时等待线程结束，然后主线程才读取 heartbeat。

    // 此处线程已经汇合；若只在工作线程加锁而主线程提前无锁读取，仍可能发生数据竞争。
    assert(heartbeat == 1 && values.size() == 4 && *object == 42);

    for (int value : values) { assert(value == 777); }

    std::cout << "heartbeat=" << heartbeat << ", values=" << values.size() << " x " << values[0] << '\n';
    std::cout << "owned object=" << *object << '\n';
}
```

实际输出：

```text
heartbeat=1, values=4 x 777
owned object=42
```

## 6.4 运算符重载（Operator Overloading）

来源：书内第 80—81 页；PDF 第 93—94 页。

原书以 `Matrix` 对照成员赋值与非成员加法：

```cpp
// 类内声明片段：Matrix 已定义其余成员。
Matrix& operator=(const Matrix& a);
```

```cpp
class Matrix;
Matrix operator+(const Matrix& m1, const Matrix& m2);
```

原书加法声明后的注释写“assign m1 to m2 and return the sum”，
正文意图是返回和；加法不应赋值修改两个只读实参。
下面 `Money` 是补充，将 `+` 建立在 `+=` 上。

自己的类型也可以使用 `+`、`==` 等已有运算符：定义对应函数，就是运算符重载。
编译器根据操作数类型，从同名函数中选择合适的一个，这叫重载决议。
例如，复数加法、整数加法和浮点加法各有自己的实现。

不能创建 `^^`、`===`、`**`、`$` 或一元 `%` 等新运算符。
也不能改变已有运算符的优先级、结合性和操作数数量。
至少一个操作数应具有用户定义类型。

| 可重载的操作类别 | 运算符 |
|---|---|
| 二元算术 | `+ - * / %` |
| 位运算 | `& \| ^` |
| 比较 | `== != < <= > >= <=>` |
| 逻辑 | `&& \|\|` |
| 一元算术、位与逻辑 | `+ - ~ !` |
| 赋值 | `= += -= *= /= %= &= \|= ^= <<= >>=` |
| 自增与自减 | `++ --` |
| 指针操作 | `-> * &` |
| 调用与下标 | `() []` |
| 逗号 | `,` |
| 移位 | `<< >>` |

`.` 不能重载，因此不能靠它定义通用“智能引用”。
重载 `&&` 和 `||` 后，不再像内建逻辑运算那样保证短路；左边已经决定结果时，右边仍可能被求值。
只有含义自然时才重载，不能把 `+` 实现成减法。

修改首个操作数的操作通常设为成员。
加法等对称操作通常写成类所在命名空间中的自由函数，让左右两边都作为普通参数传入。
大型结果可以按值返回，依靠移动或消除拷贝保持效率。

在原书采用的 C++20 中，`= -> () []` 必须定义为成员函数。
C++23 仍要求它们是成员函数，但允许 `()` 和 `[]` 为静态成员。
`=` 与 `->` 仍必须是非静态成员。

下面让相加复用 `+=`。
本例相加的结果没有超出 `int` 范围；代码没有检查溢出，也不支持任意大的整数。

示例：[06_04_symmetric_arithmetic_operator_overloads.cpp](../examples/06_essential_operations/06_04_symmetric_arithmetic_operator_overloads.cpp)。

```cpp
// 对应《A Tour of C++》第三版 §6.4；书内第 80 页。
// 教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11。
#include <cassert>

import std;

class Money {
public:
    explicit Money(int cents) : cents_{cents} {}

    // 把 other 加到当前金额中并返回 *this；相加结果不能超出 int 的范围。
    Money& operator+=(const Money& other) noexcept {
        cents_ += other.cents_;
        return *this;
    }

    int cents() const noexcept { return cents_; }

private:
    int cents_;
};

// 复制左边的金额来保存结果，右边只读取；相加结果不能超出 int 的范围。
Money operator+(Money left, const Money& right) { return left += right; }

int main() {
    Money first{125};
    const Money second{75};
    const Money sum = first + second; // 按值复制左操作数，原对象不变。

    assert(sum.cents() == 200 && first.cents() == 125);

    // 复合赋值修改 first 本身；与前面的加法返回独立值形成对照。
    first += second;

    assert(first.cents() == sum.cents());

    std::cout << "sum cents=" << sum.cents() << ", accumulated=" << first.cents() << '\n';
}
```

实际输出：

```text
sum cents=200, accumulated=200
```

## 6.5 惯用操作（Conventional Operations）

来源：书内第 81—81 页；PDF 第 94—94 页。

程序员和标准库对若干接口有稳定预期。
为新类型提供这些操作时，应遵循相关约定。
仅实现对该类型有意义的部分。

| 操作 | 约定 | 位置 |
|---|---|---|
| `== != < <= > >= <=>` | 值相等与顺序关系 | §6.5.1 |
| `size() begin() end()` | 容器大小与序列边界 | §6.5.2 |
| `-> * [] ++ -- + - += -=` | 迭代器或智能指针的能力 | §6.5.3 |
| `operator()` | 函数对象调用 | §7.3.2 |
| `>> <<` | 流输入输出 | §6.5.4 |
| `swap()` | 交换对象的值 | §6.5.5 |
| `hash<>` | 为无序关联容器计算哈希 | §6.5.6 |

下面的函数对象通过调用语法执行变换。
容器则通过迭代器接口参与标准算法。
算法只需要能调用函数对象、能遍历容器，不需要知道倍数或元素在对象内部怎样保存。

示例：[06_05_conventional_callable_and_container_interfaces.cpp](../examples/06_essential_operations/06_05_conventional_callable_and_container_interfaces.cpp)。

```cpp
// 对应《A Tour of C++》第三版 §6.5；书内第 81 页。
// 教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11。
#include <cassert>

import std;

class Scale {
public:
    explicit Scale(int factor) : factor_{factor} {}

    // 返回 value 乘以保存的倍数，不修改倍数；乘积不能超出 int 的范围，noexcept 不会检查溢出。
    int operator()(int value) const noexcept { return value * factor_; }

private:
    int factor_;
};

int main() {
    std::vector<int> values{1, 2, 3};
    // transform 对每个元素调用 Scale，把结果写回原位置；这些位置已经有元素。
    std::transform(values.begin(), values.end(), values.begin(), Scale{2});

    // 初值 0 的类型是 int，因此累加器也使用 int，不会自动改为更宽的类型。
    const int total = std::accumulate(values.begin(), values.end(), 0);

    assert(total == 12 && values.size() == 3);

    std::cout << "size=" << values.size() << ", transformed sum=" << total << '\n';
}
```

实际输出：

```text
size=3, transformed sum=12
```

### 6.5.1 比较（关系运算符）（Comparisons (Relational Operators)）

来源：书内第 81—83 页；PDF 第 94—96 页。

原书类型名为 `R`、`R2`、`R3`。
`R` 的默认 `<=>` 支持 `(r1<=>r2)==0`、`<0`、`>0` 以及 `==`、`<`。
`R2` 的原手写表达式有反向顺序问题：

```cpp
// 语义错误：左边的 m 较大时却返回 -1，把较大的对象判成较小。
struct R2 {
    int m;
    auto operator<=>(const R2& a) const
    {
        return a.m == m ? 0 : a.m < m ? -1 : 1;
    }
};
```

例如 `R2{2} < R2{1}` 会为真。
修正方向可写 `m == a.m ? 0 : m < a.m ? -1 : 1`。
`R2` 还要单独定义 `==`；改对大小比较方向，不会自动补出相等比较。
`R3` 方案也分别定义非成员 `<=>` 与 `==`。

原书字符串数据 `s1="asdfghjkl"`、`s2="asdfghjk"` 在两种相等查询中都为假。
默认字典序一遇到不等就停止；原书“必须检查所有元素”只适合该公共前缀案例。
下面 `Key`／`Rank` 是补充，另展示 NaN 的偏序边界。

值类型复制后，原值与副本应比较相等。
定义 `==` 时，要让 `!=` 表示 `!(a == b)`。
对称比较适合定义为同一命名空间中的非成员。

| 关系 | 惯用等价形式 |
|---|---|
| `a <= b` | `(a < b) \|\| (a == b)`，全序下也等价于 `!(b < a)` |
| `a > b` | `b < a` |
| `a >= b` | `(a > b) \|\| (a == b)`，全序下也等价于 `!(a < b)` |

这些等价写法要求相等和大小比较采用一致的规则。
浮点 NaN 可导致无序状态，不能套用全序中的全部等价式。
例如无序时，`!(b < a)` 为真，而 `a <= b` 为假。

C++20 的三路比较运算符 `<=>` 比较左右操作数。
小于、等于、大于分别对应小于零、等于零、大于零的比较结果。
比较类别还可区分强序、弱序和偏序。

使用 `= default` 时，编译器按基类和成员的声明顺序逐项比较，这叫字典序。
遇到第一项不等时就停止，不会无条件读取全部成员。
默认化 `<=>` 通常还隐式声明默认化的 `==`。

调用 `< <= > >=` 时，编译器可以把 `<=>` 加入候选并转换比较结果；这种选择叫重写候选。
`!=` 也可以通过 `==` 的重写候选得到，不必总是另写一个函数。
自定义 `<=>` 不自动提供 `==`，应单独定义。

原书 `R2` 的手写表达式将左右方向颠倒。
PDF 第 95 页的表达式应改为比较 `m` 与 `other.m`。
下面用成员的 `<=>` 避免手写符号方向错误。

条件表达式 `condition ? yes : no` 仅选择并求值其中一支。
原书借它说明三路结果；这种写法也需保持左右方向。

字符串和容器常分别实现 `==` 与 `<=>`。
`==` 可先比较大小，不同则立即返回假。
`<=>` 需要找到第一个差异或确认公共前缀，再判断长度。

原书的 `"asdfghjkl"` 和 `"asdfghjk"` 就展示这一差异。
旧标准代码没有 `<=>`，需要显式定义关系运算符。
下面同时展示默认比较、自定义比较和浮点无序。

示例：[06_05_01_spaceship_default_custom_and_partial_order.cpp](../examples/06_essential_operations/06_05_01_spaceship_default_custom_and_partial_order.cpp)。

```cpp
// 对应《A Tour of C++》第三版 §6.5.1；书内第 81 页。
// 教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20。
#include <cassert>

import std;

struct Key {
    int group;
    int item;

    // 按成员声明顺序比较，遇到差异就停止；编译器还会声明默认的 ==。
    auto operator<=>(const Key&) const = default;
};

struct Rank {
    int value;

    std::strong_ordering operator<=>(const Rank& other) const noexcept {
        return value <=> other.value; // 左操作数与右操作数比较，方向不能颠倒。
    }

    // 手写的 <=> 不会自动生成 ==，因此 Rank 单独定义相等规则。
    bool operator==(const Rank& other) const noexcept { return value == other.value; }
};

int main() {
    const Key first{1, 9};
    const Key copy = first;

    // 先比较 group；它已有差异时 item 不会改变排序结果。
    const Key later{2, 0};

    assert(first == copy && first <= copy && first < later && later > first);
    assert(!(first != copy) && later >= first);

    const Rank low{1};
    const Rank high{2};

    assert(low < high && low != high && (low <=> high) < 0);

    std::cout << "default less=" << std::boolalpha << (first < later)
              << ", custom less=" << (low < high) << '\n';

    const std::string longer = "asdfghjkl";
    const std::string prefix = "asdfghjk";

    assert(longer != prefix && longer > prefix);

    std::cout << "string equal=" << (longer == prefix) << ", three-way equal=" << ((longer <=> prefix) == 0) << '\n';

    // NaN 与 1.0 比较得到无序结果，既不是相等，也不是小于或大于。
    const double nan = std::numeric_limits<double>::quiet_NaN();

    assert((nan <=> 1.0) == std::partial_ordering::unordered);

    std::cout << "nan unordered=" << ((nan <=> 1.0) == std::partial_ordering::unordered) << '\n';
}
```

实际输出：

```text
default less=true, custom less=true
string equal=false, three-way equal=false
nan unordered=true
```

编译错误对照：非默认的三路比较不会自动生成相等运算符。
下面的完整反例会在编译时被拒绝，已做编译检查。

```cpp
// 编译错误：非默认的三路比较不会自动生成相等运算符。
#include <compare>
struct Rank { int value; auto operator<=>(const Rank& other) const { return value <=> other.value; } };
int main() { const Rank first{1}, second{1}; return first == second; }
```

### 6.5.2 容器操作（Container Operations）

来源：书内第 83—84 页；PDF 第 96—97 页。

原书三种遍历都执行同一任务：把元素设为零。
容器 `c` 的接口和存活条件由调用环境提供：

```cpp
// 片段：c 支持对应访问；依赖 import std;。
for (std::size_t i = 0; i != c.size(); ++i)
    c[i] = 0;

for (auto p = c.begin(); p != c.end(); ++p)
    *p = 0;

for (auto& x : c)
    x = 0;
```

算法例是 `sort(v.begin(),v.end())`。
原书将只读 `begin/end` 称为 `cbegin/cend`；实际仍有同名的 `const` 重载，
`cbegin/cend` 是明确请求只读访问的另一套名字。
下面 `Numbers` 是补充，使用倍增、加一和排序来区分三个操作阶段。

新容器通常应遵循标准库风格。
资源安全来自合适的构造、析构、拷贝和移动操作。
可以直接保存一个标准容器成员，由它完成构造、复制、移动和释放。

`size()` 返回元素数。
标准容器通常使用 `size_type`，其类型常为 `size_t`。
不同容器的具体类型不必完全一样。

`forward_list` 不提供 `size()`，这是原书“全部容器知道大小”的例外。

| 访问方式 | 说明 |
|---|---|
| `c[i]`，`0 <= i < c.size()` | 需要容器支持下标 |
| `begin()` 到 `end()` | 读取 begin 到 end 之前的元素，不读取 end |
| `++it` 与 `*it` | 前进到下一元素并访问当前值 |
| 范围 `for` | 使用序列的起止接口 |
| `sort(begin, end)` | 把可随机访问序列交给排序算法 |

`begin()` 指向首元素；空容器中它与 `end()` 相等。
`end()` 指向最后一个元素之后，是停止位置，不是可读取的元素。
算法通过一对迭代器处理序列，不必知道容器的内部结构。

`begin/end` 也可以是通过 ADL 找到的自由函数。
常量容器的 `begin/end` 返回只读迭代器。
`cbegin/cend` 明确要求只读迭代器，并不替代常量重载。

下面展示索引、迭代器和范围遍历三种方式。
示例不改变容器大小，避免了增长导致的迭代器失效。

示例：[06_05_02_container_size_iterators_and_range_for.cpp](../examples/06_essential_operations/06_05_02_container_size_iterators_and_range_for.cpp)。

```cpp
// 对应《A Tour of C++》第三版 §6.5.2；书内第 83 页。
// 教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11。
#include <cassert>

import std;

class Numbers {
public:
    Numbers(std::initializer_list<int> values) : values_{values} {}

    std::size_t size() const noexcept { return values_.size(); }

    // 下标访问实际调用 at，越界就抛异常；看到 [] 不能直接认为它不检查边界。
    int& operator[](std::size_t index) { return values_.at(index); }
    std::vector<int>::iterator begin() noexcept { return values_.begin(); }
    std::vector<int>::iterator end() noexcept { return values_.end(); }
    std::vector<int>::const_iterator begin() const noexcept { return values_.begin(); }
    std::vector<int>::const_iterator end() const noexcept { return values_.end(); }
    std::vector<int>::const_iterator cbegin() const noexcept { return values_.cbegin(); }
    std::vector<int>::const_iterator cend() const noexcept { return values_.cend(); }

private:
    std::vector<int> values_;
};

int main() {
    Numbers numbers{3, 1, 2};
    for (std::size_t index = 0; index < numbers.size(); ++index) { numbers[index] *= 2; }
    for (auto it = numbers.begin(); it != numbers.end(); ++it) { *it += 1; }
    std::sort(numbers.begin(), numbers.end()); // 本序列提供随机访问迭代器。

    assert(std::is_sorted(numbers.cbegin(), numbers.cend()));

    // view 是 const 引用，所以调用只读版本的 begin/end；循环可以读取元素，不能改写元素。
    const Numbers& view = numbers;

    std::cout << "size=" << view.size() << ':';

    for (int value : view) { std::cout << ' ' << value; }

    std::cout << '\n';
}
```

实际输出：

```text
size=3: 3 5 7
```

### 6.5.3 迭代器与智能指针（Iterators and ‘‘smart pointers’’）

来源：书内第 84—84 页；PDF 第 97—97 页。

迭代器和智能指针实现适合其用途的指针操作。
它们还可以限制哪些访问合法、规定谁负责删除数据，以及能否移动或复制。
不是每个类型都支持全部指针算术。

| 能力 | 操作 | 限制 |
|---|---|---|
| 访问 | `*`、`->`、`[]` | `[]` 仅在适用类型中提供 |
| 前进与后退 | `++`、`--` | 前向迭代器不要求 `--` |
| 随机导航 | `+= -= + -` | 需要随机访问迭代器 |
| 复制或移动 | `=` | 由这个类型规定是否能复制、谁负责释放 |

`vector` 迭代器支持随机导航。
单对象 `unique_ptr` 支持 `*` 与 `->`，不支持通用指针算术。
数组版本 `unique_ptr<T[]>` 还提供下标访问。

迭代器使用容器里已有的元素，不负责释放；容器销毁或某个操作让迭代器失效后，就不能再用。
独占指针移动会转移删除责任，复制则被禁止。
下面展示迭代器导航，以及所有权转移后的访问。

示例：[06_05_03_iterator_navigation_and_unique_pointer_access.cpp](../examples/06_essential_operations/06_05_03_iterator_navigation_and_unique_pointer_access.cpp)。

```cpp
// 对应《A Tour of C++》第三版 §6.5.3；书内第 84 页。
// 教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++14。
#include <cassert>

import std;

struct Item { int value; };

int main() {
    std::vector<Item> items{{10}, {20}, {30}};
    auto it = items.begin();
    ++it; it += 1; --it; // 随机访问迭代器支持这些导航操作。

    assert(it->value == 20 && (*it).value == 20 && it[1].value == 30);

    // 这两个位置都在同一个 vector 中，相减得到间隔的元素数；不能拿不同容器的位置相减。
    const auto distance = (it + 1) - items.begin();
    it -= 1;

    assert(distance == 2 && it->value == 10);

    std::cout << "iterator=" << it->value << ", distance=" << distance << '\n';

    auto owner = std::make_unique<Item>(Item{42});
    auto target = std::move(owner); // unique_ptr 明确保证移动后源为空。

    assert(!owner && target->value == 42 && (*target).value == 42);

    // 数组版 unique_ptr 用下标读写，析构时调用 delete[]；下标超出数组范围不会自动报错。
    auto array = std::make_unique<int[]>(2);
    array[0] = 7; array[1] = 8;

    std::cout << "owned=" << target->value << ", array=" << array[0] << ',' << array[1] << '\n';
}
```

实际输出：

```text
iterator=10, distance=2
owned=42, array=7,8
```

### 6.5.4 输入输出操作（Input and Output Operations）

来源：书内第 84—84 页；PDF 第 97—97 页。

整数的 `<<` 和 `>>` 表示左右移位。
流对象的同名操作则表示输出和输入。
使用者应能从操作数类型理解含义。

自定义输出通常接收 `ostream&` 和常量对象引用。
输入通常接收 `istream&` 和可修改对象引用。
返回流引用，支持连续输入输出。

本例先把坐标读入临时对象；括号、逗号和数值都读对后，才修改目标坐标。
格式错误设置 `failbit`，原对象保持不变。
这是本例明确提供的保证；更多输入输出流功能见第 11 章。

示例：[06_05_04_stream_operators_and_failed_input_commit.cpp](../examples/06_essential_operations/06_05_04_stream_operators_and_failed_input_commit.cpp)。

```cpp
// 对应《A Tour of C++》第三版 §6.5.4；书内第 84 页。
// 教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11。
#include <cassert>

import std;

struct Point { int x; int y; };

// 输出 (x,y) 并返回原流引用，支持继续链式输出。
std::ostream& operator<<(std::ostream& output, const Point& point) {
    return output << '(' << point.x << ',' << point.y << ')';
}

// 读取 (x,y)；失败时 point 不变，调用者检查流状态。已经读过的字符不会退回。
// 返回同一个流；如果调用者配置流在相应错误状态下抛异常，读取失败也可能抛出异常。
std::istream& operator>>(std::istream& input, Point& point) {
    char open = 0, comma = 0, close = 0;

    // 先把坐标读进 candidate；确认括号和逗号都正确后，才更新 point。
    Point candidate{0, 0};
    if (input >> open >> candidate.x >> comma >> candidate.y >> close) {
        if (open == '(' && comma == ',' && close == ')') { point = candidate; }
        else { input.setstate(std::ios::failbit); }
    }

    return input;
}

int main() {
    Point point{9, 9};
    std::istringstream valid{"(1,2)"};
    valid >> point;

    assert(!valid.fail() && point.x == 1 && point.y == 2);

    // 同一个 << 符号随操作数类型执行流插入或整数移位，括号先形成移位结果。
    std::cout << "read=" << point << ", shift=" << (1 << 3) << '\n';

    std::istringstream invalid{"[3,4]"};
    invalid >> point;

    assert(invalid.fail() && point.x == 1 && point.y == 2);

    std::cout << "failed=" << std::boolalpha << invalid.fail() << ", preserved=" << point << '\n';
}
```

实际输出：

```text
read=(1,2), shift=8
failed=true, preserved=(1,2)
```

### 6.5.5 swap()（swap()）

来源：书内第 84—84 页；PDF 第 97—97 页。

`swap(a, b)` 交换两个对象的值。
许多算法依赖高效的交换操作，并希望交换不抛异常。
是否能保证不抛异常，仍取决于具体类型。

通用 `std::swap` 通常通过一次移动构造和两次移动赋值交换。
如果大对象的复制成本高，应提供高效的移动操作、专用交换，或两者都提供。
标准容器和字符串通常只交换地址、大小等存储信息，不必逐个复制元素。

专用 `swap` 可以只交换指针和大小，把数组的释放责任交给另一个对象。
`using std::swap; swap(a, b);` 允许通过 ADL 查找专用版本，也保留默认版本。
仅当内部交换都不抛时，才承诺 `noexcept`。

下面把交换定义在类型的命名空间中。
默认分配器的 `vector` 交换不必逐个复制元素。

示例：[06_05_05_adl_swap_and_noexcept_resource_exchange.cpp](../examples/06_essential_operations/06_05_05_adl_swap_and_noexcept_resource_exchange.cpp)。

```cpp
// 对应《A Tour of C++》第三版 §6.5.5；书内第 84 页。
// 教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11。
#include <cassert>

import std;

namespace learning {
class Buffer {
public:
    Buffer(std::initializer_list<int> values) : values_{values} {}

    int first() const { return values_.at(0); }
    // 这里使用默认分配器，交换 vector 的存储信息，不逐个复制元素，也不抛异常。
    void swap(Buffer& other) noexcept { values_.swap(other.values_); }

private:
    std::vector<int> values_;
};

// 这个自由函数调用成员 swap，算法只调用它就能交换 Buffer，不必知道数组如何保存。
void swap(Buffer& left, Buffer& right) noexcept { left.swap(right); }
}

int main() {
    learning::Buffer left{1, 2};
    learning::Buffer right{8, 9, 10};

    // 后面写 swap(left,right)，不指定命名空间；这样既能找到 std::swap，也能通过 ADL 找到 learning::swap。
    using std::swap;

    static_assert(noexcept(swap(left, right)), "resource exchange must not throw");

    swap(left, right); // ADL 选择同一命名空间的专用交换。

    assert(left.first() == 8 && right.first() == 1);

    std::cout << "left=" << left.first() << ", right=" << right.first() << '\n';
}
```

实际输出：

```text
left=8, right=1
```

### 6.5.6 hash<>（hash<>）

来源：书内第 84—84 页；PDF 第 97—97 页。

`unordered_map<K, V>` 是以 `K` 为键、`V` 为值的哈希表。
默认哈希器为 `std::hash<K>`。
标准库已为字符串等常用类型提供实现。

用户类型可提供 `std::hash` 特化，也可把自定义哈希器传给容器。
前者属于标准允许的用户类型特化，但不能因此任意向 `std` 添加内容。
键还必须有与哈希一致的相等关系。

相等键必须产生相同哈希值。
不同键允许发生碰撞，容器会继续用相等比较区分它们。
不能依赖具体哈希数值或无序容器的遍历顺序。

下面按同一组成员定义相等和哈希。
输出查询结果，避免把实现相关的哈希整数当作固定结果。

示例：[06_05_06_hash_specialization_and_equal_keys.cpp](../examples/06_essential_operations/06_05_06_hash_specialization_and_equal_keys.cpp)。

```cpp
// 对应《A Tour of C++》第三版 §6.5.6；书内第 84 页。
// 教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20。
#include <cassert>

import std;

struct Key {
    int group;
    int item;

    bool operator==(const Key&) const = default;
};

namespace std {
// 这里只为自己的 Key 提供 std::hash<Key> 的完整特化，不能借此随意向 std 添加其他函数。
template<> struct hash<Key> {
    // 哈希与相等比较使用相同字段；相等键哈希相同，不同键允许碰撞。
    std::size_t operator()(const Key& key) const noexcept {
        return std::hash<int>{}(key.group) ^ (std::hash<int>{}(key.item) << 1);
    }
};
}

int main() {
    const Key key{1, 2};
    const Key copy = key;

    assert(key == copy && std::hash<Key>{}(key) == std::hash<Key>{}(copy));

    std::unordered_map<Key, std::string> names;
    names.emplace(key, "entry");

    // copy 和 key 的成员值相同，所以能查到同一个条目；查询不要求它们是同一个对象。
    assert(names.at(copy) == "entry");

    std::cout << "lookup=" << names.at(copy) << ", size=" << names.size() << '\n';
}
```

实际输出：

```text
lookup=entry, size=1
```

## 6.6 用户定义字面量（User-Defined Literals）

来源：书内第 84—85 页；PDF 第 97—98 页。

原书给出了说明字面量运算符的片段，但用户代码不能原样照写：

```cpp
// 编译错误：arg 为 long double，列表初始化 double 分量发生窄化。
// i 后缀保留给标准库；自己的后缀必须以下划线开头。
// 片段：已 import std;，并使用 using namespace std;。
constexpr complex<double> operator""i(long double arg)
{
    return {0, arg};
}
```

原书另有 `complex<double> z=2.7182818+6.283185i`。
仅将运算符声明为 `constexpr` 不强制这个普通变量在编译期初始化；
声明 `constexpr auto z` 才要求常量表达式。
下面保留该数值，用标准 `i` 构造；自定义后缀另以 `_imag` 说明。

用户定义字面量（user-defined literal，UDL）给字面量加后缀。
编译器根据后缀调用对应的字面量运算符，得到所需类型的值。
例如 `2min` 创建时长，`12.7i` 创建复数，不必每次都写出构造函数。

| 内建字面量 | 类型 |
|---|---|
| `123` | `int` |
| `0xFF00u` | `unsigned int` |
| `123.456` | `double` |
| `"Surprise!"` | `const char[10]`，包含结尾空字符 |

| 头文件 | 字面量命名空间 | 后缀 | 引入版本 |
|---|---|---|---|
| `<chrono>` | `std::literals::chrono_literals` | `h min s ms us ns` | C++14 |
| `<string>` | `std::literals::string_literals` | `s` | C++14 |
| `<string_view>` | `std::literals::string_view_literals` | `sv` | C++17 |
| `<complex>` | `std::literals::complex_literals` | `i il if` | C++14 |

原书 `sv` 一行误写为 `string_literals`。
PDF 第 98 页有此笔误，上表列出了实际命名空间。
`"Surprise!"s` 是字符串，`123s` 是秒，类型由字面量类别区分。

`12.7i + 47.0` 可构造实部 47、虚部 12.7 的复数。
使用标准复数时，标量需匹配分量类型。
原书泛称 `+47`；`complex<double> + int` 无对应模板重载。

| 字面量运算符部分 | 含义 |
|---|---|
| `operator""` | 声明字面量运算符 |
| 后缀名 | 选择转换接口 |
| `long double` 参数 | 接收浮点字面量 |
| 返回类型 | 决定结果类型 |

用户自己的后缀必须以下划线开头。
无下划线的 `i` 等后缀保留给标准库。
原书用 `operator""i` 说明后缀如何工作；自己的代码不能直接占用标准库保留的 i 后缀。

转成 `double` 时显式使用 `static_cast`，结果精度可能降低。
下面用 `_imag` 演示用户定义浮点后缀。
标准 `complex` 的相关运算在 C++20 可用于常量求值。

`constexpr` 函数可以在编译期求值，但普通调用仍可以在运行时执行。
原书普通 `complex<double> z` 的编译期求值表述是优化期望，不是语言要求。
本例的 `constexpr` 对象要求初始化式成为常量表达式。
字符串视图只使用字面量里的字符，不负责释放；字面量一直存在到程序结束，因此这里的视图不会引用失效数据。

示例：[06_06_standard_literal_namespaces_and_custom_suffix.cpp](../examples/06_essential_operations/06_06_standard_literal_namespaces_and_custom_suffix.cpp)。

```cpp
// 对应《A Tour of C++》第三版 §6.6；书内第 84 页。
// 教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20。
#include <cassert>

import std;

// 自己的后缀要以下划线开头；这里把传入的 long double 当作虚部，实部设为 0。
constexpr std::complex<double> operator""_imag(long double value) noexcept {
    return {0, static_cast<double>(value)};
}

int main() {
    using namespace std::literals::chrono_literals;
    using namespace std::literals::string_literals;
    using namespace std::literals::string_view_literals;
    using namespace std::literals::complex_literals;
    const auto owned = "Surprise!"s;

    // view 只使用字面量里的字符，不负责释放；字面量一直存在到程序结束，所以这里不会引用失效数据。
    constexpr auto view = "Surprise!"sv;

    // 分钟与秒先转换到公共秒周期，所以这里 count() 表示 123 秒。
    constexpr auto duration = 2min + 3s;
    constexpr auto standard = 47.0 + 12.7i;
    constexpr auto custom = 2.0 + 3.0_imag;
    constexpr auto original = 2.7182818 + 6.283185i;

    static_assert(view.size() == 9 && duration.count() == 123, "literal values");
    assert(owned == view && std::abs(standard.imag() - 12.7) < 1e-10);

    std::cout << "string=" << owned << ", view size=" << view.size() << '\n';
    std::cout << "seconds=" << duration.count() << '\n';
    std::cout << "standard=" << standard.real() << ',' << standard.imag() << '\n';
    std::cout << "custom=" << custom.real() << ',' << custom.imag() << '\n';
    std::cout << "original=" << original.real() << ',' << original.imag() << '\n';
}
```

实际输出：

```text
string=Surprise!, view size=9
seconds=123
standard=47,12.7
custom=2,3
original=2.71828,6.28318
```

编译错误对照：标准复数模板要求标量与分量类型匹配。
下面的完整反例会在编译时被拒绝，已做编译检查。

```cpp
// 编译错误：标准复数模板要求标量与分量类型匹配。
#include <complex>
int main() { const std::complex<double> value{1, 2}; const auto result = value + 47; (void)result; }
```

## 6.7 建议（Advice）

来源：书内第 85—86 页；PDF 第 98—99 页。

以下 19 条建议按原书顺序排列。
第 11 条保留原文，并在表后说明函数名问题。

| 编号 | 建议 | 原书位置／CG |
|---|---|---|
| 1 | 设计类型时，一起决定怎样构造、复制、移动和销毁对象。 | §6.1.1；R.1 |
| 2 | 构造、赋值和析构要配合，明确每一步由谁保存和释放资源。 | §6.1.1；C.22 |
| 3 | 特殊成员要一起检查；可以自己实现、默认生成或禁止，也可以全部交给默认实现。 | §6.1.1；C.21 |
| 4 | 默认构造、赋值或析构合适时，让编译器生成。 | §6.1.1；C.20 |
| 5 | 有指针成员时，需检查析构、拷贝和移动是否应自定义或删除。 | §6.1.1；C.32、C.33 |
| 6 | 自定义析构通常还需处理拷贝和移动。 | §6.2.1 |
| 7 | 单参数构造默认使用 `explicit`。 | §6.1.2；C.46 |
| 8 | 成员有合理默认值时，用默认成员初始化器。 | §6.1.3；C.48 |
| 9 | 默认拷贝不适合时，重新定义或禁止复制。 | §6.1.1；C.61 |
| 10 | 按值返回容器，依靠消除拷贝和移动保持效率。 | §6.2.2；F.20 |
| 11 | 原文：避免显式使用 `std::copy()`。 | §16.6；ES.56 |
| 12 | 大型操作数使用常量引用参数。 | §6.2.2；F.16 |
| 13 | 保证正常返回和异常退出都能清理资源，不留下泄漏。 | §6.3；R.1 |
| 14 | 直接管理裸资源的对象，要自己处理申请、释放及默认复制不适用的操作。 | §6.3；R.1 |
| 15 | 内存与非内存资源全部使用 RAII 管理。 | §6.3；R.1 |
| 16 | 重载后的操作要符合使用者预期，例如 `+` 应计算和。 | §6.5；C.160 |
| 17 | 重载某个操作时，提供惯例上配套的操作。 | §6.1.1、§6.5 |
| 18 | 手写非默认 `<=>` 时，也定义 `==`。 | §6.5.1 |
| 19 | 自定义容器尽量沿用标准库的构造、大小和遍历接口。 | §6.5.2；C.100 |

第 11 条在 PDF 第 99 页写作 `std::copy()`。
它引用的 ES.56 针对不必要的 `std::move()`。
不应将这条排印问题解释为禁止合理使用复制算法。

第 14 条描述直接管理资源的底层句柄。
用 `vector`、`unique_ptr` 等成员组成的类，可采用 Rule of Zero。
不必重新手写成员已经提供的资源管理操作。

下面复制一个由值成员组成的对象，再将副本移动到目标。
随后重新使用源对象。
只检查目标结果，不假定普通标准容器移动后为空。

示例：[06_07_rule_zero_copy_move_and_reuse.cpp](../examples/06_essential_operations/06_07_rule_zero_copy_move_and_reuse.cpp)。

```cpp
// 对应《A Tour of C++》第三版 §6.7；书内第 85 页。
// 教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11。
#include <cassert>

import std;

// string 和 vector 自己复制、移动和释放数据，Dataset 不必再手写这些操作。
struct Dataset {
    std::string label;
    std::vector<int> values;
};

Dataset make_dataset() { return {"values", {1, 2, 3}}; }

int main() {
    const Dataset original = make_dataset();

    // 复制两个拥有资源的成员，随后修改副本的元素不会修改 original。
    Dataset copy = original;
    copy.values[0] = 9;

    // std::move 让这次初始化选择移动构造，再分别移动 label 和 values；不是直接复制整块对象字节。
    Dataset target = std::move(copy);

    assert(original.values[0] == 1 && target.values[0] == 9);

    copy = make_dataset(); // 只要求移动后的对象可重新赋值，不依赖其此前的具体内容。

    assert(copy.values.size() == 3);

    std::cout << "original=" << original.values[0] << ", moved target=" << target.values[0] << '\n';
    std::cout << "reused=" << copy.label << ", size=" << copy.values.size() << '\n';
}
```

实际输出：

```text
original=1, moved target=9
reused=values, size=3
```

相关章节：[第 5 章：类](05-classes.md)。
