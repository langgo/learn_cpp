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

`vector` 可以保存一组整数，也可以保存一组字符串，不必固定为 `double`。
把元素类型等信息写成参数，就是模板（template）；给出 `int`、`string` 等实参后，编译器会得到对应的具体类或函数。

同一存储接口可保存整数、字符串或用户类型。
整数仍按整数保存，字符串仍按字符串保存，不必先转成同一个基类。
本节补充：Storage 的访问结果使用底层容器的 `const_reference`。

本章介绍模板怎样写、怎样推导类型；第 8 章介绍如何把同一个算法用于不同类型。
第 10—18 章介绍标准库怎样使用这些写法。

普通元素的 `const_reference` 是只读引用。
`std::vector<bool>` 的 const 访问返回 bool 值，不是 `const bool&`。
返回容器自己规定的 `const_reference`：普通元素用只读引用，`bool` 用值，就不会误把临时 `bool` 当作长期有效的引用。

完整补充示例：[源文件](../examples/07_templates/07_01_type_parameterized_storage.cpp)。
完整模块补充：C++23；不含模块导入时的最低标准为 C++11。

```cpp
// 对应《A Tour of C++》第三版 §7.1，书第 87 页起。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11；主题：引言。
#include <cassert>

import std;

// T 决定保存哪种元素；换一个 T，就能复用这套存储代码。
template<typename T>
struct Storage {
    std::vector<T> values;

    // 返回类型使用 vector 自己的 const_reference：一般元素返回只读引用，bool 返回值。没有首元素时，at 会抛异常。
    typename std::vector<T>::const_reference first() const { return values.at(0); }
};

int main()
{
    Storage<int> numbers{{4, 8}};

    // Storage<int> 与 Storage<string> 是不同类型，分别实例化相同的类模板定义。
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

类模板把原来固定的元素类型改成参数 `T`；写 `Vector<char>` 保存字符，写 `Vector<string>` 保存字符串。
类型参数声明中，`class` 与 `typename` 等价。
在类外定义成员时，仍需写出模板前缀，并用 `Vector<T>` 指明所属类。

原例用 `T*` 保存数组，并以 `new[]`、`delete[]` 管理资源。
原书非成员 `begin(x)` 返回 `&x[0]`，`end(x)` 返回 `&x[0]+x.size()`。
由于这个 Vector 的下标会检查，大小为零时两者都会抛异常；并不是有效的空范围。
完整例让 `data()` 直接返回 `new[]` 得到的地址；长度为 0 时，首尾位置相同，不调用越界的下标。另补 `const` 重载供只读访问。
构造函数拒绝负大小；下标操作检查索引。

完整例保留 `T*`、`new T[s]` 和 `delete[]`，拒绝负大小和越界。
原书没有补齐拷贝和移动。本例删除复制操作，并且不自动生成移动操作，避免两个对象保存同一地址后重复删除数组。
`new T[s]` 对标量执行默认初始化，不会自动清零；本例先写入值，再读取。

| 原文实例 | 保存内容 |
|---|---|
| `Vector<char>(200)` | 200 个字符 |
| `Vector<std::string>(17)` | 17 个字符串 |
| `Vector<std::list<int>>(45)` | 45 个整数链表 |

嵌套模板结束符可连续写成 `>>`，自 C++11 起有效。

普通元素的 const 下标返回只读引用；非 const 下标返回可写引用。
包装标准容器时，使用它提供的 `reference`、`const_reference`，不要把所有结果都写死为 `T&`。
返回引用后，原元素必须还在；容器销毁或相关操作让引用失效后，就不能再用。

`std::vector<bool>` 有专门的实现；非 `const` 下标返回代理对象，写这个代理就能修改对应位，并不返回普通 `bool&`。
它的 const 下标返回 bool 值，不是 `const bool&`。
若强制返回 `const bool&`，会引用已经销毁的临时值。

范围 for 需要适当的 `begin()`、`end()`。
原例的 `&x[0]` 对空容器仍会访问索引零。
本例通过 `data()` 取得数组指针，再给出首尾位置，支持空范围和只读范围；它的裸 `bool` 数组返回真正的 `bool` 引用。

列表、映射、散列表也可按元素或键值类型参数化。
给模板指定实参后，得到具体实例，也称特化。
类型在编译时已经确定，不必仅仅为了使用模板就在运行时判断元素是哪种类型。

编译器把模板用于具体实参时，会生成所需代码；这个过程叫实例化，详见 §8.5。
原书比较手写代码与模板代码的生成质量。
相同机器指令与最佳性能并非语言标准保证。

完整补充示例：[源文件](../examples/07_templates/07_02_vector_interfaces_and_empty_ranges.cpp)。
完整模块补充：C++23；不含模块导入时的最低标准为 C++11。

```cpp
// 对应《A Tour of C++》第三版 §7.2，书第 88 页起。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11；主题：参数化类型。
#include <cassert>

import std;

// Vector 销毁数组元素并释放数组存储；这里禁止复制，也不会自动生成移动操作。
// 如果元素是裸指针，不会自动删除它所指的对象。
template<typename T>
class Vector {
public:
    // size 是元素个数，不能为负，否则抛 length_error；int 等标量元素创建后还没有初值，必须先赋值再读取。
    explicit Vector(int size);

    // delete[] 对应数组 new，并逐个析构 string 或 list 等类类型元素。
    ~Vector() { delete[] elem_; }

    // 原书省略拷贝、移动操作；删除复制并抑制隐式移动，避免浅拷贝重复释放。
    Vector(const Vector&) = delete;
    Vector& operator=(const Vector&) = delete;

    // 两个下标重载都在 index 不属于 [0,size_) 时抛 out_of_range。
    T& operator[](int index)
    {
        if (index < 0 || size_ <= index) throw std::out_of_range{"Vector::operator[]"};
        return elem_[index];
    }

    const T& operator[](int index) const;
    int size() const { return size_; }
    // data 只返回数组地址，不让调用者负责删除；Vector 销毁后，这个地址不能再用。
    T* data() { return elem_; }
    const T* data() const { return elem_; }

private:
    T* elem_;
    int size_;
};

// 在类外定义成员时仍需模板参数列表，并用 Vector<T> 指明所属实例。
template<typename T>
Vector<T>::Vector(int size)
{
    if (size < 0) throw std::length_error{"Vector constructor: negative size"};

    // 保留原书不带 {} 的 new T[size]：类类型默认构造，标量不清零。
    elem_ = new T[size];
    size_ = size;
}

template<typename T>
const T& Vector<T>::operator[](int index) const
{
    if (index < 0 || size_ <= index) throw std::out_of_range{"Vector::operator[]"};
    return elem_[index];
}

// 范围 for 能根据 Vector 类型找到这些自由函数，这叫参数相关查找（ADL）；不一定要有成员 begin/end。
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

    // 零长度 new[] 仍可形成合法数组指针；空范围只比较首尾，不解引用元素。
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

    // 此模板直接分配 bool 数组，因此它与标准 vector<bool> 的专门存储实现不同。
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
这种在编译时判断类型是否满足要求的规则，叫概念（concept）。

原书以 `copyable` 近似表示可拷贝的元素要求。
如果还要按大小构造容器，就必须另行检查元素的默认初始化。
本例同时检查能否复制和能否默认初始化，避免类型通过检查后，却不能按数量创建元素。

`int` 可拷贝；`std::thread` 只能移动，因此不满足要求。
标准容器根据调用的成员函数规定元素要求，并不是所有容器的所有操作都要求元素能复制。
本例的约束只代表这个教学容器。

C++20 引入语言层面的 concepts。
此前通常把要求写在文档中，违反要求的错误则要等到实例化时才发现。
未约束模板仍进行类型检查，只是错误可能出现较晚。

编译器在使用模板时先检查约束，不符合就拒绝这次使用，错误通常更靠近调用处。
检查在编译时完成，不会每次运行再检查一次。

完整补充示例：[源文件](../examples/07_templates/07_02_01_copyable_element_constraints_cpp20.cpp)。
完整模块补充：C++23；不含模块导入时的最低标准为 C++20。

```cpp
// 对应《A Tour of C++》第三版 §7.2.1，书第 89 页起。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20；主题：受约束的模板实参。
#include <cassert>

import std;

// 容器要能创建指定数量的默认元素，也要能复制，所以把这两个要求写在 Element 中。
template<typename T>
concept Element = std::copyable<T> && std::default_initializable<T>;

template<Element T>
struct CopyVector {
    // values(size) 会创建 size 个默认元素，因此 T 必须支持默认初始化。
    explicit CopyVector(std::size_t size) : values(size) {}
    std::vector<T> values;
};

int main()
{
    static_assert(Element<int>);

    // thread 不能复制，所以不满足 Element；这与当前有没有线程在运行无关。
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
`Buffer<T, N>` 同时写明元素类型和数量；例如 `Buffer<int,10>` 就有十个整数元素。
大小由常量表达式指定，内嵌数组无需动态分配。

全局对象具有静态存储期；普通局部对象具有自动存储期。
原书把后者称为“在栈上”，具体位置属于实现细节。
本例用 `std::array`，也支持大小为零的缓冲区。

字符串字面量不能直接作为 `const char*` 的模板实参。
原书通过具名字符数组传递地址，绕过这个限制。
模板记住的是数组地址；之后修改数组字符，函数输出的内容也会变，并不是把字符内容固定下来。

C++20 允许符合结构化类型要求的类对象作为非类型模板参数。
补充示例的 `FixedString` 用公开字符数组保存文本，模板这次保存的是字符值，不只是地址。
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
    // 花括号使元素值初始化；int 元素为零，N 为零时也能形成合法空 array。
    std::array<T, N> elements{};

    constexpr std::size_t size() const { return N; }
};

Buffer<char, 1024> global_buffer;

// message 是具名数组，一直存在到程序结束；可以把它的地址传给模板，不能直接传字符串字面量给这个指针参数。
char message[] = "Weird workaround!";

// Text 必须指向有效且以空字符结尾的字符序列；输出字符内容。
template<const char* Text>
void write_address_text() { std::cout << Text << '\n'; }

// C++20 允许这种类对象作为模板实参；这里的字符数组是 public 且不是 mutable，满足结构化类型的要求。
template<std::size_t N>
struct FixedString {
    char data[N]{};

    // 数组引用保留长度 N；复制全部 N 个字符，包括传入数组已有的结尾空字符。
    constexpr FixedString(const char (&text)[N])
    {
        for (std::size_t i = 0; i < N; ++i) data[i] = text[i];
    }
};

// 从 Text.data 输出字符，直到遇到结尾空字符；调用前必须保证数组中有这个结束标记。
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
// 这里使用本节的 Vector，它同时提供列表构造和迭代器范围构造。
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
构造实参或复制源对象能告诉编译器类型时，就可以省略模板实参，不必每次都手写 `<...>`。
例如 `std::pair{1, 5.2}` 推导为 `pair<int, double>`。

传入 `{1,2,3}` 可以确定元素是 `int`；从已有对象复制，可以沿用源对象的类型。
`new Vector{1,2,3}` 也能推导类型；得到的对象仍需要有人负责删除，通常交给智能指针。
只传大小 `1`，编译器只知道要一个元素，不知道元素是什么类型，因此需要写 `Vector<int>(1)`。

| 写法 | 结果或要求 |
|---|---|
| `Vector{1, 2, 3}` | `Vector<int>` |
| `Vector<std::string>{"Hello", "World"}` | 显式指定字符串元素 |
| `Vector{"Hello", "World"}` | 本例推导为 `Vector<const char*>` |
| `Vector{"Hello"s, "World"s}` | 推导为 `Vector<std::string>` |
| 混用 `std::string` 与字符串字面量 | 无法推导统一元素类型 |
| `Vector<int>(1)` | 大小构造需要显式元素类型 |

字符串字面量本身是 `const char[N]`，包含终止零。
但这里从实参推导初始化列表的元素类型时，数组会退化成指向首字符的指针，所以得到 `const char*`。
书第 92 页的 `Vector<const char[6]>` 注释有误。

通过一对迭代器构造时，`T` 不一定出现在可推导的位置。
推导指引（deduction guide）补充这条规则：先取迭代器的元素值类型，再用它作为 `T`。
本例用 `iterator_traits`，也支持原始指针迭代器。
原书的指引本身为 `template<typename Iter> Vector(Iter,Iter) -> Vector<typename Iter::value_type>;`。
它依赖迭代器成员类型，不能直接用于没有该成员的原始指针。
原书随后用 `Vector v1{1,2,3,4,5}`。
`Vector v2(v1.begin(),v1.begin()+2)` 得到两个整数；`Vector v3{v1.begin(),v1.begin()+2}` 则得到两个迭代器元素。
`Vector v3(9,17)` 没有可推导的元素类型；不是有效的尺寸构造调用。

圆括号调用范围构造；花括号优先考虑初始化列表构造。
因此 `{first,last}` 可能把两个迭代器本身存进容器，而不是复制它们之间的元素；同样写了首尾，构造的含义却不同。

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
    // size 只告诉编译器要几个元素，没有告诉它元素是什么类型，所以要明确写 Vector<int>。
    explicit Vector(std::size_t size) : values_(size) {}
    Vector(std::initializer_list<T> values) : values_(values) {}
    // 从 first 读取到 last 之前；这段区间必须有效，读出的元素必须能创建 T 对象。
    template<typename Iter>
    Vector(Iter first, Iter last) : values_(first, last) {}

    std::size_t size() const { return values_.size(); }
    auto begin() { return values_.begin(); }
    auto end() { return values_.end(); }

private:
    std::vector<T> values_;
};

// 构造参数只给出迭代器，无法直接确定 T；这个推导指引从迭代器的 value_type 取出元素类型。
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

    // 字面量在这里推导为 const char* 元素；带 s 后缀的表达式才得到拥有字符的 string。
    Vector literal_words{"Hello", "World"};
    Vector words{"Hello"s, "World"s};
    Vector<std::string> mixed{"Hello"s, "World"};

    static_assert(std::is_same_v<decltype(literal_words), Vector<const char*>>);
    static_assert(std::is_same_v<decltype(words), Vector<std::string>>);

    // 圆括号选取范围构造，由指引推导出 int；区间右端不包含在结果中。
    Vector range(values.begin(), values.begin() + 2);

    // 花括号优先选 initializer_list，所以这里存的是两个迭代器，而不是它们之间的两个整数。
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

模板不只用来选择元素类型，也可以让算法接收不同操作。
例如同一个遍历算法可以接收“是否小于阈值”的判断，也可以接收旋转图形的动作。
这些操作常采用以下三种形式。

| 形式 | 特点 |
|---|---|
| 函数模板 | 根据传入类型生成对应函数 |
| 函数对象 | 对象携带数据，通过 `operator()` 调用 |
| lambda 表达式 | 直接在调用处写出操作，编译器创建函数对象 |

本例让三种形式完成同一个阈值比较。
下面分别讨论推导、保存状态和捕获规则。

完整补充示例：[源文件](../examples/07_templates/07_03_three_callable_forms.cpp)。
完整模块补充：C++23；不含模块导入时的最低标准为 C++11。

```cpp
// 对应《A Tour of C++》第三版 §7.3，书第 93 页起。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11；主题：参数化操作。
#include <cassert>

import std;

// 两个参数的类型都必须是同一个 T；如果实参类型不同，编译器可能无法确定该用哪一个类型。
template<typename T>
bool below(T value, T limit) { return value < limit; }

// limit 保存在这个对象里，不必另外用全局变量保存阈值。
struct Below {
    int limit;

    bool operator()(int value) const { return value < limit; }
};

int main()
{
    int limit = 5;
    Below predicate{limit};

    // 值捕获在创建闭包时保存 limit，调用闭包时不需要再提供阈值参数。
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


序列能用于范围 for，而且读出的元素能加进选定的累加器时，这个函数模板才能求和。
编译器从序列实参确定遍历哪种容器，从初值确定用哪种类型累加。
传 `0` 就用 `int` 从零开始，传 `0.0` 就用 `double` 从零开始。

| 序列与初值 | 累加方式 |
|---|---|
| 整数序列、`0` | 用 `int` 累加 |
| 整数序列、`0.0` | 用 `double` 累加 |
| `list<double>`、`0.0` | 用 `double` 累加 |
| 复数序列、`complex<double>{}` | 用复数累加 |

改用能保存更大数值的累加器，可以避免总和超出 `int` 范围造成的溢出。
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

// 从传入的 result 开始累加，并按 Value 返回；序列以 const 引用传入，必须可遍历；result += 元素和返回 result 都必须有效。
template<typename Sequence, typename Value>
Value sum(const Sequence& sequence, Value result)
{
    // 按 const 引用读取元素；真正参与运算的是 Value 的 +=，它负责元素转换。
    for (const auto& value : sequence) result += value;
    return result;
}

int main()
{
    std::vector<int> integers{1, 2, 3};
    std::list<double> reals{1.5, 2.5};
    std::vector<std::complex<double>> complex_values{{1, 2}, {3, 4}};
    const int integer_sum = sum(integers, 0);

    // 传入 0.0 后，Value 就是 double；左边写 double 接收结果，不会反过来决定模板类型。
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
`operator()` 决定调用这个对象时做什么；成员保存阈值等调用所需数据。
函数对象也常称 functor。

原例的 `Less_than<T>` 保存比较阈值。
整数使用整数比较，字符串使用字符串字典序比较。
C 字符串应显式转为 `std::string`，避免误用指针比较。

用来判断一个元素是否符合条件的操作叫谓词（predicate），调用结果能用于真假判断。
算法接收谓词后，不需要为每个阈值另写一套遍历。
本例的计数操作对应简化的 `std::count_if`。

阈值随对象传递，不需要借助全局变量保存。
具体的可调用类型为编译器提供了内联机会，效果仍由实现决定。
把算法中的某个选择交给函数对象，例如怎样比较元素，这个对象也叫策略对象（policy object）。

完整补充示例：[源文件](../examples/07_templates/07_03_02_stateful_predicates_and_policy_objects.cpp)。
完整模块补充：C++23；不含模块导入时的最低标准为 C++17。

```cpp
// 对应《A Tour of C++》第三版 §7.3.2，书第 94 页起。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++17；主题：函数对象。
#include <cassert>

import std;

// 把阈值复制到成员中；之后比较时使用这个副本，不要求原阈值变量继续存在。
template<typename T>
class LessThan {
public:
    explicit LessThan(const T& limit) : limit_(limit) {}

    bool operator()(const T& value) const { return value < limit_; }

private:
    T limit_;
};

// 读取容器中的每个元素，并调用传入的谓词副本；谓词必须能接收这个元素，返回结果必须能判断真假。
// 符合条件的数量不能超出 int 的范围。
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

    // s 后缀使阈值类型推导为 string，比较文本内容而非字符指针地址。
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


lambda 表达式直接在调用处写出操作，编译器创建函数对象。
捕获列表决定 Lambda 保存哪些外部变量，以及保存副本还是直接使用原变量。
优先写清楚捕获谁，便于检查调用时原变量是否还在。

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
保存引用或 `this` 只让 Lambda 使用原对象，不延长它的生命；每次调用时原对象必须还在。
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

    // 返回的 Lambda 保存 this 指针，每次调用都读取原对象；原对象销毁后不能再调用。
    auto observe() { return [this] { return value; }; }

    // 保存对象副本，使结果不受原对象后续修改的影响。
    auto snapshot() const { return [*this] { return value; }; }
};

int main()
{
    int limit = 10;

    // 这个 Lambda 引用外部的 limit；最后一次调用结束前，limit 必须一直存在。
    auto reference = [&limit](int value) { return value < limit; };
    auto copy = [limit](int value) { return value < limit; };
    auto no_capture = [](int value) { return value * 2; };
    limit = 3;

    assert(!reference(5) && copy(5) && no_capture(2) == 4);

    Threshold threshold{7};
    auto observed = threshold.observe();
    auto saved = threshold.snapshot();

    // observed 会读到 9；saved 保存了之前的对象副本，所以仍读到 7。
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
// 原书用了 r 却没有捕获；这里补成 [r]，把旋转角度保存进 Lambda。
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
绘制和旋转直接通过原指针访问图形，不复制 `unique_ptr`，也不改变谁负责删除图形。
原例的 `op(x)` 传入指针元素本身，而非 `*x`。

带 `auto` 参数的泛型 lambda 自 C++14 起可用。
C++20 可以用概念约束这个参数。
只检查 `*`、`->` 并不能保证存在 `draw()`、`rotate()`。

本例直接检查 `rotate()`、`draw()` 能否调用，以及返回类型是否为 `void`。
原始指针和智能指针都可使用，也不要求共同的 Shape 基类。
概念只能检查指针类型支持哪些操作，不能知道当前指针是不是空；使用前仍要检查空值。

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

    // 把 degrees 加到 angle 上；结果不能超出 int 的范围。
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

// operation 必须能直接接收当前元素；执行时不能让循环正在使用的迭代器失效。
// 保存操作对象的副本，对原元素执行操作；如果抛异常，本函数不处理，之前已经完成的操作也不会撤销。
template<typename Container, typename Operation>
void apply_each(Container& container, Operation operation)
{
    // 循环拿到原来的指针元素，不复制 unique_ptr，否则会因为禁止复制而编译失败。
    for (auto& element : container) operation(element);
}

// 通过现有指针修改图形，不接管图形的删除责任；图形必须还在，空指针会抛 invalid_argument。
// 后面的元素出错时，前面的旋转不会撤销；旋转数值还要满足具体图形的限制。
template<ShapePointer Pointer>
void rotate_and_draw(std::vector<Pointer>& shapes, int rotation)
{
    // 本例显式捕获所用的外围变量；指针元素按引用传入。
    apply_each(shapes, [rotation](ShapePointer auto& shape) {
        // 满足 ShapePointer 不代表当前值非空，使用箭头运算前仍要检查。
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

    // 裸指针容器不拥有 local；rotate_and_draw 同步执行，返回前 local 始终存活。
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
    case Init_mode::patrn: break; // 原书没有实现这个选项，这条路径不能作为有效例子运行。
    }
    throw invalid_argument{"unhandled initialization mode"}; // 为片段补全出口。
}();
```

原书先分散赋值：zero 分支 `v=vector<int>(n)`，cpy 分支 `v=arg`，之后另用 `v.assign(p,q)` 处理 seq；再把它们收进立即调用 lambda。完整例的 0/1 交替 pattern 是本教程自行补出的模式，不是书中给出的模式数据。seq 在原书用独立迭代器区间，完整例用 source 的整个区间简化输入。


先让 Lambda 执行多条语句并返回结果，再立即调用它来初始化变量。
这样变量一创建就有最终值，不必先创建空对象再分支赋值，也就可以声明成 `const`。

| 分散赋值的风险 | 直接初始化的作用 |
|---|---|
| 变量先被使用，尚未取得目标值 | 初值计算完成后才进入后续代码 |
| 初始化与其他操作混杂 | 分支集中在一处 |
| 某个选项被遗漏 | 将 switch 选项与返回路径集中在一处检查 |
| 实际是赋值而非初始化 | 从 lambda 返回值直接构造 |

原例列出 zero、seq、cpy、patrn，但故意遗漏最后一个。
本例补齐零值、迭代器范围、拷贝和模式四种情况；0/1 交替模式是补充数据。
范围构造使用圆括号，避免初始化列表优先规则的干扰。

各分支要返回同一种推导类型，否则编译器无法确定 Lambda 返回什么。
每条可能执行到的路径都要返回结果，或者明确抛出异常。

完整补充示例：[源文件](../examples/07_templates/07_03_03_02_immediately_invoked_complete_initialization.cpp)。
完整模块补充：C++23；不含模块导入时的最低标准为 C++11。

```cpp
// 对应《A Tour of C++》第三版 §7.3.3.2，书第 97 页起。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11；主题：用 Lambda 初始化。
#include <cassert>

import std;

enum class InitMode { zero, sequence, copy, pattern };

// zero/pattern 创建 count 个元素，sequence/copy 复制 source；返回序列有自己的元素。
// 所有模式都要求 count 非负；负数量或未知模式抛 invalid_argument。
std::vector<int> initialize(InitMode mode, int count, const std::vector<int>& source)
{
    if (count < 0) throw std::invalid_argument{"negative count"};

    // 每个分支都返回 vector<int>，所以编译器可以确定 Lambda 的返回类型。
    // 结果在分支完成后一次初始化，因此可以声明为 const，不需要先造空容器再赋值。
    const std::vector<int> result = [&] {
        switch (mode) {
        case InitMode::zero: return std::vector<int>(static_cast<std::size_t>(count));
        case InitMode::sequence: return std::vector<int>(source.begin(), source.end());

        // 这里返回 vector<int> 对象，会复制 source；不是把 source 的引用作为结果。
        case InitMode::copy: return source;
        case InitMode::pattern: {
            std::vector<int> values(static_cast<std::size_t>(count));
            for (std::size_t i = 0; i < values.size(); ++i)
                values[i] = static_cast<int>(i % 2);
            return values;
        }
        }

        throw std::invalid_argument{"unknown mode"};

    // 结尾的圆括号立即执行 Lambda；捕获引用不会留到外围局部对象失效之后。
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
C 接口得到的内存，以及需要一起清理的多个对象，都可以交给局部守卫：守卫析构时执行清理动作。
`finally()` 接收一个退出时执行的可调用对象。

原例用 `malloc()` 分配，再用 lambda 调用 `free()`。
无论正常返回还是异常退出，守卫都执行清理。
资源获取失败也必须按对应 C 接口的规则处理。

`[[nodiscard]]` 自 C++17 起提示不要丢弃返回对象。
如果只调用 `finally(...)` 却不保存结果，临时守卫会在这条语句结束时立刻清理。
想在离开当前作用域时才清理，就必须把返回的守卫保存为局部变量。

原书的极简守卫可以复制，复制后可能重复清理。
本例禁止拷贝和移动，并要求清理操作保证不抛异常。
C++17 保证这种同类型纯右值返回会直接创建结果对象，不需要复制或移动守卫，所以工厂仍能返回它。

清理 lambda 的生命周期不应超过它引用的对象。
本例申请内存后，马上用不会抛异常的步骤创建守卫，让内存有明确的释放负责人。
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

// 守卫保存的 Function 必须能移动和调用，而且这两个操作都不能抛异常；守卫不能复制或移动，离开作用域时清理一次。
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

// 把清理动作移动到守卫中，再返回这个守卫；清理动作的移动和调用都不能抛异常。
template<typename Function>
[[nodiscard]] auto finally(Function action) noexcept
{
    // 这里直接返回刚创建的守卫。C++17 起保证直接创建结果对象，不调用已经删除的复制或移动构造，这叫保证的复制消除。
    return FinalAction<Function>{std::move(action)};
}

// 内存申请成功后，不管正常返回还是抛异常，都会释放内存并给计数加一；加一不能超出 int 的范围。
// 申请失败抛 bad_alloc；fail 为真时，在建立清理守卫后抛 runtime_error。
void use_c_resource(bool fail, int& cleanup_count)
{
    void* memory = std::malloc(4 * sizeof(int));
    if (!memory) throw std::bad_alloc{};

    // Lambda 保存 memory 地址；建立守卫的步骤不抛异常，所以刚申请的内存马上就有了负责释放它的对象。
    auto cleanup = finally([memory, &cleanup_count]() noexcept {
        std::free(memory);
        ++cleanup_count;
    });

    // 抛出异常会展开局部作用域，cleanup 的析构仍执行 free，与正常返回使用同一释放路径。
    if (fail) throw std::runtime_error{"operation failed"};
}

int main()
{
    // 清理 Lambda 以引用方式访问计数器；调用结束前计数器保持存活，捕获的内存地址按值保存。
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

编写模板时，还会需要查询类型、给类型起别名，以及按编译期条件选择代码。
这些写法常用于通用库内部，帮助同一份代码适应不同类型。
`constexpr` 函数与 `static_assert` 也常参与设计和检查。

| 机制 | 用途 | 引入版本 |
|---|---|---|
| 变量模板 | 为不同类型保存对应的值 | C++14 |
| 别名模板 | 为类型或模板取简短名称 | C++11 |
| `if constexpr` | 编译时选出需要执行的代码分支 | C++17 |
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
    // 不仅要求 size() 存在，还要求结果能转为 size_t；此检查不会真的调用函数。
    { value.size() } -> std::convertible_to<std::size_t>;
};

// const 对象有 size() 且结果能转为 size_t 时，就返回它；否则把对象当作一个值，返回 1。
template<typename T>
std::size_t extent(const T& value)
{
    // kHasSize<T> 为 true 时，才为这个类型生成调用 size() 的分支。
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


换一组模板实参，就会得到对应的变量；例如 `viscosity<double>` 和 `viscosity<float>` 各有自己的类型。
它常用于类型相关常量，但不要求一定是 const。
初始化表达式也可以依赖多个类型参数。

原例来自流体模拟，按类型提供黏度和三维外部加速度。
原书为此例引用 [Garcia,2015]；这里保留其应用背景，不把常量例替换为其他题目。
本例使用显式转换，让整数或浮点的转换意图清楚可见。
真正做模拟时，还要按计算需要选择足够精确的数值类型。

类型特征 `is_assignable` 可转换为布尔变量模板。
这个检查只说明赋值表达式能否编译，不能证明赋值结果是否符合业务或数学要求。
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

// Target& 代表赋值表达式左侧的对象；这里只检查能不能赋值，不检查赋值后具体得到什么数值。
template<typename Target, typename Source>
constexpr bool kAssignable = std::is_assignable<Target&, Source>::value;

int main()
{
    static_assert(kAssignable<double, int>);
    static_assert(!kAssignable<int, std::string>);

    // 这里选用 float 版本的数组，-9.8 会转换成 float 保存。
    const auto acceleration = kExternalAcceleration<float>;

    // 数学常量和浮点数值是本次运行的输出，不做精确相等断言。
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
模板从容器的 `value_type` 取出元素类型，就能让结果容器继续保存同一种元素。
还不知道模板参数是哪种类型时，通常用 `typename` 明确告诉编译器：后面的成员名称是类型名。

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

// 还不知道 Container 是哪种容器，所以这里用 typename 明确告诉编译器 value_type 是类型名。
template<typename Container>
using ValueType = typename Container::value_type;

// 键类型固定为 string，只把映射值类型留给调用者指定。
template<typename Value>
using StringMap = std::map<std::string, Value>;

int main()
{
    std::vector<int> input{2, 3};

    // 从 input 的 value_type 得到 int，结果容器保存的仍是 int 元素。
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

为某个类型生成模板代码时，不会生成被 `if constexpr` 排除、又依赖模板参数的分支。
但这段代码仍要能通过语法解析；不依赖模板参数的名字等内容，也仍会检查。
在普通非模板函数中，即使分支不会执行，类型错误也不能忽略。

原书以 `is_trivially_copyable_v<T>` 选择快或安全操作。
这个特征说明，在标准允许的条件下可以用对象字节复制并恢复它的值；它不说明 process 会不会抛异常，也不保证哪条路径更快。
这不意味着可以任意处理字节。

本例对整数直接调用；对字符串在完整 try 块中调用。
不能用两个 `if constexpr` 拼接 try 的开始和 catch 的结束。

原书失败写法（只验证编译拒绝）：

```cpp
// 编译错误：不能靠 if constexpr 把分开的 try 和 catch 拼成完整语法。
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

编译时已经按类型选好分支，运行时不必再判断这个类型。
但选中分支里的循环、异常处理等操作，仍可以在运行时执行。

完整补充示例：[源文件](../examples/07_templates/07_04_03_discarded_branches_and_exception_boundaries.cpp)。
完整模块补充：C++23；不含模块导入时的最低标准为 C++17。

```cpp
// 对应《A Tour of C++》第三版 §7.4.3，书第 101 页起。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++17；主题：编译期 if。
#include <cassert>

import std;

// 直接给 target 加一；结果不能超出 int 的范围。
void process(int& target) { ++target; }

// 空字符串抛 runtime_error，否则追加感叹号。
void process(std::string& target)
{
    if (target.empty()) throw std::runtime_error{"empty string"};
    target += '!';
}

// 选中的分支必须能调用 process(target)；else 分支只处理 runtime_error，其他异常仍交给调用者。
template<typename T>
void update(T& target)
{
    // 该特征只决定本例走哪条路径；可平凡复制并不意味着任意 process 调用都不会抛异常。
    if constexpr (std::is_trivially_copyable_v<T>) {
        process(target);
        std::cout << "direct\n";
    } else {
        // try/catch 必须完整地属于同一个分支，不能按条件拆开再拼接。
        try { process(target); std::cout << "guarded\n"; }
        catch (const std::runtime_error&) { std::cout << "caught empty string\n"; }
    }
}

// 整数按一个值处理，返回 1；其他类型必须能在 const 对象上调用 size()，并把结果以 size_t 返回。
template<typename T>
std::size_t logical_size(const T& value)
{
    // T 是 int 时，只选 return 1；不会为这个实例检查 value.size() 是否存在。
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

1. 让同一个算法通过模板处理多种参数类型；见 §7.1。 [CG: T.2]
2. 用模板让容器保存不同类型的元素；见 §7.2。 [CG: T.3]
3. 把不影响算法步骤的具体类型改成模板参数，复用同一份代码；见 §7.2。 [CG: T.1]
4. 模板仍会检查类型；没有写约束时，错误可能等到生成具体实例才出现；见 §7.2。
5. 让构造函数或函数模板推导模板实参；见 §7.2.3。
6. 把函数对象作为算法实参；见 §7.3.2。 [CG: T.40]
7. 只使用一次的短函数对象可以用 lambda 表达；见 §7.3.2。
8. 虚成员函数不能是成员函数模板；见 §7.3.1。
9. 资源本身没有析构函数时，用 `finally()` 守卫在离开作用域时清理它；见 §7.3.3.3。
10. 用模板别名缩短类型名称，让调用者不必知道完整的实现类型；见 §7.4.2。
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

// 只接受整数类型的元素；把判断是否大于零的 Lambda 传给算法。
template<std::integral T>
std::size_t count_positive(const Values<T>& values)
{
    // 谓词对零返回 false，对正值返回 true；算法的结果是迭代器差值类型的计数。
    const auto result = std::count_if(values.begin(), values.end(), [](T value) { return value > 0; });

    // 符合条件的数量不可能为负，所以这里把计数转换成 size_t 返回。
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
以下命令把编译结果放在 `build` 目录中。
替换源文件名即可运行本章其他示例。

```bash
cmake -B build
cmake --build build --target 07_01_type_parameterized_storage
ctest --test-dir build --output-on-failure -R "^(07_01_type_parameterized_storage)$"
```

验证：模块程序使用 LLVM 20；显式头文件兼容程序使用 Apple Clang 21，均启用严格警告。
声明的最低标准也逐一编译、运行，输出与 C++23 一致。
浮点显示值只表示当前运行结果，不作为精确相等断言。
