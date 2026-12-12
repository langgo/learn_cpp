# 2 用户定义类型（User-Defined Types）

> “不要慌张！”——Douglas Adams。

本章依据 Bjarne Stroustrup 的 *A Tour of C++*（2014）。
讲解保留原书的 C++11 背景。
原书页码 15–22，PDF 第 26–33 页。

后续标准的说明另行标注。
完整示例最低支持 C++11，已在 C++11 与 C++23 下验证。

以下示例可独立编译，无第三方依赖。
输出来自 Apple Clang 21.0.0、arm64 macOS 环境的实际运行。

## 2.1 引言（Introduction）

来源：原书第 15–16 页，PDF 第 26–27 页。

基础类型与 `const` 修饰、数组、指针、引用等声明符组合，形成内置类型。
C++ 的内置类型和操作直接、高效地对应普通计算机的硬件，抽象层次较低。
它们本身无法提供复杂应用所需的全部高层接口。

C++ 为此提供抽象机制，让程序员设计自己的类型、数据表示和操作。
这些类型称为用户定义类型（user-defined types），包括类与枚举。
使用者应通过类型提供的操作完成工作，而不必反复处理底层表示细节。

本书大部分篇幅讨论用户定义类型的设计、实现和使用。
本章介绍结构体、类、联合体和枚举的基础用法。
第 4–5 章继续讲抽象机制与编程方式。

第 6–13 章介绍标准库。它主要由用户定义类型组成。
这些组件也是第 1–5 章语言机制的应用实例。

**补充示例：** 原书 §2.1 没有 `Length` 或 `Unit` 程序。下面用 `Length` 封装非负长度，用 `Unit` 枚举表示单位。
普通 `int` 可以保存负值，`Length` 的构造函数则拒绝违反长度约束的值。
异常处理将在第 3.4 节展开；此处先展示构造函数如何保证初始化有效。

```cpp
// 对应《A Tour of C++》§2.1，原书第 15 页。
// 来源说明：补充示例：原书引言没有 Length/Unit 程序，构造约束是基于本章主题的补充。
// 教学重点：用类与枚举构建用户定义类型，让接口表达裸整数不能保证的含义。

#include <cassert>
#include <iostream>
#include <stdexcept>

// 类把底层整数与长度约束组合成用户类型，用户通过公开接口读取。
class Length {
public:
    // 成员初始化列表先设置 value_；explicit 防止把普通 int 隐式当作 Length。
    explicit Length(int value) : value_{value}
    {
        // 负值使构造抛出异常，对象不会构造完成，不能得到违反约束的 Length。
        if (value < 0) {
            throw std::invalid_argument{"negative length"};
        }
    }

    // const 成员函数可用于只读对象；按值返回 int，不暴露可写内部引用。
    int value() const
    {
        return value_;
    }

private:
    // 私有表示防止用户跳过构造检查；公开接口不提供修改长度的操作。
    int value_;
};

// 作用域枚举给单位命名，枚举项用 Unit:: 限定，也不能隐式混成整数。
enum class Unit { millimetre, centimetre };

int main()
{
    const Length length{12};
    const Unit unit{Unit::centimetre};
    // 检查类保存的值和枚举比较结果；两种用户定义类型分别表达长度与单位。
    assert(length.value() == 12 && unit == Unit::centimetre);
    std::cout << "length = " << length.value() << " cm\n";
    try {
        const Length invalid{-1};
        std::cout << invalid.value() << '\n';
        // 若负值意外构造成功，返回失败；正常路径应进入下面的异常处理。
        return 1;
    } catch (const std::invalid_argument&) {
        std::cout << "negative length rejected\n";
    }
}
```

实际输出：

```text
length = 12 cm
negative length rejected
```

示例：[02_01_length_type_with_constructor_validation.cpp](../examples/02_user_defined_types/02_01_length_type_with_constructor_validation.cpp)。最低标准：C++11。

## 2.2 结构体（Structures）

来源：原书第 16–17 页，PDF 第 27–28 页。

建立新类型时，常先把相关数据组织成结构体（`struct`）。
原书的第一版 `Vector` 包含元素数量 `int sz` 与元素指针 `double* elem`。
两者合起来描述一个向量，但仅声明 `Vector v` 不会为指针分配元素存储。

原文的 `vector_init(Vector&, int)` 用 `new double[s]` 分配数组，
把返回地址写入元素指针，再设置大小。
参数是非常量引用，所以函数修改调用者的结构体，而不是它的副本。

`new` 从自由存储区（free store，也称动态内存或堆）取得空间。
动态对象的生命周期独立于创建它的局部作用域，需用匹配的释放操作销毁。

原例假定大小为正，逐个读取数值，再循环求和。
原文注释写“读取整数”，实际数组与求和值都为 `double`。
因此也能读取浮点输入。

| 访问路径 | 原书形式 | 含义 |
|---|---|---|
| 对象名字 | `v.sz` | 用 `.` 访问成员 |
| 引用 | `rv.sz` | 同样用 `.` 访问被引用对象的成员 |
| 指针 | `pv->sz` | 用 `->` 访问所指对象的成员 |

按值传递结构体会复制其成员。
第一版的指针成员只复制地址，不会复制所指数组；因此它尚未形成可靠的所有权规则。
只使用这个结构体时，用户必须自行掌握指针、大小、初始化和释放的全部细节。

后续章节逐步改进教学用 `Vector`，说明语言特性与设计技术。
第 9 章介绍标准库 `vector`，它的功能更加完整。

原书通过 `vector`、`string` 讲解语言机制与库用法。
实际程序应使用标准库组件。

原书的结构体和初始化函数如下；`Vector v;` 之后，成员尚未初始化。需要的读写循环假定 `s` 为正且输入全部成功。

```cpp
// 资源泄漏：原书 read_and_sum 省略了返回前的数组释放；片段不直接运行。
struct Vector {
    int sz;
    double* elem;
};
void vector_init(Vector& v, int s)
{
    v.elem = new double[s];
    v.sz = s;
}
double read_and_sum(int s)
{
    Vector v;
    vector_init(v, s);
    for (int i = 0; i != s; ++i) std::cin >> v.elem[i];
    double sum = 0;
    for (int i = 0; i != s; ++i) sum += v.elem[i];
    return sum;
}
```

原书成员访问对照保持按值、引用、指针三个参数。

```cpp
// 接口片段：沿用上面的 Vector，pv 必须指向有效对象。
void f(Vector v, Vector& rv, Vector* pv)
{
    int i1 = v.sz;
    int i2 = rv.sz;
    int i4 = pv->sz;
}
```

**安全补全：** 下方改名、值初始化、固定输入与局部 `unique_ptr` 是为独立运行增加的内容。

下面保留公开大小和原始指针，展示引用初始化及三种成员访问。
字段 `size`、`elements` 对应原书的 `sz`、`elem`。

分配后立即交给 C++11 的 `unique_ptr<double[]>` 管理。
退出函数或输入失败抛出异常时，数组都会按 `delete[]` 释放。
这样可以在局部作用域内管理数组所有权；结构体本身仍不是可自由复制的完整容器。

本例把数组元素初始化为零，并检查每次读取的流状态。
原书的 `new double[s]` 未初始化元素，依赖全部读取成功。
固定输入替代交互输入，求和过程保持一致。

```cpp
// 对应《A Tour of C++》§2.2，原书第 16–17 页。
// 来源说明：安全补全：保留公开结构体与动态数组，增加局部拥有者和输入检查；原名见文档。
// 教学重点：结构体组织公开数据；演示成员访问，并为原书裸数组补足局部所有权。

#include <cassert>
#include <iostream>
#include <memory>
#include <sstream>
#include <stdexcept>

// struct 默认公开成员；大小与地址组合描述数组，但不自动建立所有权。
struct Vector {
    int size;
    // 原始指针只保存地址；复制 Vector 时不会复制所指数组。
    double* elements;
};

// 非常量引用修改调用者的结构体；只初始化尚未拥有数组的对象，重复覆盖指针会丢失原地址。
void vector_init(Vector& value, int size)
{
    if (size < 0) {
        throw std::invalid_argument{"negative size"};
    }
    // 先排除负长度，再转成无符号大小；new[] 分配动态数组，空列表把元素初始化为零。
    value.elements = new double[static_cast<std::size_t>(size)]{};
    value.size = size;
}

void show_sizes(Vector value, Vector& reference, Vector* pointer)
{
    // 此处按值复制结构体，只读取元数据；不会复制它指向的数组。
    // 对象名字和引用用 . 访问；下一行的指针用 ->，且这里的 pointer 保证非空。
    std::cout << "sizes = " << value.size << ',' << reference.size
              << ',' << pointer->size << '\n';
}

double read_and_sum(std::istream& input, int size)
{
    // 聚合初始化给公开成员明确初值；空指针表示此时没有元素数组。
    Vector value{0, nullptr};
    vector_init(value, size);
    // 用智能指针负责原书略去的数组释放；即使读取失败，数组也会释放。
    // 数组专用 unique_ptr 是唯一所有者，作用域结束时执行 delete[]；value 只保留观察地址。
    // owner 本身为 const 不影响其析构释放，也不会让所指 double 数组变成只读。
    const std::unique_ptr<double[]> owner{value.elements};
    show_sizes(value, value, &value);
    for (int index{0}; index != size; ++index) {
        // 输入结果按流状态判断；读取失败立即退出，避免把失败当作有效输入。
        if (!(input >> value.elements[index])) {
            throw std::runtime_error{"input failure"};
        }
    }
    double sum{0};
    for (int index{0}; index != size; ++index) {
        sum += value.elements[index];
    }
    // 先保存返回值，再由局部 owner 的析构释放数组；离开函数后不能继续使用 elements。
    return sum;
}

int main()
{
    std::istringstream input{"1 2 3"};
    const double sum{read_and_sum(input, 3)};
    // 用范围核对 double 求和结果，避免假设十进制小数在浮点中精确表示。
    assert(sum > 5.99 && sum < 6.01);
    std::cout << "sum = " << sum << '\n';
}
```

实际输出：

```text
sizes = 3,3,3
sum = 6
```

示例：[02_02_struct_members_and_array_ownership.cpp](../examples/02_user_defined_types/02_02_struct_members_and_array_ownership.cpp)。最低标准：C++11。

## 2.3 类（Classes）

来源：原书第 17–19 页，PDF 第 28–30 页。

将数据与操作分开放置，用户就能直接使用数据。
若需要保证使用方式一致，则应把数据表示与操作结合，并限制直接访问。
这样可以缩小用户接口，也便于以后调整实现。

类（class）区分接口和实现。成员可以是数据、函数或类型。

| 访问属性 | 用途 |
|---|---|
| `public` | 组成用户接口 |
| `private` | 供类实现访问，用户不能从外部直接读写 |

友元等更完整的访问规则见后续章节。

原书 `Vector` 内部保存元素指针与数量。
公开接口为构造函数、`operator[]` 和 `size()`。
创建六元素向量后，用 `v[i]` 读写，用 `v.size()` 取得数量。

向量对象本身是固定大小的控制对象，保存元素指针和元素数量。
指针指向存储在别处的元素，元素数量可变，存储通常位于自由存储区。

不同向量可保存不同数量的元素；更完整的向量还可调整数量。
元素数量可以变化，而控制对象本身的大小不必变化。
这是处理可变数量信息的基本做法，第 4 章继续讨论。

与类同名、用于初始化对象的成员函数称为构造函数（constructor）。
构造函数没有返回类型；创建对象时，必须采用适用的构造方式。

原书 `Vector(int)` 代替外部 `vector_init()`。
这样，用户就不会先取得指针和大小尚未设置的对象，再忘记初始化。

这一保证仅适用于构造函数实际初始化的成员。
未显式初始化的基础类型数组元素，仍没有可读取的初值。

冒号后的成员初始化列表初始化元素指针和大小。
实际顺序由成员的声明顺序决定，调整列表顺序不会改变它。

原书这一阶段的类如下。表示仍是原始指针和整数；下标尚不检查范围，析构将在 §4.2.2 引入。

```cpp
// 资源泄漏：此阶段的 Vector 尚未定义释放数组的析构；不作为运行版本。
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
// 使用片段：需要 <iostream>，s 为正、下标有效、输入全部成功。
double read_and_sum(int s)
{
    Vector v(s);
    for (int i = 0; i != v.size(); ++i) std::cin >> v[i];
    double sum = 0;
    for (int i = 0; i != v.size(); ++i) sum += v[i];
    return sum;
}
```

**安全补全：** 完整程序增加范围检查、只读重载、`explicit`、复制限制与所有权管理。

原文用 `new double[s]` 分配数组。
本例用 `unique_ptr` 接管分配结果，并将元素初始化为零。

`operator[]` 是下标操作函数，返回 `double&`。
因此，`v[i]` 可以作为赋值目标或流输入目标。
`size()` 提供元素数量，让读取输入和求和的代码不再依赖公开字段。

原书把下标错误处理和释放机制留到第 3.4、4.2.2 节。
完整例子补上范围检查与 C++11 的 `unique_ptr`。

常量下标重载返回 `const double&`，支持只读访问。
`size()` 同样声明为 `const`。

本节只提供构造与访问，显式禁止复制和移动。
默认移动只会转移指针，却保留源对象的旧大小，破坏二者对应关系。
完整的复制、移动语义见第 4.6 节；实际容器优先使用 `std::vector`。

`struct` 与 `class` 都定义类类型，没有根本区别。
`struct` 默认成员访问和基类继承访问为 `public`，`class` 默认为 `private`。
`struct` 同样可以定义构造函数和其他成员函数。

```cpp
// 对应《A Tour of C++》§2.3，原书第 17–19 页。
// 来源说明：所有权对照：unique_ptr、范围检查和禁用复制移动是补充，原书裸指针类见文档。
// 教学重点：类区分接口与表示；构造、下标与 size 共同维护对象的使用约束。

#include <cassert>
#include <iostream>
#include <memory>
#include <sstream>
#include <stdexcept>
#include <type_traits>

// 构造和访问组成公开接口，指针与大小隐藏在私有表示中，使用者无需再从外部初始化。
class Vector {
public:
    // 成员按声明顺序初始化：先分配并接管数组，再保存大小；explicit 防止从 int 隐式转换。
    explicit Vector(int size) : elements_{allocate(size)}, size_{size}
    {
    }

    // 本节只提供构造与访问；禁止复制和移动，避免大小与所有权失去对应关系。
    // 完整的值复制和移动语义见 §4.6。
    Vector(const Vector&) = delete;
    Vector& operator=(const Vector&) = delete;
    Vector(Vector&&) = delete;
    Vector& operator=(Vector&&) = delete;

    // 返回原元素引用，让 values[index] 可以作为赋值和流输入的目标，而不是操作副本。
    double& operator[](int index)
    {
        check_index(index);
        return elements_[static_cast<std::size_t>(index)];
    }

    // const 对象选择只读重载；返回的 const 引用不允许用户通过它改写元素。
    const double& operator[](int index) const
    {
        check_index(index);
        return elements_[static_cast<std::size_t>(index)];
    }

    // 只返回元素数量，不暴露内部可写状态；const 允许通过只读视图查询。
    int size() const
    {
        return size_;
    }

private:
    // static 辅助函数不依赖已构造的对象；它在构造期间检查长度并准备数组资源。
    static std::unique_ptr<double[]> allocate(int size)
    {
        if (size < 0) {
            throw std::invalid_argument{"negative size"};
        }
        // 数组值初始化为零，unique_ptr 接管 new[] 的结果；原书此节略去释放，这里予以补足。
        return std::unique_ptr<double[]>{new double[static_cast<std::size_t>(size)]{}};
    }

    void check_index(int index) const
    {
        // 先拒绝负索引及尾后索引，再转换为 size_t，避免无符号转换掩盖越界。
        if (index < 0 || index >= size_) {
            throw std::out_of_range{"Vector index"};
        }
    }

    // 对象本身保存固定大小的控制信息，元素数组位于别处；成员析构自动释放数组。
    // 非负 size_ 与所拥有的数组对应；禁止移动，源对象就不会残留失效的旧大小。
    std::unique_ptr<double[]> elements_;
    int size_;
};

double read_and_sum(std::istream& input, int size)
{
    // 构造即初始化，调用者不再手动协调元素指针与大小。
    Vector values{size};
    for (int index{0}; index != values.size(); ++index) {
        // 下标接口返回引用，因此 >> 能写入原元素；流失败会抛出异常并释放局部资源。
        if (!(input >> values[index])) {
            throw std::runtime_error{"input failure"};
        }
    }
    double sum{0};
    for (int index{0}; index != values.size(); ++index) {
        sum += values[index];
    }
    return sum;
}

int main()
{
    // 编译期核对受限接口，防止以后无意恢复破坏不变式的隐式移动。
    static_assert(!std::is_copy_constructible<Vector>::value, "copy disabled");
    static_assert(!std::is_copy_assignable<Vector>::value, "copy assignment disabled");
    static_assert(!std::is_move_constructible<Vector>::value, "move disabled");
    static_assert(!std::is_move_assignable<Vector>::value, "move assignment disabled");
    std::istringstream input{"1 2 3 4 5 6"};
    const double sum{read_and_sum(input, 6)};
    // 核对六个输入的求和范围；断言不依赖 double 精确相等。
    assert(sum > 20.99 && sum < 21.01);
    std::cout << "sum = " << sum << '\n';
    Vector values{2};
    values[0] = 7;
    // 绑定只读引用而不复制容器，调用常量下标重载与常量 size。
    const Vector& view{values};
    std::cout << "size = " << view.size() << ", first = " << view[0] << '\n';
    try {
        // 长度为 2 的有效下标只有 0、1；下标检查应先抛出异常，不能写入尾后位置。
        values[2] = 1;
        return 1;
    } catch (const std::out_of_range&) {
        std::cout << "out of range rejected\n";
    }
}
```

实际输出：

```text
sum = 21
size = 2, first = 7
out of range rejected
```

示例：[02_03_vector_class_with_checked_subscripts.cpp](../examples/02_user_defined_types/02_03_vector_class_with_checked_subscripts.cpp)。最低标准：C++11。

## 2.4 联合体（Unions）

来源：原书第 19–20 页，PDF 第 30–31 页。

联合体（union）让不同成员共享存储位置。
一次保存其中一个成员的值，空间至少能容纳最大的成员，并满足对齐要求。
原书概括为占用最大成员的空间；实际 `sizeof` 还可能包含对齐填充。

原例中的符号表条目有名字、类型标签、字符串指针和整数值。
若类型标签表示字符串，就读取字符串；若标签表示数值，就读取整数。
两个值不会同时使用，却在普通结构体中分别占空间。

`union Value` 让字符串指针与整数共享空间。
`Entry` 再把 `Value` 与类型标签组合起来。
读取时按标签选择联合体中的字符串或整数成员。

语言不会自动替程序员记录哪个成员当前有效。
程序负责维护类型标签与活动成员的对应关系；标签表示字符串时，必须访问字符串成员。
标签与活动成员不对应时会导致非法访问；打印出的结果不能证明访问正确。

带标签的联合体（tagged union）在应用抽象中很常见。
原书建议把联合体和标签封装进类，
由构造函数及成员函数统一维护对应关系，尽量避免直接暴露裸联合体。

原书先给出两个成员各占空间的结构体，再把互斥值放进联合体。下面两版放在不同命名空间以便一起阅读；命名空间是补全，原书都名为 `Entry`。需要 `<iostream>`；字符指针借用有效文本，`p` 有效且标签与值一致。

```cpp
namespace before_union {
enum Type { str, num };
struct Entry {
    char* name;
    Type t;
    char* s;
    int i;
};
void f(Entry* p)
{
    if (p->t == str) std::cout << p->s;
}
}

namespace after_union {
enum Type { str, num };
union Value { char* s; int i; };
struct Entry {
    char* name;
    Type t;
    Value v;
};
void f(Entry* p)
{
    if (p->t == str) std::cout << p->v.s;
}
}
```

**封装对照：** 原书建议将联合体与标签封装，但本节没有完整的封装实现。下面的私有 `Entry` 是这一建议的补充示例。

下面将标签和联合体封装进 `Entry` 的私有表示。
两个构造函数分别激活文本或数值成员，`print()` 按标签读取。
`number()` 在标签不匹配时抛出异常。

文本用 `const char*` 借用，不能通过该指针改写字符。
被借用的文本在使用期间必须有效；本例的字符串字面量具有静态存储期。

**C++17 以后补充：** `std::variant` 提供标准库的类型安全联合体抽象，
由库记录活动类型。这里保留 C++11 的带标签联合体，以对应原书机制。

```cpp
// 对应《A Tour of C++》§2.4，原书第 19 页。
// 来源说明：封装补充：原书先演示普通 Entry 再改为 union；本代码完整实现其封装建议。
// 教学重点：把联合体与类型标签封装在类中，避免读错活动成员。

#include <cassert>
#include <iostream>
#include <stdexcept>
#include <string>

// 类同时隐藏标签与联合体，构造和访问都由同一接口维护二者的一致性。
class Entry {
public:
    // 文本构造借用字符序列；复制 name 保存条目名字，不复制 text 指向的文字。
    Entry(const std::string& name, const char* text)
        : name_{name}, type_{Type::text}, value_{}
    {
        if (text == nullptr) {
            throw std::invalid_argument{"null text"};
        }
        // 空列表先初始化联合体首成员；这里保存文本地址，标签保持 Type::text。
        value_.text = text;
    }

    Entry(const std::string& name, int number)
        : name_{name}, type_{Type::number}, value_{}
    {
        // 给平凡的 number 成员赋值激活该成员；之后只按 Type::number 解释这份共享存储。
        value_.number = number;
    }

    void print() const
    {
        std::cout << name_ << " = ";
        // 根据标签读取活动成员，不能把同一存储中的文本指针直接当整数读。
        switch (type_) {
        case Type::text:
            std::cout << value_.text;
            break;
        case Type::number:
            std::cout << value_.number;
            break;
        }
        std::cout << '\n';
    }

    int number() const
    {
        // 先检查类型标签；错误访问抛出异常，尚未读取非活动成员。
        if (type_ != Type::number) {
            throw std::logic_error{"entry does not hold a number"};
        }
        return value_.number;
    }

private:
    enum class Type { text, number };
    // 两个成员共享存储，一次只保存其中一种值；实际大小还受对齐要求影响。
    union Value {
        const char* text;
        int number;
    };

    std::string name_;
    // 联合体本身不自动记录活动类型，type_ 是类维护的显式标签。
    Type type_;
    Value value_;
};

int main()
{
    // 文本指向字符串字面量，生命周期覆盖整个程序。
    const Entry text{"language", "C++"};
    // 整数实参选择数值构造重载；两种构造方式都用于创建条目。
    const Entry number{"year", 2011};
    text.print();
    number.print();
    // 核对正确标签允许读取对应值；下面另外核对不匹配标签的访问被拒绝。
    assert(number.number() == 2011);
    try {
        // 显式丢弃结果不绕过成员函数检查；预期在读取前抛出 logic_error。
        static_cast<void>(text.number());
        return 1;
    } catch (const std::logic_error&) {
        std::cout << "wrong member access rejected\n";
    }
}
```

实际输出：

```text
language = C++
year = 2011
wrong member access rejected
```

示例：[02_04_tagged_union_and_member_access.cpp](../examples/02_user_defined_types/02_04_tagged_union_and_member_access.cpp)。最低标准：C++11。

## 2.5 枚举（Enumerations）

来源：原书第 20–21 页，PDF 第 31–32 页。

枚举（enumeration）通过列出命名值定义用户类型，
适合表示颜色、交通灯状态等较小的整数值集合。
用有意义的名字表达值，比到处直接写数字更易读，也能减少混用错误。

C++11 的 `enum class` 是作用域枚举。
`Color::red` 与 `TrafficLight::red` 可以并存，因为枚举项分别位于各自的枚举作用域。
`class` 还使类型保持独立：颜色与交通灯不能直接赋值给彼此。

| 原文检查的用法 | 结果 |
|---|---|
| 不限定作用域的 `red` | 没有合适声明时无法查找；应明确写枚举名 |
| 用 `TrafficLight::red` 初始化 `Color` | 编译错误，类型不同 |
| 用 `Color::red` 初始化 `Color` | 正确 |
| 把 `Color::red` 隐式赋给 `int` | 编译错误，不能隐式转为整数 |
| 用整数 `2` 隐式初始化 `Color` | 编译错误，不能隐式把整数当成枚举 |

作用域枚举默认支持初始化、赋值和比较等操作，
不会自动把加法、递增等算术操作解释为状态转换。
枚举是用户定义类型，可以为它定义所需运算符。

原书为交通灯定义前缀 `operator++`：绿变黄，黄变红，红变绿。
函数接收并返回引用，既更新原对象，也让 `++light` 产生更新后的对象。
在 `red` 状态上执行一次递增，得到 `green`。

原函数只处理三个列出的值，没有处理其他值的路径。
作用域枚举有固定底层类型，显式转换可产生未列出的可表示值。

本例补上异常路径，用 `static_cast<TrafficLight>(99)` 核对边界。
未列出的可表示枚举值本身合法。
异常路径避免非 `void` 函数处理该值后走到末尾。

去掉 `class` 得到普通枚举（plain enum）。
枚举项进入枚举所在作用域，并可隐式转换为整数。

未显式赋值时，首项为 `0`，后续各加一。
原书 `enum Color { red, green, blue }` 的 `green` 因而转成 `1`。

普通枚举自 C 与早期 C++ 就存在，历史代码中很常见。
它仍是独立枚举类型，不能把任意整数隐式赋回枚举。

原书的两个作用域枚举及普通枚举保持原名称。下方运行程序将 `Traffic_light` 改名为 `TrafficLight`，状态值和转换规则保持一致。

```cpp
enum class Color { red, blue, green };
enum class Traffic_light { green, yellow, red };
Color col = Color::red;
Traffic_light light = Traffic_light::red;
```

```cpp
// 编译错误：未限定名称、不同枚举类型与整数不能按下列方式混用。
Color x = red;
Color y = Traffic_light::red;
Color z = Color::red; // 这一行合法。
int i = Color::red;
Color c = 2;
```

```cpp
// 普通枚举对照：单独作用域，避免与前面的 Color 重定义。
namespace plain {
enum Color { red, green, blue };
int col = green; // 值为 1。
}
```

本例将旧式枚举放在单独命名空间中，避免名字冲突。

```cpp
// 对应《A Tour of C++》§2.5，原书第 20–21 页。
// 来源说明：原例补全：保留枚举和红绿黄转换，增加未列出值的异常路径与验证。
// 教学重点：作用域枚举防止类型混用；自定义递增表达状态转换，对照普通枚举。

#include <cassert>
#include <iostream>
#include <stdexcept>
#include <type_traits>

// enum class 的枚举项在各自类型作用域内，两个类型的 red 不冲突。
enum class Color { red, blue, green };
enum class TrafficLight { green, yellow, red };

// 枚举不自动提供算术递增；此重载把前缀 ++ 定义成绿、黄、红之间的状态转换。
// 非常量引用修改原状态，并返回同一个对象的引用以保留前缀递增语义。
TrafficLight& operator++(TrafficLight& light)
{
    switch (light) {
    case TrafficLight::green:
        // 赋值先更新 light，赋值表达式再产生引用作为返回值，调用者拿到的是新状态。
        return light = TrafficLight::yellow;
    case TrafficLight::yellow:
        return light = TrafficLight::red;
    case TrafficLight::red:
        return light = TrafficLight::green;
    }
    // 显式转换可以产生未列出的值；用异常处理其他值，避免非 void 函数执行到末尾。
    throw std::invalid_argument{"unknown traffic light"};
}

// 小型枚举按值传参；返回字符串字面量的观察指针，不要求调用者释放文字。
const char* name(TrafficLight light)
{
    switch (light) {
    case TrafficLight::green:
        return "green";
    case TrafficLight::yellow:
        return "yellow";
    case TrafficLight::red:
        return "red";
    }
    throw std::invalid_argument{"unknown traffic light"};
}

namespace legacy {
// 旧式枚举项进入 legacy 作用域且可隐式转为整数；未指定值时从 0 依次递增。
enum Color { red, green, blue };
}

int main()
{
    // 编译期核对 Color 不隐式转换为 int；这种类型限制防止颜色常量与普通整数误混。
    static_assert(!std::is_convertible<Color, int>::value, "scoped enum stays typed");
    const Color color{Color::red};
    TrafficLight light{TrafficLight::red};
    // ++light 更新原变量，再按值复制当前枚举状态给 next。
    const TrafficLight next{++light};
    // 核对交通灯从红变绿，独立的颜色值仍是 Color::red，二者属于不同类型。
    assert(next == TrafficLight::green && color == Color::red);
    std::cout << "next = " << name(next) << '\n';
    const int old_color{legacy::green};
    std::cout << "plain enum green = " << old_color << '\n';
    // 作用域枚举转换为整数需要显式表达意图；打印底层值并不改变枚举的类型。
    std::cout << "explicit red value = " << static_cast<int>(Color::red) << '\n';
    try {
        // 固定底层类型允许这个可表示的非枚举项值；随后 ++ 应走异常路径，而不是走到函数末尾。
        light = static_cast<TrafficLight>(99);
        ++light;
        return 1;
    } catch (const std::invalid_argument&) {
        std::cout << "unknown value rejected\n";
    }
}
```

实际输出：

```text
next = green
plain enum green = 1
explicit red value = 0
unknown value rejected
```

示例：[02_05_scoped_enums_and_state_transitions.cpp](../examples/02_user_defined_types/02_05_scoped_enums_and_state_transitions.cpp)。最低标准：C++11。

## 2.6 建议（Advice）

来源：原书第 21–22 页，PDF 第 32–33 页。

以下保留原书 9 条建议的顺序。

1. 本章内容在 [Stroustrup,2013] 第 8 章有更详细说明。
2. 把相关数据组织到结构体或类中（第 2.2 节）。
3. 用类表达接口与实现的区别（第 2.3 节）。
4. `struct` 也是类，成员默认公开（第 2.3 节）。
5. 定义构造函数，保证并简化类的初始化（第 2.3 节）。
6. 避免裸联合体；把它与类型标签一起封装进类（第 2.4 节）。
7. 用枚举表示一组命名常量（第 2.5 节）。
8. 优先用作用域枚举，减少普通枚举带来的意外转换（第 2.5 节）。
9. 为枚举定义所需操作，让使用方式安全、直接（第 2.5 节）。

[Stroustrup,2013]：Bjarne Stroustrup，*The C++ Programming Language*，第 4 版，
Addison-Wesley，2013。完整参考文献见第 14.4 节。

**补充示例：** 原书 Advice 没有任务状态程序。
下面用 `Record` 组织数据，用 `Task` 隐藏状态。
构造函数检查初始数据，`finish()` 表达状态转换。
`enum class` 提供命名状态，调用者通过接口操作。

```cpp
// 对应《A Tour of C++》§2.6，原书第 21 页。
// 来源说明：补充示例：原书 Advice 没有 Task 程序，本例组合构造、封装与枚举建议。
// 教学重点：实践原书建议：结构体组合数据、类保护状态、构造函数保证初始化。

#include <cassert>
#include <iostream>
#include <stdexcept>
#include <string>

// 将相关的名字与分数组合在一起；公开聚合便于初始化，数据约束由使用它的 Task 检查。
struct Record {
    std::string name;
    int score;
};

// 用命名状态替代整数编码，并让状态保持独立类型。
enum class Status { pending, complete };

class Task {
public:
    // 参数借用记录，成员 record_ 保存副本；状态直接初始化为 pending，避免状态未初始化。
    explicit Task(const Record& record) : record_{record}, status_{Status::pending}
    {
        // 构造失败时没有完整 Task 对象；已构造的 Record 成员会随异常清理。
        if (record.score < 0) {
            throw std::invalid_argument{"negative score"};
        }
    }

    // 用命名操作修改私有状态，调用者不必知道状态的整数表示或成员布局。
    void finish()
    {
        status_ = Status::complete;
    }

    // 只读查询返回比较结果，不允许调用者通过返回值修改状态。
    bool complete() const
    {
        return status_ == Status::complete;
    }

    // 只读引用避免复制名字；它依赖所属 Task 的寿命，不能在任务销毁后继续使用。
    const std::string& name() const
    {
        return record_.name;
    }

private:
    // 私有成员把表示与公开操作分开，外部不能绕过检查改写记录或状态。
    Record record_;
    Status status_;
};

int main()
{
    // 临时 Record 在构造调用期间有效；Task 复制记录后不依赖该临时对象继续存在。
    Task task{Record{"read chapter", 10}};
    // 先核对构造得到 pending，再核对 finish 将同一对象改成 complete。
    assert(!task.complete());
    task.finish();
    assert(task.complete());
    std::cout << std::boolalpha << task.name() << ": complete = " << task.complete() << '\n';
}
```

实际输出：

```text
read chapter: complete = true
```

示例：[02_06_record_and_task_state_encapsulation.cpp](../examples/02_user_defined_types/02_06_record_and_task_state_encapsulation.cpp)。最低标准：C++11。

验证方式（在 `a-tour-of-cpp-1st-edition/` 中执行，以本章首节为例）：

```bash
clang++ -std=c++23 -Wall -Wextra -Wpedantic -Wshadow -Werror -pthread examples/02_user_defined_types/02_01_length_type_with_constructor_validation.cpp -o /tmp/tour_02_01
/tmp/tour_02_01
```

本章全部 6 个示例均按上述警告选项，在 C++11 与 C++23 下分别编译并运行。
每次运行检查退出状态，设置 5 秒上限；两种标准下的输出一致。
原书未定义行为版本没有执行；涉及的编译错误另用完整上下文核对。
