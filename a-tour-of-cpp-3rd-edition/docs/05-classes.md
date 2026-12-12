# 第 5 章 类（Classes）

> 原书题辞：“Those types are not ‘abstract’; they are as real as int and float.”
> ——Doug McIlroy。

本章以《A Tour of C++》第三版（2022）的 C++20 语境为依据。
后续标准变化与原例修正单独标明。
来源：书内第 53—70 页；PDF 第 66—83 页。

每节都提供完整的运行补充，标准库模块按 C++23 编译。
源码另标出不含模块导入时的最低标准。
文中输出来自实际运行，错误示例已做编译检查。

示例保留 `import std;`，宏所需头文件可以共存。
标准库模块与头文件兼容构建的条件见项目 README。

从本项目根目录运行，例如：

```bash
cmake -B build
cmake --build build --target 05_01_01_class_interface_and_domain_rules
ctest --test-dir build --output-on-failure -R "^05_01_01_class_interface_and_domain_rules$"
```

## 5.1 引言（Introduction）

来源：书内第 53—54 页；PDF 第 66—67 页。

本章介绍用户定义类型的实现方法及相关语言机制。
具体类、抽象类和类层次是重点，用于实现抽象和资源管理。

| 章节 | 主题 |
|---|---|
| 第 5 章 | 定义类型，组织接口和表示 |
| 第 6 章 | 构造、析构、拷贝、移动和赋值 |
| 第 7 章 | 用模板把类型与算法参数化 |
| 第 8 章 | 泛型编程、concepts 和可变参数模板 |
| 第 9—18 章 | 标准库设施及其应用 |

函数表达计算过程；函数模板和函数对象则进一步推广这种表达。
类层次支持面向对象编程；模板与 concepts 支持泛型编程。
下面把温度范围和换算规则放入类型。

示例：[05_01_encapsulated_temperature_invariant.cpp](../examples/05_classes/05_01_encapsulated_temperature_invariant.cpp)。

```cpp
// 对应《A Tour of C++》第三版 §5.1；书内第 53 页。
// 教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11。。
#include <cassert>
import std;

class Temperature {
public:
    // 构造时检查约束，拒绝越界值和 NaN。
    explicit Temperature(double celsius) : celsius_{celsius} {
        if (!(celsius >= -273.15)) { throw std::out_of_range{"temperature"}; }
    }
    double fahrenheit() const noexcept { return celsius_ * 1.8 + 32; }
private:
    double celsius_;
};

int main() {
    const Temperature freezing{0};
    assert(std::abs(freezing.fahrenheit() - 32) < 1e-10);
    std::cout << "freezing=" << freezing.fahrenheit() << '\n';
    bool rejected = false;
    try { const Temperature invalid{-300}; (void)invalid; }
    catch (const std::out_of_range&) { rejected = true; }
    assert(rejected); // 无效对象不能进入正常使用路径。
    std::cout << "invalid rejected=" << std::boolalpha << rejected << '\n';
}
```

实际输出：

```text
freezing=32
invalid rejected=true
```

### 5.1.1 类（Classes）

来源：书内第 54—54 页；PDF 第 67—67 页。

类（class）是用户定义类型，用于表达程序中的实体。
把有意义的概念写成类型，就能通过代码检查相关规则。
库也常通过类提供接口。

类设计应兼顾正确性、效率、可维护性与可读性。
清晰的接口能让使用者更容易理解和推断对象的行为。
许多语言设施都用于帮助定义或使用类。

| 类别 | 典型用途 | 本章位置 |
|---|---|---|
| 具体类 | 数值、容器和直接使用的值 | §5.2 |
| 抽象类 | 分离接口与实现 | §5.3 |
| 类层次中的类 | 表达固有的层级关系 | §5.5 |

这三类技术可以组合使用，实际类也可能采用它们的变体。
这里的“概念”指设计含义，不是 C++20 的 `concept` 语法。
下面用类控制余额的更新。

示例：[05_01_01_class_interface_and_domain_rules.cpp](../examples/05_classes/05_01_01_class_interface_and_domain_rules.cpp)。

```cpp
// 对应《A Tour of C++》第三版 §5.1.1；书内第 54 页。
// 教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11。。
#include <cassert>
import std;

class Account {
public:
    explicit Account(int balance) : balance_{balance} {
        if (balance < 0) { throw std::invalid_argument{"negative balance"}; }
    }
    void withdraw(int amount) {
        // 在修改前检查全部条件，失败时保留原余额。
        if (amount < 0 || amount > balance_) { throw std::out_of_range{"withdraw"}; }
        balance_ -= amount;
    }
    int balance() const noexcept { return balance_; }
private:
    int balance_;
};

int main() {
    Account account{100};
    account.withdraw(30);
    assert(account.balance() == 70);
    std::cout << "balance=" << account.balance() << '\n';
    try { account.withdraw(80); }
    catch (const std::out_of_range&) { std::cout << "withdraw rejected\n"; }
    assert(account.balance() == 70);
}
```

实际输出：

```text
balance=70
withdraw rejected
```

## 5.2 具体类型（Concrete Types）

来源：书内第 54—55 页；PDF 第 67—68 页。

具体类（concrete class）提供类似内建类型的使用方式。
复数、大整数、`vector` 和 `string` 都是例子。
每种类型都有自己的语义和操作。

具体类的表示出现在类定义中。
成员即使是私有的，编译器仍知道对象大小。
成员也可以只是指向其他存储区的句柄。

| 能力 | 含义 |
|---|---|
| 自动、静态或成员存储 | 直接创建对象，不必统一通过指针 |
| 按名字访问 | 对象可直接参与表达式 |
| 构造 | 立即建立完整状态 |
| 拷贝和移动 | 在类型语义允许时传递值 |

对象表示发生明显变化后，依赖它的代码通常需要重新编译。
如果表示稳定，且需要清晰、高效地使用局部对象，这种取舍就合适。

可变大小数据可以放在自由存储区（free store，通常称堆）。
对象内部只保存访问数据的表示。
`vector` 和 `string` 可按资源句柄理解，标准不强制具体布局。

示例：[05_02_concrete_point_storage_and_values.cpp](../examples/05_classes/05_02_concrete_point_storage_and_values.cpp)。

```cpp
// 对应《A Tour of C++》第三版 §5.2；书内第 54 页。
// 教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11。。
#include <cassert>
import std;

class Point {
public:
    Point(int x, int y) : x_{x}, y_{y} {}
    int x() const noexcept { return x_; }
    void move_x(int distance) noexcept { x_ += distance; }
private:
    // 每个对象拥有自己的表示；private 限制访问，但不隐藏布局依赖。
    int x_;
    int y_;
public:
    int y() const noexcept { return y_; }
};

struct Marker { Point position; };
static const Point kOrigin{0, 0};

int main() {
    Point local{2, 3};
    Marker marker{local}; // 成员对象按值拥有独立状态。
    local.move_x(5);
    assert(marker.position.x() == 2 && local.x() == 7);
    std::cout << "origin=" << kOrigin.x() << ',' << kOrigin.y() << '\n';
    std::cout << "local=" << local.x() << ", member=" << marker.position.x() << '\n';
}
```

实际输出：

```text
origin=0,0
local=7, member=2
```

### 5.2.1 算术类型（An Arithmetic Type）

来源：书内第 55—57 页；PDF 第 68—70 页。

原书教学类型写作小写 `complex`，运行程序按项目约定写作 `Complex`。
原书提供三个独立构造函数；运行程序保留这一结构：

```cpp
// 类内片段：double re, im 已声明。
complex(double r, double i) : re{r}, im{i} {}
complex(double r) : re{r}, im{0} {}
complex() : re{0}, im{0} {}
```

`+=`、`-=` 修改 `re`、`im` 并返回 `*this`；`*=`、`/=` 留给类外定义。
只读 `real()/imag()` 与修改用的同名成员构成接口。
非成员 `+ - * /` 复用对应复合赋值，一元 `-` 返回两分量的负值，
`==` 逐分量比较，`!=` 返回 `!(a==b)`。

原书的混合算术数据与操作为：

```cpp
// 片段：complex 及以上全部运算符已定义。
// 教学 complex 应放在自己的命名空间中，避免与 std::complex 发生名称冲突。
void f(complex z)
{
    complex a{2.3};
    complex b{1 / a};
    complex c{a + z * complex{1, 2.3}};
    if (c != b)
        c = -(b / a) + 2 * b;
}
```

`1/a` 转换为 `operator/(complex{1}, a)`，这依赖单标量构造允许隐式转换。
原书另以 `complex z={1,0}; const complex cz{1,3}; z=cz;` 展示复制，
`cz=z` 是赋给常量的编译错误，`z.real()` 合法。
下面的输出是补充运行数据，未声称原书打印了这些数值。

复数是典型的用户定义算术类型，由实部和虚部表示。
实际程序优先使用 `<complex>` 中的 `std::complex`。

双分量表示长期用于与 Fortran 数值代码互操作。

下面保留原书的教学类，补齐乘除操作。
除数模长为零时抛出异常，停止用无效分母计算。
这是本例的接口约定，不是标准复数的错误处理约定。

构造函数支持传入两个标量、一个标量或不传参数。
默认构造得到零值，避免留下未初始化的状态。
单标量的隐式转换用于自然的混合算术，如 `1 / a`。

`const` 成员函数承诺不通过普通成员修改对象。
常量和非常量对象都能调用它。
非常量成员函数只能用于非常量对象。

访问表示的操作放在类内。
对称的算术操作放在类外，通过已有成员实现。
按值参数是副本，修改它不会修改调用者的对象。

这些小操作的效率会影响算术类型的实用性。
类内定义的函数通常隐式 `inline`。
`inline` 不保证生成的机器码会消除函数调用。

是否展开调用，仍由编译器决定。
标准 `complex` 的部分操作支持 `constexpr`，能力随标准版本增加。
命名模块中的类内定义还有不同的隐式 `inline` 规则。

这个类的拷贝初始化和赋值逐个复制成员即可。
浮点分量的 `==` 是精确比较，通常不适合检查计算误差。
本例用误差范围检查计算结果。

运算符只能按已有语法重载。
不能定义一元 `/`，也不能把内建整数 `+` 改成减法。

教学小写 `complex` 与标准模板 `std::complex` 同名。
将前者放在专用命名空间，或保持标准类型显式限定，避免 `using namespace std` 引起歧义。

示例：[05_02_01_complex_arithmetic_and_const_members.cpp](../examples/05_classes/05_02_01_complex_arithmetic_and_const_members.cpp)。

```cpp
// 对应《A Tour of C++》第三版 §5.2.1；书内第 55 页。
// 教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11。。
#include <cassert>
import std;

class Complex {
public:
    Complex(double real, double imag) : real_{real}, imag_{imag} {}
    Complex(double real) : real_{real}, imag_{0} {}
    Complex() : real_{0}, imag_{0} {}
    double real() const noexcept { return real_; }
    double imag() const noexcept { return imag_; }
    void real(double value) noexcept { real_ = value; }
    void imag(double value) noexcept { imag_ = value; }
    Complex& operator+=(Complex other) noexcept {
        real_ += other.real_; imag_ += other.imag_; return *this;
    }
    Complex& operator-=(Complex other) noexcept {
        real_ -= other.real_; imag_ -= other.imag_; return *this;
    }
    Complex& operator*=(Complex other) noexcept {
        // 先保存两个结果，避免更新实部后破坏虚部计算。
        const double real = real_ * other.real_ - imag_ * other.imag_;
        const double imag = real_ * other.imag_ + imag_ * other.real_;
        real_ = real; imag_ = imag; return *this;
    }
    Complex& operator/=(Complex other) {
        const double denominator = other.real_ * other.real_ + other.imag_ * other.imag_;
        if (denominator == 0) { throw std::domain_error{"zero divisor"}; }
        const double real = (real_ * other.real_ + imag_ * other.imag_) / denominator;
        const double imag = (imag_ * other.real_ - real_ * other.imag_) / denominator;
        real_ = real; imag_ = imag; return *this;
    }
private:
    double real_;
    double imag_;
};

// 对称操作不需要访问私有表示，两个操作数都允许相同转换。
Complex operator+(Complex left, Complex right) { return left += right; }
Complex operator-(Complex left, Complex right) { return left -= right; }
Complex operator*(Complex left, Complex right) { return left *= right; }
Complex operator/(Complex left, Complex right) { return left /= right; }
Complex operator-(Complex value) { return {-value.real(), -value.imag()}; }
bool operator==(Complex left, Complex right) {
    return left.real() == right.real() && left.imag() == right.imag();
}
bool operator!=(Complex left, Complex right) { return !(left == right); }

int main() {
    const Complex a{1, 2};
    Complex b = 3; // 本算术类型有意允许标量转换。
    const auto sum = a + b;
    const auto product = a * b;
    const auto quotient = product / b;
    const auto difference = b - a;
    const auto negative = -a;
    assert(std::abs(quotient.real() - a.real()) < 1e-10);
    assert(std::abs(quotient.imag() - a.imag()) < 1e-10);
    assert(sum != a && !(sum == a));
    b.real(4); b.imag(1);
    std::cout << "sum=" << sum.real() << ',' << sum.imag() << '\n';
    std::cout << "product=" << product.real() << ',' << product.imag() << '\n';
    std::cout << "difference=" << difference.real() << ',' << difference.imag() << '\n';
    std::cout << "negative=" << negative.real() << ',' << negative.imag() << '\n';
}
```

实际输出：

```text
sum=4,2
product=3,6
difference=2,-2
negative=-1,-2
```

编译错误对照：const 对象不能调用修改状态的普通成员函数。
下面的完整反例会在编译时被拒绝，已做编译检查。

```cpp
// 编译错误：const 对象不能调用修改状态的普通成员函数。
class Complex { public: void real(double) {} };
int main() { const Complex value; value.real(2); }
```

### 5.2.2 容器（A Container）

来源：书内第 57—58 页；PDF 第 70—71 页。

原书通过手写析构释放先前的裸数组：

```cpp
class Vector {
public:
    Vector(int s) : elem{new double[s]}, sz{s}
    {
        for (int i = 0; i != s; ++i)
            elem[i] = 0;
    }
    ~Vector() { delete[] elem; }
    double& operator[](int i);
    int size() const;
private:
    double* elem;
    int sz;
};
```

它依赖有效大小，尚需 §6.2 的复制语义，不能直接复制这版拥有者。
原书用 `Vector gv(10)`、`Vector* gp = new Vector(100)`、
`fct(int n)` 内的 `Vector v(n)` 和嵌套块 `Vector v2(2*n)` 对照生命周期。
`gv` 正常结束时销毁，`gp` 的目标必须另行删除；`v2` 先于 `v` 析构。
这保留构造／析构配对的原教学主线。

下面是现代补充：`NumberBuffer` 把资源交给 `std::vector` 成员。
Rule of Zero 解释由成员组合释放，不取代上面手写析构的语言机制。

容器（container）保存一组元素。
原书前面的 `Vector` 建立了大小与元素的约束，但还没有释放操作。
构造函数申请数组后，需要由析构函数负责释放。

析构函数写作 `~类型名()`。
单对象 `new` 匹配 `delete`，数组 `new[]` 匹配 `delete[]`。
两种释放方式不能混用。

| 对象位置 | 生命周期 |
|---|---|
| 自动对象 | 离开作用域时析构，包括异常展开 |
| 全局对象 | 正常程序终止时析构 |
| `new` 创建的对象 | 必须由所有者负责删除 |
| 智能指针拥有的对象 | 随所有者析构或重置而删除 |

对象中的句柄指向元素数组。
元素数组的大小可以变化，对象自身的大小仍然固定。
构造函数建立状态，析构函数释放资源。

这称为 RAII：资源获取即初始化。

| 缩写 | 英文全称 |
|---|---|
| RAII | Resource Acquisition Is Initialization |

把申请和释放封装在资源句柄中，调用者只创建和使用对象。
业务代码应避免直接出现裸 `new` 和裸 `delete`。

下面用 `std::vector` 保存元素，成员自动释放内存。
这种写法遵循 Rule of Zero，不必再手写析构函数。
原书裸数组的深拷贝与移动实现放在 §6.2。

原书省略了错误处理，实际类还必须处理大小和下标边界。
本例采用无符号大小和带检查的 `at()`。
不要把负数直接转换成容器大小。

示例：[05_02_02_container_handle_and_scoped_destruction.cpp](../examples/05_classes/05_02_02_container_handle_and_scoped_destruction.cpp)。

```cpp
// 对应《A Tour of C++》第三版 §5.2.2；书内第 57 页。
// 教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++14。。
#include <cassert>
import std;

class NumberBuffer {
public:
    explicit NumberBuffer(std::size_t size) : elements_(size, 0.0) {}
    double& operator[](std::size_t index) { return elements_.at(index); }
    const double& operator[](std::size_t index) const { return elements_.at(index); }
    std::size_t size() const noexcept { return elements_.size(); }
private:
    // 成员拥有元素，默认生成的析构、拷贝和移动操作即可满足要求。
    std::vector<double> elements_;
};

int main() {
    NumberBuffer outer{3};
    {
        auto inner = std::make_unique<NumberBuffer>(2);
        (*inner)[0] = 7;
        assert(inner->size() == 2);
        std::cout << "inner=" << (*inner)[0] << '\n';
    } // inner 释放 NumberBuffer，再释放它拥有的元素。
    assert(outer.size() == 3);
    std::cout << "outer size=" << outer.size() << '\n';
    try { outer[3] = 1; }
    catch (const std::out_of_range&) { std::cout << "index rejected\n"; }
}
```

实际输出：

```text
inner=7
outer size=3
index rejected
```

### 5.2.3 初始化容器（Initializing Containers）

来源：书内第 58—60 页；PDF 第 71—73 页。

原书的列表构造把元素复制进自己申请的数组：

```cpp
// 片段：Vector 已声明列表构造，elem 为 double*，sz 为 int；依赖 import std;。
Vector::Vector(std::initializer_list<double> lst)
    : elem{new double[lst.size()]}, sz{static_cast<int>(lst.size())}
{
    std::copy(lst.begin(), lst.end(), elem);
}
```

此转换的前提是列表大小可由 `int` 表示。
原数据是 `Vector v1={1,2,3,4,5}` 和 `Vector v2={1.23,3.45,6.7,8}`，
分别为五、四个元素。
读取任意长度输入的原接口为：

```cpp
// 片段：Vector 提供默认构造、push_back 与正确移动／复制，依赖 import std;。
Vector read(std::istream& is)
{
    Vector v;
    for (double d; is >> d;)
        v.push_back(d);
    return v;
}
```

`Vector v = read(cin)` 依靠消除构造或移动交付拥有者。
下面的 `NumberSequence` 是标准容器成员实现的补充版本。

容器可以先按大小创建，再逐个赋值。
还可以通过列表构造，或向尾部追加元素。

| 接口 | 行为 |
|---|---|
| 默认构造 | 建立空容器 |
| `initializer_list` 构造 | 按列表中的元素创建容器 |
| `push_back()` | 在序列尾部增加元素 |
| 按值返回 | 返回独立容器，依赖消除拷贝或移动 |

输入循环每次读取一个数，读取成功后才追加。
到达文件末尾或遇到格式错误时，循环结束。
循环中的局部变量只在 `for` 的作用域内有效。

编译器为 `{1,2,3}` 生成 `initializer_list` 对象。
它提供只读元素，不拥有可长期保存的独立动态数组。
构造函数应把值复制到自己的存储中。

原书使用 `new[]` 和 `copy()` 完成复制。
下面把复制交给 `std::vector`，它也支持增长和按值返回。
其容量与增长策略另见第 12 章。

`initializer_list::size()` 使用 `size_t`。
原书将它转换为 `int`，转换前应确认目标类型能表示该值。
16 位 `int` 的典型最大值为 32767，32 位为 2147483647。

类型系统依据可能的取值范围检查转换。
即使手写列表通常很小，也仍需确认大小没有超出范围。

`static_cast` 不进行范围检查。
不要用转换代替验证；本例保持原大小类型。
高层代码应通过类型和接口减少未检查转换。

| 转换 | 用途与边界 |
|---|---|
| `static_cast` | 明确常规转换；数值范围仍需检查 |
| `reinterpret_cast` | 低层表示或指针转换；不保证类型安全 |
| `std::bit_cast`（C++20） | 按位生成另一种同尺寸可平凡复制类型 |
| `const_cast` | 改变 cv 限定；不能据此合法修改原本的常量 |

示例：[05_02_03_initializer_list_and_stream_growth.cpp](../examples/05_classes/05_02_03_initializer_list_and_stream_growth.cpp)。

```cpp
// 对应《A Tour of C++》第三版 §5.2.3；书内第 58 页。
// 教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11。。
#include <cassert>
import std;

class NumberSequence {
public:
    NumberSequence() = default;
    NumberSequence(std::initializer_list<double> values) : elements_{values} {}
    void push_back(double value) { elements_.push_back(value); }
    std::size_t size() const noexcept { return elements_.size(); }
    double operator[](std::size_t index) const { return elements_.at(index); }
private:
    std::vector<double> elements_;
};

NumberSequence read_numbers(std::istream& input) {
    NumberSequence result;
    // 只追加成功读取的值；格式错误和 EOF 都终止循环。
    for (double value; input >> value;) { result.push_back(value); }
    return result; // 不返回局部对象的引用。
}

int main() {
    const NumberSequence listed{1, 2, 3, 4, 5};
    std::istringstream input{"1.5 2.5 3.5 stop"};
    const auto numbers = read_numbers(input);
    assert(listed.size() == 5 && numbers.size() == 3);
    std::cout << "listed=" << listed.size() << ", read=" << numbers.size() << '\n';
    std::cout << "last=" << numbers[2] << ", format failure=" << std::boolalpha << input.fail() << '\n';
}
```

实际输出：

```text
listed=5, read=3
last=3.5, format failure=true
```

## 5.3 抽象类型（Abstract Types）

来源：书内第 60—62 页；PDF 第 73—75 页。

原书的纯接口使用 `int` 下标与大小；派生类是 `Vector_container` 与 `List_container`：

```cpp
class Container {
public:
    virtual double& operator[](int) = 0;
    virtual int size() const = 0;
    virtual ~Container() {}
};

// 片段：Vector 已实现正确资源管理与以上接口。
class Vector_container : public Container {
public:
    Vector_container(int s) : v(s) {}
    ~Vector_container() {}
    double& operator[](int i) override { return v[i]; }
    int size() const override { return v.size(); }
private:
    Vector v;
};
```

```cpp
// 片段：上述 Container 已定义；依赖 import std;。
class List_container : public Container {
public:
    List_container() {}
    List_container(std::initializer_list<double> il) : ld{il} {}
    ~List_container() {}
    double& operator[](int i) override;
    int size() const override { return static_cast<int>(ld.size()); }
private:
    std::list<double> ld;
};

double& List_container::operator[](int i)
{
    for (auto& x : ld) {
        if (i == 0)
            return x;
        --i;
    }
    throw std::out_of_range{"List container"};
}
```

大小转换须可表示，且原遍历要求非负下标；负值先拒绝可避免递减溢出。
这里仅保留原算法，不调用违反前提的索引。
原书 `use(Container& c)` 保存 `const int sz=c.size()` 后逐项 `cout<<c[i]<<'\n'`。
`g()` 创建 `Vector_container vc(10)`，填入数据后调用 `use(vc)`；
`h()` 创建 `List_container lc={1,2,3,4,5,6,7,8,9}` 并调用 `use(lc)`。
原书没有指定十元素 `vc` 的填充值。

下面是补充：采用项目类型名、标准容器表示与 `size_t` 接口，改为打印求和。

抽象接口把使用方式与具体表示分开。
调用者通过基类指针或引用使用对象。
具体实现仍可创建为局部对象，不强制堆分配。

原书用“不能创建抽象类局部值”解释这种分离。
限制针对抽象类自身，不针对所有派生对象。
原书也随后在 `g()` 和 `h()` 中创建局部派生对象。

`virtual` 声明可由派生类覆盖的成员函数。
`= 0` 表示纯虚函数。
仍有纯虚最终覆盖者的类不能创建完整对象。

| 术语 | 含义 |
|---|---|
| 基类（base class） | 提供接口或实现的父类型 |
| 派生类（derived class） | 继承基类并补充实现的类型 |
| 继承（inheritance） | 派生类继承基类成员的关系 |
| 覆盖（override） | 派生函数实现同一虚函数接口 |
| 多态类型（polymorphic type） | 含虚函数，支持运行期分派 |

`public` 继承使派生对象可用作基类接口。
`override` 不是必需语法，但能让签名错误在编译时暴露。

参数与成员 cv 限定应匹配。
返回类型应相同，或满足协变返回规则。

纯接口没有状态，通常不需要自定义构造函数。
通过基类指针删除派生对象时，基类需要虚析构函数。
派生类析构后，其成员和基类也会自动析构。

下面让数组和链表实现同一接口。
使用者只知道 `size()` 和下标，不依赖具体数据布局。
实现改变或增加派生类型时，接口使用者通常不必改变。

链表的下标访问需要线性遍历。
这里用链表展示不同实现；常规设计不宜用它提供随机访问。
循环调用下标遍历整个链表会达到平方复杂度。

示例：[05_03_abstract_container_vector_and_list.cpp](../examples/05_classes/05_03_abstract_container_vector_and_list.cpp)。

```cpp
// 对应《A Tour of C++》第三版 §5.3；书内第 60 页。
// 教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11。。
#include <cassert>
import std;

class Container {
public:
    virtual double& operator[](std::size_t index) = 0;
    virtual std::size_t size() const noexcept = 0;
    virtual ~Container() = default; // 基类指针删除时必须执行派生类析构。
};

class VectorContainer final : public Container {
public:
    VectorContainer(std::initializer_list<double> values) : elements_{values} {}
    double& operator[](std::size_t index) override { return elements_.at(index); }
    std::size_t size() const noexcept override { return elements_.size(); }
private:
    std::vector<double> elements_;
};

class ListContainer final : public Container {
public:
    ListContainer(std::initializer_list<double> values) : elements_{values} {}
    double& operator[](std::size_t index) override {
        // 线性遍历仅用于展示另一种表示，不是随机访问接口的推荐实现。
        for (auto& value : elements_) {
            if (index == 0) { return value; }
            --index;
        }
        throw std::out_of_range{"list index"};
    }
    std::size_t size() const noexcept override { return elements_.size(); }
private:
    std::list<double> elements_;
};

double sum(Container& container) {
    double result = 0;
    for (std::size_t index = 0; index < container.size(); ++index) { result += container[index]; }
    return result;
}

int main() {
    VectorContainer vector{1, 2, 3};
    ListContainer list{4, 5}; // 具体派生类可直接作为自动对象。
    std::cout << "vector sum=" << sum(vector) << ", list sum=" << sum(list) << '\n';
    assert(vector.size() == 3 && list.size() == 2);
    try { list[2] = 0; }
    catch (const std::out_of_range&) { std::cout << "list index rejected\n"; }
}
```

实际输出：

```text
vector sum=6, list sum=9
list index rejected
```

编译错误对照：仍有纯虚最终覆盖者的类不能创建完整对象。
下面的完整反例会在编译时被拒绝，已做编译检查。

```cpp
// 编译错误：仍有纯虚最终覆盖者的类不能创建完整对象。
class Container { public: virtual int size() const = 0; virtual ~Container() = default; };
int main() { Container value; }
```

## 5.4 虚函数（Virtual Functions）

来源：书内第 62—63 页；PDF 第 75—76 页。

本节原代码仍为 `use(Container&)`，不是另一种业务类型：

```cpp
// 片段：Container 如 §5.3，依赖 import std;。
void use(Container& c)
{
    const int sz = c.size();
    for (int i = 0; i != sz; ++i)
        std::cout << c[i] << '\n';
}
```

`g()` 传入 `Vector_container`，`h()` 传入 `List_container`，
同一个下标调用分别选择对应覆盖者。
下面 `Speaker` 是补充示例，用于进一步比较虚调用与显式基类限定调用。

通过基类引用调用虚函数时，选择实际对象的最终覆盖者。
调用者不必知道派生对象的大小或数据布局。
§5.3 的两种容器就依赖这种分派。

常见实现会在每个多态对象中保存虚表指针。
每种动态类型的虚表保存对应函数入口。
调用时，程序通过虚表中对应操作的槽位间接跳转。

| 实现关系 | 例子 |
|---|---|
| `VectorContainer` 对象 → 其虚表 | 下标、大小、析构的覆盖函数 |
| `ListContainer` 对象 → 其虚表 | 另一组下标、大小、析构的覆盖函数 |
| 基类调用者 → 同一接口槽位 | 按动态类型选择实现 |

虚表、指针个数和布局属于实现技术，不是标准要求。
原书描述“一对象一指针、一类一虚表”的常见成本。
其“调用成本差异约 25%”是实现经验，不能当作性能保证。

优化器有时能确定动态类型，并消除间接调用。
使用显式限定名 `Base::function()` 会抑制虚分派。
下面同时展示两种调用。

示例：[05_04_virtual_dispatch_and_qualified_calls.cpp](../examples/05_classes/05_04_virtual_dispatch_and_qualified_calls.cpp)。

```cpp
// 对应《A Tour of C++》第三版 §5.4；书内第 62 页。
// 教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11。。
#include <cassert>
import std;

class Speaker {
public:
    virtual int code() const noexcept { return 1; }
    virtual ~Speaker() = default;
};

class SpecialSpeaker final : public Speaker {
public:
    int code() const noexcept override { return 2; }
};

int read_code(const Speaker& speaker) { return speaker.code(); }

int main() {
    SpecialSpeaker special;
    const Speaker& interface = special;
    const int dynamic_code = read_code(interface);
    // 显式使用基类限定名，调用基类实现并跳过虚分派。
    const int base_code = special.Speaker::code();
    assert(dynamic_code == 2 && base_code == 1);
    std::cout << "virtual=" << dynamic_code << ", qualified=" << base_code << '\n';
}
```

实际输出：

```text
virtual=2, qualified=1
```

## 5.5 类层次（Class Hierarchies）

来源：书内第 63—65 页；PDF 第 76—78 页。

原书 `Circle` 用 `Point x`、`int r` 保存中心和半径，
接口继承 `Shape` 的中心、移动、绘制、旋转及虚析构。
初始化器在 PDF 第 77 页是 `:x{p}, r{rad}`；文本提取中的点号不是书中错误。
原书 `Smiley` 的裸指针所有权表示为：

```cpp
// 类内片段：Circle、Shape 已定义；依赖 import std;。
Smiley(Point p, int rad) : Circle{p, rad}, mouth{nullptr} {}
~Smiley()
{
    delete mouth;
    for (auto p : eyes)
        delete p;
}
void add_eye(Shape* s) { eyes.push_back(s); }
void set_mouth(Shape* s);
virtual void wink(int i);
// private:
std::vector<Shape*> eyes;
Shape* mouth;
```

原绘制函数按以下顺序调用：

```cpp
// 未定义行为：若 mouth 仍为空，mouth->draw() 不能执行。
// 片段：依赖上面 Smiley；只核对原控制流，不执行不完整对象。
void Smiley::draw() const
{
    Circle::draw();
    for (auto p : eyes)
        p->draw();
    mouth->draw();
}
```

有效调用要求眼睛与嘴部都已配置，并且拥有关系没有重复。
`move`、`rotate` 与 `set_mouth` 的实现由原书省略。
下面是 §5.5.3 的所有权对照加可运行补全，用 `unique_ptr` 明确删除责任。

类层次（class hierarchy）是由派生关系组织的一组类。
它适合表达概念自身的层级关系。
原书图形层次的关系如下。

| 基类 | 派生类 | 关系 |
|---|---|---|
| `Shape` | `Circle`、`Triangle` | 圆和三角形都是图形 |
| `Circle` | `Smiley` | 笑脸复用圆的外轮廓 |

层次图通常从顶部基类向下排列派生类。
大型系统的类层次可能既深又宽。
派生类可以添加数据、操作，也可以同时添加两者。

`Shape` 定义中心、移动、绘制、旋转和虚析构接口。
`Circle` 保存中心与半径，复用这些数据实现接口。
圆的旋转不改变其可见几何状态。

`Smiley` 继承圆，并拥有表示眼睛和嘴部的其他图形。
绘制时先显式调用 `Circle::draw()`，再绘制部件。
`wink()` 是笑脸独有的扩展操作。

原书用 `vector<Shape*>` 和裸指针表示部件所有权。
析构必须删除每个部件，但复制会导致重复所有权。
下面直接使用 `unique_ptr`，让成员负责释放。

嘴部可以暂时为空，绘制前需检查。
传入的部件必须非空；移动笑脸时，也会更新部件位置。
眼睛和嘴的位置仍由使用者选择。

示例用输出表示绘制调用，未实现图形画布。
三角形只保存中心和角度，原书工厂允许读取三个顶点。
旋转只展示部件分派，未实现整体几何坐标变换。

通过 `Shape*` 删除对象时，`Shape` 需要虚析构函数。
派生类析构函数主体执行完后，依次析构成员与基类。
下面的多态部件会随笑脸一起释放。

示例：[05_05_shape_hierarchy_and_owned_smiley_parts.cpp](../examples/05_classes/05_05_shape_hierarchy_and_owned_smiley_parts.cpp)。

```cpp
// 对应《A Tour of C++》第三版 §5.5；书内第 63 页。
// 教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++14。。
#include <cassert>
import std;

struct Point { int x; int y; };

class Shape {
public:
    virtual Point center() const noexcept = 0;
    virtual void move(Point to) = 0;
    virtual void draw() const = 0;
    virtual void rotate(int angle) = 0;
    virtual ~Shape() = default;
};

class Circle : public Shape {
public:
    Circle(Point center, int radius) : center_{center}, radius_{radius} {
        if (radius <= 0) { throw std::invalid_argument{"radius"}; }
    }
    Point center() const noexcept override { return center_; }
    void move(Point to) override { center_ = to; }
    void draw() const override { std::cout << "circle " << center_.x << ',' << center_.y << " r=" << radius_ << '\n'; }
    void rotate(int) override {} // 圆绕自身中心旋转不改变轮廓。
private:
    Point center_;
    int radius_;
};

class Triangle final : public Shape {
public:
    explicit Triangle(Point center) : center_{center} {}
    Point center() const noexcept override { return center_; }
    void move(Point to) override { center_ = to; }
    void draw() const override { std::cout << "triangle " << center_.x << ',' << center_.y << '\n'; }
    void rotate(int angle) override { angle_ = (angle_ + angle) % 360; }
private:
    Point center_;
    int angle_ = 0;
};

class Smiley final : public Circle {
public:
    Smiley(Point center, int radius) : Circle{center, radius} {}
    void add_eye(std::unique_ptr<Shape> eye) {
        if (!eye) { throw std::invalid_argument{"eye"}; }
        eyes_.push_back(std::move(eye)); // 接口明确接管所有权。
    }
    void set_mouth(std::unique_ptr<Shape> mouth) {
        if (!mouth) { throw std::invalid_argument{"mouth"}; }
        mouth_ = std::move(mouth); // 替换时自动释放旧嘴部。
    }
    void move(Point to) override {
        const Point from = center();
        for (auto& eye : eyes_) { translate(*eye, to.x - from.x, to.y - from.y); }
        if (mouth_) { translate(*mouth_, to.x - from.x, to.y - from.y); }
        Circle::move(to);
    }
    void draw() const override {
        Circle::draw(); // 显式使用基类外轮廓，避免递归虚调用。
        for (const auto& eye : eyes_) { eye->draw(); }
        if (mouth_) { mouth_->draw(); }
    }
    void rotate(int angle) override {
        for (auto& eye : eyes_) { eye->rotate(angle); }
        if (mouth_) { mouth_->rotate(angle); }
    }
    void wink(std::size_t index) {
        if (index >= eyes_.size()) { throw std::out_of_range{"eye index"}; }
        std::cout << "wink " << index << '\n';
    }
private:
    static void translate(Shape& shape, int dx, int dy) {
        const Point old = shape.center();
        shape.move({old.x + dx, old.y + dy});
    }
    std::vector<std::unique_ptr<Shape>> eyes_;
    std::unique_ptr<Shape> mouth_; // 成员自动析构，无需手写 delete。
};

int main() {
    Smiley face{{0, 0}, 10};
    face.add_eye(std::make_unique<Circle>(Point{-2, 2}, 1));
    face.add_eye(std::make_unique<Circle>(Point{2, 2}, 1));
    face.set_mouth(std::make_unique<Triangle>(Point{0, -2}));
    Shape& interface = face;
    interface.move({10, 10}); interface.rotate(45); interface.draw();
    assert(face.center().x == 10 && face.center().y == 10);
    face.wink(0);
}
```

实际输出：

```text
circle 10,10 r=10
circle 8,12 r=1
circle 12,12 r=1
triangle 10,8
wink 0
```

### 5.5.1 类层次的收益（Benefits from Hierarchies）

来源：书内第 65—67 页；PDF 第 78—80 页。

原工厂的种类与数据不是仅一个半径：

| `Kind` | 原工厂需要读取的数据 | 创建操作 |
|---|---|---|
| `circle` | `Point p`、`int r` | `new Circle{p,r}` |
| `triangle` | 三个点 `p1,p2,p3` | `new Triangle{p1,p2,p3}` |
| `smiley` | 中心、半径、两眼 `e1,e2`、嘴 `m` | 创建 `Smiley` 后添加部件 |

```cpp
// 工厂分支片段：p、r、e1、e2、m 是成功解析的数据；Smiley 接管部件。
Smiley* ps = new Smiley{p, r};
ps->add_eye(e1);
ps->add_eye(e2);
ps->set_mouth(m);
return ps;
```

原 `user()` 用 `vector<Shape*> v` 保存 `read_shape(cin)` 的结果，
先 `draw_all(v)`，再 `rotate_all(v,45)`，最后逐个 `delete`。
其 `while(cin)` 和读取函数没有完整失败协议，不能把 EOF 前的流状态当作读取成功。

下面是简化工厂补充：只保留图形类别和半径，三角形只保存角度，
笑脸不解析眼睛与嘴部；旋转后绘制的输出用于验证分派。
它没有实现原书的三点三角形或完整笑脸输入格式。

类层次有两种收益，设计时应明确需要哪一种。

| 继承 | 收益 | 原书例子 |
|---|---|---|
| 接口继承 | 派生对象可用于基类接口 | `Container`、`Shape` |
| 实现继承 | 复用基类的数据与函数 | `Smiley` 复用圆的构造和绘制 |

小型具体类通常直接创建、访问和复制。
多态对象常通过指针或引用使用，动态存储便于保存不同类型。
是否动态分配仍由所有权和生命周期决定。

原书 `read_shape()` 根据种类创建圆、三角形或笑脸。
调用者保存通过 `Shape` 接口访问对象的句柄，再统一绘制或旋转。
增加图形类型不要求修改这些通用操作。

原书返回裸指针，让调用者逐个 `delete`。
下面的工厂改为返回 `unique_ptr<Shape>`。
工厂返回空指针表示 EOF，遇到格式错误则抛出异常。

构造时先构造基类，再构造派生类。
析构函数主体则从最派生类开始，再处理成员与基类。
虚析构使基类接口也能释放派生类拥有的全部资源。

文件、锁、输出流等资源同样需要这条析构链。
不要通过非虚析构的基类指针删除派生对象。

示例：[05_05_01_interface_inheritance_and_shape_factory.cpp](../examples/05_classes/05_05_01_interface_inheritance_and_shape_factory.cpp)。

```cpp
// 对应《A Tour of C++》第三版 §5.5.1；书内第 65 页。
// 教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++14。。
#include <cassert>
import std;

class Shape {
public:
    virtual void draw() const = 0;
    virtual void rotate(int angle) = 0;
    virtual ~Shape() = default;
};

class Circle : public Shape {
public:
    explicit Circle(int radius) : radius_{radius} {
        if (radius <= 0) { throw std::invalid_argument{"radius"}; }
    }
    void draw() const override { std::cout << "circle r=" << radius_ << '\n'; }
    void rotate(int) override {}
private:
    int radius_;
};

class Smiley final : public Circle {
public:
    using Circle::Circle; // 复用基类构造，是实现继承。
    void draw() const override { Circle::draw(); std::cout << "smiley\n"; }
};

class Triangle final : public Shape {
public:
    void draw() const override { std::cout << "triangle angle=" << angle_ << '\n'; }
    void rotate(int angle) override { angle_ += angle; }
private:
    int angle_ = 0;
};

std::unique_ptr<Shape> read_shape(std::istream& input) {
    std::string kind;
    if (!(input >> kind)) {
        if (input.eof() && !input.bad()) { return {}; }
        throw std::runtime_error{"shape input"};
    }
    if (kind == "triangle") { return std::make_unique<Triangle>(); }
    int radius = 0;
    if (!(input >> radius)) { throw std::runtime_error{"missing radius"}; }
    if (kind == "circle") { return std::make_unique<Circle>(radius); }
    if (kind == "smiley") { return std::make_unique<Smiley>(radius); }
    throw std::runtime_error{"unknown shape"};
}

int main() {
    std::istringstream input{"circle 3 triangle smiley 5"};
    std::vector<std::unique_ptr<Shape>> shapes;
    // 只保存成功构造的非空对象，不把 EOF 当成另一个图形。
    while (auto shape = read_shape(input)) { shapes.push_back(std::move(shape)); }
    assert(shapes.size() == 3);
    for (auto& shape : shapes) { shape->rotate(45); shape->draw(); }
} // 每个 unique_ptr 通过虚析构释放实际派生对象。
```

实际输出：

```text
circle r=3
triangle angle=45
circle r=5
smiley
```

### 5.5.2 类层次导航（Hierarchy Navigation）

来源：书内第 67—67 页；PDF 第 80—80 页。

原书从工厂取得 `Shape*` 后恢复 `Smiley` 接口：

```cpp
// 片段：ps 指向存活的多态 Shape；Shape 与 Smiley 已定义。
if (Smiley* p = dynamic_cast<Smiley*>(ps)) {
    // 使用 p 的笑脸操作。
} else {
    // 不是笑脸，选择正常的另一条路径。
}
```

```cpp
// 片段：ps 非空且指向存活 Shape；类型不符时由上层捕获 std::bad_cast。
Smiley& r{dynamic_cast<Smiley&>(*ps)};
```

下面补齐独立类型和确定的数据，用于分别运行成功、指针失败和引用失败。

基类接口不一定提供某个派生类的专用操作。
需要恢复动态类型时，可以使用 `dynamic_cast`。
基类必须是多态类型，相关继承关系还要满足访问条件。

| 转换目标 | 失败行为 | 适用情形 |
|---|---|---|
| 指针 | 返回 `nullptr` | 另一种类型是正常分支 |
| 引用 | 抛 `std::bad_cast` | 类型不匹配应视为错误 |

指针转换接受目标类型的对象及其派生对象。
转换前先确认原指针可解引用。
引用转换不替代空指针检查。

如果专用行为能合理放入基类接口，应优先用虚函数。
限制类型检查的使用有助于减少分支和耦合。
不过，对象经过只接受基类接口的系统后，有时仍需要恢复其类型。

这类操作也常称为“是否属于某种类型”的检查。
下面展示笑脸的 `wink()`、正常失败分支和异常失败分支。

示例：[05_05_02_dynamic_cast_pointer_and_reference_failures.cpp](../examples/05_classes/05_05_02_dynamic_cast_pointer_and_reference_failures.cpp)。

```cpp
// 对应《A Tour of C++》第三版 §5.5.2；书内第 67 页。
// 教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11。。
#include <cassert>
import std;

class Shape { public: virtual ~Shape() = default; };
class Circle : public Shape {};
class Smiley final : public Circle {
public:
    void wink() const { std::cout << "wink\n"; }
};

int main() {
    Smiley smiley;
    Circle circle;
    Shape* shape = &smiley; // 借用指针不拥有对象。
    auto* face = dynamic_cast<Smiley*>(shape);
    assert(face != nullptr);
    if (face) { face->wink(); }
    shape = &circle;
    const bool normal_alternative = dynamic_cast<Smiley*>(shape) == nullptr;
    assert(normal_alternative);
    std::cout << "pointer mismatch=" << std::boolalpha << normal_alternative << '\n';
    bool rejected = false;
    try { (void)dynamic_cast<Smiley&>(*shape); }
    catch (const std::bad_cast&) { rejected = true; }
    assert(rejected); // 引用转换适用于类型必须匹配的场景。
    std::cout << "reference mismatch=" << rejected << '\n';
}
```

实际输出：

```text
wink
pointer mismatch=true
reference mismatch=true
```

### 5.5.3 避免资源泄漏（Avoiding Resource Leaks）

来源：书内第 67—69 页；PDF 第 80—82 页。

原书以具体的两条路径说明泄漏：

```cpp
// 资源泄漏：x<0 的异常与 x==0 的提前返回都会跳过 delete p；不运行。
// 片段：Shape、Circle、Point、Bad_x 已定义。
void user(int x)
{
    Shape* p = new Circle{Point{0, 0}, 10};
    if (x < 0) throw Bad_x{};
    if (x == 0) return;
    delete p;
}
```

原书修订的 `Smiley` 成员是 `vector<unique_ptr<Shape>> eyes` 与
`unique_ptr<Shape> mouth`，不再手写删除部件的析构。
`read_shape(istream&)` 返回 `unique_ptr<Shape>`，圆分支为
`return unique_ptr<Shape>{new Circle{p,r}};`。
`user()` 的 `vector<unique_ptr<Shape>> v` 由作用域自动释放全部图形。
`draw_all`／`rotate_all` 也要接受新的容器元素类型。

下面补充异常路径的存活计数，替换 `new` 表达式为 `make_unique`。

申请资源后没有释放，会造成泄漏（leak）。
泄漏的资源无法再用，程序长期运行后可能耗尽资源、变慢或崩溃。
内存之外的资源也有这个问题。

原书笑脸示例有三种遗漏风险。

| 位置 | 可能遗漏 |
|---|---|
| `Smiley` 实现 | 未删除嘴部或眼睛 |
| `read_shape()` 调用者 | 未删除返回对象 |
| 图形指针容器所有者 | 只删除容器，没有删除所指对象 |

裸指针不宜表达独占所有权。
`new` 后的提前返回或异常，可能绕过末尾的 `delete`。
`unique_ptr` 把删除责任绑定到作用域。

眼睛可以保存在 `vector<unique_ptr<Shape>>` 中。
嘴部和工厂返回值则可以使用 `unique_ptr<Shape>`。
成员自动析构后，笑脸无需再手写删除代码。

容器移动智能指针时，只转移所有权，不复制派生对象。
通用绘制函数可以接受智能指针容器。
第 7 章再用泛型函数减少类似 `_all()` 操作的重复。

`unique_ptr` 适合独占；确实共享所有权时才选 `shared_ptr`。
引用计数安全不意味着被指对象可无同步地并发修改。
下面展示异常展开时，容器和局部所有者如何释放对象。

示例：[05_05_03_unique_ownership_during_exception_unwinding.cpp](../examples/05_classes/05_05_03_unique_ownership_during_exception_unwinding.cpp)。

```cpp
// 对应《A Tour of C++》第三版 §5.5.3；书内第 67 页。
// 教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++14。。
#include <cassert>
import std;

class Shape {
public:
    explicit Shape(int& live) : live_{live} { ++live_; }
    Shape(const Shape&) = delete;
    Shape& operator=(const Shape&) = delete;
    virtual ~Shape() { --live_; }
private:
    int& live_; // 借用计数器；main 中计数器的生命周期超过所有图形。
};

class Circle final : public Shape { public: using Shape::Shape; };

int main() {
    int live = 0;
    try {
        auto local = std::make_unique<Circle>(live);
        std::vector<std::unique_ptr<Shape>> shapes;
        shapes.push_back(std::make_unique<Circle>(live));
        assert(live == 2);
        std::cout << "before exception=" << live << '\n';
        throw std::runtime_error{"stop"}; // 两层所有者都参与异常展开。
    } catch (const std::runtime_error&) {
        assert(live == 0);
        std::cout << "after exception=" << live << '\n';
    }
}
```

实际输出：

```text
before exception=2
after exception=0
```

## 5.6 建议（Advice）

来源：书内第 69—70 页；PDF 第 82—83 页。

以下 24 条建议按原书顺序排列。
`[CG: ...]` 是原书引用的 C++ Core Guidelines 条目。

| 编号 | 建议 | 原书位置／CG |
|---|---|---|
| 1 | 在代码中直接表达设计意图。 | §5.1；P.1 |
| 2 | 适用时优先选具体类，而非复杂层次或裸数据结构。 | §5.2；C.10 |
| 3 | 用具体类表达直接的概念。 | §5.2 |
| 4 | 性能关键部分优先考虑具体类。 | §5.2 |
| 5 | 用构造函数完成对象初始化。 | §5.2.1、§6.1.1；C.40、C.41 |
| 6 | 需要直接访问表示的函数才设为成员。 | §5.2.1；C.4 |
| 7 | 重载运算符应符合惯用含义。 | §5.2.1；C.160 |
| 8 | 对称运算符使用非成员函数。 | §5.2.1；C.161 |
| 9 | 不改变对象状态的成员函数声明为 `const`。 | §5.2.1 |
| 10 | 构造函数申请的资源应由析构函数负责释放。 | §5.2.2；C.20 |
| 11 | 避免裸 `new` 和裸 `delete`。 | §5.2.2；R.11 |
| 12 | 使用资源句柄和 RAII。 | §5.2.2；R.1 |
| 13 | 容器应提供适用的列表构造函数。 | §5.2.3；C.103 |
| 14 | 需要完全分离接口和实现时，使用抽象类。 | §5.3；C.122 |
| 15 | 通过指针或引用访问多态对象。 | §5.3 |
| 16 | 抽象纯接口通常不需自定义构造函数。 | §5.3；C.126 |
| 17 | 用类层次表达固有的层级关系。 | §5.5 |
| 18 | 有虚函数的类应提供虚析构函数。 | §5.5；C.127 |
| 19 | 用 `override` 明确覆盖意图。 | §5.3；C.128 |
| 20 | 区分接口继承与实现继承。 | §5.5.1；C.129 |
| 21 | 无法避免层次导航时使用 `dynamic_cast`。 | §5.5.2；C.146 |
| 22 | 类型不匹配属于失败时，转换到引用。 | §5.5.2；C.147 |
| 23 | 类型不匹配属于正常分支时，转换到指针。 | §5.5.2；C.148 |
| 24 | 用 `unique_ptr` 或 `shared_ptr` 防止遗漏删除。 | §5.5.3；C.149 |

第 10 条所需的析构可以由成员的析构组合完成，无需一律手写。
第 18 条适用于通过基类接口删除对象的设计，应使用公开的虚析构函数。
另一种合法设计是使用受保护的非虚析构函数，禁止通过基类删除。

下面把具体值与独占的多态接口组合起来。
数值成员按值复制；行为对象由所有者管理。

示例：[05_06_concrete_values_and_polymorphic_owners.cpp](../examples/05_classes/05_06_concrete_values_and_polymorphic_owners.cpp)。

```cpp
// 对应《A Tour of C++》第三版 §5.6；书内第 69 页。
// 教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++14。。
#include <cassert>
import std;

class Distance {
public:
    explicit Distance(int meters) : meters_{meters} {}
    int meters() const noexcept { return meters_; }
private:
    int meters_;
};

class Display {
public:
    virtual void show(const Distance& distance) const = 0;
    virtual ~Display() = default;
};

class MeterDisplay final : public Display {
public:
    void show(const Distance& distance) const override { std::cout << distance.meters() << " meters\n"; }
};

int main() {
    const Distance distance{42};
    const auto copy = distance; // 具体值按成员复制。
    auto display = std::make_unique<MeterDisplay>();
    const Display& interface = *display; // 引用只借用，unique_ptr 保留所有权。
    assert(copy.meters() == distance.meters());
    interface.show(copy);
}
```

实际输出：

```text
42 meters
```

相关章节：[第 6 章：基本操作](06-essential-operations.md)。
