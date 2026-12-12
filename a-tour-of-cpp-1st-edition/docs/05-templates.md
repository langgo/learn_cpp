# 第 5 章 模板（Templates）

原书题记：“Your quote here.”——B. Stroustrup。

来源：*A Tour of C++*（2014），书第 59—70 页，PDF 第 70—81 页。
正文按原书 C++11 语境翻译；后续标准差异单独注明。完整示例以 C++23 和标注的最低标准验证。

## 5.1 引言（Introduction）

书第 59 页起；PDF 第 70 页起。

`vector` 表示一组元素，元素类型不应固定为 `double`。
设计时应把元素类型与容器操作分开表示。
模板（template）将类或函数所用的类型、值作为参数。给定实参后，便可生成具体类型或函数。

**补充示例：** 原书 §5.1 没有 `Box` 类。
例如，`Box<int>` 与 `Box<std::string>` 的接口相同，但各自保存对应类型的值。

模板可以表达一般概念，再通过参数得到具体实现。
这里的“概念”是设计层面的术语，不表示 C++20 的 `concept` 关键字。
类型参数也保留了类型信息，无需把所有数据转换到共同基类。

完整示例：[源文件](../examples/05_templates/05_01_class_templates_and_type_parameters.cpp)。最低标准：C++11。

```cpp
// 对应《A Tour of C++》§5.1，原书第 59 页。
// 来源说明：补充示例：原书引言没有 Box 类，本代码展示类型参数实例化。
// 学习重点：类型参数把一般接口实例化为具体类型。
// 最低标准：C++11。类型参数保留元素的实际类型。
#include <cassert>
#include <iostream>
#include <string>
#include <vector>

// T 将存储类型与通用接口分开；实例化后，成员 value_ 仍保留具体类型。
template<typename T>
class Box {
public:
    // explicit 禁止把 T 隐式转换为 Box；参数虽按引用传入，成员仍由该参数拷贝构造。
    explicit Box(const T& value) : value_(value) {}
    // 返回只读引用避免复制；引用的有效期受所属 Box 对象的生命周期限制。
    const T& get() const { return value_; }
private:
    T value_;
};

int main()
{
    // Box<int> 与 Box<string> 是不同类型，不靠运行期类型标记区分元素。
    Box<int> number{42};
    Box<std::string> word{"template"};
    // 容器保存 Box<int> 对象；从 number 初始化首元素会复制对象，而不是借用它。
    std::vector<Box<int>> numbers{number, Box<int>{7}};
    // 断言核对两个独立元素的值；这里的模板实例化保留了整数加法语义。
    assert(numbers[0].get() + numbers[1].get() == 49);
    std::cout << number.get() << ' ' << word.get() << '\n';
    std::cout << "sum=" << numbers[0].get() + numbers[1].get() << '\n';
}
```

实际输出：

```text
42 template
sum=49
```

## 5.2 参数化类型（Parameterized Types）

书第 59 页起；PDF 第 70 页起。

类模板用参数 `T` 替代原来固定的元素类型。
`template<typename T>` 表示“对类型 T 参数化”；类型参数声明中的 `class` 与 `typename` 等价，旧代码常写 `template<class T>`。

类外定义构造函数或下标操作时，仍需模板参数前缀，并用 `Vector<T>` 指明所属类型。

原文的 `Vector` 用 `T* elem` 指向数组，用整数保存大小。
构造函数检查负数后执行 `new T[s]`，析构函数执行 `delete[] elem`；拷贝、移动操作留待补全。
`new T[s]` 要求该元素类型能按此方式构造。

非 const 下标操作返回 `T&`，const 下标操作返回 `const T&`。
两种操作都拒绝小于零或大于等于容器大小的索引。

原文 `new T[s]` 默认初始化元素；标量元素的值可能不确定。
本例按大小构造使用标准分配器的 `std::vector<T>`，对元素进行值初始化。

原书的模板保持 `T* elem`、`int sz` 以及类外定义；其 `Negative_size` 是待定义的自定义异常。

```cpp
// 类型片段：需要 <stdexcept>；实际使用须补足复制/移动和非常量下标定义。
struct Negative_size {};
template<typename T>
class Vector {
    T* elem;
    int sz;
public:
    explicit Vector(int s);
    ~Vector() { delete[] elem; }
    T& operator[](int i);
    const T& operator[](int i) const;
    int size() const { return sz; }
};
template<typename T>
Vector<T>::Vector(int s)
{
    if (s < 0) throw Negative_size{};
    elem = new T[s];
    sz = s;
}
template<typename T>
const T& Vector<T>::operator[](int i) const
{
    if (i < 0 || size() <= i) throw std::out_of_range{"Vector::operator[]"};
    return elem[i];
}
```

原书实例与调用保持 200、17、45 个元素，以及字符串的两种遍历形式。

```cpp
// 使用片段：需要 <string>、<list>、<iostream> 与完整 Vector 定义。
Vector<char> vc(200);
Vector<std::string> vs(17);
Vector<std::list<int>> vli(45);
void write(const Vector<std::string>& vs)
{
    for (int i = 0; i != vs.size(); ++i) std::cout << vs[i] << '\n';
}
```

原始范围接口使用指针。空范围的 `begin()` 返回空指针；下面在 `end()` 显式处理空范围，非空时保持原书的尾后计算。

```cpp
template<typename T>
T* begin(Vector<T>& x)
{
    return x.size() ? &x[0] : nullptr;
}
template<typename T>
T* end(Vector<T>& x)
{
    return x.size() ? begin(x) + x.size() : nullptr;
}
void f2(Vector<std::string>& vs)
{
    for (auto& s : vs) std::cout << s << '\n';
}
```

原书 `end()` 直接写 `return begin(x)+x.size();`；显式空分支使空范围表达清楚。下方通过标准库迭代器实现，是存储及范围接口的对照。

本节保留这些接口行为，改用 `std::vector<T>` 保存元素，自动完成资源管理、拷贝与移动。
大小为负时抛出 `std::length_error`，索引越界时抛出 `std::out_of_range`。

原文的 `Negative_size` 是需要另行定义的用户异常。
示例中的 `Vector` 用于展示模板接口；实际开发优先直接使用标准库容器。

| 原文实例 | 含义 |
|---|---|
| `Vector<char>(200)` | 200 个字符 |
| `Vector<std::string>(17)` | 17 个字符串 |
| `Vector<std::list<int>>(45)` | 45 个整数链表 |

嵌套模板的结束符 `>>` 在 C++11 中可以连续写。
C++98 需要在两个 `>` 之间留空格。
使用时仍可按索引访问元素，或遍历整个范围。示例减少了字符串和链表的数量，便于观察输出。

范围 for 需要可用的 `begin()`、`end()`。
原文用同命名空间的自由函数返回首元素和尾后指针。
本例通过成员函数返回标准库迭代器，支持 const 范围和空范围，无需手写空范围的指针运算。

链表、顺序容器、映射和散列表也可以通过类模板表达。

模板是编译期机制，不会仅因使用模板就增加运行期分派。
原文指出，`Vector<double>` 与第 4 章的手写版本可以生成相同代码；标准库 `vector<double>` 的实现可能更好。

这是对实例化机制和实现质量的说明，不保证任意两份代码的机器指令都相同。

模板也接受值参数。
`Buffer<T, N>` 把元素类型和固定大小写进类型，`N` 必须是常量表达式。
`value_type` 公开元素类型，`constexpr size()` 允许查询固定大小。

内嵌数组不需要动态分配：全局缓冲区具有静态存储期，普通局部缓冲区具有自动存储期。
原文将后者称为“在栈上”；具体存放位置由实现决定。

**原书勘误：** 已核对 PDF 第 72 页（书第 61 页），`Buffer` 中写成 `T[N];`，缺少成员名。
仅补成员名的原书 `Buffer` 如下，仍为内嵌 C 风格数组，`N` 为 `int` 值参数；元素数量要求大于零。`T[N];` 的原页写法是编译错误。

```cpp
template<typename T, int N>
struct Buffer {
    using value_type = T;
    constexpr int size() { return N; }
    T elem[N]; // 补上原书缺失的成员名。
};
Buffer<char, 1024> glob;
void fct() { Buffer<int, 10> buf; }
```

数组标量元素未由这一声明初始化，不能直接读取未设置的局部元素。下方 `std::array` 并使用值初始化，是明确的标准容器对照。

示例用有名称的 `std::array<T, N> elements` 表达同样的固定大小存储，仍适用于 C++11。

完整示例：[源文件](../examples/05_templates/05_02_type_and_value_template_parameters.cpp)。最低标准：C++11。

```cpp
// 对应《A Tour of C++》§5.2，原书第 59—62 页。
// 来源说明：存储对照：标准 vector/array 替代原书裸数组及自由 begin/end，原片段与数据见文档。
// 学习重点：类型参数、值参数、资源管理与范围接口。
// 最低标准：C++11。用标准容器管理资源，保留原文的类型参数与边界检查。
#include <array>
#include <cassert>
#include <cstddef>
#include <iostream>
#include <list>
#include <stdexcept>
#include <string>
#include <vector>

// 类模板只把元素类型参数化；T 仍须满足实际调用的构造、访问等操作要求。
template<typename T>
class Vector {
public:
    // value_type 对外公开元素类型；typename 指明依赖 T 的 iterator 名称表示类型。
    using value_type = T;
    using iterator = typename std::vector<T>::iterator;
    using const_iterator = typename std::vector<T>::const_iterator;

    explicit Vector(int size);
    // 返回引用允许修改原元素；先拒绝负索引，再由 at 拒绝达到或超过大小的索引。
    T& operator[](int index) { return elements_.at(checked_index(index)); }
    // const 重载只提供只读元素引用；不会通过容器的 const 接口返回可写 T&。
    const T& operator[](int index) const
    {
        return elements_.at(checked_index(index));
    }
    std::size_t size() const { return elements_.size(); }
    // 首迭代器与尾后迭代器构成范围，尾后位置不可解引用；const 容器选用 const_iterator。
    iterator begin() { return elements_.begin(); }
    iterator end() { return elements_.end(); }
    const_iterator begin() const { return elements_.begin(); }
    const_iterator end() const { return elements_.end(); }

private:
    static std::size_t checked_size(int size)
    {
        // 必须先检查负数，避免转换为无符号 size_t 后，申请数量变得很大。
        if (size < 0) throw std::length_error{"negative size"};
        return static_cast<std::size_t>(size);
    }
    static std::size_t checked_index(int index)
    {
        // 负索引属于错误输入；显式类型转换本身不会替程序完成范围检查。
        if (index < 0) throw std::out_of_range{"negative index"};
        return static_cast<std::size_t>(index);
    }
    // 标准容器拥有存储，无需手写 delete[] 来析构，也无需手写深拷贝。
    // 此教学包装器的 T& 接口覆盖普通元素类型，不适配 vector<bool> 的代理引用。
    std::vector<T> elements_;
};

// 类外定义仍需模板参数前缀与 Vector<T>；构造 size 个元素，要求 T 可按该方式构造。
template<typename T>
Vector<T>::Vector(int size) : elements_(checked_size(size)) {}

// T 是类型参数，N 是值参数且必须为常量表达式；不同 N 得到不同 Buffer 类型。
template<typename T, std::size_t N>
struct Buffer {
    using value_type = T;
    // array 把元素内嵌在对象中，固定大小存储自身无需动态分配；元素类型仍可能自行分配资源。
    std::array<T, N> elements{};
    // constexpr 允许在常量表达式中查询固定大小；它不表示所有调用只能发生在编译期。
    constexpr std::size_t size() const { return N; }
};

// 全局缓冲区具有静态存储期；main 内的 local_buffer 具有自动存储期。
Buffer<char, 1024> global_buffer;

int main()
{
    Vector<char> letters{200};
    Vector<std::string> words{2};
    // 模板可以嵌套，元素本身又是容器；C++11 允许用相邻的 >> 结束模板实参。
    Vector<std::list<int>> lists{1};
    words[0] = "type";
    words[1] = "value";
    lists[0] = {1, 2, 3};
    for (const auto& word : words) std::cout << word << '\n';
    std::cout << "sizes=" << letters.size() << ',' << lists[0].size() << '\n';

    // 该引用只访问 words，不复制容器；view[0] 会选择 const 下标重载。
    const Vector<std::string>& view = words;
    assert(view[0] == "type");
    Vector<std::string> empty{0};
    // 空范围的正确性质是 begin 等于 end，不要求迭代器的内部表示为空指针。
    assert(empty.begin() == empty.end());
    // 通过受控错误输入演示异常报告；越界访问由检查拒绝，没有执行无效元素访问。
    try { Vector<int> invalid{-1}; }
    catch (const std::length_error&) { std::cout << "negative size rejected\n"; }
    try { static_cast<void>(view[2]); }
    catch (const std::out_of_range&) { std::cout << "bad index rejected\n"; }

    Buffer<int, 10> local_buffer;
    // 断言在编译期验证模板值参数决定的大小，与观察某次运行结果不同。
    static_assert(Buffer<int, 10>{}.size() == 10, "fixed extent");
    std::cout << "buffers=" << global_buffer.size() << ',' << local_buffer.size() << '\n';
}
```

实际输出：

```text
type
value
sizes=200,3
negative size rejected
bad index rejected
buffers=1024,10
```

## 5.3 函数模板（Function Templates）

书第 62 页起；PDF 第 73 页起。

函数模板也可以同时参数化算法和数据类型。
`sum(container, initial_value)` 遍历容器，把元素累加到初值中。
调用者决定累加器的类型与初始值；函数实参用于推导模板参数，通常无需显式写类型。

| 调用方式 | 累加器 |
|---|---|
| 对整数容器传 `0` | `int`，以整数进行累加 |
| 对整数容器传 `0.0` | `double`，元素转换后累加 |
| 对 `std::list<double>` 传 `0.0` | `double` |
| 对复数容器传 `std::complex<double>{}` | 复数，初值为实部和虚部均为零 |

用 `double` 累加整数可扩大数值范围，避免本次整数累加发生溢出。
较大整数转为浮点数可能损失精度；浮点运算也有自身范围限制。
空容器返回初值。

这是标准库 `std::accumulate()` 的简化版本，后者见第 12 章。
原书算法按值取得范围元素，初值决定累加类型。需要完整范围类型与复数声明。

```cpp
template<typename Container, typename Value>
Value sum(const Container& c, Value v)
{
    for (auto x : c) v += x;
    return v;
}
void user(Vector<int>& vi, std::list<double>& ld,
          std::vector<std::complex<double>>& vc)
{
    int x = sum(vi, 0);
    double d = sum(vi, 0.0);
    double dd = sum(ld, 0.0);
    auto z = sum(vc, std::complex<double>{});
}
```

该 `sum()` 接收常量引用，故自定义 `Vector` 还需提供常量范围的 `begin()`／`end()`；§5.2 只展示非常量自由函数版本，不能直接用来遍历常量对象。
原书的整数范围使用自定义 `Vector<int>`；下方用 `std::vector<int>` 提供相同范围接口。固定元素、空范围验证和按引用遍历均为补充。

示例通过 const 引用访问元素，避免原文按值循环造成的不必要拷贝。

完整示例：[源文件](../examples/05_templates/05_03_function_templates_and_accumulator_types.cpp)。最低标准：C++11。

```cpp
// 对应《A Tour of C++》§5.3，原书第 62 页。
// 来源说明：范围对照：const 引用遍历替代原书按值循环，标准 vector 替代自定义 Vector。
// 学习重点：容器形式与累加类型分别推导。
// 最低标准：C++11。初值决定累加器的类型。
#include <cassert>
#include <complex>
#include <iostream>
#include <list>
#include <vector>

// 算法分别将范围和累加值参数化；Container 须支持 const 范围遍历，Value 须支持对元素执行 +=。
template<typename Container, typename Value>
Value sum(const Container& container, Value value)
{
    // 本例只读元素并避免复制它们；累加器按值传入，修改的是这次调用的局部副本。
    for (const auto& element : container) value += element;
    return value;
}

int main()
{
    const std::vector<int> integers{1, 2, 3};
    const std::list<double> fractions{0.5, 1.5};
    const std::vector<std::complex<double>> complex_values{{1, 2}, {3, -1}};
    // 实参 0 推导出 int 累加器，0.0 推导出 double；元素是 int 并不强制结果也为 int。
    const int integer_sum = sum(integers, 0);
    // double 可扩大这里的数值范围，但不保证所有大整数都能无损表示，也不保证任意求和不溢出。
    const double wide_sum = sum(integers, 0.0);
    // 复数默认初值的实部和虚部均为零；同一算法依靠复数的 += 实现累加。
    const auto complex_sum = sum(complex_values, std::complex<double>{});
    assert(integer_sum == 6);
    // 空范围不执行任何累加，返回调用者的初值；初值不必为零。
    assert(sum(std::vector<int>{}, 7) == 7);
    std::cout << "integer=" << integer_sum << ", double=" << wide_sum << '\n';
    std::cout << "list=" << sum(fractions, 0.0) << '\n';
    std::cout << "complex=" << complex_sum << '\n';
}
```

实际输出：

```text
integer=6, double=6
list=2
complex=(4,1)
```

## 5.4 概念与泛型编程（Concepts and Generic Programming）

书第 62 页起；PDF 第 73 页起。

模板提供三种编译期能力：

| 能力 | 用途 |
|---|---|
| 传递类型、值乃至模板 | 保留完整信息，为内联提供条件 |
| 延迟检查依赖参数的操作 | 在实例化时结合不同位置的信息 |
| 传递常量值 | 支持编译期计算 |

完整的类型信息也为内联提供条件。类型本身可以包含操作和数据，因此模板的用途不限于生成容器。

泛型编程（generic programming）围绕一般算法的设计、实现与使用展开。
算法可以接受多种类型，只要求这些类型支持所需操作，并满足相应语义。
模板提供编译期的参数多态（parametric polymorphism）。

类型不必继承共同基类；同一算法可以针对不同类型生成实现。

`sum()` 有两个独立的泛化方向：容器如何保存元素，以及累加器如何与元素相加。
范围需要支持 `begin()`、`end()`，元素需要能用于累加器的 `+=`。

`vector`、`list` 和提供范围的 `map` 都能遍历，但能遍历并不意味着元素能求和。
例如，`map` 的元素是键值对，仍需单独满足累加要求。
可累加的对象也不局限于内置数值。
**补充示例：** 原书提到 `Matrix`，没有给出矩阵类实现；示例用表示标量对角矩阵的类型展示同一算法处理两种容器。

**原文的 concepts 是非形式要求，语境为 C++11。**
例如，“容器”“数值”描述参数应有的操作和含义。C++11 不能直接把这些要求写成语言级约束。
类型参数声明只能说明参数是一个类型；模板体使用该类型时，才会暴露未满足的要求。

原文还提到检查技术和语言支持提案，引用 [Stroustrup,2013]、[Sutton,2012]。
本章不展开这些技术。

有用的概念来自应用领域的基本结构，设计者需要识别这些结构，并适度形式化。
原文举出整数、浮点数、域（field）、向量空间（vector space）与容器。
对参数的要求既涉及语法，也涉及语义；把 `+` 定义为除法，即使能编译，也不符合通常数值的加法要求。

| 原文概念 | 要求 |
|---|---|
| Regular（常规类型） | 能默认构造；能拷贝构造和拷贝赋值；副本独立且与原值相等；支持 `==`、`!=`；不靠破坏通常对象规律的技巧实现 |
| Ordered（有序类型） | 比较运算 `<`、`<=`、`>`、`>=` 具有符合预期的顺序语义 |

`int`、`vector`、`string` 是原文用来说明常规值语义的例子；实际容器能力仍受元素类型限制。
`string` 与 `int` 也支持有序比较。
示例验证字符串的默认构造、拷贝独立性和顺序比较。

这些名称是设计术语，不能据此认为 C++11 已提供 `std::regular`。

完整示例：[源文件](../examples/05_templates/05_04_generic_requirements_and_value_semantics.cpp)。最低标准：C++11。

```cpp
// 对应《A Tour of C++》§5.4，原书第 62—64 页。
// 来源说明：补充示例：原书提到 Matrix 但未实现，本代码补标量对角矩阵和 Regular 值语义验证。
// 学习重点：C++11 非形式概念同时约定操作与语义。
// 最低标准：C++11。概念是对操作及语义的要求，此处没有语言级 concept。
#include <cassert>
#include <iostream>
#include <list>
#include <string>
#include <vector>

// 此类型只保存标量对角矩阵的对角值，用一个整数展示自定义数值类型的加法要求。
struct Matrix {
    int diagonal = 0;
    explicit Matrix(int value = 0) : diagonal(value) {}
    // 按通常的加法语义更新对角值；能否编译和是否具有正确的数学语义，是两层要求。
    Matrix& operator+=(const Matrix& other)
    {
        diagonal += other.diagonal;
        return *this;
    }
};

// 原书 C++11 的 concept 指设计要求，此处没有 concept 关键字或语言级约束。
template<typename Container, typename Value>
Value sum(const Container& container, Value value)
{
    // 依赖参数的遍历和 += 是否成立，在对应实例化中检查；并不要求 Matrix 继承某个数值基类。
    for (const auto& element : container) value += element;
    return value;
}

int main()
{
    // vector 与 list 的存储方式不同，但都提供范围；泛化同时涉及容器形式与元素操作。
    const std::vector<Matrix> vector_values{Matrix{2}, Matrix{3}};
    const std::list<Matrix> list_values{Matrix{4}, Matrix{5}};
    // Matrix{} 的对角值为零，本例将它用作加法初值；模板本身不会替类型定义这个语义。
    const auto vector_sum = sum(vector_values, Matrix{});
    const auto list_sum = sum(list_values, Matrix{});
    assert(vector_sum.diagonal == 5 && list_sum.diagonal == 9);
    std::cout << "matrix sums=" << vector_sum.diagonal << ',' << list_sum.diagonal << '\n';

    std::string original{"alpha"};
    // Regular 的拷贝语义要求副本初值相等且彼此独立，这些语义不能只靠函数签名说明。
    std::string copy = original;
    assert(copy == original);
    // 只修改副本后原字符串仍为 alpha；断言验证本次拷贝确实是独立的值。
    copy[0] = 'o';
    assert(original == "alpha" && copy != original);
    // 默认构造的 string 为空；字符串还提供有序比较，下面按字典序比较 alpha 与 olpha。
    std::string default_value;
    std::cout << std::boolalpha << "default empty=" << default_value.empty() << '\n';
    std::cout << "copy independent=" << (copy != original) << '\n';
    std::cout << "ordered=" << (original < copy) << '\n';
}
```

实际输出：

```text
matrix sums=5,9
default empty=true
copy independent=true
ordered=true
```

**现代补充：C++20 语言级 concepts。**

下面用 `concept`、`requires` 约束范围、累加表达式及结果构造。
另用 `std::regular<std::string>` 检查标准库的常规类型概念。
这与原文 C++11 的非形式设计要求属于不同层次。

约束检查可以改善错误定位，但编译器不能自动证明副本独立、比较具有正确顺序，或 `+=` 确实满足数学加法规律。
即使语法约束成立，类型仍须遵守所承诺的语义。

示例用 `static_assert` 验证两种不满足约束的情况：
整数累加器不能接收字符串；结果类型不能同时禁止复制和移动。
此程序最低需要 C++20，不计入原文的独立编号节。

约束与函数体必须使用一致的元素引用类型。
`const std::span<int>` 的元素仍是 `int&`，视图自身为 const 不会把所指元素变成 const。

示例的 `Accumulator` 只接受 `int&`；解引用后用 `auto&&` 保留范围提供的引用类型。
额外添加 const 会让约束与调用不一致。

按值返回具名累加器时，必须有可用的移动或复制构造函数。
`std::move_constructible<Value>` 检查能否从右值构造结果，也允许通过 `const&` 复制。
不能复制或移动的累加器会在约束阶段被拒绝。

`input_range` 使用 ranges 的定制点查找 `begin/end`。
函数体也使用 `std::ranges::begin/end`，通过迭代器遍历，并用哨兵判断结束。
范围 for 的查找规则不同，不能仅凭 ranges 约束就保证它可用。

解引用 `iota_view` 的迭代器会产生纯右值；`auto&&` 使临时值存活到当前循环体结束。
具名 `element` 仍是左值，与约束中具名形参一致。
因此接受 `int&` 的累加器也能处理这里生成的整数。

完整示例：[C++20 补充源文件](../examples/05_templates/05_04_cpp20_concepts_and_range_references.cpp)。

```cpp
// 对应《A Tour of C++》§5.4，原书第 62—64 页。
// 来源说明：现代补充：本程序最低 C++20；原书 C++11 的 concepts 是非形式设计要求。
// 学习重点：基于原书主题的 C++20 扩展，语言级约束与范围引用类型。
// 现代补充，最低标准：C++20。约束表达式合法性，语义仍由设计者保证。
#include <cassert>
#include <concepts>
#include <iostream>
#include <ranges>
#include <span>
#include <string>
#include <vector>

// 这是基于原书设计概念的 C++20 补充；input_range 检查 const 参数能否作为输入范围。
template<typename Container, typename Value>
concept Summable = std::ranges::input_range<const Container> && std::move_constructible<Value> &&
    // range_reference_t 查询解引用结果的类型；requires 只检查表达式，不在这里执行累加。
    requires(Value accumulator, std::ranges::range_reference_t<const Container> element) {
        accumulator += element;
    };

// 把可检查的要求放进接口，便于在约束不满足时拒绝候选；数学与值语义仍需类型自身保证。
template<typename Container, typename Value>
    requires Summable<Container, Value>
Value sum(const Container& container, Value value)
{
    // 与 input_range 约束使用相同的 ranges 查找，不混用范围 for 的 begin/end 查找规则。
    const auto finish = std::ranges::end(container);
    for (auto current = std::ranges::begin(container); current != finish; ++current) {
        // 保留解引用结果的引用类型；具名 element 与 requires 中的 element 都是左值表达式。
        auto&& element = *current;
        value += element;
    }
    // 返回具名参数需要可用的移动或复制构造；move_constructible 也允许由 const& 复制。
    return value;
}

// 特意要求 += 接收 int&，以检查函数体是否将视图元素的可写引用意外改成 const int&。
class Accumulator {
public:
    Accumulator& operator+=(int& value)
    {
        // 该实现仅读取所引用的整数，修改累加器自身；可写引用形参不意味着必须修改原元素。
        total_ += value;
        return *this;
    }
    int total() const { return total_; }
private:
    int total_ = 0;
};

// 该类型可在局部累加，但不能通过复制或移动构造返回；这里只检查约束是否拒绝这种返回类型。
class ImmobileAccumulator {
public:
    ImmobileAccumulator() = default;
    ImmobileAccumulator(const ImmobileAccumulator&) = delete;
    ImmobileAccumulator(ImmobileAccumulator&&) = delete;
    ImmobileAccumulator& operator+=(const int& value) { total_ += value; return *this; }
private:
    int total_ = 0;
};

int main()
{
    // std::regular 是 C++20 标准库概念；编译器检查相关操作，拷贝独立等语义仍是类型的契约。
    static_assert(std::regular<std::string>);
    static_assert(Summable<std::vector<int>, int>);
    // 用否定约束验证 int 不能累加 string，无需加入一个故意不能编译的 sum 调用。
    static_assert(!Summable<std::vector<std::string>, int>);
    static_assert(!Summable<std::vector<int>, ImmobileAccumulator>);
    const std::vector<int> numbers{1, 2, 3};
    const int result = sum(numbers, 0);
    assert(result == 6);
    std::cout << "constrained sum=" << result << '\n';
    std::cout << std::boolalpha << "string to int accepted="
              << Summable<std::vector<std::string>, int> << '\n';

    // const span 只限制视图对象，所指向的整数仍可通过 int& 访问。
    // const vector<int> 给出 const int&，而 const span<int> 仍给出 int&；视图的 const 不会传递到所指元素。
    static_assert(std::same_as<std::ranges::range_reference_t<const std::span<int>>, int&>);
    static_assert(Summable<std::span<int>, Accumulator>);
    int elements[]{1, 2, 3};
    // span 只借用元素，不拥有数组；本例数组存活到 main 结束，足以覆盖视图及求和的使用期。
    const std::span<int> view{elements};
    const auto accumulated = sum(view, Accumulator{});
    // 除了约束成立，还实例化并执行 sum，验证接受 int& 的累加器在函数体中确实可用。
    assert(accumulated.total() == 6);
    std::cout << "span reference sum=" << accumulated.total() << '\n';
    // iota 解引用产生纯右值；auto&& 延长临时值寿命，具名 element 可绑定到 int&。
    const auto generated = std::views::iota(1, 4);
    static_assert(Summable<decltype(generated), Accumulator>);
    const auto generated_sum = sum(generated, Accumulator{});
    assert(generated_sum.total() == 6);
}
```

实际输出：

```text
constrained sum=6
string to int accepted=false
span reference sum=6
```

## 5.5 函数对象（Function Objects）

书第 64 页起；PDF 第 75 页起。

定义 `operator()` 的对象可以像函数一样调用，称为函数对象（function object，也称 functor）。
类模板 `LessThan<T>` 保存一个阈值，调用时判断参数是否小于该阈值。

同一个模板既可比较整数，也可比较字符串；调用 `object(value)` 实际执行其调用运算符。

返回真假结果的可调用对象称为谓词（predicate）。
算法把遍历交给通用代码，把判定规则交给谓词。
例如，`count_matching()` 统计满足给定条件的元素。

函数对象自身保存阈值，无需为每种类型和每个阈值另写函数，也无需用全局变量保存状态。
这类定义算法关键操作的对象，也称策略对象（policy object）。

原文强调，小型函数对象易于内联，通常比通过函数指针进行间接调用更有利于优化。
具体效率取决于编译器和调用方式，语言不保证每次调用都被内联。

lambda 表达式直接生成函数对象，适合只用一次的短操作。
捕获列表决定如何访问外部局部变量。

| 捕获列表 | 含义 |
|---|---|
| `[]` | 不捕获外部局部变量 |
| `[&x]` | 按引用捕获 `x` |
| `[x]` | 复制 `x` 到闭包中 |
| `[&]` | 默认按引用捕获所需局部变量 |
| `[=]` | 默认按值捕获所需局部变量 |

这里的“所需”指 lambda 使用并满足捕获规则的变量，不是把作用域里所有变量都装进闭包。
引用捕获不会延长被引用局部对象的生命周期；闭包不得在该对象销毁后访问它。
较复杂的操作宜使用有名称的函数或函数对象，以说明用途并支持复用。

**原书勘误：** 已核对 PDF 第 76 页（书第 65 页），单个变量的按值捕获写成 `[=x]`，正确写法是 `[x]`。

原文还把引用捕获 lambda 描述为与按值保存阈值的 `Less_than` 完全相同；二者只能在特定使用条件下得到相同判定结果。
示例修改阈值后，引用捕获看到新值，按值捕获保留旧值。

函数对象还能把“遍历指针容器”与“操作所指对象”分开。
`for_all()` 解引用每个元素，再把对象引用交给操作。
操作接收 `Shape&`，无需知道容器保存的是裸指针还是 `unique_ptr`；同一个遍历函数可用于两者。

这避免为绘制、旋转等动作分别重复编写 `draw_all()`、`rotate_all()`。

示例用 `unique_ptr` 拥有形状，再通过借用的裸指针验证接口不依赖所有权形式。
示例只在读取成功后才加入容器，修正了原文先检查流、再直接加入读取结果的演示写法。
因此，所有元素都指向有效对象。

为使示例在 C++11 中可运行，`new` 创建的对象立即交给 `unique_ptr` 管理。
C++14 补充：同类构造可使用 `std::make_unique`；本节未把它作为 C++11 功能。

原书先定义策略对象并保存阈值，再用同一个 `count()` 算法接受整数与字符串策略。名称保持原书形式，需 `<string>`。

```cpp
template<typename T>
class Less_than {
    const T val;
public:
    Less_than(const T& v) : val(v) {}
    bool operator()(const T& x) const { return x < val; }
};
Less_than<int> lti{42};
Less_than<std::string> lts{"Backus"};
template<typename C, typename P>
int count(const C& c, P pred)
{
    int cnt = 0;
    for (const auto& x : c) if (pred(x)) ++cnt;
    return cnt;
}
```

原书 `f()` 对 `Vector<int>` 与 `list<string>` 输出“number of values less than x/s”，分别调用 `count(vec,Less_than<int>{x})`、`count(lst,Less_than<string>{s})`。改成 lambda 后，两个策略分别写为 `[&](int a){ return a<x; }` 和 `[&](const string& a){ return a<s; }`；调用与输出的意图保持一致。

原书还有分离指针遍历与操作的完整模板：

```cpp
template<typename C, typename Oper>
void for_all(C& c, Oper op)
{
    for (auto& x : c) op(*x);
}
```

`user()` 创建 `vector<unique_ptr<Shape>>`，逐次读入形状，再调用 `for_all(v,[](Shape& s){ s.draw(); })` 和 `for_all(v,[](Shape& s){ s.rotate(45); })`。下方保留 42、Backus、45 度等原意，同时增加捕获差异与安全读取验证。

完整示例：[源文件](../examples/05_templates/05_05_function_objects_and_lambda_captures.cpp)。最低标准：C++11。

```cpp
// 对应《A Tour of C++》§5.5，原书第 64—66 页。
// 来源说明：策略补全：保留42、Backus与45度，名称和计数类型调整，另验证捕获差异与安全输入。
// 学习重点：策略对象、lambda 捕获及所指对象的通用遍历。
// 最低标准：C++11。函数对象保存策略；遍历与具体操作分开。
#include <cassert>
#include <cstddef>
#include <iostream>
#include <list>
#include <memory>
#include <sstream>
#include <string>
#include <vector>

// 函数对象把阈值保存为状态，通过 operator() 提供谓词；不需要全局变量传递策略。
template<typename T>
class LessThan {
public:
    explicit LessThan(const T& value) : value_(value) {}
    bool operator()(const T& value) const { return value < value_; }
private:
    // 本例在构造时复制整数或字符串阈值；调用方后来修改原变量，不会改变已保存的阈值。
    const T value_;
};

// 容器遍历与判定规则分别参数化；算法只要求谓词可调用且结果可作条件。
template<typename Container, typename Predicate>
std::size_t count_matching(const Container& container, Predicate predicate)
{
    std::size_t count = 0;
    for (const auto& element : container)
        // 调用小型函数对象为内联提供条件，但模板和 operator() 并不保证编译器一定内联。
        if (predicate(element)) ++count;
    return count;
}

class Shape {
public:
    explicit Shape(int id) : id_(id) {}
    // 绘制只读取形状状态，旋转修改同一对象；操作收到对象引用时无需复制形状。
    void draw() const { std::cout << "shape=" << id_ << ", angle=" << angle_ << '\n'; }
    void rotate(int angle) { angle_ += angle; }
private:
    int id_;
    int angle_ = 0;
};

template<typename Container, typename Operation>
void for_all(Container& container, Operation operation)
{
    // 元素指针非空是本算法的调用前提，assert 只在启用断言时检查；解引用后统一传递 Shape&。
    for (auto& pointer : container) {
        assert(pointer); // 本示例的元素必须指向对象。
        operation(*pointer);
    }
}

int main()
{
    const std::vector<int> numbers{10, 42, 50};
    // 字符串谓词使用字典序，统计严格小于阈值的名字，等于 Backus 的元素不计入。
    const std::list<std::string> names{"Ada", "Backus", "Turing"};
    assert(count_matching(numbers, LessThan<int>{42}) == 1);
    std::cout << "below 42=" << count_matching(numbers, LessThan<int>{42}) << '\n';
    std::cout << "before Backus="
              << count_matching(names, LessThan<std::string>{"Backus"}) << '\n';

    int threshold = 42;
    // 引用捕获观察 threshold 本身；这个 lambda 必须在 threshold 的生命周期内使用。
    const auto by_reference = [&threshold](int value) { return value < threshold; };
    // 按值捕获保存创建时的阈值 42；原书单变量复制捕获的正确语法是 [threshold]，不是 [=threshold]。
    const auto by_value = [threshold](int value) { return value < threshold; };
    // 修改外部阈值后，引用捕获看到 60，复制捕获仍比较 42，因此两种统计结果不同。
    threshold = 60;
    std::cout << "reference=" << count_matching(numbers, by_reference)
              << ", value=" << count_matching(numbers, by_value) << '\n';

    std::istringstream input{"1 2"};
    std::vector<std::unique_ptr<Shape>> shapes;
    // 读取成功后才加入形状；流结束或失败时不使用未成功读取的 id。
    for (int id; input >> id;)
        // 先构造拥有 Shape 的 unique_ptr 临时对象，再交给容器；容器扩容抛异常时资源也有所有者。
        // 保留 C++11 写法；C++14 起可用 make_unique 完成同类构造。
        shapes.push_back(std::unique_ptr<Shape>{new Shape{id}});
    // 用无捕获 lambda 指定一次操作，复用同一遍历函数完成绘制与旋转。
    for_all(shapes, [](Shape& shape) { shape.draw(); });
    for_all(shapes, [](Shape& shape) { shape.rotate(45); });
    // 同一个遍历函数也适用于借用指针，所有权仍保留在 shapes 中。
    std::vector<Shape*> borrowed;
    // get() 不转移所有权；借用指针仅在 shapes 中对应对象仍存活时有效。
    for (const auto& shape : shapes) borrowed.push_back(shape.get());
    for_all(borrowed, [](Shape& shape) { shape.draw(); });
}
```

实际输出：

```text
below 42=1
before Backus=1
reference=3, value=1
shape=1, angle=0
shape=2, angle=0
shape=1, angle=45
shape=2, angle=45
```

## 5.6 变参模板（Variadic Templates）

书第 66 页起；PDF 第 77 页起。

变参模板（variadic template）接受任意数量、不同类型的模板实参。
`typename... Tail` 声明类型参数包，`tail...` 展开对应函数实参包。

实现通常取出首个参数（head），处理后把余下参数（tail）交给下一次调用。

原书将单项操作 `g()` 与递归遍历 `f()` 分开。下面补上 `<iostream>`，并把 `g` 定义放到 `f` 之前，避免定义期名字查找的歧义。

```cpp
#include <iostream>
template<typename T>
void g(T x) { std::cout << x << ' '; }
void f() {}
template<typename T, typename... Tail>
void f(T head, Tail... tail)
{
    g(head);
    f(tail...);
}
int main()
{
    std::cout << "first: ";
    f(1, 2.2, "hello");
    std::cout << "\nsecond: ";
    f(0.2, 'c', "yuck!", 0, 1, 2);
    std::cout << '\n';
}
```

原版本每项后有空格；下方补充实现合并单项输出，去掉尾随空格，保持原始实参类型、次序和显示内容。

本例把原文的 `g(head)` 输出操作合并到 `write_values()`。
调用 `write_values(output, 1, 2.2, "hello")` 时，先输出整数，再处理浮点数与字符串，最后调用空参数重载。

空参数重载必须可见，用于终止递归。
`sizeof...(tail)` 查询剩余参数数目，以避免尾随空格。

变参模板与 `printf` 一样能处理混合实参，但无需用格式字符串指定实参类型。每个实参仍须支持模板体要求的流插入操作。
灵活接口的代价是：若要表达复杂参数约束，可能需要更复杂的模板检查。标准库广泛使用这项能力。

同一类型的普通数据列表通常应使用 `initializer_list`，无需变参模板。

完整示例：[源文件](../examples/05_templates/05_06_variadic_templates_and_recursive_expansion.cpp)。最低标准：C++11。

```cpp
// 对应《A Tour of C++》§5.6，原书第 66—67 页。
// 来源说明：递归对照：保留原参数类型与次序，合并原书 f/g 操作，并省去尾随空格。
// 学习重点：异类参数包的展开、递归和终止重载。
// 最低标准：C++11。参数包逐次展开，空参数重载终止递归。
#include <cassert>
#include <iostream>
#include <sstream>
#include <string>

// 空参数重载是递归终点；先声明它，使模板中的递归调用能够找到它。
void write_values(std::ostream&) {}

// Head 表示首项类型，Tail 是剩余类型包；各项不需要转换为共同类型。
template<typename Head, typename... Tail>
void write_values(std::ostream& output, const Head& head, const Tail&... tail)
{
    // 每项都必须支持流插入；const 引用避免为输出复制任意大小的实参。
    output << head;
    // sizeof... 在编译期得到剩余参数数目；只在后面还有参数时输出分隔空格。
    if (sizeof...(tail) != 0) output << ' ';
    // tail... 展开剩余实参，再次选择相应重载；实例化发生在编译期，字符输出仍在运行期执行。
    write_values(output, tail...);
}

int main()
{
    std::ostringstream first;
    std::ostringstream second;
    // 混合 int、double 与字符串使用同一入口；同类数据列表通常优先考虑 initializer_list。
    write_values(first, 1, 2.2, "hello");
    write_values(second, 0.2, 'c', "yuck!", 0, 1, 2);
    // 字符串流把输出保存为文本；断言检查格式与参数顺序，不把输出的浮点文本当作浮点精确相等证明。
    assert(first.str() == "1 2.2 hello");
    assert(second.str() == "0.2 c yuck! 0 1 2");
    std::cout << "first: " << first.str() << '\n';
    std::cout << "second: " << second.str() << '\n';
}
```

实际输出：

```text
first: 1 2.2 hello
second: 0.2 c yuck! 0 1 2
```

## 5.7 别名（Aliases）

书第 67 页起；PDF 第 78 页起。

别名（alias）为已有类型提供另一个名称，不创建新类型。

标准头 `<cstddef>` 提供 `std::size_t`，它是表示大小的无符号整数类型。
底层类型由实现决定，可能是 `unsigned int`、`unsigned long` 等。
程序应使用这个名字，避免假定其底层类型。

参数化类型通常公开与模板实参有关的类型名称。
标准库容器用 `value_type` 表示元素类型；例如 `vector<int>::value_type` 是 `int`。
依赖模板参数的嵌套类型需要在适当位置用 `typename` 指明它是类型。

`ElementType<Container>` 把这条查询规则封装为别名模板，让算法据此声明结果容器。
映射容器的 `value_type` 是键值对，而不是单独的 mapped type。

别名也能固定原模板的部分或全部参数。
`StringMap<Value>` 将 `std::map` 的键类型固定为字符串，调用者只需选择值类型。
`StringMap<int>` 与 `std::map<std::string, int>` 是同一个类型。

这样既能减少书写，也能隐藏具体模板的选择细节。

C++11 的 `using` 能直接表达别名模板。
更早的 `typedef` 可以声明普通类型别名，但不能直接声明这种带参数的别名模板。

原书的别名主线包括普通别名、嵌套类型、别名模板、算法结果类型及固定键类型的自定义 `Map`。

```cpp
// 示意：某实现可以这样定义 size_t，不能用此行替换标准头文件的定义。
using size_t = unsigned int;
```

```cpp
// 接口片段：省略的容器/算法实现需另行提供；Vector 必须支持所需默认构造。
template<typename T>
class Vector { public: using value_type = T; };
template<typename C>
using Element_type = typename C::value_type;
template<typename Container>
void algo(Container& c)
{
    Vector<Element_type<Container>> vec;
}
template<typename Key, typename Value>
class Map {};
template<typename Value>
using String_map = Map<std::string, Value>;
String_map<int> m;
```

原书 `Map` 只给出省略内容的模板草图，不能据此推断完整容器行为。下方将它替换为 `std::map`，将结果容器替换为 `std::vector`；这属于可运行的标准库对照。

完整示例：[源文件](../examples/05_templates/05_07_type_aliases_and_alias_templates.cpp)。最低标准：C++11。

```cpp
// 对应《A Tour of C++》§5.7，原书第 67—68 页。
// 来源说明：别名对照：std::map/vector 代替原书 Map/Vector 草图；原别名片段见文档。
// 学习重点：普通别名、依赖类型名称与部分绑定的别名模板。
// 最低标准：C++11。别名不创建新类型；别名模板可以固定部分参数。
#include <cassert>
#include <cstddef>
#include <iostream>
#include <map>
#include <string>
#include <type_traits>
#include <vector>

// value_type 是容器公开的元素类型；C++11 中 typename 指明该依赖名称是类型。
template<typename Container>
using ElementType = typename Container::value_type;

// 别名模板固定键类型为 string，只留下值类型供调用者选择；不会产生新的包装类型。
template<typename Value>
using StringMap = std::map<std::string, Value>;

template<typename Container>
std::vector<ElementType<Container>> copy_elements(const Container& container)
{
    // 从源容器的迭代器范围拷贝构造结果，元素类型通过别名取得；结果拥有自己的元素。
    return std::vector<ElementType<Container>>{container.begin(), container.end()};
}

int main()
{
    // size_t 的底层无符号整数类型与宽度由实现决定；使用别名表示标准大小类型，无需猜测位宽。
    using Count = std::size_t;
    // 三个编译期断言分别验证普通别名、元素类型查询与固定模板实参，不需要运行期类型转换。
    static_assert(std::is_same<Count, std::size_t>::value, "same type");
    static_assert(std::is_same<ElementType<std::vector<int>>, int>::value, "element type");
    static_assert(std::is_same<StringMap<int>, std::map<std::string, int>>::value, "bound key");
    const std::vector<int> numbers{2, 3};
    const auto copied = copy_elements(numbers);
    StringMap<int> counts{{"cpp", 2}, {"templates", 3}};
    const Count size = copied.size();
    // 断言检查拷贝结果的元素数量和值，别名本身没有改变容器的存储行为。
    assert(size == 2 && copied[1] == 3);
    std::cout << "copied size=" << size << '\n';
    // map::at 查询已存在的键，缺失时抛异常；它不会像 operator[] 那样补入默认值。
    std::cout << "cpp=" << counts.at("cpp") << '\n';
}
```

实际输出：

```text
copied size=2
cpp=2
```

## 5.8 模板编译模型（Template Compilation Model）

书第 68 页起；PDF 第 79 页起。

C++11 模板主要根据模板体怎样使用参数来检查类型，而不是先用显式约束接口检查所有要求。
只要实参支持实际用到的操作，相关实例化就可以成立；这是一种编译期的按操作检查（原文称 duck typing）。

**补充示例：** 原书 §5.8 没有 `twice` 或 `Score` 程序。
例子中 `int` 和自定义 `Score` 都能相加，同一 `twice()` 就能用于二者，不要求继承关系。

原文把模板的编译期工作描述为对类型和值进行操作：信息来自多处定义与调用，不需要为了传递类型信息而引入运行期对象。
运行期的值仍放在有类型的对象中，必须符合该对象的类型要求。
模板函数本身也可以生成操作运行期对象的代码。

常见包含模型要求实例化处能看到模板定义。
仅有函数声明不足以生成任意未知实参的实现；因此 `<vector>` 提供 `vector` 的定义，用户模板通常也放在头文件中。
示例把定义写在同一源文件、调用之前，展示这种可见性。

依赖参数的错误可能到实例化时才被发现。
诊断同时涉及模板定义、实参和调用位置，因此信息往往较长，出现也较晚。
非依赖名称及明显语法错误仍可在定义模板时检查，不能把“延迟检查”理解为整个模板直到调用才被解析。

**编译模型边界：** 原文及 Advice 第 20 条使用“模板没有独立编译”的概括，指这里采用的包含模型。
C++11 已支持显式实例化：若预先限制支持的实参集合，可以把相应实例化定义放在实现文件，其他翻译单元通过声明使用。

本节不把原文概括扩展为“语言禁止所有模板分离实现”。

完整示例：[源文件](../examples/05_templates/05_08_template_instantiation_and_operator_requirements.cpp)。最低标准：C++11。

```cpp
// 对应《A Tour of C++》§5.8，原书第 68 页。
// 来源说明：补充示例：原书编译模型节没有 twice/Score 程序，本代码展示实例化操作要求。
// 学习重点：模板定义可见性与实例化时的操作要求。
// 最低标准：C++11。模板定义位于调用之前，具体操作随实例化检查。
#include <cassert>
#include <iostream>

struct Score {
    int value;
};

// 自定义类型提供自身的加法运算；返回新的 Score，而不是修改两个输入。
Score operator+(Score left, Score right)
{
    return Score{left.value + right.value};
}

// 实例化通常需要可见的完整定义，所以本例把模板体写在调用之前；只给声明无法生成未知实参的实现。
template<typename T>
T twice(const T& value)
{
    // 这条依赖 T 的表达式按具体实参检查；类型不支持加法时，对应调用无法实例化。
    return value + value;
}

int main()
{
    // int 使用内置加法，Score 使用自定义加法；模板根据操作能力复用代码，无需共同基类或虚调用。
    const int number = twice(21);
    const Score score = twice(Score{7});
    // 断言同时核对两个实例的结果，类型不同而算法的加倍意图相同。
    assert(number == 42 && score.value == 14);
    std::cout << "int=" << number << '\n';
    std::cout << "score=" << score.value << '\n';
}
```

实际输出：

```text
int=42
score=14
```

## 5.9 建议（Advice）

书第 68 页起；PDF 第 79 页起。

以下保留原文 20 条建议的顺序。
第 8、20 条须结合 C++11 语境理解。
**补充示例：** 原书 Advice 没有工厂或同类求和程序。
示例用函数模板推导策略类的参数，并用初始化列表处理同类数据。

1. 本章内容在 [Stroustrup,2013] 第 20—29 章有更详细的说明。
2. 用模板表达适用于多种实参类型的算法（§5.1）。
3. 用模板表达容器（§5.2）。
4. 用模板提高代码的抽象层次（§5.2）。
5. 定义模板前，先设计并调试一个非模板版本，再通过参数化推广其用途。
6. 模板保持类型安全，但依赖实参的检查发生较晚（§5.4）。
7. 模板传递实参类型时不会丢失类型信息。
8. 用函数模板推导类模板所需的实参类型（§5.3）；示例的工厂函数应用此做法。
9. 模板提供通用的编译期编程机制（§5.4）。
10. 设计模板时，仔细考虑实参应满足的概念与要求（§5.4）。
11. 把概念作为设计工具（§5.4）。
12. 把函数对象作为算法实参（§5.5）。
13. 某处需要短小且不必复用的函数对象时，用 lambda（§5.5）。
14. 虚成员函数自身不能是成员函数模板；类模板可以拥有普通虚成员函数。
15. 用模板别名简化书写并隐藏实现细节（§5.7）。
16. 需要数量可变、类型各异的函数实参时，使用变参模板（§5.6）。
17. 对同类实参列表优先使用初始化列表，不要为此使用变参模板（§5.6）。
18. 使用模板时，确保定义可见，不只是声明可见（§5.8）。
19. 模板提供编译期的按操作检查（§5.8）。
20. 模板没有独立编译：每个使用模板的翻译单元都应 `#include` 模板定义。

第 20 条保留原书的概括，具体限制是本章采用的包含模型；C++11 显式实例化的边界见 §5.8。

C++17 补充：类模板实参推导（CTAD）为某些直接构造提供了新选择。
它不改变第 8 条在 C++11 中通过函数模板推导参数的历史含义。

完整示例：[源文件](../examples/05_templates/05_09_factory_type_deduction_and_initializer_lists.cpp)。最低标准：C++11。

```cpp
// 对应《A Tour of C++》§5.9，原书第 68—69 页。
// 来源说明：补充示例：原书 Advice 没有工厂或求和程序，本代码应用参数推导与同类列表建议。
// 学习重点：函数模板推导类模板参数，同类实参优先用初始化列表。
// 最低标准：C++11。用函数模板推导类模板参数；同类数据用初始化列表。
#include <algorithm>
#include <cassert>
#include <initializer_list>
#include <iostream>
#include <numeric>
#include <vector>

// 先把判定操作表达为有名称的策略对象，状态随对象传递，算法不依赖外部全局阈值。
template<typename T>
class LessThan {
public:
    explicit LessThan(T value) : value_(value) {}
    bool operator()(const T& value) const { return value < value_; }
private:
    T value_;
};

// C++11 通过函数实参推导 T，再构造相应类模板实例；这不是 C++17 才加入的类模板实参推导。
template<typename T>
LessThan<T> make_less_than(T value)
{
    return LessThan<T>{value};
}

// 同类整数用 initializer_list 表达；它是对只读元素的视图，本例不把其元素引用保留到调用之后。
int total(std::initializer_list<int> values)
{
    // 初值 0 决定用 int 累加，本例的和在其表示范围内；通用代码仍须选择范围足够的累加类型。
    return std::accumulate(values.begin(), values.end(), 0);
}

int main()
{
    const std::vector<int> numbers{1, 2, 3, 4};
    // 工厂函数从 3 推导出 int，无需在调用处重复写 LessThan<int>。
    const auto predicate = make_less_than(3);
    // 标准算法接收函数对象决定哪些元素符合条件，不需要为每个阈值重写遍历。
    const auto count = std::count_if(numbers.begin(), numbers.end(), predicate);
    // 断言验证策略只计入 1、2 两项，并检查同类列表求和为 6，分别落实原书的两条建议。
    assert(count == 2 && total({1, 2, 3}) == 6);
    std::cout << "below 3=" << count << '\n';
    std::cout << "homogeneous sum=" << total({1, 2, 3}) << '\n';
}
```

实际输出：

```text
below 3=2
homogeneous sum=6
```

**编译与验证**

在本目录的上一级 `a-tour-of-cpp-1st-edition/` 中执行，例如：

```bash
clang++ -std=c++23 -Wall -Wextra -Wpedantic -Wshadow -Werror -pthread examples/05_templates/05_01_class_templates_and_type_parameters.cpp -o /tmp/05_01_class_templates_and_type_parameters
/tmp/05_01_class_templates_and_type_parameters
```

本章全部 10 个程序已使用上述警告选项编译、运行，均无警告且正常退出。
原文对应示例另外按 C++11 编译运行；第 5 章的 concepts 补充示例按 C++20 编译运行。
