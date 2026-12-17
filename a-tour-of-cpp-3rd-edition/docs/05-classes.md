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

本章说明怎样把数据和操作写成类，以及怎样让不同类共用一组接口。
重点是直接使用的具体类、通过抽象类提供的共同接口，以及用继承组织的类层次。
这些写法也能让对象负责申请和释放资源。

| 章节 | 主题 |
|---|---|
| 第 5 章 | 定义类型，写清公开操作和内部数据 |
| 第 6 章 | 构造、析构、拷贝、移动和赋值 |
| 第 7 章 | 用模板让同一类型或算法适用于不同参数 |
| 第 8 章 | 泛型编程、concepts 和可变参数模板 |
| 第 9—18 章 | 标准库类型、函数及其使用方式 |

函数写出一次计算怎样完成，模板和函数对象让同一做法适用于更多输入。
类层次让代码通过统一接口操作不同对象，这属于面向对象编程。
模板配合 concepts 检查类型要求，让算法适用于多种类型，这属于泛型编程。
下面先让 `Temperature` 检查温度范围，再提供换算函数。

示例：[05_01_encapsulated_temperature_invariant.cpp](../examples/05_classes/05_01_encapsulated_temperature_invariant.cpp)。

```cpp
/*
文件：examples/05_classes/05_01_encapsulated_temperature_invariant.cpp
示例：温度类的构造约束与只读换算
作用：把摄氏零度换成华氏 32 度，再尝试创建低于绝对零度的温度，确认创建失败。
知识点：
  - 构造函数检查温度下限，私有成员让调用者不能直接绕过检查。
  - NaN 的 >= 比较为假，所以本例也拒绝 NaN，但仍允许正无穷。
  - 查询不修改对象，浮点结果用误差范围检查。
背景与标准：
  对应《A Tour of C++》第三版 §5.1；书内第 53 页。
  教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11。
*/

#include <cassert>

import std;

class Temperature {
public:
    // 拒绝低于 -273.15 的值和 NaN；当前接口仍允许正无穷。
    explicit Temperature(double celsius) : celsius_{celsius} {
        // NaN 与任何数的 >= 比较都为假，因此取反同时拒绝 NaN 和低于下界的值。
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

来源：书内第 54 页；PDF 第 67 页。

类（class）把一个具体用途的数据和操作放在一起，例如账户保存余额并提供取款。
代码可以在创建和修改对象时检查要求，库也常用类来提供这样的接口。

设计类时，要保证操作正确，也要让调用者容易看懂，并便于以后修改。
接口写清参数、结果和限制，调用者就不必猜对象会怎样变化。
C++ 提供构造、访问控制和虚函数等写法来支持这些要求。

| 类别 | 典型用途 | 本章位置 |
|---|---|---|
| 具体类 | 直接创建并使用的数值、容器等对象 | §5.2 |
| 抽象类 | 规定有哪些操作，由派生类完成它们 | §5.3 |
| 类层次中的类 | 表达圆是图形等类型之间的关系 | §5.5 |

这三类技术可以组合使用，实际类也可能采用它们的变体。
这里的“概念”指设计含义，不是 C++20 的 `concept` 语法。
下面用类控制余额的更新。

示例：[05_01_01_class_interface_and_domain_rules.cpp](../examples/05_classes/05_01_01_class_interface_and_domain_rules.cpp)。

```cpp
/*
文件：examples/05_classes/05_01_01_class_interface_and_domain_rules.cpp
示例：账户接口与余额不变式
作用：从余额 100 中取出 30，再拒绝超过剩余余额的取款，确认失败后余额仍为 70。
知识点：
  - Account 创建时拒绝负余额，后续只能通过公开函数改余额。
  - 取款先查金额再减余额，检查失败不会改变原余额。
  - const 查询只读取对象；explicit 阻止整数自动转换成账户。
背景与标准：
  对应《A Tour of C++》第三版 §5.1.1；书内第 54 页。
  教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11。
*/

#include <cassert>

import std;

// Account 不接受负余额，调用者只能通过公开操作取款，余额一直不小于零。
class Account {
public:
    explicit Account(int balance) : balance_{balance} {
        if (balance < 0) { throw std::invalid_argument{"negative balance"}; }
    }

    // amount 必须位于 [0, balance()]；越界抛出 out_of_range，失败时余额保持不变。
    void withdraw(int amount) {
        // 全部条件通过后才写入余额。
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

复数、大整数、vector 和 string 都能像普通值一样创建、命名和使用。
这类类型叫具体类（concrete class），但每种类型能做的操作仍由自己规定。

具体类的定义列出成员类型，编译器据此知道对象大小；private 只是不让外部直接访问。
成员可以直接保存数据，也可以是指针，用来访问放在别处的数据；这样的成员常叫句柄。

| 能力 | 含义 |
|---|---|
| 自动、静态或成员存储 | 可以直接创建局部对象、静态对象或成员对象，不一定用 new |
| 按名字访问 | 对象可直接参与表达式 |
| 构造 | 创建时把成员设好，对象随后才能使用 |
| 拷贝和移动 | 类型允许时，可以复制值或让另一对象接手资源 |

类的成员类型或布局改变后，使用这个定义的代码通常要重新编译。
如果内部数据结构比较稳定，又希望直接使用局部对象，这种做法通常合适。

数量会变的数据可以放在自由存储区（free store，通常称堆）中。
对象自身只保留访问和管理数据所需的成员。
vector 和 string 可以这样理解，但标准没有要求它们一定采用某种固定布局。

示例：[05_02_concrete_point_storage_and_values.cpp](../examples/05_classes/05_02_concrete_point_storage_and_values.cpp)。

```cpp
/*
文件：examples/05_classes/05_02_concrete_point_storage_and_values.cpp
示例：具体类布局、按值成员与不同存储期
作用：创建原点、局部点和含点成员的 Marker，移动局部点后，Marker 中复制的坐标不变。
知识点：
  - Point 自己保存两个坐标；private 限制直接访问，编译器仍知道成员类型和对象大小。
  - Marker 复制 Point 的值，不保存对原 Point 的引用。
  - 静态原点和局部点存活时间不同；整数位移结果不能超出 int 的范围。
背景与标准：
  对应《A Tour of C++》第三版 §5.2；书内第 54 页。
  教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11。
*/

#include <cassert>

import std;

// 每个 Point 自己存两个坐标；private 不让调用者直接访问，但编译器仍知道成员类型。
class Point {
public:
    Point(int x, int y) : x_{x}, y_{y} {}

    int x() const noexcept { return x_; }

    // 给当前横坐标加上 distance；调用方需保证结果不超出 int 的范围。
    void move_x(int distance) noexcept { x_ += distance; }

private:
    int x_;
    int y_;

public:
    int y() const noexcept { return y_; }
};

// 直接保存一个 Point 副本，原 Point 对象销毁后这里的坐标仍可用。
struct Marker { Point position; };

// kOrigin 具有静态存储期，不随 main 返回而销毁。
static const Point kOrigin{0, 0};

int main() {
    Point local{2, 3};
    Marker marker{local}; // 复制 local 的坐标，后面改 local 不会改到这个成员。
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
不传参数的 `real()`/`imag()` 读取分量，传入数值的同名函数修改分量。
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

分别保存实部和虚部的这种方式，也长期用于与 Fortran 数值代码交换复数数据。

下面保留原书的教学类，补齐乘除操作。
除数模长为零时抛出异常，停止用无效分母计算。
这是本例自己选择的失败处理方式，不能用它推断标准 `std::complex` 怎样处理零除数。

构造函数支持传入两个标量、一个标量或不传参数。
默认构造得到零值，避免留下未初始化的状态。
单标量的隐式转换用于自然的混合算术，如 `1 / a`。

const 成员函数不能通过普通数据成员修改这个对象。
const 对象和非 const 对象都能调用它；没有 const 限定的成员函数只能由非 const 对象调用。

需要直接读写私有分量的操作放在类中。
左右操作数应受到同样对待的算术运算放在类外，调用已有成员来完成。
它们的值参数是副本，修改副本不会改到原对象。

算术类型经常调用这些短函数，它们的开销会影响使用效率。
类内定义的函数通常自动具有 inline 属性，这允许按相关规则在多处定义。
inline 不保证机器码中没有函数调用。

是否展开调用，仍由编译器决定。
标准 `complex` 的部分操作支持 `constexpr`，能力随标准版本增加。
命名模块中的类内定义还有不同的隐式 `inline` 规则。

这个类只保存两个 double，复制初始化和赋值时复制这两个成员即可。
浮点分量的 `==` 是精确比较，通常不适合检查计算误差。
本例用误差范围检查计算结果。

运算符只能按已有语法重载。
不能定义一元 `/`，也不能把内建整数 `+` 改成减法。

教学小写 `complex` 与标准模板 `std::complex` 同名。
将前者放在专用命名空间，或保持标准类型显式限定，避免 `using namespace std` 引起歧义。

示例：[05_02_01_complex_arithmetic_and_const_members.cpp](../examples/05_classes/05_02_01_complex_arithmetic_and_const_members.cpp)。

```cpp
/*
文件：examples/05_classes/05_02_01_complex_arithmetic_and_const_members.cpp
示例：复数值类型、标量转换与算术运算符
作用：创建复数和由实数转换来的复数，算出和、差、积、商与相反数，再读取分量检查结果。
知识点：
  - 单参数构造函数没有 explicit，实数可以自动变成虚部为零的复数。
  - 复合赋值改当前对象，普通二元运算改左参数的副本并返回新值。
  - 乘除先算完实部和虚部再写回，除法发现零分母时抛出异常。
背景与标准：
  对应《A Tour of C++》第三版 §5.2.1；书内第 55 页。
  教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11。
*/

#include <cassert>

import std;

class Complex {
public:
    Complex(double real, double imag) : real_{real}, imag_{imag} {}

    // 不加 explicit 是为了让实数自动变成虚部为零的 Complex，参与混合运算。
    Complex(double real) : real_{real}, imag_{0} {}
    Complex() : real_{0}, imag_{0} {}

    double real() const noexcept { return real_; }
    double imag() const noexcept { return imag_; }
    void real(double value) noexcept { real_ = value; }
    void imag(double value) noexcept { imag_ = value; }

    // 修改当前复数后返回它自己的引用，可以继续使用这个对象。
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

    // 分母为零时抛出 domain_error，当前对象保持原值。
    Complex& operator/=(Complex other) {
        const double denominator = other.real_ * other.real_ + other.imag_ * other.imag_;

        // 在计算并写回两个新分量之前先检查分母。
        if (denominator == 0) { throw std::domain_error{"zero divisor"}; }
        const double real = (real_ * other.real_ + imag_ * other.imag_) / denominator;
        const double imag = (imag_ * other.real_ - real_ * other.imag_) / denominator;
        real_ = real; imag_ = imag; return *this;
    }

private:
    double real_;
    double imag_;
};

// 这几个运算通过公开成员完成，左边和右边都允许从实数转换成 Complex。
// left 是副本，+= 改这个副本，函数按值返回结果，不改原输入。
Complex operator+(Complex left, Complex right) { return left += right; }

Complex operator-(Complex left, Complex right) { return left -= right; }

Complex operator*(Complex left, Complex right) { return left *= right; }

Complex operator/(Complex left, Complex right) { return left /= right; }

Complex operator-(Complex value) { return {-value.real(), -value.imag()}; }

// 比较两个分量是否精确相等，不做浮点近似判断。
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

它要求有效长度，还没有 §6.2 的深拷贝处理；直接复制会让两个对象指向同一数组，不能这样使用。
原书用 `Vector gv(10)`、`Vector* gp = new Vector(100)`、
`fct(int n)` 内的 `Vector v(n)` 和嵌套块 `Vector v2(2*n)` 对照生命周期。
`gv` 正常结束时销毁，`gp` 的目标必须另行删除；`v2` 先于 `v` 析构。
这些例子分别说明何时构造、何时析构，以及哪些动态对象仍要手动删除。

下面的 `NumberBuffer` 用 `std::vector` 成员保存和释放元素。
它不必自己写析构、复制和移动，这种依靠成员完成清理的做法叫 Rule of Zero。
上面的手写析构仍用于说明语言怎样调用析构函数。

容器（container）保存一组元素。
原书前面的 Vector 已记录长度并保存元素，但还没写删除数组的操作。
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

对象用成员保存数组地址和管理信息。
元素数量可以变化，对象自身仍占固定大小。
构造函数把数据设好，析构函数在不再使用时释放资源。

这称为 RAII：资源获取即初始化。

| 缩写 | 英文全称 |
|---|---|
| RAII | Resource Acquisition Is Initialization |

让一个对象负责申请和释放，调用者只管创建和使用它，不必在每条退出路径记得 delete。
业务代码优先用这样的资源管理对象，少直接写裸 new 和 delete。

下面用 `std::vector` 保存元素，成员自动释放内存。
vector 自己会清理，所以外层类不用再写析构函数，这正是 Rule of Zero 的做法。
原书裸数组的深拷贝与移动实现放在 §6.2。

原书省略了错误处理，实际类还必须处理大小和下标边界。
本例采用无符号大小和带检查的 `at()`。
不要把负数直接转换成容器大小。

示例：[05_02_02_container_handle_and_scoped_destruction.cpp](../examples/05_classes/05_02_02_container_handle_and_scoped_destruction.cpp)。

```cpp
/*
文件：examples/05_classes/05_02_02_container_handle_and_scoped_destruction.cpp
示例：容器成员与嵌套唯一所有者的析构
作用：创建外层缓冲区和由 unique_ptr 管理的内层缓冲区，离开内层作用域后继续使用外层对象，并拒绝越界下标。
知识点：
  - vector 成员负责释放元素，编译器生成的析构、复制和移动就能处理它。
  - unique_ptr 删除内层 NumberBuffer，后者的 vector 再释放元素存储。
  - at 检查下标范围，返回的引用指向原元素，元素销毁后引用不能再用。
背景与标准：
  对应《A Tour of C++》第三版 §5.2.2；书内第 57 页。
  教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++14。
*/

#include <cassert>

import std;

// vector 成员负责释放元素，编译器生成的析构、复制和移动会调用成员的对应操作。
class NumberBuffer {
public:
    explicit NumberBuffer(std::size_t size) : elements_(size, 0.0) {}

    double& operator[](std::size_t index) { return elements_.at(index); }
    const double& operator[](std::size_t index) const { return elements_.at(index); }
    std::size_t size() const noexcept { return elements_.size(); }

private:
    // 这个 vector 负责保存和释放元素。
    std::vector<double> elements_;
};

int main() {
    NumberBuffer outer{3};
    {
        // inner 负责删除 NumberBuffer，后者的 vector 再释放元素存储。
        auto inner = std::make_unique<NumberBuffer>(2);
        (*inner)[0] = 7;
        assert(inner->size() == 2);
        std::cout << "inner=" << (*inner)[0] << '\n';
    } // inner 删除 NumberBuffer，后者再释放元素存储。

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

转换前要保证列表长度没有超出 int 的范围。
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

Vector v = read(cin) 让返回的容器由 v 管理，编译器可以省掉一次构造或用移动完成。
下面的 `NumberSequence` 是标准容器成员实现的补充版本。

容器可以先按大小创建，再逐个赋值。
还可以通过列表构造，或向尾部追加元素。

| 接口 | 行为 |
|---|---|
| 默认构造 | 建立空容器 |
| `initializer_list` 构造 | 按列表中的元素创建容器 |
| `push_back()` | 在序列尾部增加元素 |
| 按值返回 | 返回自己保存元素的新容器，可省掉拷贝或使用移动 |

输入循环每次读取一个数，读取成功后才追加。
到达文件末尾或遇到格式错误时，循环结束。
循环中的局部变量只在 `for` 的作用域内有效。

调用 initializer_list 构造函数时，编译器为 {1,2,3} 准备临时列表和 initializer_list 对象。
initializer_list 只让代码读取这些元素，不能把它当成长期保存数据的动态数组。
容器构造函数要把值复制到自己的存储里。

原书使用 `new[]` 和 `copy()` 完成复制。
下面把复制交给 `std::vector`，它也支持增长和按值返回。
其容量与增长策略另见第 12 章。

`initializer_list::size()` 使用 `size_t`。
原书把它转成 int，转换前要检查这个长度没有超出 int 的范围。
16 位 `int` 的典型最大值为 32767，32 位为 2147483647。

编译器能拒绝某些会丢失信息的转换，但不能替调用者检查所有运行时数值。
即使平时列表很小，也不能据此假定长度永远装得进目标类型。

`static_cast` 不进行范围检查。
不要用转换代替验证；本例保持原大小类型。
上层代码尽量保留合适的大小类型，少做没有范围检查的转换。

| 转换 | 用途与边界 |
|---|---|
| `static_cast` | 明确常规转换；数值范围仍需检查 |
| `reinterpret_cast` | 按低层规则改看数据或地址，不保证新类型就能安全读取 |
| `std::bit_cast`（C++20） | 用原比特生成另一个同大小、可平凡复制类型的值，结果仍受该类型有效值规则限制 |
| `const_cast` | 去掉或加上 const/volatile；去掉 const 后仍不能修改原本就是常量的对象 |

示例：[05_02_03_initializer_list_and_stream_growth.cpp](../examples/05_classes/05_02_03_initializer_list_and_stream_growth.cpp)。

```cpp
/*
文件：examples/05_classes/05_02_03_initializer_list_and_stream_growth.cpp
示例：列表构造与按输入增长的序列值
作用：用五个数字创建序列，再从输入追加三个 double，遇到 stop 后结束读取并返回新序列。
知识点：
  - 构造函数把列表元素复制进 vector，不保存临时列表的地址。
  - 每次读取成功才追加，EOF 或格式错误结束循环，并保留流的失败状态。
  - 返回的序列自己保存元素，不能用局部序列的引用作为结果。
背景与标准：
  对应《A Tour of C++》第三版 §5.2.3；书内第 58 页。
  教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11。
*/

#include <cassert>

import std;

class NumberSequence {
public:
    NumberSequence() = default;

    // initializer_list 只提供临时列表的只读访问，vector 把元素复制进自己长期保存的存储。
    NumberSequence(std::initializer_list<double> values) : elements_{values} {}

    void push_back(double value) { elements_.push_back(value); }
    std::size_t size() const noexcept { return elements_.size(); }
    double operator[](std::size_t index) const { return elements_.at(index); }

private:
    std::vector<double> elements_;
};

// 读取后返回一个保存着元素的新序列；EOF 或格式错误结束循环，流抛出的异常交给调用者。
NumberSequence read_numbers(std::istream& input) {
    NumberSequence result;

    // 只追加成功读取的值；格式错误和 EOF 都终止循环。
    for (double value; input >> value;) { result.push_back(value); }
    return result;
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

大小必须装得进目标整数类型；原遍历也要求下标非负，先拒绝负值可以避免一直递减造成溢出。
这里仅保留原算法，不调用违反前提的索引。
原书 `use(Container& c)` 保存 `const int sz=c.size()` 后逐项 `cout<<c[i]<<'\n'`。
`g()` 创建 `Vector_container vc(10)`，填入数据后调用 `use(vc)`；
`h()` 创建 `List_container lc={1,2,3,4,5,6,7,8,9}` 并调用 `use(lc)`。
原书没有指定十元素 `vc` 的填充值。

下面的补充程序使用项目类型名、标准容器成员和 `size_t` 下标，打印的是总和。

本节用抽象类规定共同操作，调用者通过基类指针或引用使用实际派生对象，不必知道数据怎样保存。
抽象类也可以包含数据和已经实现的成员函数。
派生对象仍能直接创建为局部变量，不一定要在堆上分配。

原书用“不能创建抽象类局部值”解释这种分离。
限制针对抽象类自身，不针对所有派生对象。
原书也随后在 `g()` 和 `h()` 中创建局部派生对象。

virtual 让派生类能提供自己的函数版本，调用时选择实际对象对应的版本。
函数声明末尾的 `= 0` 把它标为纯虚函数。
判断能否创建这个类的完整对象，要看每个虚函数在这个类中的最终覆盖版本。
只要其中一个仍是纯虚函数，就不能创建完整对象。给纯虚函数另写函数体，也不会取消它的纯虚属性。

| 术语 | 含义 |
|---|---|
| 基类（base class） | 提供接口或实现的父类型 |
| 派生类（derived class） | 继承基类并补充实现的类型 |
| 继承（inheritance） | 派生类继承基类成员的关系 |
| 覆盖（override） | 派生类提供同一虚函数的版本，调用时可选择它 |
| 多态类型（polymorphic type） | 含虚函数，调用时可以按实际对象类型选择函数 |

public 继承让代码能把派生对象当作基类接口使用。
override 不是必须写，但写上后编译器会检查函数是否真的覆盖基类函数，签名不符就报错。

覆盖函数的参数类型、成员函数的 const/volatile 等限定必须匹配。
返回类型通常也相同；特定的类指针或引用允许改为派生类型，这叫协变返回，必须满足对应规则。

纯接口没有要初始化的数据，通常不必另外写构造函数。
通过基类指针删除派生对象时，基类需要虚析构函数。
派生类析构后，其成员和基类也会自动析构。

下面让数组和链表实现同一接口。
使用者只知道 `size()` 和下标，不依赖具体数据布局。
以后换掉容器实现或增加派生类时，只要接口不变，这些调用代码通常不用改。

链表的下标访问需要线性遍历。
这里用链表展示不同实现；常规设计不宜用它提供随机访问。
每个下标都从头查找，遍历整个链表的工作量约随元素数的平方增长。

示例：[05_03_abstract_container_vector_and_list.cpp](../examples/05_classes/05_03_abstract_container_vector_and_list.cpp)。

```cpp
/*
文件：examples/05_classes/05_03_abstract_container_vector_and_list.cpp
示例：抽象容器接口与不同存储实现
作用：让同一个求和函数分别读取 vector 和 list 派生对象，再尝试链表的越界下标。
知识点：
  - Container 只声明纯虚接口，派生类要提供实现才能创建完整对象。
  - 基类引用调用虚函数时选择实际派生类的函数，虚析构保证删除时清理派生对象。
  - 接口相同不代表速度相同，链表每次按下标访问都要从头遍历。
背景与标准：
  对应《A Tour of C++》第三版 §5.3；书内第 60 页。
  教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11。
*/

#include <cassert>

import std;

class Container {
public:
    virtual double& operator[](std::size_t index) = 0;
    virtual std::size_t size() const noexcept = 0;

    // 通过 Container 指针删除时，虚析构会先清理实际派生对象。
    virtual ~Container() = default;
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

    // 从头找指定下标并返回原元素的引用；找不到就抛出 out_of_range，元素销毁后引用不能再用。
    double& operator[](std::size_t index) override {
        // 每越过一项便减小剩余下标，减到零时到达目标。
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

// 通过原容器的接口读元素并求和，下标函数抛出的异常交给调用者。
double sum(Container& container) {
    double result = 0;
    // 虚调用会选实际容器的 size 和下标函数，不必知道它用数组还是链表。
    for (std::size_t index = 0; index < container.size(); ++index) { result += container[index]; }
    return result;
}

int main() {
    VectorContainer vector{1, 2, 3};

    // 链表每次下标查找都从头开始，整个 sum 的工作量约随元素数的平方增长。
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

编译错误对照：仍有虚函数没有可用实现的抽象类，不能直接创建完整对象。
下面的完整反例会在编译时被拒绝，已做编译检查。

```cpp
// 编译错误：仍有虚函数最终选中的版本是纯虚函数，这个类不能直接创建完整对象。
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

用基类引用调用虚函数，程序会选择实际派生对象对应的函数版本，而不是只看引用写了什么类型。
这叫虚分派，§5.3 用它让同一代码处理数组和链表；调用者不必了解派生对象的大小和布局。

常见实现让对象保存一个指向函数表的指针，这张表叫虚表。
不同派生类型的表记录各自的函数入口，调用时沿指针找到对应入口再执行。
表中的某一项常叫槽位。

| 实现关系 | 例子 |
|---|---|
| `VectorContainer` 对象 → 其虚表 | 下标、大小、析构的覆盖函数 |
| `ListContainer` 对象 → 其虚表 | 另一组下标、大小、析构的覆盖函数 |
| 基类调用者 → 同一接口槽位 | 按动态类型选择实现 |

编译器怎样放虚表和指针、放几个，属于实现选择，标准没有规定必须这样做。
原书描述“一对象一指针、一类一虚表”的常见成本。
其“调用成本差异约 25%”是实现经验，不能当作性能保证。

优化器如果能确定实际类型，有时可以直接调用对应函数，不再查表。
明确写 `Base::function()` 则要求调用这个基类版本，不按派生类型选择。
下面同时展示两种调用。

示例：[05_04_virtual_dispatch_and_qualified_calls.cpp](../examples/05_classes/05_04_virtual_dispatch_and_qualified_calls.cpp)。

```cpp
/*
文件：examples/05_classes/05_04_virtual_dispatch_and_qualified_calls.cpp
示例：虚函数动态分派与显式基类调用
作用：通过 Speaker 引用调用 SpecialSpeaker，得到代码 2；明确指定基类函数后得到代码 1。
知识点：
  - 基类引用仍指向原派生对象，普通虚调用选择派生类的覆盖函数。
  - override 让编译器核对函数是否确实覆盖基类接口。
  - 用基类名限定调用时，直接执行基类版本，不再根据实际对象选择。
背景与标准：
  对应《A Tour of C++》第三版 §5.4；书内第 62 页。
  教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11。
*/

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

// 参数写的是 Speaker，调用 code 时仍会按原对象的实际类型选择函数。
int read_code(const Speaker& speaker) { return speaker.code(); }

int main() {
    SpecialSpeaker special;
    const Speaker& interface = special;
    const int dynamic_code = read_code(interface);

    // 明确指定基类函数，这次直接调用基类版本，不按派生类型选择。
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
原书用裸指针保存 Smiley 的部件地址，由 Smiley 负责删除：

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

圆和三角形都是图形，笑脸又复用圆的外轮廓，这些类通过继承连在一起，形成类层次（class hierarchy）。
只有类型本身存在这样的关系时，才适合用继承来组织它们。
原书的关系如下。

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

Smiley 复用圆，并管理用作眼睛和嘴部的其他图形。
绘制时先显式调用 `Circle::draw()`，再绘制部件。
`wink()` 是笑脸独有的扩展操作。

原书用裸指针保存部件地址，并要求 Smiley 删除这些部件。
如果只复制地址，两个笑脸会以为自己都该删除同一部件。
下面让 unique_ptr 成员负责删除，避免直接复制这种拥有关系。

嘴部可以暂时为空，绘制前需检查。
传入的部件必须非空；移动笑脸时，也会更新部件位置。
眼睛和嘴的位置仍由使用者选择。

示例用打印说明调用了哪个绘制函数，没有真正画出图形。
三角形只保存中心和角度，原书工厂允许读取三个顶点。
旋转时只是调用每个部件自身的 rotate，没有计算眼睛和嘴部绕笑脸中心旋转后的新位置。

通过 `Shape*` 删除对象时，`Shape` 需要虚析构函数。
派生类析构函数主体执行完后，依次析构成员与基类。
下面的多态部件会随笑脸一起释放。

示例：[05_05_shape_hierarchy_and_owned_smiley_parts.cpp](../examples/05_classes/05_05_shape_hierarchy_and_owned_smiley_parts.cpp)。

```cpp
/*
文件：examples/05_classes/05_05_shape_hierarchy_and_owned_smiley_parts.cpp
示例：图形继承体系与笑脸部件组合所有权
作用：给 Smiley 加上两只眼和嘴部，通过 Shape 引用移动、旋转和绘制，再调用眨眼操作。
知识点：
  - Circle 和 Triangle 各自保存位置，通过 Shape 的虚函数让使用者执行相同操作。
  - Smiley 用 unique_ptr 管理部件，笑脸销毁时会删除全部眼睛和嘴部。
  - 移动会把部件平移相同距离；旋转只调用部件自身的函数，不改变部件中心位置。
  - 绘制先明确调用 Circle 的轮廓函数，再调用各部件的虚函数。
背景与标准：
  对应《A Tour of C++》第三版 §5.5；书内第 63 页。
  教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++14。
*/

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

    // 圆绕自身中心旋转不改变轮廓，因此这个接口不修改状态。
    void rotate(int) override {}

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

// 复用 Circle 的圆形轮廓，并由成员 unique_ptr 管理眼睛和可选嘴部。
class Smiley final : public Circle {
public:
    // 先创建 Circle 部分，再创建 eyes_ 和 mouth_；中途失败会清理已经创建好的部分。
    Smiley(Point center, int radius) : Circle{center, radius} {}

    // 接收负责删除眼睛的 unique_ptr；空指针抛出 invalid_argument。追加失败时，形参仍持有这只眼睛，并负责删除它。
    void add_eye(std::unique_ptr<Shape> eye) {
        if (!eye) { throw std::invalid_argument{"eye"}; }
        eyes_.push_back(std::move(eye)); // 成功时移动所有者到容器，形参不再拥有眼睛。
    }

    // 接收管理新嘴部的 unique_ptr，替换时删除旧嘴部；空指针抛出 invalid_argument。
    void set_mouth(std::unique_ptr<Shape> mouth) {
        if (!mouth) { throw std::invalid_argument{"mouth"}; }
        mouth_ = std::move(mouth); // 移动后形参为空，成员持有新嘴部。
    }

    // 先把全部部件平移同样的距离，再改笑脸中心；位移和新坐标都不能超出 int 的范围。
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

    // 这里只让部件绕各自中心旋转，未计算眼睛和嘴部围绕笑脸中心的新位置。
    void rotate(int angle) override {
        for (auto& eye : eyes_) { eye->rotate(angle); }
        if (mouth_) { mouth_->rotate(angle); }
    }

    // 仅接受已有眼睛的下标，越界抛出 out_of_range。
    void wink(std::size_t index) {
        if (index >= eyes_.size()) { throw std::out_of_range{"eye index"}; }
        std::cout << "wink " << index << '\n';
    }

private:
    // 只调用原部件的虚函数读取中心并移动，不删除部件，Smiley 仍负责管理它。
    static void translate(Shape& shape, int dx, int dy) {
        const Point old = shape.center();
        shape.move({old.x + dx, old.y + dy});
    }

    std::vector<std::unique_ptr<Shape>> eyes_;
    // 嘴部可以为空；这个 unique_ptr 销毁时会删除嘴部，不用再手写 delete。
    std::unique_ptr<Shape> mouth_;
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
它的 while(cin) 检查和读取函数没有完整约定失败结果，进入循环前流正常，不代表下一次读取一定成功。

下面是简化工厂补充：只保留图形类别和半径，三角形只保存角度，
笑脸不解析眼睛与嘴部；旋转后绘制的输出用于验证分派。
它没有实现原书的三点三角形或完整笑脸输入格式。

继承可以统一使用方式，也可以复用代码，设计时要分清需要哪一种。

| 继承 | 收益 | 原书例子 |
|---|---|---|
| 接口继承 | 通过同一个基类接口操作不同派生对象 | `Container`、`Shape` |
| 实现继承 | 派生类直接使用基类已有的数据和函数代码 | `Smiley` 复用圆的构造和绘制 |

小型具体类通常直接创建、访问和复制。
多态对象常通过指针或引用使用，动态存储便于保存不同类型。
是否用动态分配，还要看谁负责删除，以及对象需要存活到什么时候。

原书 `read_shape()` 根据种类创建圆、三角形或笑脸。
调用者保存图形指针，再通过 `Shape` 接口统一调用 `draw` 和 `rotate`。
增加图形类型不要求修改这些通用操作。

原书返回裸指针，让调用者逐个 `delete`。
下面的工厂改为返回 `unique_ptr<Shape>`。
未读到种类且到达 EOF、没有 badbit 时工厂返回空指针；读取格式错误时抛出异常，流本身的异常也会交给调用者。

构造时先构造基类，再构造派生类。
析构函数主体则从最派生类开始，再处理成员与基类。
通过基类指针删除时，虚析构会执行实际派生类的清理，让它的成员资源也能释放。

文件、锁、输出流等资源同样需要这条析构链。
不要通过非虚析构的基类指针删除派生对象。

示例：[05_05_01_interface_inheritance_and_shape_factory.cpp](../examples/05_classes/05_05_01_interface_inheritance_and_shape_factory.cpp)。

```cpp
/*
文件：examples/05_classes/05_05_01_interface_inheritance_and_shape_factory.cpp
示例：图形接口继承、构造复用与拥有结果的工厂
作用：读取 circle、triangle 和 smiley，创建相应对象，再统一旋转、绘制，并在退出时删除全部图形。
知识点：
  - Shape 规定要有哪些操作，派生类提供实现，虚析构让基类指针也能正确删除对象。
  - Smiley 使用 Circle 的构造和绘制代码，不必再写一份圆的实现。
  - 工厂把释放责任交给返回的 unique_ptr，结束输入的空结果与错误异常分开处理。
背景与标准：
  对应《A Tour of C++》第三版 §5.5.1；书内第 65 页。
  教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++14。
*/

#include <cassert>

import std;

class Shape {
public:
    virtual void draw() const = 0;
    virtual void rotate(int angle) = 0;

    virtual ~Shape() = default;
};

// 成功构造后的半径为正；非正输入抛出 invalid_argument。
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
    // 直接使用 Circle 的构造函数及半径检查，这就是复用实现的继承。
    using Circle::Circle;

    void draw() const override { Circle::draw(); std::cout << "smiley\n"; }
};

class Triangle final : public Shape {
public:
    void draw() const override { std::cout << "triangle angle=" << angle_ << '\n'; }
    void rotate(int angle) override { angle_ += angle; }

private:
    int angle_ = 0;
};

// 成功后返回 unique_ptr，由调用者负责管理图形；读不到种类且 eof() 真、bad() 假时返回空指针。
// 未知种类、缺半径或半径无效都会抛出异常，流抛出的异常也交给调用者。
std::unique_ptr<Shape> read_shape(std::istream& input) {
    std::string kind;
    if (!(input >> kind)) {
        if (input.eof() && !input.bad()) { return {}; }
        throw std::runtime_error{"shape input"};
    }

    // 把管理派生对象的 unique_ptr 转成管理 Shape 的 unique_ptr，仍由它负责删除对象。
    if (kind == "triangle") { return std::make_unique<Triangle>(); }

    // 非 triangle 分支都先读取半径；未知种类的错误也可能先表现为半径输入失败。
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

来源：书内第 67 页；PDF 第 80 页。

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

Shape 接口里不一定有 Smiley 的 wink，代码有时需要先确认原对象是不是笑脸。
可以用 `dynamic_cast` 做运行期检查，再取得派生类指针或引用。
这种下行检查要求基类有虚函数，继承关系也要满足访问条件。

| 转换目标 | 失败行为 | 适用情形 |
|---|---|---|
| 指针 | 返回 `nullptr` | 另一种类型是正常分支 |
| 引用 | 抛 `std::bad_cast` | 类型不匹配应视为错误 |

转换成某个派生类指针时，原对象可以是该类型，也可以是它更下层的派生类型，具体仍按 dynamic_cast 规则检查。
指针形式能接受空指针并返回空；要用 *指针 转成引用时，必须先保证原指针指向仍然存活的对象。

如果专用行为能合理放入基类接口，应优先用虚函数。
少写到处判断具体类型的分支，代码就不必总跟着所有派生类型一起改。
不过，对象经过只接受基类接口的系统后，有时仍需要恢复其类型。

这类操作也常称为“是否属于某种类型”的检查。
下面展示笑脸的 `wink()`、正常失败分支和异常失败分支。

示例：[05_05_02_dynamic_cast_pointer_and_reference_failures.cpp](../examples/05_classes/05_05_02_dynamic_cast_pointer_and_reference_failures.cpp)。

```cpp
/*
文件：examples/05_classes/05_05_02_dynamic_cast_pointer_and_reference_failures.cpp
示例：运行期下行转换的指针与引用失败形式
作用：先把 Shape 指针转换成 Smiley 并调用 wink()，再让它指向普通 Circle，比较指针和引用转换失败的结果。
知识点：
  - dynamic_cast 检查对象的实际类型，本例的虚析构让 Shape 支持运行期检查。
  - 指针转换失败返回 nullptr，引用转换失败抛出 bad_cast。
  - 转换只是换一种类型访问原对象，不复制对象，也不改变谁负责释放。
背景与标准：
  对应《A Tour of C++》第三版 §5.5.2；书内第 67 页。
  教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11。
*/

#include <cassert>

import std;

// Shape 有虚析构，运行时可以检查实际派生类型，也能通过 Shape 指针正确删除对象。
class Shape { public: virtual ~Shape() = default; };

class Circle : public Shape {};

class Smiley final : public Circle {
public:
    void wink() const { std::cout << "wink\n"; }
};

int main() {
    Smiley smiley;
    Circle circle;
    Shape* shape = &smiley; // 指针只是指向原对象，不负责删除它，使用期间对象必须还在。

    // shape 指向的实际对象是 Smiley，所以运行时转换检查通过。
    auto* face = dynamic_cast<Smiley*>(shape);

    assert(face != nullptr);

    if (face) { face->wink(); }
    shape = &circle;
    const bool normal_alternative = dynamic_cast<Smiley*>(shape) == nullptr;

    assert(normal_alternative);

    std::cout << "pointer mismatch=" << std::boolalpha << normal_alternative << '\n';

    bool rejected = false;

    // shape 现在指向普通 Circle；引用不能返回空值，转换失败会抛出异常。
    try { (void)dynamic_cast<Smiley&>(*shape); }
    catch (const std::bad_cast&) { rejected = true; }

    assert(rejected); // 需要把类型不匹配视为错误时，可以用引用转换报告失败。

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
遗失释放机会的资源会一直占着，程序长期运行后可能耗尽资源、变慢或崩溃。
内存之外的资源也有这个问题。

原书笑脸示例有三种遗漏风险。

| 位置 | 可能遗漏 |
|---|---|
| `Smiley` 实现 | 未删除嘴部或眼睛 |
| `read_shape()` 调用者 | 未删除返回对象 |
| 图形指针容器所有者 | 只删除容器，没有删除所指对象 |

一个对象只由一处负责删除时，优先用 unique_ptr，而不是仅靠裸指针和注释约定。
new 后提前 return 或抛出异常，可能跳过后面的 delete。
unique_ptr 自己析构时会删除目标，离开作用域的各种路径都能清理。

眼睛可以保存在 `vector<unique_ptr<Shape>>` 中。
嘴部和工厂返回值则可以使用 `unique_ptr<Shape>`。
成员自动析构后，笑脸无需再手写删除代码。

容器移动 unique_ptr 时，只是换一个指针负责删除，图形对象本身没有复制。
通用绘制函数可以接受智能指针容器。
第 7 章再用泛型函数减少类似 `_all()` 操作的重复。

只有一个管理者负责删除时用 `unique_ptr`；多个管理者共同决定何时删除时才考虑 `shared_ptr`。
`shared_ptr` 能安全管理引用计数，不代表多个线程就能不加同步地修改同一个目标对象。
下面展示异常展开时，容器和局部所有者如何释放对象。

示例：[05_05_03_unique_ownership_during_exception_unwinding.cpp](../examples/05_classes/05_05_03_unique_ownership_during_exception_unwinding.cpp)。

```cpp
/*
文件：examples/05_classes/05_05_03_unique_ownership_during_exception_unwinding.cpp
示例：异常展开时的唯一所有权与存活计数
作用：分别用局部 unique_ptr 和容器中的 unique_ptr 创建两个 Circle，抛出异常后确认存活数从 2 降为 0。
知识点：
  - 每个 unique_ptr 负责删除一个对象，vector 负责销毁其中的 unique_ptr。
  - 虚析构让基类指针删除实际派生对象，同时减少共同计数器。
  - 异常退出时局部对象按创建的逆序析构，计数器必须比所有图形存活更久。
背景与标准：
  对应《A Tour of C++》第三版 §5.5.3；书内第 67 页。
  教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++14。
*/

#include <cassert>

import std;

class Shape {
public:
    // 使用调用者的计数器，创建时加一、销毁时减一；计数器必须比图形存活更久。
    explicit Shape(int& live) : live_{live} { ++live_; }

    Shape(const Shape&) = delete;
    Shape& operator=(const Shape&) = delete;

    virtual ~Shape() { --live_; }

private:
    // 使用 main 中的计数器，不负责释放它；所有图形销毁后计数器仍在。
    int& live_;
};

class Circle final : public Shape { public: using Shape::Shape; };

int main() {
    int live = 0;
    try {
        auto local = std::make_unique<Circle>(live);

        // shapes 比 local 后构造，异常退出时先销毁容器内图形，再销毁 local 中的图形。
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
| 1 | 让类型和函数名直接说明代码要做什么。 | §5.1；P.1 |
| 2 | 适用时优先选具体类，而非复杂层次或裸数据结构。 | §5.2；C.10 |
| 3 | 距离、复数等直接作为值使用的概念，用具体类表达。 | §5.2 |
| 4 | 性能关键部分优先考虑具体类。 | §5.2 |
| 5 | 用构造函数完成对象初始化。 | §5.2.1、§6.1.1；C.40、C.41 |
| 6 | 需要直接读写类内部数据的函数才优先设为成员。 | §5.2.1；C.4 |
| 7 | 重载运算符仍按通常含义工作，例如 + 表示相加。 | §5.2.1；C.160 |
| 8 | 左右操作数应受到同样对待的运算符，用非成员函数实现。 | §5.2.1；C.161 |
| 9 | 不改变对象状态的成员函数声明为 `const`。 | §5.2.1 |
| 10 | 构造函数申请的资源应由析构函数负责释放。 | §5.2.2；C.20 |
| 11 | 避免裸 `new` 和裸 `delete`。 | §5.2.2；R.11 |
| 12 | 让资源管理对象在创建时取得资源，销毁时释放资源，即 RAII。 | §5.2.2；R.1 |
| 13 | 容器应提供适用的列表构造函数。 | §5.2.3；C.103 |
| 14 | 调用者只需知道操作、不应依赖内部数据结构时，使用抽象类。 | §5.3；C.122 |
| 15 | 通过指针或引用访问多态对象。 | §5.3 |
| 16 | 纯接口没有数据要设置，通常不必另写构造函数。 | §5.3；C.126 |
| 17 | 类型本来就有圆是图形这样的关系时，再用类层次。 | §5.5 |
| 18 | 有虚函数的类应提供虚析构函数。 | §5.5；C.127 |
| 19 | 覆盖基类虚函数时写 override，让编译器检查签名。 | §5.3；C.128 |
| 20 | 分清是共用一组操作接口，还是复用基类已有代码。 | §5.5.1；C.129 |
| 21 | 确实需要从基类接口找回具体类型时，使用 dynamic_cast 检查。 | §5.5.2；C.146 |
| 22 | 类型不匹配属于失败时，转换到引用。 | §5.5.2；C.147 |
| 23 | 类型不匹配属于正常分支时，转换到指针。 | §5.5.2；C.148 |
| 24 | 用 `unique_ptr` 或 `shared_ptr` 防止遗漏删除。 | §5.5.3；C.149 |

第 10 条的清理可以由 `vector`、`unique_ptr` 等成员的析构完成，不必每个外层类都手写析构。
第 18 条适用于通过基类接口删除对象的设计，应使用公开的虚析构函数。
也可以把非虚析构设为 protected，让外部不能通过基类指针删除对象，这是另一种合法设计。

下面复制一个 Distance 值，再用 Display 接口调用 MeterDisplay。
距离副本自己保存米数，unique_ptr 负责删除显示对象，引用只负责访问。

示例：[05_06_concrete_values_and_polymorphic_owners.cpp](../examples/05_classes/05_06_concrete_values_and_polymorphic_owners.cpp)。

```cpp
/*
文件：examples/05_classes/05_06_concrete_values_and_polymorphic_owners.cpp
示例：可复制的具体值与借用的多态接口
作用：复制 42 米的 Distance，用 unique_ptr 管理 MeterDisplay，再通过 Display 引用显示这个距离副本。
知识点：
  - 复制 Distance 会复制整数成员，两个距离对象各自保存数据。
  - Display 只规定显示接口，MeterDisplay 实现它，引用仍访问这个派生对象。
  - unique_ptr 负责删除显示对象，引用不负责释放，使用时显示对象必须还在。
背景与标准：
  对应《A Tour of C++》第三版 §5.6；书内第 69 页。
  教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++14。
*/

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
    // 调用时只读传入的距离，不保存它的地址，也不负责释放它。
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
    const Display& interface = *display; // 引用只访问原显示对象，display 仍负责删除它。

    assert(copy.meters() == distance.meters());

    // 这里会调用 MeterDisplay::show；显示对象和距离副本都还在，可以安全读取。
    interface.show(copy);
}
```

实际输出：

```text
42 meters
```

相关章节：[第 6 章：基本操作](06-essential-operations.md)。
