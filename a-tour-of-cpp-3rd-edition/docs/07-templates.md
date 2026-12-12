# 第 7 章 模板（Templates）

原书题记：“Your quote here.”——B. Stroustrup。

来源：*A Tour of C++*，第三版，2022 年出版、2023 年版权。
书第 87—102 页；PDF 第 100—115 页。
ISBN：9780136816485。

正文按第三版 C++20 语境整理，后续标准差异另行标注。
完整模块示例以 C++23 编译运行；原核心标准另行标注。
标准库代码保留 `import std;`，按 C++23 标准模块构建；兼容方式见附录 A。

原书片段保留类型、任务和数据；省略的应用接口在相邻文字中说明。
除显式头文件或完整程序外，标准库片段以 `import std;`、`using namespace std;` 为上下文；字面量后缀需另引入相应子命名空间。
下方完整补充示例用于补全输入、资源管理或展示边界，不等于逐字原书实现。

## 7.1 引言（Introduction）

书第 87 页起；PDF 第 100 页起。

`vector` 表示一组元素，不必绑定到 `double`。
模板（template）把类型、值等信息作为参数。
给出实参后，通用的模板定义就能形成具体的类或函数。

同一存储接口可保存整数、字符串或用户类型。
这些实例保留各自的元素类型，不必转换到共同基类。
本节补充 Storage 的访问结果使用底层容器的 `const_reference`。

本章介绍语言机制；第 8 章讨论泛型编程技术。
第 10—18 章展示这些机制在标准库中的应用。

普通元素的 `const_reference` 是只读引用。
`std::vector<bool>` 的 const 访问返回 bool 值，不是 `const bool&`。
按容器的关联类型返回结果，可避免引用临时 bool。

完整补充示例：[源文件](../examples/07_templates/07_01_type_parameterized_storage.cpp)。
完整模块补充：C++23；不含模块导入时的最低标准为 C++11。

```cpp
// 对应《A Tour of C++》第三版 §7.1，书第 87 页起。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11；主题：引言。
#include <cassert>
import std;

// 类型参数把存储接口与元素类型分开。
template<typename T>
struct Storage {
    std::vector<T> values;
    typename std::vector<T>::const_reference first() const { return values.at(0); }
};

int main()
{
    Storage<int> numbers{{4, 8}};
    Storage<std::string> words{{"templates", "types"}};
    Storage<bool> bits{{true, false}};
    // vector<bool> 的 const_reference 是 bool，读取结果按值保存。
    const bool bit = bits.first();
    assert(numbers.first() == 4 && words.first() == "templates" && bit);
    std::cout << numbers.first() << ' ' << words.first() << '\n';
    std::cout << std::boolalpha << "bit=" << bit << '\n';
}
```

实际输出：

```text
4 templates
bit=true
```

## 7.2 参数化类型（Parameterized Types）

书第 88 页起；PDF 第 101 页起。

类模板把固定元素类型换成类型参数 `T`。
类型参数声明中，`class` 与 `typename` 等价。
在类外定义成员时，仍需写出模板前缀，并用 `Vector<T>` 指明所属类。

原例用 `T*` 保存数组，并以 `new[]`、`delete[]` 管理资源。
原书非成员 `begin(x)` 返回 `&x[0]`，`end(x)` 返回 `&x[0]+x.size()`。
由于这个 Vector 的下标会检查，大小为零时两者都会抛异常；并不是有效的空范围。
完整例以 `data()` 直接返回 new[] 所得位置，空数组的首尾相同；另补 const 重载。
构造函数拒绝负大小；下标操作检查索引。
拷贝、移动操作在原例中尚未补全。

完整例保留 `T*`、`new T[s]` 和 `delete[]`，拒绝负大小和越界。
原书省略拷贝与移动，本例将它们禁用，避免默认浅拷贝重复释放。
`new T[s]` 默认初始化标量；本例先给标量赋值，再读取。

| 原文实例 | 保存内容 |
|---|---|
| `Vector<char>(200)` | 200 个字符 |
| `Vector<std::string>(17)` | 17 个字符串 |
| `Vector<std::list<int>>(45)` | 45 个整数链表 |

嵌套模板结束符可连续写成 `>>`，自 C++11 起有效。

普通元素的 const 下标返回只读引用；非 const 下标返回可写引用。
接口使用容器的 `reference`、`const_reference`，不固定为 `T&`。
引用的有效期受所属容器和迭代器失效规则约束。

`std::vector<bool>` 是特化，非 const 下标返回可写代理对象。
它的 const 下标返回 bool 值，不是 `const bool&`。
若强制返回 `const bool&`，会引用已经销毁的临时值。

范围 for 需要适当的 `begin()`、`end()`。
原例的 `&x[0]` 对空容器仍会访问索引零。
本例转发标准迭代器，支持空范围与 const 范围。

列表、映射、散列表也可按元素或键值类型参数化。
模板结合实参形成具体实例，也称特化。
使用模板本身不要求额外的运行期类型分派。

编译器在实例化时生成需要的代码，详见 §8.5。
原书比较手写代码与模板代码的生成质量。
相同机器指令与最佳性能并非语言标准保证。

完整补充示例：[源文件](../examples/07_templates/07_02_vector_interfaces_and_empty_ranges.cpp)。
完整模块补充：C++23；不含模块导入时的最低标准为 C++11。

```cpp
// 对应《A Tour of C++》第三版 §7.2，书第 88 页起。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11；主题：参数化类型。
#include <cassert>
import std;

template<typename T>
class Vector {
public:
    explicit Vector(int size);
    ~Vector() { delete[] elem_; }
    // 原书省略拷贝、移动操作；本例禁用它们，避免默认浅拷贝重复释放。
    Vector(const Vector&) = delete;
    Vector& operator=(const Vector&) = delete;
    T& operator[](int index)
    {
        if (index < 0 || size_ <= index) throw std::out_of_range{"Vector::operator[]"};
        return elem_[index];
    }
    const T& operator[](int index) const;
    int size() const { return size_; }
    T* data() { return elem_; }
    const T* data() const { return elem_; }
private:
    T* elem_;
    int size_;
};

template<typename T>
Vector<T>::Vector(int size)
{
    if (size < 0) throw std::length_error{"Vector constructor: negative size"};
    // 保留原书默认初始化；读取标量前必须先赋值。
    elem_ = new T[size];
    size_ = size;
}

template<typename T>
const T& Vector<T>::operator[](int index) const
{
    if (index < 0 || size_ <= index) throw std::out_of_range{"Vector::operator[]"};
    return elem_[index];
}

template<typename T>
T* begin(Vector<T>& values) { return values.data(); }
template<typename T>
T* end(Vector<T>& values) { return values.data() + values.size(); }
template<typename T>
const T* begin(const Vector<T>& values) { return values.data(); }
template<typename T>
const T* end(const Vector<T>& values) { return values.data() + values.size(); }

int main()
{
    Vector<char> chars(200);
    Vector<std::string> words(17);
    Vector<std::list<int>> lists(45);
    chars[0] = 'C';
    words[0] = "generic";
    words[1] = "vector";
    lists[0].push_back(7);
    const auto& read_only = words;
    // 展示赋过值的两项；所有 17 项均可按范围 for 遍历。
    std::cout << read_only[0] << '\n' << read_only[1] << '\n';
    int visited = 0;
    for (const auto& word : read_only) { static_cast<void>(word); ++visited; }
    assert(visited == 17 && chars.size() == 200 && lists.size() == 45);
    Vector<int> empty(0);
    assert(begin(empty) == end(empty));
    bool negative_rejected = false;
    try { Vector<int> bad(-1); }
    catch (const std::length_error&) { negative_rejected = true; }
    bool bounds_rejected = false;
    try { static_cast<void>(words[words.size()]); }
    catch (const std::out_of_range&) { bounds_rejected = true; }
    assert(negative_rejected && bounds_rejected && chars[0] == 'C');
    std::cout << "nested=" << lists[0].front() << " empty=" << empty.size() << '\n';
    std::cout << "negative/bounds rejected\n";
    Vector<bool> bits(1);
    bits[0] = true;
    const auto& read_only_bits = bits;
    // 裸 bool 数组返回真正的 bool 引用，没有标准 vector<bool> 的代理。
    const bool bit = read_only_bits[0];
    assert(bit);
    std::cout << std::boolalpha << "bit=" << bit << '\n';
}
```

实际输出：

```text
generic
vector
nested=7 empty=0
negative/bounds rejected
bit=true
```

### 7.2.1 受约束的模板实参（Constrained Template Arguments）

书第 89 页起；PDF 第 102 页起。

**原书片段与必要补全**（书第89—90页）。

```cpp
template<typename T>
concept Element = copyable<T>; // 原书以 copyable 近似说明元素要求。
template<Element T>
class Vector; // 参数化 Vector 的其余成员见 §7.2。
```

原书的 Element 只近似表达可拷贝。本节完整例额外加入默认初始化要求；这是补充约束，不是原书定义。


容器的元素必须满足它实际提供的操作要求。
`template<Element T>` 表示：类型 `T` 必须满足 `Element`。
这种编译期谓词称为概念（concept）。

原书以 `copyable` 近似表示可拷贝的元素要求。
如果还要按大小构造容器，就必须另行检查元素的默认初始化。
本例组合这两项要求，避免通过接口检查后仍无法构造。

`int` 可拷贝；`std::thread` 只能移动，因此不满足要求。
标准容器按具体成员操作规定元素要求，未统一要求可拷贝。
本例的约束只代表这个教学容器。

C++20 引入语言层面的 concepts。
此前通常把要求写在文档中，违反要求的错误则要等到实例化时才发现。
未约束模板仍进行类型检查，只是错误可能出现较晚。

约束在使用点筛选实参，通常能让错误出现在更接近调用处的位置。
概念检查发生在编译期，不引入运行期检查。

完整补充示例：[源文件](../examples/07_templates/07_02_01_copyable_element_constraints_cpp20.cpp)。
完整模块补充：C++23；不含模块导入时的最低标准为 C++20。

```cpp
// 对应《A Tour of C++》第三版 §7.2.1，书第 89 页起。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20；主题：受约束的模板实参。
#include <cassert>
import std;

// 按大小构造容器并支持拷贝，需要满足这两组操作要求。
template<typename T>
concept Element = std::copyable<T> && std::default_initializable<T>;

template<Element T>
struct CopyVector {
    explicit CopyVector(std::size_t size) : values(size) {}
    std::vector<T> values;
};

int main()
{
    static_assert(Element<int>);
    static_assert(!Element<std::thread>);
    CopyVector<int> first(2);
    first.values[0] = 9;
    auto second = first;
    second.values[0] = 3;
    assert(first.values[0] == 9 && second.values[0] == 3);
    std::cout << "copy independent: " << first.values[0] << ' ' << second.values[0] << '\n';
    std::cout << "thread rejected by Element\n";
}
```

实际输出：

```text
copy independent: 9 3
thread rejected by Element
```

### 7.2.2 值模板实参（Value Template Arguments）

书第 90 页起；PDF 第 103 页起。

**原书片段与必要补全**（书第90—91页）。

```cpp
template<typename T, int N>
struct Buffer {
    constexpr int size() { return N; }
    T elem[N];
};
Buffer<char,1024> glob;
void fct() { Buffer<int,10> buf; (void)buf; }
template<char* s>
void outs() { cout << s; }
char arr[] = "Weird workaround!";
void use() { outs<arr>(); }
```

保留内嵌 C++ 数组、int 大小参数、具名字符数组及原输出文本。完整例的 std::array、零长度数组和结构化 FixedString 属于现代对照。`outs<"straightforward use">()` 对指针参数非法；它与 C++20 的按值结构化参数不是同一用法。


模板还可接受值，即非类型模板参数（NTTP）。
`Buffer<T, N>` 把元素类型与固定大小一起写进类型。
大小由常量表达式指定，内嵌数组无需动态分配。

全局对象具有静态存储期；普通局部对象具有自动存储期。
原书把后者称为“在栈上”，具体位置属于实现细节。
本例用 `std::array`，也支持大小为零的缓冲区。

字符串字面量不能直接作为 `const char*` 的模板实参。
原书通过具名字符数组传递地址，绕过这个限制。
数组所指内容仍可变化；模板固定的是它的地址。

C++20 允许结构化类类型作为非类型模板参数。
补充示例用公开的字符数组保存字符串，按值传递字符内容。
这没有取消字符串字面量作为指针实参的限制。

固定缓冲区和具名数组写法最低为 C++11。
这个完整程序还展示结构化字符串参数，最低为 C++20。

完整补充示例：[源文件](../examples/07_templates/07_02_02_fixed_buffers_and_string_values_cpp20.cpp)。
完整模块补充：C++23；不含模块导入时的最低标准为 C++20。

```cpp
// 对应《A Tour of C++》第三版 §7.2.2，书第 90 页起。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20；主题：值模板实参。
#include <cassert>
import std;

template<typename T, std::size_t N>
struct Buffer {
    std::array<T, N> elements{};
    constexpr std::size_t size() const { return N; }
};

Buffer<char, 1024> global_buffer;
char message[] = "Weird workaround!";

template<const char* Text>
void write_address_text() { std::cout << Text << '\n'; }

// C++20：公开、非 mutable 的字符数组使这个类型满足结构化类型要求。
template<std::size_t N>
struct FixedString {
    char data[N]{};
    constexpr FixedString(const char (&text)[N])
    {
        for (std::size_t i = 0; i < N; ++i) data[i] = text[i];
    }
};

template<FixedString Text>
void write_value_text() { std::cout << Text.data << '\n'; }

int main()
{
    Buffer<int, 10> local_buffer;
    Buffer<int, 0> empty_buffer;
    assert(local_buffer.elements[0] == 0 && empty_buffer.size() == 0);
    std::cout << "sizes=" << global_buffer.size() << ',' << local_buffer.size() << '\n';
    write_address_text<message>();
    write_value_text<"value string">();
}
```

实际输出：

```text
sizes=1024,10
Weird workaround!
value string
```

### 7.2.3 模板实参推导（Template Argument Deduction）

书第 91 页起；PDF 第 104 页起。

**原书片段与必要补全**（书第91—93页）。

```cpp
pair<int,double> p = {1, 5.2};
pair p2 = {1, 5.2};
// 以下使用本节带 initializer_list 和迭代器构造函数的 Vector。
Vector v1{1, 2, 3};
Vector v2 = v1;
auto p3 = new Vector{1, 2, 3};
Vector<int> v3(1);
Vector<string> vs{"Hello", "World"};
Vector vs1{"Hello", "World"};
Vector vs2{"Hello"s, "World"s};
Vector<string> vs4{"Hello"s, "World"};
```

这些对象使用 §7.2.3 补充构造函数后的可拷贝 Vector，与 §7.2 的省略版不同。`p3` 是原书原始指针写法，完整例及时交给 unique_ptr 管理。PDF 第 105 页把 vs1 注释为 `Vector<const char[6]>`，实际按值推导为 `Vector<const char*>`。


类模板实参推导（CTAD）自 C++17 起可用。
构造函数、拷贝初始化等能提供推导信息时，就可以省略模板实参。
例如 `std::pair{1, 5.2}` 推导为 `pair<int, double>`。

初始化列表可推导元素类型，复制对象可推导源对象类型。
动态分配表达式也可以推导；所有权仍应用智能指针管理。
只有大小参数的构造函数不能据此推导元素类型。

| 写法 | 结果或要求 |
|---|---|
| `Vector{1, 2, 3}` | `Vector<int>` |
| `Vector<std::string>{"Hello", "World"}` | 显式指定字符串元素 |
| `Vector{"Hello", "World"}` | 本例推导为 `Vector<const char*>` |
| `Vector{"Hello"s, "World"s}` | 推导为 `Vector<std::string>` |
| 混用 `std::string` 与字符串字面量 | 无法推导统一元素类型 |
| `Vector<int>(1)` | 大小构造需要显式元素类型 |

字符串字面量本身是 `const char[N]`，包含终止零。
但这里按值推导初始化列表元素时，会退化为指针。
书第 92 页的 `Vector<const char[6]>` 注释有误。

通过一对迭代器构造时，`T` 不一定出现在可推导的位置。
推导指引（deduction guide）可由迭代器的值类型确定 `T`。
本例用 `iterator_traits`，也支持原始指针迭代器。
原书的指引本身为 `template<typename Iter> Vector(Iter,Iter) -> Vector<typename Iter::value_type>;`。
它依赖迭代器成员类型，不能直接用于没有该成员的原始指针。
原书随后用 `Vector v1{1,2,3,4,5}`，
`Vector v2(v1.begin(),v1.begin()+2)` 得到两个整数，
`Vector v3{v1.begin(),v1.begin()+2}` 则得到两个迭代器元素。
`Vector v3(9,17)` 没有可推导的元素类型；不是有效的尺寸构造调用。

圆括号调用范围构造；花括号优先考虑初始化列表构造。
因此 `{first, last}` 可得到“两个迭代器元素”的容器。
它并不一定表示迭代器指定的范围。

原书的两个整数例未提供可用的元素类型推导依据。
设计模板时应尽量减少对复杂推导指引的依赖。
混合类型和缺少推导信息的失败例均已单独编译验证。

完整补充示例：[源文件](../examples/07_templates/07_02_03_ctad_initializers_and_deduction_guides.cpp)。
完整模块补充：C++23；不含模块导入时的最低标准为 C++17。

```cpp
// 对应《A Tour of C++》第三版 §7.2.3，书第 91 页起。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++17；主题：模板实参推导。
#include <cassert>
import std;

template<typename T>
class Vector {
public:
    explicit Vector(std::size_t size) : values_(size) {}
    Vector(std::initializer_list<T> values) : values_(values) {}
    template<typename Iter>
    Vector(Iter first, Iter last) : values_(first, last) {}
    std::size_t size() const { return values_.size(); }
    auto begin() { return values_.begin(); }
    auto end() { return values_.end(); }
private:
    std::vector<T> values_;
};

// 迭代器构造参数不能直接推导出 T，由推导指引补充信息。
template<typename Iter>
Vector(Iter, Iter) -> Vector<typename std::iterator_traits<Iter>::value_type>;

int main()
{
    using namespace std::string_literals;
    std::pair pair{1, 5.2};
    static_assert(std::is_same_v<decltype(pair), std::pair<int, double>>);
    Vector values{1, 2, 3, 4, 5};
    Vector copied = values;
    auto owned = std::unique_ptr<Vector<int>>{new Vector{1, 2, 3}};
    Vector<int> sized(1);
    Vector literal_words{"Hello", "World"};
    Vector words{"Hello"s, "World"s};
    Vector<std::string> mixed{"Hello"s, "World"};
    static_assert(std::is_same_v<decltype(literal_words), Vector<const char*>>);
    static_assert(std::is_same_v<decltype(words), Vector<std::string>>);
    Vector range(values.begin(), values.begin() + 2);
    Vector iterator_values{values.begin(), values.begin() + 2};
    static_assert(std::is_same_v<decltype(iterator_values), Vector<std::vector<int>::iterator>>);
    assert(range.size() == 2 && iterator_values.size() == 2);
    assert(copied.size() == 5 && owned->size() == 3 && sized.size() == 1);
    std::cout << "pair=" << pair.first << ',' << pair.second << '\n';
    std::cout << "range=" << range.size() << " iterator elements=" << iterator_values.size() << '\n';
    std::cout << "literal=const char* strings=" << words.size() << " mixed=" << mixed.size() << '\n';
}
```

实际输出：

```text
pair=1,5.2
range=2 iterator elements=2
literal=const char* strings=2 mixed=2
```

## 7.3 参数化操作（Parameterized Operations）

书第 93 页起；PDF 第 106 页起。

模板也可用于参数化算法和其他操作。
标准库既对数据类型进行参数化，也对处理数据的操作进行参数化。
这些操作常采用以下三种形式。

| 形式 | 特点 |
|---|---|
| 函数模板 | 由参数类型生成具体函数 |
| 函数对象 | 对象携带数据，通过 `operator()` 调用 |
| lambda 表达式 | 在使用处生成函数对象 |

本例让三种形式完成同一个阈值比较。
下面分别讨论推导、保存状态和捕获规则。

完整补充示例：[源文件](../examples/07_templates/07_03_three_callable_forms.cpp)。
完整模块补充：C++23；不含模块导入时的最低标准为 C++11。

```cpp
// 对应《A Tour of C++》第三版 §7.3，书第 93 页起。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11；主题：参数化操作。
#include <cassert>
import std;

template<typename T>
bool below(T value, T limit) { return value < limit; }

struct Below {
    int limit;
    // 状态随函数对象传递，无需全局阈值变量。
    bool operator()(int value) const { return value < limit; }
};

int main()
{
    int limit = 5;
    Below predicate{limit};
    auto lambda = [limit](int value) { return value < limit; };
    const bool first = below(3, limit);
    const bool second = predicate(3);
    const bool third = lambda(3);
    assert(first && second && third);
    std::cout << std::boolalpha << first << ' ' << second << ' ' << third << '\n';
}
```

实际输出：

```text
true true true
```

### 7.3.1 函数模板（Function Templates）

书第 93 页起；PDF 第 106 页起。

**原书片段与必要补全**（书第93—94页）。

```cpp
template<typename Sequence, typename Value>
Value sum(const Sequence& s, Value v)
{
    for (const auto& x : s) v += x;
    return v;
}
// vi: Vector<int>；ld: list<double>；vc: vector<complex<double>>。
void user(Vector<int>& vi, list<double>& ld, vector<complex<double>>& vc)
{
    int x = sum(vi,0);
    double d = sum(vi,0.0);
    double dd = sum(ld,0.0);
    auto z = sum(vc,complex{0.0,0.0});
    (void)x; (void)d; (void)dd; (void)z;
}
```

四种序列／初值组合保持原书任务。完整例用标准 vector<int> 补齐可运行输入，属于存储实现对照；不会改变累加器选择规则。


函数模板可对任意适合范围 for 的序列求和。
序列类型与累加器类型分别由函数实参推导。
调用者通过初值指定累加器的类型和起点。

| 序列与初值 | 累加方式 |
|---|---|
| 整数序列、`0` | 用 `int` 累加 |
| 整数序列、`0.0` | 用 `double` 累加 |
| `list<double>`、`0.0` | 用 `double` 累加 |
| 复数序列、`complex<double>{}` | 用复数累加 |

较宽的累加器可避免仅因 `int` 容量不足而溢出。
浮点累加仍有范围和舍入限制，不保证任意精度。
本例选用数值较小、可确定表示的输入，只断言确定的结果。

这是标准库 `accumulate()` 的简化形式，见 §17.3。
函数模板可以是成员函数，却不能声明为虚成员函数。
虚函数表无法列出所有尚未确定的模板实例。

完整补充示例：[源文件](../examples/07_templates/07_03_01_sum_with_caller_chosen_accumulator.cpp)。
完整模块补充：C++23；不含模块导入时的最低标准为 C++11。

```cpp
// 对应《A Tour of C++》第三版 §7.3.1，书第 93 页起。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11；主题：函数模板。
#include <cassert>
import std;

// 初值同时指定累加器类型和起始值；序列只需支持这里的遍历。
template<typename Sequence, typename Value>
Value sum(const Sequence& sequence, Value result)
{
    for (const auto& value : sequence) result += value;
    return result;
}

int main()
{
    std::vector<int> integers{1, 2, 3};
    std::list<double> reals{1.5, 2.5};
    std::vector<std::complex<double>> complex_values{{1, 2}, {3, 4}};
    const int integer_sum = sum(integers, 0);
    const double wider_sum = sum(integers, 0.0);
    const double real_sum = sum(reals, 0.0);
    const auto complex_sum = sum(complex_values, std::complex<double>{});
    assert(integer_sum == 6);
    // 只断言整数性质；浮点结果作为本次运行输出核对。
    std::cout << integer_sum << ' ' << wider_sum << ' ' << real_sum << ' ' << complex_sum << '\n';
}
```

实际输出：

```text
6 6 4 (4,6)
```

### 7.3.2 函数对象（Function Objects）

书第 94 页起；PDF 第 107 页起。

**原书片段与必要补全**（书第94—95页）。

```cpp
template<typename T>
class Less_than {
    const T val;
public:
    Less_than(const T& v) : val{v} {}
    bool operator()(const T& x) const { return x < val; }
};
Less_than lti{42};
Less_than lts{"Backus"s};
Less_than<string> lts2{"Naur"};
template<typename C, typename P>
int count(const C& c, P pred)
{
    int cnt = 0;
    for (const auto& x : c) if (pred(x)) ++cnt;
    return cnt;
}
```

Less_than 的状态为 const T。完整例的 LessThan 与 count_matches 是命名调整后的补全版本，仍保留 42、Backus、Naur 三个阈值。


函数对象（function object）是可以像函数一样调用的对象。
`operator()` 定义调用行为；对象成员保存调用所需的状态。
函数对象也常称 functor。

原例的 `Less_than<T>` 保存比较阈值。
整数使用整数比较，字符串使用字符串字典序比较。
C 字符串应显式转为 `std::string`，避免误用指针比较。

谓词（predicate）是调用后产生真假结果的操作。
算法接收谓词后，不需要为每个阈值另写一套遍历。
本例的计数操作对应简化的 `std::count_if`。

阈值随对象传递，不需要借助全局变量保存。
具体的可调用类型为编译器提供了内联机会，效果仍由实现决定。
决定算法关键行为的函数对象也称策略对象（policy object）。

完整补充示例：[源文件](../examples/07_templates/07_03_02_stateful_predicates_and_policy_objects.cpp)。
完整模块补充：C++23；不含模块导入时的最低标准为 C++17。

```cpp
// 对应《A Tour of C++》第三版 §7.3.2，书第 94 页起。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++17；主题：函数对象。
#include <cassert>
import std;

template<typename T>
class LessThan {
public:
    explicit LessThan(const T& limit) : limit_(limit) {}
    bool operator()(const T& value) const { return value < limit_; }
private:
    // 保存阈值副本，调用不依赖原阈值变量的生命周期。
    T limit_;
};

template<typename Container, typename Predicate>
int count_matches(const Container& container, Predicate predicate)
{
    int result = 0;
    for (const auto& value : container)
        if (predicate(value)) ++result;
    return result;
}

int main()
{
    using namespace std::string_literals;
    LessThan integer_limit{42};
    LessThan string_limit{"Backus"s};
    LessThan<std::string> explicit_string{"Naur"};
    std::vector<int> values{1, 42, 70};
    std::list<std::string> names{"Ada", "Dijkstra", "Zuse"};
    const int integers = count_matches(values, integer_limit);
    const int strings = count_matches(names, string_limit);
    assert(integers == 1 && strings == 1 && explicit_string("Ada"));
    std::cout << "below 42=" << integers << " below Backus=" << strings << '\n';
}
```

实际输出：

```text
below 42=1 below Backus=1
```

### 7.3.3 Lambda 表达式（Lambda Expressions）

书第 95 页起；PDF 第 108 页起。

**原书片段与必要补全**（书第95—96页）。

```cpp
// vec: Vector<int>；lst: list<string>；x 和 s 是外围阈值。
cout << "number of values less than " << x
     << ": " << count(vec,[&](int a){ return a < x; }) << '\n';
cout << "number of values less than " << s
     << ": " << count(lst,[&](const string& a){ return a < s; }) << '\n';
```

原书是在同一 count 算法中用 lambda 替换函数对象；下方改变阈值和捕获当前对象的程序是捕获生命周期补充。


lambda 表达式在使用处生成函数对象。
捕获列表决定它如何访问外围局部变量或当前对象。
优先明确写出需要捕获的对象，便于检查依赖与生命周期。

| 捕获 | 含义 |
|---|---|
| `[]` | 不捕获外围变量 |
| `[&]` | 按引用捕获实际使用的局部变量 |
| `[=]` | 按值捕获实际使用的局部变量 |
| `[x]` / `[&x]` | 只捕获 `x` 的副本或引用 |
| `[this]` | 保存当前对象指针，访问原对象 |
| `[*this]` | 保存当前对象副本，自 C++17 起可用 |
| `[i, this]` | 同时保存 `i` 的副本与当前对象指针 |

lambda 及初始化捕获分别自 C++11、C++14 起可用。
捕获引用或 `this` 后，调用期间相应对象必须仍然有效。
按值捕获的副本默认不可修改，使用 `mutable` 可解除这一限制。

本例改变阈值后，引用捕获读取新值，值捕获仍读取旧值。
捕获当前对象的指针与捕获对象副本，也有类似区别。
C++20 弃用 `[=]` 隐式捕获 `this`，宜显式写出。

完整补充示例：[源文件](../examples/07_templates/07_03_03_explicit_captures_and_object_lifetimes.cpp)。
完整模块补充：C++23；不含模块导入时的最低标准为 C++17。

```cpp
// 对应《A Tour of C++》第三版 §7.3.3，书第 95 页起。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++17；主题：Lambda 表达式。
#include <cassert>
import std;

struct Threshold {
    int value;
    auto observe() { return [this] { return value; }; }
    // 保存对象副本，使结果不受原对象后续修改的影响。
    auto snapshot() const { return [*this] { return value; }; }
};

int main()
{
    int limit = 10;
    auto reference = [&limit](int value) { return value < limit; };
    auto copy = [limit](int value) { return value < limit; };
    auto no_capture = [](int value) { return value * 2; };
    limit = 3;
    assert(!reference(5) && copy(5) && no_capture(2) == 4);
    Threshold threshold{7};
    auto observed = threshold.observe();
    auto saved = threshold.snapshot();
    threshold.value = 9;
    assert(observed() == 9 && saved() == 7);
    std::cout << std::boolalpha << "reference=" << reference(5) << " copy=" << copy(5) << '\n';
    std::cout << "object=" << observed() << " snapshot=" << saved() << '\n';
}
```

实际输出：

```text
reference=false copy=true
object=9 snapshot=7
```

#### 7.3.3.1 Lambda 作为函数实参（Lamdas as function arguments）

书第 96 页起；PDF 第 109 页起。

**原书片段与必要补全**（书第96—97页）。

```cpp
template<typename C, typename Oper>
void for_each(C& c, Oper op)
{
    for (auto& x : c) op(x);
}
// v 已保存 read_shape(cin) 返回的有效 unique_ptr<Shape>。
for_each(v,[](unique_ptr<Shape>& ps){ ps->draw(); });
for_each(v,[](unique_ptr<Shape>& ps){ ps->rotate(45); });
// 原书泛型版本的 [] 遗漏 r；此处明确修正为 [r]。
template<class S>
void rotate_and_draw(vector<S>& v, int r)
{
    for_each(v,[r](auto& s){ s->rotate(r); s->draw(); });
}
```

原书输入循环为 `while (cin) v.push_back(read_shape(cin));`。实际补齐时应检查 read_shape 的返回值，再加入非空指针；不能因为 EOF 加入空指针后解引用。原书调用为 `rotate_and_draw(v1,45)`（unique_ptr）与 `rotate_and_draw(v2,90)`（原始指针）。完整例保留两类指针和两个角度，并补足非空检查。


lambda 适合只用一次的短操作。
较复杂或需要复用的操作宜单独命名，以明确表达用途。
遍历容器与每个元素的操作可以分别定义。

原例遍历 `unique_ptr<Shape>`，按引用把指针传给 lambda。
调用绘制、旋转不需要复制指针，也不转移所有权。
原例的 `op(x)` 传入指针元素本身，而非 `*x`。

带 `auto` 参数的泛型 lambda 自 C++14 起可用。
C++20 可以用概念约束这个参数。
只检查 `*`、`->` 并不能保证存在 `draw()`、`rotate()`。

本例直接检查所调用的表达式及返回类型。
原始指针和智能指针都可使用，也不要求共同的 Shape 基类。
指针非空仍是运行期前提，概念不能证明它。

书第 96 页的 lambda 使用了 `r`，捕获列表却是 `[]`。
本例以 `[rotation]` 捕获旋转角度，修正缺失捕获。

完整补充示例：[源文件](../examples/07_templates/07_03_03_01_generic_shape_operations_cpp20.cpp)。
完整模块补充：C++23；不含模块导入时的最低标准为 C++20。

```cpp
// 对应《A Tour of C++》第三版 §7.3.3.1，书第 96 页起。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20；主题：Lambda 作为函数实参。
#include <cassert>
import std;

struct Shape {
    int angle = 0;
    void rotate(int degrees) { angle += degrees; }
    void draw() const { std::cout << "angle=" << angle << '\n'; }
};

template<typename Pointer>
concept ShapePointer = requires(Pointer& pointer, int degrees) {
    *pointer;
    { static_cast<bool>(pointer) } -> std::same_as<bool>;
    { pointer->rotate(degrees) } -> std::same_as<void>;
    { pointer->draw() } -> std::same_as<void>;
};

template<typename Container, typename Operation>
void apply_each(Container& container, Operation operation)
{
    for (auto& element : container) operation(element);
}

template<ShapePointer Pointer>
void rotate_and_draw(std::vector<Pointer>& shapes, int rotation)
{
    // 本例显式捕获所用的外围变量；指针元素按引用传入。
    apply_each(shapes, [rotation](ShapePointer auto& shape) {
        if (!static_cast<bool>(shape)) throw std::invalid_argument{"null shape"};
        shape->rotate(rotation);
        shape->draw();
    });
}

int main()
{
    std::vector<std::unique_ptr<Shape>> owned;
    owned.push_back(std::make_unique<Shape>());
    Shape local;
    std::vector<Shape*> borrowed{&local};
    rotate_and_draw(owned, 45);
    rotate_and_draw(borrowed, 90);
    assert(owned[0]->angle == 45 && local.angle == 90);
}
```

实际输出：

```text
angle=45
angle=90
```

#### 7.3.3.2 用 Lambda 初始化（Lambdas for initialization）

书第 97 页起；PDF 第 110 页起。

**原书片段与必要补全**（书第97—98页）。

```cpp
// 原书思路；为合法使用有作用域枚举，补齐 Init_mode:: 限定。
enum class Init_mode { zero, seq, cpy, patrn };
// m、n、arg、p、q 来自 user 的参数，p/q 为迭代器。
vector<int> v = [&] {
    switch (m) {
    case Init_mode::zero: return vector<int>(n);
    case Init_mode::seq:  return vector<int>{p,q};
    case Init_mode::cpy:  return arg;
    case Init_mode::patrn: break; // 原书故意遗漏这一项，不能执行此路径。
    }
    throw invalid_argument{"unhandled initialization mode"}; // 为片段补全出口。
}();
```

原书先分散赋值：zero 分支 `v=vector<int>(n)`，cpy 分支 `v=arg`，之后另用 `v.assign(p,q)` 处理 seq；再把它们收进立即调用 lambda。完整例的 0/1 交替 pattern 是本教程自行补出的模式，不是书中给出的模式数据。seq 在原书用独立迭代器区间，完整例用 source 的整个区间简化输入。


立即调用 lambda 可以把多条语句转成初始化表达式。
变量直接获得最终初值，无需先构造再分支赋值。
因此，也可以将变量声明为 const。

| 分散赋值的风险 | 直接初始化的作用 |
|---|---|
| 变量先被使用，尚未取得目标值 | 初值计算完成后才进入后续代码 |
| 初始化与其他操作混杂 | 分支集中在一处 |
| 某个选项被遗漏 | 将 switch 选项与返回路径集中在一处检查 |
| 实际是赋值而非初始化 | 从 lambda 返回值直接构造 |

原例列出 zero、seq、cpy、patrn，但故意遗漏最后一个。
本例补齐零值、迭代器范围、拷贝和模式四种情况；0/1 交替模式是补充数据。
范围构造使用圆括号，避免初始化列表优先规则的干扰。

各分支的返回类型必须能一致推导。
所有可能到达的路径都必须返回，或明确抛出异常。

完整补充示例：[源文件](../examples/07_templates/07_03_03_02_immediately_invoked_complete_initialization.cpp)。
完整模块补充：C++23；不含模块导入时的最低标准为 C++11。

```cpp
// 对应《A Tour of C++》第三版 §7.3.3.2，书第 97 页起。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11；主题：用 Lambda 初始化。
#include <cassert>
import std;

enum class InitMode { zero, sequence, copy, pattern };

std::vector<int> initialize(InitMode mode, int count, const std::vector<int>& source)
{
    if (count < 0) throw std::invalid_argument{"negative count"};
    // 分支用于产生初值；所有选项都返回同一个类型。
    const std::vector<int> result = [&] {
        switch (mode) {
        case InitMode::zero: return std::vector<int>(static_cast<std::size_t>(count));
        case InitMode::sequence: return std::vector<int>(source.begin(), source.end());
        case InitMode::copy: return source;
        case InitMode::pattern: {
            std::vector<int> values(static_cast<std::size_t>(count));
            for (std::size_t i = 0; i < values.size(); ++i)
                values[i] = static_cast<int>(i % 2);
            return values;
        }
        }
        throw std::invalid_argument{"unknown mode"};
    }();
    return result;
}

int main()
{
    const std::vector<int> source{7, 8};
    const auto zeros = initialize(InitMode::zero, 3, source);
    const auto sequence = initialize(InitMode::sequence, 0, source);
    const auto copy = initialize(InitMode::copy, 0, source);
    const auto pattern = initialize(InitMode::pattern, 4, source);
    assert(std::all_of(zeros.begin(), zeros.end(), [](int value) { return value == 0; }));
    assert(sequence == source && copy == source);
    assert((pattern == std::vector<int>{0, 1, 0, 1}));
    std::cout << "zero=" << zeros.size() << " sequence=" << sequence.size() << " copy=" << copy.size() << '\n';
    std::cout << "pattern:";
    for (int value : pattern) std::cout << ' ' << value;
    std::cout << '\n';
}
```

实际输出：

```text
zero=3 sequence=2 copy=2
pattern: 0 1 0 1
```

#### 7.3.3.3 离开作用域时清理（Finally）

书第 98 页起；PDF 第 111 页起。

**原书片段与必要补全**（书第98—99页）。

```cpp
template<class F>
struct Final_action {
    explicit Final_action(F f) : act(f) {}
    ~Final_action() { act(); }
    F act;
};
template<class F>
[[nodiscard]] auto finally(F f) { return Final_action{f}; }
void old_style(int n)
{
    void* p = malloc(n*sizeof(int));
    auto act = finally([&]{ free(p); });
    // 使用 p 的操作省略；free(nullptr) 本身合法。
}
```

原书守卫允许复制，不能把这种极简接口当成通用资源类。下方不可拷贝、不可移动及不抛异常约束，是单独标出的健壮性补充；其工厂依赖 C++17 保证复制消除。


析构函数支持 RAII：离开作用域时自动清理。
C 接口资源的清理，或涉及多个对象的清理动作，也可交给局部守卫对象。
`finally()` 接收一个退出时执行的可调用对象。

原例用 `malloc()` 分配，再用 lambda 调用 `free()`。
无论正常返回还是异常退出，守卫都执行清理。
资源获取失败也必须按对应 C 接口的规则处理。

`[[nodiscard]]` 自 C++17 起提示不要丢弃返回对象。
如果只创建临时守卫，它会在当前完整表达式结束时析构。
因此，必须把守卫保存为目标作用域内的对象。

原书的极简守卫可以复制，复制后可能重复清理。
本例禁止拷贝和移动，并要求清理操作保证不抛异常。
C++17 的保证复制消除使工厂仍可返回这个守卫。

清理 lambda 的生命周期不应超过它引用的对象。
本例在获取资源后，以不抛异常的步骤建立所有权守卫。
实际管理普通对象应优先使用容器或智能指针。

原书提及 GSL 的 `finally()` 和标准库 scope-exit 提案。
`std::scope_exit` 没有进入 C++23 标准库。
某些实现的 `<experimental/scope>` 属于实验库扩展。

完整补充示例：[源文件](../examples/07_templates/07_03_03_03_finally_guard_and_c_resource_cleanup.cpp)。
完整模块补充：C++23；不含模块导入时的最低标准为 C++17。

```cpp
// 对应《A Tour of C++》第三版 §7.3.3.3，书第 98 页起。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++17；主题：离开作用域时清理。
#include <cassert>
import std;

template<typename Function>
class FinalAction {
public:
    static_assert(std::is_nothrow_move_constructible_v<Function>);
    static_assert(std::is_nothrow_invocable_v<Function&>);
    explicit FinalAction(Function action) noexcept : action_(std::move(action)) {}
    FinalAction(const FinalAction&) = delete;
    FinalAction& operator=(const FinalAction&) = delete;
    FinalAction(FinalAction&&) = delete;
    FinalAction& operator=(FinalAction&&) = delete;
    // 清理不可抛异常，避免在异常展开期间终止程序。
    ~FinalAction() noexcept { action_(); }
private:
    Function action_;
};

template<typename Function>
[[nodiscard]] auto finally(Function action) noexcept
{
    return FinalAction<Function>{std::move(action)};
}

void use_c_resource(bool fail, int& cleanup_count)
{
    void* memory = std::malloc(4 * sizeof(int));
    if (!memory) throw std::bad_alloc{};
    // 捕获指针值；构造守卫不抛异常，资源取得后没有所有权空档。
    auto cleanup = finally([memory, &cleanup_count]() noexcept {
        std::free(memory);
        ++cleanup_count;
    });
    if (fail) throw std::runtime_error{"operation failed"};
}

int main()
{
    int cleanup_count = 0;
    use_c_resource(false, cleanup_count);
    try { use_c_resource(true, cleanup_count); }
    catch (const std::runtime_error&) { std::cout << "exception handled\n"; }
    assert(cleanup_count == 2);
    std::cout << "cleanup count=" << cleanup_count << '\n';
}
```

实际输出：

```text
exception handled
cleanup count=2
```

## 7.4 模板机制（Template Mechanisms）

书第 99 页起；PDF 第 112 页起。

编写模板时，还需要类型查询、命名和编译期选择等机制。
这些机制通常位于通用库和基础抽象内部。
`constexpr` 函数与 `static_assert` 也常参与设计和检查。

| 机制 | 用途 | 引入版本 |
|---|---|---|
| 变量模板 | 表示依赖类型的值 | C++14 |
| 别名模板 | 为类型或模板取简短名称 | C++11 |
| `if constexpr` | 根据常量条件选择实现 | C++17 |
| requires 表达式 | 检查类型和表达式要求 | C++20 |

本例先查询类型是否有大小接口，再选择处理分支。
后续三节分别介绍表中的前三项；第 8 章介绍 requires。

完整补充示例：[源文件](../examples/07_templates/07_04_traits_aliases_and_compile_time_dispatch.cpp)。
完整模块补充：C++23；不含模块导入时的最低标准为 C++20。

```cpp
// 对应《A Tour of C++》第三版 §7.4，书第 99 页起。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20；主题：模板机制。
#include <cassert>
import std;

template<typename T>
using Values = std::vector<T>;

template<typename T>
constexpr bool kHasSize = requires(const T& value) {
    { value.size() } -> std::convertible_to<std::size_t>;
};

template<typename T>
std::size_t extent(const T& value)
{
    // 只有提供 size() 的类型才会实例化这个调用。
    if constexpr (kHasSize<T>) return static_cast<std::size_t>(value.size());
    else return 1;
}

int main()
{
    Values<int> values{2, 4, 6};
    static_assert(kHasSize<Values<int>> && !kHasSize<int>);
    const auto vector_extent = extent(values);
    const auto scalar_extent = extent(9);
    assert(vector_extent == 3 && scalar_extent == 1);
    std::cout << vector_extent << ' ' << scalar_extent << '\n';
}
```

实际输出：

```text
3 1
```

### 7.4.1 变量模板（Variable Templates）

书第 99 页起；PDF 第 112 页起。

**原书片段与必要补全**（书第99—100页）。

```cpp
// space_vector<T> 是三维向量类型，原书未给出其定义。
template<class T>
constexpr T viscosity = 0.4;
template<class T>
constexpr space_vector<T> external_acceleration = {T{}, T{-9.8}, T{}};
auto vis2 = 2*viscosity<double>;
auto acc = external_acceleration<float>;
template<typename T, typename T2>
constexpr bool Assignable = is_assignable<T&,T2>::value;
template<typename T>
void testing()
{
    static_assert(Assignable<T&,double>, "can't assign a double to a T");
    static_assert(Assignable<T&,string>, "can't assign a string to a T");
}
```

保留书中的三维类型、0.4、-9.8 和两个赋值检查；任意 T 不保证通过 testing。完整例用 std::array 补出三维存储，显式转换说明窄化意图，数学常量是同节补充。


变量模板为每组模板实参提供一个变量。
它常用于类型相关常量，但不要求一定是 const。
初始化表达式也可以依赖多个类型参数。

原例来自流体模拟，按类型提供黏度和三维外部加速度。
原书为此例引用 [Garcia,2015]；这里保留其应用背景，不把常量例替换为其他题目。
本例使用显式转换，让整数或浮点的转换意图清楚可见。
在真实模拟中，数值类型还应满足领域的精度要求。

类型特征 `is_assignable` 可转换为布尔变量模板。
该谓词检查赋值表达式，不能证明赋值的领域语义。
这类编译期谓词也是概念定义的基础。

变量模板自 C++14 起可用。
C++20 的 `<numbers>` 提供 `pi_v<T>`、`log2e_v<T>` 等常量。
这个完整程序包含数学常量，因此最低标准为 C++20。

完整补充示例：[源文件](../examples/07_templates/07_04_01_typed_constants_and_assignability.cpp)。
完整模块补充：C++23；不含模块导入时的最低标准为 C++20。

```cpp
// 对应《A Tour of C++》第三版 §7.4.1，书第 99 页起。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20；主题：变量模板。
import std;

template<typename T>
constexpr T kViscosity = static_cast<T>(0.4);

template<typename T>
constexpr std::array<T, 3> kExternalAcceleration{
    T{}, static_cast<T>(-9.8), T{}
};

template<typename Target, typename Source>
constexpr bool kAssignable = std::is_assignable<Target&, Source>::value;

int main()
{
    static_assert(kAssignable<double, int>);
    static_assert(!kAssignable<int, std::string>);
    const auto acceleration = kExternalAcceleration<float>;
    // 数学常量和浮点输出为本次运行结果，不以精确相等断言。
    std::cout << std::fixed << std::setprecision(1);
    std::cout << "viscosity=" << 2 * kViscosity<double> << " acceleration=" << acceleration[1] << '\n';
    std::cout << std::setprecision(3) << "pi=" << std::numbers::pi_v<double>
              << " log2e=" << std::numbers::log2e_v<double> << '\n';
    std::cout << "int accepts string: " << std::boolalpha << kAssignable<int, std::string> << '\n';
}
```

实际输出：

```text
viscosity=0.8 acceleration=-9.8
pi=3.142 log2e=1.443
int accepts string: false
```

### 7.4.2 别名（Aliases）

书第 100 页起；PDF 第 113 页起。

**原书片段与必要补全**（书第100—101页）。

```cpp
// 示意 size_t 在一种实现中的可能别名；不重定义 std::size_t。
using Example_size_t = unsigned int;
template<typename C>
using Value_type = typename C::value_type;
template<typename Container>
void algo(Container& c)
{
    Vector<Value_type<Container>> vec; // 用来保存算法结果，需 Vector 的默认构造。
    (void)c; (void)vec;
}
template<typename Key, typename Value> class Map;
template<typename Value> using String_map = Map<string,Value>;
```

原书用自定义 Vector/Map 说明关联类型和绑定部分模板实参。完整例用标准 vector/map 补齐数据和存储实现，不将它们误称为书中实现。原书 `using Value_type = C::value_type` 在 C++20 的类型专用上下文可以省略 typename；显式写出便于 C++11 对照。


别名为已有类型提供另一名称，不会创建新类型。
例如 `std::size_t` 是实现选定的无符号整数类型。
使用别名可表达用途，无需依赖它具体是哪种整数。

标准容器用 `value_type` 表示元素类型。
模板可通过这个关联名称，使结果元素与容器元素保持同型。
依赖模板参数的嵌套类型通常用 `typename` 标明。

`template<typename C> using ValueType = typename C::value_type` 是别名模板。
它只适用于提供这个成员名称的类型。
`std::ranges::range_value_t<C>` 还支持内建数组等范围。

别名模板也可固定另一模板的部分参数。
例如把映射键固定为字符串，只留下值类型可选。
使用别名时，仍需满足实际接口的要求。

完整补充示例：[源文件](../examples/07_templates/07_04_02_dependent_value_types_and_string_maps.cpp)。
完整模块补充：C++23；不含模块导入时的最低标准为 C++11。

```cpp
// 对应《A Tour of C++》第三版 §7.4.2，书第 100 页起。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11；主题：别名。
#include <cassert>
import std;

template<typename Container>
using ValueType = typename Container::value_type;

template<typename Value>
using StringMap = std::map<std::string, Value>;

int main()
{
    std::vector<int> input{2, 3};
    // 关联类型使结果元素的类型随输入容器变化。
    std::vector<ValueType<decltype(input)>> result(input.begin(), input.end());
    StringMap<int> counts{{"templates", 2}};
    static_assert(std::is_same<StringMap<int>, std::map<std::string, int>>::value,
                  "an alias does not create a new type");
    assert(result == input && counts.at("templates") == 2);
    std::cout << "value=" << result.front() << " count=" << counts.at("templates") << '\n';
}
```

实际输出：

```text
value=2 count=2
```

### 7.4.3 编译期 if（Compile-Time if）

书第 101 页起；PDF 第 114 页起。

**原书片段与必要补全**（书第101—102页）。

```cpp
template<typename T>
void update(T& target)
{
    if constexpr (is_trivially_copyable_v<T>) simple_and_fast(target);
    else slow_and_safe(target);
}
template<typename T>
void good(T arg)
{
    if constexpr (is_trivially_copyable_v<T>) g(arg);
    else try { g(arg); } catch (...) { /* 原书省略处理 */ }
}
```

simple_and_fast、slow_and_safe、g 是待补全操作，原书不定义实际任务。下方对整数加一、对字符串加 ! 的程序是补充；它展示分支实例化和完整 try/catch，不是原书的数据处理算法。


`if constexpr` 根据编译期常量条件选择实现。
它可替代某些为选择实现而建立的类层次。
每个分支仍必须构成语法正确、作用域完整的代码。

模板实例化时，不会实例化被丢弃的依赖分支。
但语法解析、非依赖名称等检查仍会进行。
普通非模板代码中的分支仍需类型正确。

原书以 `is_trivially_copyable_v<T>` 选择快或安全操作。
该特征只说明类型的可平凡复制性质。
这不意味着可以任意处理字节，也不保证某条路径一定更快。

本例对整数直接调用；对字符串在完整 try 块中调用。
不能用两个 `if constexpr` 拼接 try 的开始和 catch 的结束。

原书失败写法（只验证编译拒绝）：

```cpp
// 编译错误：if constexpr 不会拼接 try/catch 的语法结构。
template<typename T>
void bad(T arg)
{
    if constexpr (!std::is_trivially_copyable_v<T>) try {
    g(arg);
    if constexpr (!std::is_trivially_copyable_v<T>)
    } catch (...) { }
}
```

这种错误是语法错误，已独立编译验证。

类型选择发生在编译期，不需要按类型执行运行期分派。
分支内部是否含运行期逻辑，仍取决于实际操作。

完整补充示例：[源文件](../examples/07_templates/07_04_03_discarded_branches_and_exception_boundaries.cpp)。
完整模块补充：C++23；不含模块导入时的最低标准为 C++17。

```cpp
// 对应《A Tour of C++》第三版 §7.4.3，书第 101 页起。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++17；主题：编译期 if。
#include <cassert>
import std;

void process(int& target) { ++target; }
void process(std::string& target)
{
    if (target.empty()) throw std::runtime_error{"empty string"};
    target += '!';
}

template<typename T>
void update(T& target)
{
    if constexpr (std::is_trivially_copyable_v<T>) {
        process(target);
        std::cout << "direct\n";
    } else {
        // try/catch 必须完整地属于同一个分支，不能按条件拼接语法。
        try { process(target); std::cout << "guarded\n"; }
        catch (const std::runtime_error&) { std::cout << "caught empty string\n"; }
    }
}

template<typename T>
std::size_t logical_size(const T& value)
{
    if constexpr (std::is_integral_v<T>) return 1;
    else return value.size();
}

int main()
{
    int number = 4;
    std::string word = "type";
    std::string empty;
    update(number);
    update(word);
    update(empty);
    assert(number == 5 && word == "type!");
    assert(logical_size(number) == 1 && logical_size(word) == 5);
    std::cout << number << ' ' << word << '\n';
}
```

实际输出：

```text
direct
guarded
caught empty string
5 type!
```

## 7.5 建议（Advice）

书第 102 页起；PDF 第 115 页起。

下面的 11 条建议按原书顺序排列。

1. 用模板表达适用于多种参数类型的算法；见 §7.1。 [CG: T.2]
2. 用模板表达容器；见 §7.2。 [CG: T.3]
3. 用模板提高代码的抽象层次；见 §7.2。 [CG: T.1]
4. 模板有类型安全检查；未约束模板的检查可能较晚；见 §7.2。
5. 让构造函数或函数模板推导模板实参；见 §7.2.3。
6. 把函数对象作为算法实参；见 §7.3.2。 [CG: T.40]
7. 只使用一次的短函数对象可以用 lambda 表达；见 §7.3.2。
8. 虚成员函数不能是成员函数模板；见 §7.3.1。
9. 用 `finally()` 为需要清理、却没有析构函数的资源提供 RAII；见 §7.3.3.3。
10. 用模板别名简化记法、隐藏实现细节；见 §7.4.2。
11. 用 `if constexpr` 在编译期选择不同实现；见 §7.4.3。

下例组合容器别名、类型约束和局部谓词。
资源守卫与编译期分支分别见对应独立示例。

完整补充示例：[源文件](../examples/07_templates/07_05_constrained_algorithms_and_type_aliases_cpp20.cpp)。
完整模块补充：C++23；不含模块导入时的最低标准为 C++20。

```cpp
// 对应《A Tour of C++》第三版 §7.5，书第 102 页起。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20；主题：建议。
#include <cassert>
import std;

template<typename T>
using Values = std::vector<T>;

// 接口约束整数领域，谓词按值传入算法。
template<std::integral T>
std::size_t count_positive(const Values<T>& values)
{
    const auto result = std::count_if(values.begin(), values.end(), [](T value) { return value > 0; });
    return static_cast<std::size_t>(result);
}

int main()
{
    Values<int> values{-1, 0, 2, 4};
    const auto result = count_positive(values);
    assert(result == 2);
    std::cout << "positive=" << result << '\n';
}
```

实际输出：

```text
positive=2
```

编译与运行方式：在本教程根目录执行。
以下命令把临时产物放在被忽略的 `.agents/` 中。
替换源文件名即可运行本章其他示例。

```bash
cmake -B build
cmake --build build --target 07_01_type_parameterized_storage
ctest --test-dir build --output-on-failure -R "^(07_01_type_parameterized_storage)$"
```

验证：模块程序使用 LLVM 20；显式头文件兼容程序使用 Apple Clang 21，均启用严格警告。
声明的最低标准也逐一编译、运行，输出与 C++23 一致。
浮点显示值只表示当前运行结果，不作为精确相等断言。
