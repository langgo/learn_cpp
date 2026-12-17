# 第 2 章 用户自定义类型（User-Defined Types）

| 项目 | 说明 |
|---|---|
| 原书 | *A Tour of C++*, 3rd Edition，Bjarne Stroustrup |
| 来源 | 原书第 21–28 页；PDF 第 34–41 页 |
| 标准背景 | 2022 年出版，以 C++20 为主，并介绍部分预期的 C++23 内容 |
| 本教程 | 以 C++23 验证；各示例标明最低所需标准 |

本章保留原书的 `import std;` 入口。
标准库模块按 C++23 编译；`assert` 等宏仍需对应头文件。
头文件兼容构建单独启用，见附录 A.3 和项目 README。

原书题辞：“Don’t Panic!”—— Douglas Adams。

## 2.1 引言（Introduction）

来源：原书第 21–22 页；PDF 第 34–35 页。

在基础类型上加 `const`、指针或引用等声明，可以得到不同的内置类型。
这些类型靠近硬件，适合直接计算和访问内存。
程序还需要表达距离、票据、容器等具体含义，单靠整数和指针不够。

程序员可以定义新类型，决定它保存什么数据、允许哪些操作。
这样的类型叫用户定义类型（user-defined type），主要包括类和枚举。
一个类既能保存整数等内置类型，也能保存其他用户定义类型。

类型把相关数据和操作放在一起，调用者更容易用对。
设计得当时，它可以接近甚至超过直接操作底层数据的效率。
只是给整数包一层类，并不会自动得到这些好处。

本章先说明怎样定义简单的类和枚举。
第 4–8 章再介绍怎样用这些类型组织程序、管理资源和处理错误。

第 9–17 章介绍标准库中的各种类型，展示这些写法的实际用途。
标准库中的许多类也是用用户定义类型的方式写出来的。

下面把距离定义为独立类型，限制它与普通整数无意混用。
这个类型仍使用整数存储数据，并通过整数加法完成计算。

示例：[02_01_user_defined_distance_type.cpp](../examples/02_user_defined_types/02_01_user_defined_distance_type.cpp)。
本运行补充使用 C++23 标准库模块；不含模块导入时的最低标准为 C++11。

```cpp
/*
文件：examples/02_user_defined_types/02_01_user_defined_distance_type.cpp
示例：距离值类型与受控整数转换
作用：把 12 米和 8 米分别存进 Distance，相加后得到一个 20 米的距离对象。
知识点：
  - Distance 用整数保存米数，调用者通过 metres() 读取，不能直接修改私有成员。
  - explicit 阻止整数自动转成 Distance；要显式创建对象，例如 Distance{12} 或 Distance(12)。
  - 加法返回新对象，不修改输入；constexpr 允许符合条件的调用在编译时计算。
背景与标准：
  对应《A Tour of C++》第 3 版 §2.1，原书第 21–22 页。
  教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11；教学重点见本节文档。
*/

#include <cassert>

import std;

class Distance {
public:
    // 构造函数标成 explicit，整数不会自动转成 Distance；创建对象要写 Distance{12} 或 Distance(12)。
    explicit constexpr Distance(int metres) : metres_{metres} {}

    constexpr int metres() const { return metres_; }

private:
    int metres_;
};

// 返回一个新的距离对象，不改输入；米数相加不能超出 int 的范围。
constexpr Distance operator+(Distance left, Distance right)
{
    // 先读出两个米数，再用和值创建 Distance。
    return Distance{left.metres() + right.metres()};
}

int main()
{
    const Distance first{12};
    const Distance second{8};
    const Distance total{first + second};

    assert(total.metres() == 20);

    std::cout << "distance = " << total.metres() << " m\n";
}
```

实际输出：

```text
distance = 20 m
```

## 2.2 结构体（Structures）

来源：原书第 22–23 页；PDF 第 35–36 页。

原书先把指针和长度公开给使用者，也没有在声明成员时设置初值：

```cpp
struct Vector {
    double* elem;
    int sz;
};

void vector_init(Vector& v, int s)
{
    v.elem = new double[s];
    v.sz = s;
}
```

```cpp
// 资源泄漏：原片段未释放 v.elem；输入失败还可能留下未赋值元素。
// 片段：已 import std; 并引入 std 名字；Vector、vector_init 如上。
// 仅核对结构，不执行不完整输入或泄漏路径。
double read_and_sum(int s)
{
    Vector v;
    vector_init(v, s);
    for (int i = 0; i != s; ++i)
        cin >> v.elem[i];
    double sum = 0;
    for (int i = 0; i != s; ++i)
        sum += v.elem[i];
    return sum;
}
```

原书在一个函数中对比对象、引用和指针访问成员的三种写法：

```cpp
// 片段：Vector 已定义，pv 需指向有效 Vector。
void f(Vector v, Vector& rv, Vector* pv)
{
    int i1 = v.sz;
    int i2 = rv.sz;
    int i3 = pv->sz;
}
```

下面的补充程序设置初值并检查输入，读取成功或抛出异常都会执行 `delete[]`。

先用 `struct` 把相关数据放在一起。
原书的 `Vector` 用 `elem` 保存数组地址，用 `sz` 保存元素数。
只写 `Vector v;` 不会创建数组，也不会自动让 `elem` 指向有效数据。

`vector_init(Vector&, int)` 创建数组，把地址和长度写进原结构体。
参数是非 `const` 引用，所以函数修改的是调用者的 `Vector`，不是副本。

`new` 创建动态对象，这块存储通常叫自由存储区（free store）或堆。
离开创建它的代码块不会自动删除它，负责管理它的代码还要执行匹配的 `delete`。

原书 `read_and_sum(s)` 先创建数组，再读入 `s` 个值求和。
原注释称“整数”，但数组实际保存 `double`。
原例要求 `s>0`；补充程序检查这个条件，并使用固定字符串作为输入。

原文此处尚未释放数组，后续 §5.2.2 才介绍析构函数。
本例在正常返回及输入失败时都匹配 `delete[]`。

本例用尾部 `{}` 把数组元素初始化为零，这种初始化叫值初始化。
读取失败后也不会留下未初始化的元素；下一节再让对象自动管理数组。

| 访问形式 | 意义 |
|---|---|
| `value.sz` | 通过对象名字访问成员 |
| `reference.sz` | 通过引用访问成员 |
| `pointer->sz` | 沿指针读取成员，指针必须指向仍然存活的 Vector |

成员公开后，调用者可以直接改地址和长度，也必须自己保证两者匹配。
这个 `Vector` 只用于教学，没有标准库 `vector` 的完整能力。
第 12 章介绍标准容器，实际应用优先使用它，不必从头重写。

原书借容器说明类的写法，以及标准库容器怎样使用。
教学类型用首字母大写，标准库类型通常用小写。
这里保留 `Vector` 与 `std::vector` 的区别。

示例：[02_02_struct_vector_initialization_and_member_access.cpp](../examples/02_user_defined_types/02_02_struct_vector_initialization_and_member_access.cpp)。
本运行补充使用 C++23 标准库模块；不含模块导入时的最低标准为 C++11。

```cpp
/*
文件：examples/02_user_defined_types/02_02_struct_vector_initialization_and_member_access.cpp
示例：公开结构体、成员访问与手工数组管理
作用：读取三个 double 并求和，比较对象、引用和指针如何访问同一成员，再检查输入不足的情况。
知识点：
  - struct 的成员默认公开，使用者要让指针和数组长度保持一致。
  - 引用和指针都使用原对象，不负责释放；使用它们时原对象必须还在。
  - new[] 创建的数组要用 delete[] 释放，读取成功和抛出异常时都不能漏掉。
背景与标准：
  对应《A Tour of C++》第 3 版 §2.2，原书第 22–23 页。
  教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11；教学重点见本节文档。
*/

#include <cassert>

import std;

// 结构体公开数组地址和长度，不会自动释放数组；使用者要负责 delete[]。
struct Vector {
    double* elem{};
    int sz{};
};

// 要求 size > 0 且 value.elem == nullptr，避免覆盖原有数组；原 sz 不参与检查。
// 成功后 value 指向全为零的新数组，由使用者负责释放；失败时 value 不变。
void vector_init(Vector& value, int size)
{
    if (size <= 0 || value.elem != nullptr) {
        throw std::invalid_argument{"invalid initialization"};
    }

    // new 后面的 {} 把所有 double 设为零；结构体销毁不会自动删除这个数组。
    value.elem = new double[static_cast<unsigned>(size)]{};
    value.sz = size;
}

// 从 input 读 size 个 double 并返回和；size 要大于零，读不够就抛出异常。
// 正常返回或抛出异常都会释放数组，但不会把已经读过的输入退回去。
double read_and_sum(std::istream& input, int size)
{
    Vector value{};
    vector_init(value, size);

    // reference 和 pointer 都访问原 value，不创建新数组，也不负责释放。
    Vector& reference{value};
    Vector* pointer{&value};

    assert(value.sz == reference.sz && reference.sz == pointer->sz);

    double total{0};
    try {
        for (int index{0}; index != value.sz; ++index) {
            if (!(input >> value.elem[index])) {
                throw std::runtime_error{"missing input"};
            }
        }
    } catch (...) {
        // 读取失败后先删除数组，再继续抛出异常；流自身抛异常也走这里。
        delete[] value.elem;
        throw;
    }

    for (int index{0}; index != value.sz; ++index) { total += value.elem[index]; }

    // 求和成功也要删除数组，这个 Vector 没有析构函数替使用者做这件事。
    delete[] value.elem;
    return total;
}

int main()
{
    std::istringstream input{"1.5 2.5 3"};
    const double total{read_and_sum(input, 3)};

    assert(total > 6.9 && total < 7.1);

    std::cout << "struct sum = " << total << '\n';

    std::istringstream incomplete{"1"};
    try {
        const double unexpected{read_and_sum(incomplete, 2)};
        std::cout << unexpected << '\n';
        return 1;
    } catch (const std::runtime_error&) {
        std::cout << "incomplete input rejected\n";
    }
}
```

实际输出：

```text
struct sum = 7
incomplete input rejected
```

## 2.3 类（Classes）

来源：原书第 23–25 页；PDF 第 36–38 页。

原书这时仍用裸指针保存数组地址，还没有加入释放数组的代码：

```cpp
// 片段：元素数必须有效；这版尚无析构函数，不用于实际拥有数组的运行对象。
class Vector {
public:
    Vector(int s) : elem{new double[s]}, sz{s} {}
    double& operator[](int i) { return elem[i]; }
    int size() { return sz; }
private:
    double* elem;
    int sz;
};
```

```cpp
// 资源泄漏：依赖上面尚无析构函数的 Vector；只核对原接口，不运行。
// 片段：已 import std; 并引入 std 名字；s 个输入均须读取成功。
double read_and_sum(int s)
{
    Vector v(s);
    for (int i = 0; i != v.size(); ++i)
        cin >> v[i];
    double sum = 0;
    for (int i = 0; i != v.size(); ++i)
        sum += v[i];
    return sum;
}
```

下面的补充程序用 `unique_ptr<double[]>` 管数组，并检查长度、输入和下标。
unique_ptr 负责删除数组，程序才能安全运行；原书怎样从裸指针写到析构函数，仍看上面的片段和 §5.2.2。

如果指针和长度都公开，调用者可能只改其中一个，让对象变得无效。
类（class）可以把这些成员藏起来，只允许调用者执行规定好的操作。
调用者能用的部分叫公开接口，类内部完成这些操作的代码和数据叫实现。

调用者不必了解内部数组怎样分配，也不容易把地址和长度改错。
类成员可以是数据、函数或类型。
`public` 成员允许外部使用，`private` 成员不能从外部直接访问，内部实现以后也更容易替换。

访问说明符可以按任意顺序出现。
通常先列调用者能用的函数，再列私有数据；也可以按讲解需要反过来。
原例的公开接口包括构造函数、`operator[]()` 和 `size()`。

```text
Vector 对象（固定大小）
  elem ──> [0] [1] [2] [3] [4] [5]（动态数组）
  sz = 6
```

`Vector` 自身只保存数组地址和长度，真正的元素在另一块内存里。
两个 `Vector` 可以有不同数量的元素，但它们自身仍占相同大小的存储。

支持重新分配的类型还能改变长度，见 §5.2.3。
对象自身大小固定，所管理的数据数量可以变化，这是容器常用的做法。

构造函数与类同名，无返回类型，创建对象时执行。
`Vector v(6)` 要求用整数构造六元素对象。

有了构造函数，就不必让调用者另外记得调用 `vector_init`。
创建对象时会执行构造函数，但数组和长度能否设置正确，仍取决于函数怎样写。

冒号后的 `:elem{new double[s]}, sz{s}` 直接给成员设置初值，叫成员初始化列表。
执行顺序按成员在类中的声明顺序，而不是冒号后列出的顺序。

`operator[]` 返回 `double&`，既能读取也能赋值。
`size()` 让用户查询长度，无需访问私有成员。

`read_and_sum` 因而可通过 `v[i]` 与 `v.size()` 完成工作。
原文的错误处理留待第 4 章，资源释放留待 §5.2.2。
本例提前用 `unique_ptr<double[]>` 管理数组，避免泄漏。

本例检查长度、输入及下标，并暂时禁止复制和移动 `Vector`；这些是教程的安全补充。
暂时禁止复制和移动，是因为还没有设计数组要复制给谁、谁负责释放等规则。
第 6 章再给出正确的复制和移动操作。

`struct` 与 `class` 都是类类型，可有构造和成员函数。
`struct` 默认公开成员及基类，`class` 默认私有。

除此之外，两者定义数据和成员函数的规则相同。
本机 `sizeof(Vector)` 的数值只说明当前实现的大小，不代表所有编译器都相同。

示例：[02_03_class_vector_interface_and_raii.cpp](../examples/02_user_defined_types/02_03_class_vector_interface_and_raii.cpp)。
本运行补充使用 C++23 标准库模块；不含模块导入时的最低标准为 C++14。

```cpp
/*
文件：examples/02_user_defined_types/02_03_class_vector_interface_and_raii.cpp
示例：封装数组所有权的 Vector 类
作用：创建长度为 2 和 6 的 Vector，读写元素并从输入求和，访问不存在的元素时抛出异常。
知识点：
  - 构造函数先检查长度大于零，再创建数组并记下长度。
  - unique_ptr<double[]> 负责释放数组，正常退出或抛出异常时都会清理。
  - 下标函数返回原元素的引用，可以用来赋值；本例不允许复制或移动 Vector。
背景与标准：
  对应《A Tour of C++》第 3 版 §2.3，原书第 23–25 页。
  教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++14；教学重点见本节文档。
*/

#include <cassert>

import std;

// Vector 负责管理正长度数组；本章不允许复制和移动，避免多个对象误管同一数组。
class Vector {
public:
    // checked_size 先检查长度；通过后才分配数组，并让 sz_ 记录同一长度。
    explicit Vector(int size)
        : elem_{std::make_unique<double[]>(checked_size(size))}
        , sz_{size} {}

    Vector(const Vector&) = delete;
    Vector& operator=(const Vector&) = delete;

    Vector(Vector&&) = delete;
    Vector& operator=(Vector&&) = delete;

    // 返回原元素的引用，可以赋值；越界抛出 out_of_range，使用引用时 Vector 必须还在。
    double& operator[](int index)
    {
        if (index < 0 || index >= sz_) { throw std::out_of_range{"Vector index"}; }

        return elem_[static_cast<std::size_t>(index)];
    }

    int size() const { return sz_; }

private:
    // 长度不大于零就抛出异常，通过检查后转成数组分配需要的无符号数。
    static std::size_t checked_size(int size)
    {
        if (size <= 0) { throw std::invalid_argument{"positive size required"}; }
        return static_cast<std::size_t>(size);
    }

    // 这个 unique_ptr 析构时会 delete[] 数组，读取输入抛出异常也不会漏掉。
    std::unique_ptr<double[]> elem_;
    int sz_;
};

// 读取 size 个元素并求和；size 要大于零，输入失败时局部 Vector 会释放数组。
double read_and_sum(std::istream& input, int size)
{
    Vector value(size);
    for (int index{0}; index != value.size(); ++index) {
        if (!(input >> value[index])) { throw std::runtime_error{"missing input"}; }
    }

    double total{0};
    for (int index{0}; index != value.size(); ++index) { total += value[index]; }
    return total;
}

int main()
{
    Vector small(2);
    Vector large(6);
    small[0] = 10;
    const int size{small.size()};

    assert(size == 2 && large.size() == 6);

    std::istringstream input{"1 2 3"};
    const double total{read_and_sum(input, 3)};

    // sizeof(Vector) 包括对象自身的成员和可能的填充字节，不包括另外分配的 double 数组。
    std::cout << "sizes = " << size << ',' << large.size()
              << ", object bytes = " << sizeof(Vector) << '\n';
    std::cout << "element = " << small[0] << ", class sum = " << total << '\n';

    try {
        small[2] = 99;
        return 1;
    } catch (const std::out_of_range&) {
        std::cout << "index rejected\n";
    }
}
```

实际输出：

```text
sizes = 2,6, object bytes = 16
element = 10, class sum = 6
index rejected
```

编译器可以给 Vector 不同的对象大小；改变数组长度不会改变 sizeof(Vector)。

## 2.4 枚举（Enumerations）

来源：原书第 25–27 页；PDF 第 38–40 页。

原书类型名是 `Traffic_light`；运行程序采用项目命名 `TrafficLight`。
原书分别给出限定枚举项和 `using enum` 两种递增实现：

```cpp
enum class Color { red, blue, green };
enum class Traffic_light { green, yellow, red };

Traffic_light& operator++(Traffic_light& t)
{
    switch (t) {
    case Traffic_light::green: return t = Traffic_light::yellow;
    case Traffic_light::yellow: return t = Traffic_light::red;
    case Traffic_light::red: return t = Traffic_light::green;
    }
    // 原书在这里没有返回或抛出；补齐未命名枚举值的失败路径。
    throw std::invalid_argument{"unnamed traffic light"};
}
```

依赖 `import std;` 或 `<stdexcept>`。
第二种在函数中写 `using enum Traffic_light;`，case 后就能直接写 `green`、`yellow`、`red`。
`auto signal = Traffic_light::red; Traffic_light next = ++signal;` 得到绿色。
补齐失败路径，是因为 `Traffic_light{9}` 是合法的 C++17 直接列表初始化，
原书无返回路径时对它递增会落出非 `void` 函数。

枚举让代码用 `red`、`green` 这样的名字表示一组值，而不必记住对应数字。
这种类型叫枚举（enumeration），能减少把无关数字混在一起的错误。

`enum class Color { red, blue, green };` 定义独立类型。
`TrafficLight` 也能拥有自己的 `red`，两者不会混淆。
枚举项属于各自作用域，使用 `Color::red` 明确限定。

`enum class`（C++11）的值带着自己的类型，项名也归这个类型管理。
不同枚举不能自动互换，枚举值也不能自动变成整数，这就是强类型和作用域的含义。

| 表达式 | 结果 |
|---|---|
| `Color x1 = red;` | 名字未引入时编译错误 |
| `Color y2 = TrafficLight::red;` | 类型不匹配 |
| `Color z3 = Color::red;` | 合法 |
| `auto x4 = Color::red;` | 推导为 `Color` |
| `int i = Color::red;` | 无隐式整数转换 |
| `Color c = 2;` | 无隐式枚举转换 |

作用域枚举的默认底层类型是 `int`。
C++17 起可以用花括号直接传入整数，但目标类型必须装得下这个值，不能窄化。

`Color x = Color{5};` 与 `Color y{6};` 都会保存没有对应项名的值。
显式转换可用 `static_cast<int>(Color::red)`。
能构造未命名值，不代表该值符合业务要求。

枚举默认具有初始化、赋值及比较操作。
加法或递增等操作需要自行定义，见 §6.4。
原例定义了交通灯的循环顺序：绿 → 黄 → 红 → 绿。

C++20 的 `using enum TrafficLight;` 在作用域中引入枚举项。
这样可以少写枚举类型名，但不同枚举仍不能自动互换，也不会自动变成整数。
本例也处理未命名值，避免函数在这条路径上缺少返回值。

旧式普通枚举 `enum PlainColor { red, green, blue };`
把枚举项引入枚举所在作用域，并能隐式转换为整数。

没有显式初值时，首项为 `0`，其后依次递增。
所以普通枚举的 `green` 转换为 `1`。
这种形式在 C 和早期 C++ 就存在，历史代码仍常见。

上述编译错误均已验证；本例也会拒绝不符合业务要求的值。

示例：[02_04_scoped_enums_and_using_enum.cpp](../examples/02_user_defined_types/02_04_scoped_enums_and_using_enum.cpp)。
本运行补充使用 C++23 标准库模块；不含模块导入时的最低标准为 C++20。

```cpp
/*
文件：examples/02_user_defined_types/02_04_scoped_enums_and_using_enum.cpp
示例：作用域枚举、循环状态转换与未命名值
作用：让交通灯按红、绿、黄循环切换，比较两类枚举的整数转换，并拒绝没有项名的交通灯值。
知识点：
  - enum class 的项名属于自己的类型，不能自动变成整数。
  - using enum 让当前函数可以直接写项名，switch 决定下一个状态。
  - 枚举可以含没有项名的值；语言允许创建它，不代表交通灯操作接受它。
背景与标准：
  对应《A Tour of C++》第 3 版 §2.4，原书第 25–27 页。
  教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20；教学重点见本节文档。
*/

#include <cassert>

import std;

enum class Color { red, blue, green };

enum class TrafficLight { green, yellow, red };

// 改成下一个交通灯状态并返回原变量的引用；没有对应项名时抛出异常，变量不变。
TrafficLight& operator++(TrafficLight& light)
{
    // using enum 让这里能直接写 green 等项名，TrafficLight 仍不能自动转成整数。
    using enum TrafficLight;
    switch (light) {
    case green: return light = yellow;
    case yellow: return light = red;
    case red: return light = green;
    }

    // 用整数可以构造出没有项名的枚举值，这里选择抛出异常来拒绝它。
    throw std::invalid_argument{"unnamed traffic light"};
}

int main()
{
    const Color color{Color::red};

    // 直接用花括号，以可接受范围内的整数初始化；5 没有项名，但语言允许保存这个值。
    const Color unnamed{5};
    auto signal = TrafficLight::red;

    // ++signal 先改 signal 再返回它的引用，这里把改后的值复制给 next。
    const TrafficLight next{++signal};

    assert(next == TrafficLight::green && signal == next);

    enum PlainColor { red, green, blue };
    const int old_style{green};

    std::cout << "scoped red = " << static_cast<int>(color)
              << ", unnamed = " << static_cast<int>(unnamed) << '\n';
    std::cout << "next light = " << static_cast<int>(next)
              << ", plain green = " << old_style << '\n';

    auto invalid = TrafficLight{9};
    try {
        ++invalid;
        return 1;
    } catch (const std::invalid_argument&) {
        std::cout << "unnamed light rejected\n";
    }
}
```

实际输出：

```text
scoped red = 0, unnamed = 5
next light = 0, plain green = 1
unnamed light rejected
```

## 2.5 联合体（Unions）

来源：原书第 27–28 页；PDF 第 40–41 页。

原书依次展示三种保存 Entry 数据的方式；下列定义要放在不同作用域，不能同名重复定义。
`Node` 需由符号表环境声明，标准类型来自 `import std;`：

```cpp
// 原表示：两个字段分别占用空间，只使用标签选择的那个。
enum class Type { ptr, num };
struct Node;
struct Entry {
    std::string name;
    Type t;
    Node* p;
    int i;
};
```

```cpp
// 片段：Type、Node 已声明；共享空间，标签仍需由程序维护。
union Value { Node* p; int i; };
struct Entry {
    std::string name;
    Type t;
    Value v;
};

void f(Entry* pe)
{
    if (pe->t == Type::num)
        std::cout << pe->v.i;
}
```

```cpp
// 片段：Node 已声明；标准库 variant 管理活动备选类型。
struct Entry {
    std::string name;
    std::variant<Node*, int> v;
};

void f(Entry* pe)
{
    if (std::holds_alternative<int>(pe->v))
        std::cout << std::get<int>(pe->v);
}
```

两个 `f` 函数都要求 `pe` 指向仍然存活的 `Entry`；union 版本还要求标签对应当前保存的成员。
最初分开字段的版本读取 `pe->i`。
下面补充封装 `TaggedValue`、切换 variant 和检查错误备选类型。

union 的普通数据成员使用同一块内存，所以不能像 struct 那样同时保存所有成员的值。
当前正在保存的成员叫活动成员，同一时刻通常只有一个。

union 至少要放得下最大的成员，编译器还可能为对齐多留一些字节。
原书“只占最大成员大小”概括了节省空间的效果，不是精确的字节数公式。

符号表项 `Entry` 保存名字，并存储 `Node*` 或 `int`。
若在结构体中同时放入两个字段，会为两者都分配空间。

改用 `union Value { Node* p; int i; };` 可共享空间。
表项很多、需要节省内存时，共用这块空间可能有价值。

```text
分开字段: Entry { name, tag, [Node*], [int] }
共享字段: Entry { name, tag, [Node* 或 int] }
                           同一存储位置
```

union 不会自己记住当前保存的是指针还是整数，程序要另外记录。
原例用 Type::ptr 和 Type::num 记录这件事，这个记录叫标签（tag/discriminant）。

读取 `v.i` 前检查标签是否为数值类型。
如果标签写着整数，数据却是指针，读取就会出错；类应把标签和数据一起管理。

| 边界 | 规则 |
|---|---|
| 活动成员 | 通常只能读取当前已创建、尚未销毁的那个成员 |
| 读取非活动成员 | 不能靠换个成员名读取同一块内存来通用地转换类型 |
| 平凡成员切换 | 本例的整数和指针不需要额外构造或析构；对成员赋值可按特定规则开始其生命周期 |
| 非平凡成员 | 有构造或析构等要求的成员要单独处理，不能照搬整数的切换写法 |
| 例外规则 | 例如，两个标准布局结构体开头的共同初始序列允许特定访问，仍需满足标准的详细条件 |

实际程序常需要在几种值中选一种保存，但不宜每次都手写 union 和标签检查。
标准库 `std::variant`（C++17）会记住当前保存的是哪一种类型。
`variant<Node*,int>` 可以保存两种值中的一种，见 §15.4.1。

`holds_alternative<int>(v)` 判断是否保存整数。
`get<int>(v)` 取得整数；类型不匹配时抛出 `bad_variant_access`。

`get_if<int>(&v)` 在类型不匹配时返回空指针，适合显式检查。
`visit` 根据活动类型执行操作，后续章节进一步说明。

variant 还会在切换类型时正确创建和销毁需要构造、析构的对象。
某些构造或赋值抛出异常后，它可能不再保存任何值，使用前要检查这种状态。
保存 Node* 不会让 variant 自动删除 Node；这个指针只访问原对象，使用时 Node 必须还在。

本例先让 TaggedValue 管好整数、指针和标签，再用标准 variant 完成同类操作。
打印的字节数只对应本机实现；程序不读取未处于活动状态的成员。

示例：[02_05_tagged_union_and_variant_access.cpp](../examples/02_user_defined_types/02_05_tagged_union_and_variant_access.cpp)。
本运行补充使用 C++23 标准库模块；不含模块导入时的最低标准为 C++17。

```cpp
/*
文件：examples/02_user_defined_types/02_05_tagged_union_and_variant_access.cpp
示例：带标签联合体与 variant 活动类型访问
作用：分别保存整数和 Node 指针，比较手写标签与 variant 的类型检查，再故意读取错误类型。
知识点：
  - union 的成员使用同一块内存，本例只读取当前正在保存的那个成员。
  - TaggedValue 把标签和数据放在一起，先查标签再决定能读取哪个成员。
  - variant 自己记录当前类型；get 取错类型会抛出异常，get_if 会返回空指针。
背景与标准：
  对应《A Tour of C++》第 3 版 §2.5，原书第 27–28 页。
  教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++17；教学重点见本节文档。
*/

#include <cassert>

import std;

struct Node { int value; };

enum class Type { ptr, num };

union Value { Node* pointer; int number; };

// 类让标签始终对应当前保存的成员；保存 Node 指针时不负责删除 Node。
class TaggedValue {
public:
    // 传整数就设置 num 标签并保存整数，传指针就设置 ptr 标签并保存指针。
    explicit TaggedValue(int number) : tag_{Type::num}, value_{} { value_.number = number; }
    // 允许保存空指针；用非空指针访问 Node 时，那个 Node 必须还在。
    explicit TaggedValue(Node* pointer) : tag_{Type::ptr}, value_{} { value_.pointer = pointer; }

    // 只有当前保存整数时才能读取 number，否则抛出 logic_error。
    int number() const
    {
        if (tag_ != Type::num) { throw std::logic_error{"not a number"}; }
        return value_.number;
    }

    // 返回原来保存的 Node 指针，不接管 Node；当前不是指针时抛出 logic_error。
    Node* pointer() const
    {
        if (tag_ != Type::ptr) { throw std::logic_error{"not a pointer"}; }
        return value_.pointer;
    }

private:
    // 这个标签记录 value_ 当前保存的是整数还是指针，必须与数据保持一致。
    Type tag_;
    Value value_;
};

struct Entry {
    std::string name;
    std::variant<Node*, int> value;
};

int main()
{
    static_assert(sizeof(Value) >= sizeof(Node*) && sizeof(Value) >= sizeof(int),
                  "union accommodates each member");

    Node node{7};
    const TaggedValue number{42};
    const TaggedValue pointer{&node};

    assert(number.number() == 42 && pointer.pointer() == &node);

    std::cout << "tagged = " << number.number() << ',' << pointer.pointer()->value << '\n';

    Entry entry{"answer", 42};
    if (std::holds_alternative<int>(entry.value)) {
        std::cout << entry.name << " = " << std::get<int>(entry.value) << '\n';
    }

    // 赋值把 variant 从整数换成 Node 指针；它不删除 node，后续访问要求 node 还在。
    entry.value = &node;

    // get_if 返回保存着 Node* 的位置，所以 observed 是指向指针的指针。
    const auto observed = std::get_if<Node*>(&entry.value);

    assert(observed != nullptr && *observed == &node);

    std::cout << "variant node = " << (*observed)->value << '\n';

    try {
        const int wrong{std::get<int>(entry.value)};
        std::cout << wrong << '\n';
        return 1;
    } catch (const std::bad_variant_access&) {
        std::cout << "wrong alternative rejected\n";
    }

    std::cout << "union bytes = " << sizeof(Value) << '\n';
}
```

实际输出：

```text
tagged = 42,7
answer = 42
variant node = 7
wrong alternative rejected
union bytes = 8
```

联合体大小可能含对齐填充；这里未假定等于某一成员大小。

## 2.6 建议（Advice）

来源：原书第 28 页；PDF 第 41 页。

以下保留原书 10 条建议的顺序及含义。
指南引用采用本书的 C++ Core Guidelines 编号。

1. 整数和指针不能清楚表达用途时，定义有明确含义的用户类型（§2.1）。
2. 用 `struct` 或 `class` 组织相关数据（§2.2；C.1）。
3. 用类把调用者能用的操作和内部实现分开（§2.3；C.3）。
4. `struct` 是默认成员公开的类（§2.3）。
5. 用构造函数设置成员初值，让调用者创建对象时不漏掉初始化（§2.3；C.2）。
6. 用枚举给一组常量起名字，避免在代码中直接写数字（§2.4；Enum.2）。
7. 优先用 enum class，让项名归各自类型管理，避免意外整数转换（§2.4；Enum.3）。
8. 为枚举写出符合用途的操作，例如规定交通灯怎样切换（§2.4；Enum.4）。
9. 不要让调用者分别修改 union 和标签，用类一起管理它们（§2.5；C.181）。
10. 优先 `std::variant`，代替裸联合体（§2.5）。

下面用构造函数检查数据是否有效，再以作用域枚举记录状态。
variant 保存创建成功的 Ticket，或者失败时的错误字符串。

示例：[02_06_validated_types_and_safe_alternatives.cpp](../examples/02_user_defined_types/02_06_validated_types_and_safe_alternatives.cpp)。
本运行补充使用 C++23 标准库模块；不含模块导入时的最低标准为 C++17。

```cpp
/*
文件：examples/02_user_defined_types/02_06_validated_types_and_safe_alternatives.cpp
示例：票据不变式与值或错误的备选结果
作用：创建编号 42 的票据并标记为已用，拒绝编号 0，再把错误消息存进同一个 variant。
知识点：
  - Ticket 创建成功后编号一定大于零，调用者不能绕过构造检查修改编号。
  - 票据用 ready 和 used 两个项名记录状态。
  - variant 保存票据或字符串；换成字符串时会销毁原票据，原票据的引用随后失效。
背景与标准：
  对应《A Tour of C++》第 3 版 §2.6，原书第 28 页。
  教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++17；教学重点见本节文档。
*/

#include <cassert>

import std;

enum class State { ready, used };

// Ticket 保存正数编号和使用状态；编号不大于零就创建失败并抛出 invalid_argument。
class Ticket {
public:
    explicit Ticket(int number) : number_{number}
    {
        if (number <= 0) { throw std::invalid_argument{"positive ticket number required"}; }
    }

    void use() { state_ = State::used; }
    int number() const { return number_; }
    State state() const { return state_; }

private:
    int number_;
    State state_{State::ready};
};

int main()
{
    // Ticket 管理编号和状态，variant 记录当前放的是 Ticket 还是错误字符串。
    std::variant<Ticket, std::string> result{Ticket{42}};

    // get 让 ticket 直接访问 result 中的票据；result 换成字符串后这个引用就不能再用。
    auto& ticket = std::get<Ticket>(result);
    ticket.use();

    assert(ticket.state() == State::used);

    std::cout << "ticket = " << ticket.number() << ", used = "
              << std::boolalpha << (ticket.state() == State::used) << '\n';

    try {
        const Ticket invalid{0};
        std::cout << invalid.number() << '\n';
        return 1;
    } catch (const std::invalid_argument& error) {
        // 先把错误消息复制进字符串，再让 result 保存它，原 Ticket 随之销毁。
        result = std::string{error.what()};
    }

    std::cout << "error = " << std::get<std::string>(result) << '\n';
}
```

实际输出：

```text
ticket = 42, used = true
error = positive ticket number required
```

各运行补充可分别构建运行；标准库模块接口由 CMake 准备。
以本章首例为例，在本教程根目录执行：

```bash
cmake -B build
cmake --build build --target 02_01_user_defined_distance_type
ctest --test-dir build --output-on-failure -R "^(02_01_user_defined_distance_type)$"
```

本章 6 个示例均实际按 C++23 及各自最低标准编译运行。
启用上述警告和断言，检查退出状态，运行上限为 5 秒。
文中的编译错误用完整上下文核对；未定义行为不执行。
