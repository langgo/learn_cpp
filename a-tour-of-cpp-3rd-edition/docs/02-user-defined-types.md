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

基础类型可与 `const` 及声明符组合，构成内置类型。
它们提供丰富的操作，但刻意保留底层特征，以直接对应硬件。
编写复杂应用还需要更高层的数据与操作。

C++ 的抽象机制允许自定义类型，并为其选择数据表示和合适的操作。
用户定义类型（user-defined type）主要包括类和枚举。
它们可由内置类型及其他用户类型构成。

合适的类型通常更易使用，也更少出错。
设计得当时，其效率可接近甚至超过直接使用底层类型。
这是设计目标，并非所有包装类型都能自动达到。

本章说明最基础的类型定义设施。
第 4–8 章进一步介绍抽象机制及编程风格。

第 9–17 章通过标准库展示这些机制能构建哪些类型。
标准库本身以用户定义类型为基础。

下面把距离定义为独立类型，限制它与普通整数无意混用。
这个类型仍使用整数存储数据，并通过整数加法完成计算。

示例：[02_01_user_defined_distance_type.cpp](../examples/02_user_defined_types/02_01_user_defined_distance_type.cpp)。
本运行补充使用 C++23 标准库模块；不含模块导入时的最低标准为 C++11。

```cpp
// 对应《A Tour of C++》第 3 版 §2.1，原书第 21–22 页。
// 教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11；教学重点见本节文档。

#include <cassert>
import std;

class Distance {
public:
    // explicit 要求调用者明确构造距离，防止把任意整数隐式当作距离。
    explicit constexpr Distance(int metres) : metres_{metres} {}
    constexpr int metres() const { return metres_; }
private:
    int metres_;
};

constexpr Distance operator+(Distance left, Distance right)
{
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

原书从公开表示开始，没有默认成员初始化器：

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

原书的三种成员访问置于同一个函数：

```cpp
// 片段：Vector 已定义，pv 需指向有效 Vector。
void f(Vector v, Vector& rv, Vector* pv)
{
    int i1 = v.sz;
    int i2 = rv.sz;
    int i3 = pv->sz;
}
```

下面是补充实现：加入初值、输入检查及正常／异常路径的 `delete[]`。

把相关数据组织在 `struct` 中，是构造新类型的第一步。
原书的 `Vector` 含元素指针 `elem` 和元素数 `sz`。
仅声明 `Vector v;`，并不会让裸指针自动指向数组。

`vector_init(Vector&, int)` 为它分配数组并设置长度。
非常量引用让函数修改调用者的结构体。

`new` 从自由存储区（free store，亦称动态内存或堆）分配对象。
动态对象要到匹配的 `delete` 才销毁，其生命周期与创建处的块无关。

原书 `read_and_sum(s)` 先分配，再读取 `s` 个元素并求和。
注释称“整数”，存储类型实际为 `double`。
原例假定 `s>0`；本例检查长度并使用固定输入流。

原文此处尚未释放数组，后续 §5.2.2 才介绍析构函数。
本例在正常返回及输入失败时都匹配 `delete[]`。

本例对数组元素进行值初始化，避免读取失败后使用不确定值。
下一节再展示构造函数和自动资源管理。

| 访问形式 | 意义 |
|---|---|
| `value.sz` | 通过对象名字访问成员 |
| `reference.sz` | 通过引用访问成员 |
| `pointer->sz` | 通过指针访问成员，前提为有效指针 |

公开数据表示便于直接操作，也要求使用者了解所有细节。
当前 `Vector` 还不能与标准库 `vector` 相比。
第 12 章介绍完整标准容器，不应在应用中重新实现它。

原书用容器同时说明语言设施和标准库用法。
教学类型用首字母大写，标准库类型通常用小写。
这里保留 `Vector` 与 `std::vector` 的区别。

示例：[02_02_struct_vector_initialization_and_member_access.cpp](../examples/02_user_defined_types/02_02_struct_vector_initialization_and_member_access.cpp)。
本运行补充使用 C++23 标准库模块；不含模块导入时的最低标准为 C++11。

```cpp
// 对应《A Tour of C++》第 3 版 §2.2，原书第 22–23 页。
// 教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11；教学重点见本节文档。

#include <cassert>
import std;

struct Vector {
    double* elem{};
    int sz{};
};

void vector_init(Vector& value, int size)
{
    // 这个教学用初始化函数只接收尚未拥有数组的结构体，避免覆盖原有所有权。
    if (size <= 0 || value.elem != nullptr) {
        throw std::invalid_argument{"invalid initialization"};
    }
    value.elem = new double[static_cast<unsigned>(size)]{};
    value.sz = size;
}

double read_and_sum(std::istream& input, int size)
{
    Vector value{};
    vector_init(value, size);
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
        // 读取失败时必须释放已分配数组，流启用异常时也一样。
        delete[] value.elem;
        throw;
    }
    for (int index{0}; index != value.sz; ++index) { total += value.elem[index]; }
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

原书此阶段的类仍用裸数组句柄，资源释放尚未加入：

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

下面是现代补充：将 `elem` 改为 `unique_ptr<double[]>`，并加入验证。
这个所有权实现用于安全运行；原书的裸指针演进仍见以上片段和 §5.2.2。

数据与操作分开时，使用者可以任意操作数据表示。
要维持有效状态，通常需要把表示与操作更紧密地联系起来。
类（class）用于区分公开接口与内部实现。

隐藏表示可简化使用、保持一致性，并允许以后改变实现。
成员可以是数据、函数或类型。
公开接口由 `public` 成员组成，`private` 成员限制直接访问。

访问说明符可以按任意顺序出现。
通常先写公开接口，再写私有表示；强调表示时也可反过来。
原例的公开接口包括构造函数、`operator[]()` 和 `size()`。

```text
Vector 对象（固定大小）
  elem ──> [0] [1] [2] [3] [4] [5]（动态数组）
  sz = 6
```

对象包含指针与长度，通过指针访问存放在别处的可变长数据。
不同对象可以管理不同数量的元素，但对象自身的大小仍然固定。

支持重新分配的类型还能改变长度，见 §5.2.3。
用大小固定的对象管理数量可变的数据，是一种常见做法。

构造函数与类同名，无返回类型，创建对象时执行。
`Vector v(6)` 要求用整数构造六元素对象。

构造函数取代单独的 `vector_init`，保证创建对象时执行初始化。
要让成员处于有效状态，仍须正确编写构造函数。

原例 `:elem{new double[s]}, sz{s}` 是成员初始化列表。
成员按声明顺序初始化，不由列表书写顺序决定。

`operator[]` 返回 `double&`，既能读取也能赋值。
`size()` 让用户查询长度，无需访问私有成员。

`read_and_sum` 因而可通过 `v[i]` 与 `v.size()` 完成工作。
原文的错误处理留待第 4 章，资源释放留待 §5.2.2。
本例提前用 `unique_ptr<double[]>` 管理数组，避免泄漏。

本例检查长度、输入及下标；这些是教程的安全补充。
本例还禁用复制和移动，避免传播尚未明确设计的所有权或长度状态。
如何提供正确复制和移动操作见第 6 章。

`struct` 与 `class` 都是类类型，可有构造和成员函数。
`struct` 默认公开成员及基类，`class` 默认私有。

二者的数据和函数语义相同。
本机 `sizeof(Vector)` 输出不代表所有实现的布局。

示例：[02_03_class_vector_interface_and_raii.cpp](../examples/02_user_defined_types/02_03_class_vector_interface_and_raii.cpp)。
本运行补充使用 C++23 标准库模块；不含模块导入时的最低标准为 C++14。

```cpp
// 对应《A Tour of C++》第 3 版 §2.3，原书第 23–25 页。
// 教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++14；教学重点见本节文档。

#include <cassert>
import std;

class Vector {
public:
    explicit Vector(int size)
        : elem_{std::make_unique<double[]>(checked_size(size))}, sz_{size} {}
    // 本章只设计唯一所有权；复制和移动的语义留到后续章节。
    Vector(const Vector&) = delete;
    Vector& operator=(const Vector&) = delete;
    Vector(Vector&&) = delete;
    Vector& operator=(Vector&&) = delete;
    double& operator[](int index)
    {
        if (index < 0 || index >= sz_) { throw std::out_of_range{"Vector index"}; }
        return elem_[static_cast<std::size_t>(index)];
    }
    int size() const { return sz_; }
private:
    static std::size_t checked_size(int size)
    {
        if (size <= 0) { throw std::invalid_argument{"positive size required"}; }
        return static_cast<std::size_t>(size);
    }
    // 所有者析构时自动执行 delete[]，读取输入抛出异常时也会释放数组。
    std::unique_ptr<double[]> elem_;
    int sz_;
};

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

对象字节数随实现变化；不同长度不改变对象类型的大小。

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
第二种在函数体加入 `using enum Traffic_light;`，标签缩为 `green`、`yellow`、`red`。
`auto signal = Traffic_light::red; Traffic_light next = ++signal;` 得到绿色。
补齐失败路径，是因为 `Traffic_light{9}` 是合法的 C++17 直接列表初始化，
原书无返回路径时对它递增会落出非 `void` 函数。

枚举（enumeration）用名字表示一组整数值。
名字让代码更易读，减少直接使用数字造成的误用。

`enum class Color { red, blue, green };` 定义独立类型。
`TrafficLight` 也能拥有自己的 `red`，两者不会混淆。
枚举项属于各自作用域，使用 `Color::red` 明确限定。

`enum class`（C++11）同时提供强类型和作用域。
不同枚举不能隐式混用，也不能隐式转换为整数。

| 表达式 | 结果 |
|---|---|
| `Color x1 = red;` | 名字未引入时编译错误 |
| `Color y2 = TrafficLight::red;` | 类型不匹配 |
| `Color z3 = Color::red;` | 合法 |
| `auto x4 = Color::red;` | 推导为 `Color` |
| `int i = Color::red;` | 无隐式整数转换 |
| `Color c = 2;` | 无隐式枚举转换 |

作用域枚举的默认底层类型是 `int`。
C++17 起可用整数进行直接列表初始化，但不能发生窄化转换。

`Color x = Color{5};` 与 `Color y{6};` 均可表示未命名值。
显式转换可用 `static_cast<int>(Color::red)`。
能构造未命名值，不代表该值符合业务要求。

枚举默认具有初始化、赋值及比较操作。
加法或递增等操作需要自行定义，见 §6.4。
原例定义了交通灯的循环顺序：绿 → 黄 → 红 → 绿。

C++20 的 `using enum TrafficLight;` 在作用域中引入枚举项。
它减少重复限定，但不改变强类型性质。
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
// 对应《A Tour of C++》第 3 版 §2.4，原书第 25–27 页。
// 教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20；教学重点见本节文档。

#include <cassert>
import std;

enum class Color { red, blue, green };
enum class TrafficLight { green, yellow, red };

TrafficLight& operator++(TrafficLight& light)
{
    // using enum 仅引入项名，不把 TrafficLight 变为整数类型。
    using enum TrafficLight;
    switch (light) {
    case green: return light = yellow;
    case yellow: return light = red;
    case red: return light = green;
    }
    // 从底层整数构造的值可能没有对应枚举项，必须定义处理策略。
    throw std::invalid_argument{"unnamed traffic light"};
}

int main()
{
    const Color color{Color::red};
    const Color unnamed{5};
    auto signal = TrafficLight::red;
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

原书依次展示三种 `Entry` 表示；下列定义放在不同作用域。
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

两种 `f` 的前提都是 `pe` 有效，联合版本还要求标签与活动成员一致。
最初分开字段的版本读取 `pe->i`。
下面补充封装 `TaggedValue`、切换 variant 和检查错误备选类型。

联合体（union）的非静态数据成员共享存储地址。
同一时刻通常只有一个成员处于活动状态。

它的大小足以容纳最大成员，并可能包含对齐填充。
原书“只占最大成员大小”是紧凑存储的概括。

符号表项 `Entry` 保存名字，并存储 `Node*` 或 `int`。
若在结构体中同时放入两个字段，会为两者都分配空间。

改用 `union Value { Node* p; int i; };` 可共享空间。
大量表项需要紧凑布局时，这种优化可能有价值。

```text
分开字段: Entry { name, tag, [Node*], [int] }
共享字段: Entry { name, tag, [Node* 或 int] }
                           同一存储位置
```

联合体本身不跟踪当前活动成员，程序必须维护这项信息。
原例用 `Type::ptr` 或 `Type::num` 作为标签（tag/discriminant）。

读取 `v.i` 前检查标签是否为数值类型。
标签与成员不一致容易出错，应一起封装在类里。

| 边界 | 规则 |
|---|---|
| 活动成员 | 通常只能读取当前生命周期有效的成员 |
| 读取非活动成员 | 不能通用地当作标准 C++ 类型转换方式 |
| 平凡成员切换 | 特定内置赋值可自动开始成员生命周期，本例使用这一规则 |
| 非平凡成员 | 需正确处理构造、销毁；不能套用裸整数的切换方式 |
| 例外规则 | 标准布局共同初始序列等有专门条件，不能泛化 |

应用中带标签的联合类型很常见，但应减少直接使用裸联合体。
标准库 `std::variant`（C++17）记录当前备选类型。
`variant<Node*,int>` 可以保存两种值中的一种，见 §15.4.1。

`holds_alternative<int>(v)` 判断是否保存整数。
`get<int>(v)` 取得整数；类型不匹配时抛出 `bad_variant_access`。

`get_if<int>(&v)` 在类型不匹配时返回空指针，适合显式检查。
`visit` 根据活动类型执行操作，后续章节进一步说明。

`variant` 还管理非平凡对象的生命周期。
某些赋值或构造操作抛出异常后，它可能处于无值状态，需按接口检查。
它不自动拥有指针目标；`Node*` 在这里始终是借用指针。

本例先演示封装标签的平凡联合体，再运行标准 `variant`。
共享存储的具体大小是本机结果；不执行非活动成员读取。

示例：[02_05_tagged_union_and_variant_access.cpp](../examples/02_user_defined_types/02_05_tagged_union_and_variant_access.cpp)。
本运行补充使用 C++23 标准库模块；不含模块导入时的最低标准为 C++17。

```cpp
// 对应《A Tour of C++》第 3 版 §2.5，原书第 27–28 页。
// 教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++17；教学重点见本节文档。

#include <cassert>
import std;

struct Node { int value; };
enum class Type { ptr, num };
union Value { Node* pointer; int number; };

class TaggedValue {
public:
    explicit TaggedValue(int number) : tag_{Type::num}, value_{} { value_.number = number; }
    explicit TaggedValue(Node* pointer) : tag_{Type::ptr}, value_{} { value_.pointer = pointer; }
    int number() const
    {
        if (tag_ != Type::num) { throw std::logic_error{"not a number"}; }
        return value_.number;
    }
    Node* pointer() const
    {
        if (tag_ != Type::ptr) { throw std::logic_error{"not a pointer"}; }
        return value_.pointer;
    }
private:
    // 标签与活动成员共同封装；用户不能分别改写它们。
    Type tag_;
    Value value_;
};

struct Entry { std::string name; std::variant<Node*, int> value; };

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
    // variant 切换并管理活动成员；其中的指针借用 node，要求 node 仍然存活。
    entry.value = &node;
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

来源：原书第 28–28 页；PDF 第 41–41 页。

以下保留原书 10 条建议的顺序及含义。
指南引用采用本书的 C++ Core Guidelines 编号。

1. 内置类型过于底层时，优先定义清楚的用户类型（§2.1）。
2. 用 `struct` 或 `class` 组织相关数据（§2.2；C.1）。
3. 用类表达接口与实现的区别（§2.3；C.3）。
4. `struct` 是默认成员公开的类（§2.3）。
5. 定义构造函数，保证并简化类的初始化（§2.3；C.2）。
6. 用枚举表示有名字的常量集合（§2.4；Enum.2）。
7. 优先作用域枚举，减少普通枚举带来的意外（§2.4；Enum.3）。
8. 为枚举定义合适操作，方便安全使用（§2.4；Enum.4）。
9. 避免裸联合体；将联合体与类型标签共同封装（§2.5；C.181）。
10. 优先 `std::variant`，代替裸联合体（§2.5）。

下面用构造函数检查数据是否有效，再以作用域枚举记录状态。
`variant` 保存通过验证的用户值或明确的错误文本。

示例：[02_06_validated_types_and_safe_alternatives.cpp](../examples/02_user_defined_types/02_06_validated_types_and_safe_alternatives.cpp)。
本运行补充使用 C++23 标准库模块；不含模块导入时的最低标准为 C++17。

```cpp
// 对应《A Tour of C++》第 3 版 §2.6，原书第 28–28 页。
// 教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++17；教学重点见本节文档。

#include <cassert>
import std;

enum class State { ready, used };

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
    // 相关状态隐藏在类中，备选类型由 variant 跟踪。
    std::variant<Ticket, std::string> result{Ticket{42}};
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
