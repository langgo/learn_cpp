# 第 8 章 概念与泛型编程（Concepts and Generic Programming）

原书题记：“编程必须从有意义的算法开始。”——Alex Stepanov。

来源：*A Tour of C++*，第三版，2022 年出版、2023 年版权。
书第 103—118 页；PDF 第 116—131 页。
ISBN：9780136816485。

正文按第三版 C++20 语境整理，后续标准差异另行标注。
完整模块示例以 C++23 编译运行；原核心标准另行标注。
标准库代码保留 `import std;`，按 C++23 标准模块构建；兼容方式见附录 A。

原书片段保留类型、任务和数据；省略的应用接口在相邻文字中说明。
除显式头文件或完整程序外，标准库片段以 `import std;`、`using namespace std;` 为上下文；字面量后缀需另引入相应子命名空间。
下方完整补充示例用于补全输入、资源管理或展示边界，不等于逐字原书实现。

## 8.1 引言（Introduction）

书第 103 页起；PDF 第 116 页起。

模板支持编译期计算与类型操作。
类型、值、模板都可以作为实参，并保留各自的信息。
具体的类型信息为实现提供了内联和优化机会。

实例化将模板定义与调用处提供的信息结合起来。
值模板实参可参与编译期计算。
类类型还可以同时包含数据和可调用的代码。

泛型编程围绕一般算法的设计、实现与使用展开。
算法接受满足其要求的多种类型。
模板与概念是 C++ 支持这种编程方式的主要机制。

这种机制也称为编译期参数多态（parametric polymorphism）。
效率依赖具体算法和实现，不保证自动达到最佳性能。
下例同时传递类型、固定大小和容器模板。

完整补充示例：[源文件](../examples/08_concepts_and_generic_programming/08_01_compile_time_values_types_and_templates.cpp)。
完整模块补充：C++23；不含模块导入时的最低标准为 C++17。

```cpp
// 对应《A Tour of C++》第三版 §8.1，书第 103 页起。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++17；主题：引言。
#include <cassert>
import std;

template<typename T, std::size_t N, template<typename...> class Container>
Container<T> repeat(const T& value)
{
    // 值参数 N 参与具体实例的构造，不需要保存运行期类型标签。
    return Container<T>(N, value);
}

template<std::size_t N>
constexpr std::size_t triangle() { return N * (N + 1) / 2; }

int main()
{
    constexpr auto total = triangle<4>();
    static_assert(total == 10);
    auto values = repeat<int, 3, std::vector>(7);
    assert(values.size() == 3 && values.front() == 7);
    std::array<int, total> fixed{};
    std::cout << "compile-time=" << fixed.size() << " repeated=" << values.size() << '\n';
}
```

实际输出：

```text
compile-time=10 repeated=3
```

## 8.2 概念（Concepts）

书第 104 页起；PDF 第 117 页起。

概念表达模板参数需要满足的使用要求。
求和函数要求序列可以遍历，累加器可以接受元素的加法。
前者涉及数据结构，后者涉及元素与累加器之间的关系。

范围 for 依赖适当的 `begin()`、`end()`。
`vector`、`list`、`map` 都是序列，但元素类型并不相同。
`map` 的元素是键值对，不能仅因“可遍历”就按数值相加。

整数、浮点数及适当定义的 Matrix 都可能有数值操作。
要用于求和，实际的 `accumulator += element` 也必须成立。
算法同时泛化了存储形式和数值表示。

下例先使用未约束模板，将要求写在代码旁的注释中。
后续小节把要求变为 C++20 可以检查的概念。

完整补充示例：[源文件](../examples/08_concepts_and_generic_programming/08_02_sequence_and_accumulator_requirements.cpp)。
完整模块补充：C++23；不含模块导入时的最低标准为 C++11。

```cpp
// 对应《A Tour of C++》第三版 §8.2，书第 104 页起。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11；主题：概念。
#include <cassert>
import std;

// 要求：const Sequence 可范围遍历；Value 可用元素执行 +=，并支持返回构造。
template<typename Sequence, typename Value>
Value sum(const Sequence& sequence, Value result)
{
    for (const auto& element : sequence) result += element;
    return result;
}

int main()
{
    std::vector<int> vector{1, 2, 3};
    std::list<int> list{4, 5};
    const int first = sum(vector, 0);
    const int second = sum(list, first);
    assert(first == 6 && second == 15);
    std::cout << "vector=" << first << " list with initial=" << second << '\n';
}
```

实际输出：

```text
vector=6 list with initial=15
```

### 8.2.1 使用概念（Use of Concepts）

书第 104 页起；PDF 第 117 页起。

**原书片段与必要补全**（书第104—105页）。

```cpp
template<Sequence Seq, Number Num>
    requires Arithmetic<ranges::range_value_t<Seq>,Num>
Num sum(const Seq& s, Num n);
template<typename Seq, typename Num>
    requires Sequence<Seq> && Number<Num>
          && Arithmetic<ranges::range_value_t<Seq>,Num>
Num sum_explicit(const Seq& s, Num n);
template<Sequence Seq, Arithmetic<ranges::range_value_t<Seq>> Num>
Num sum_abbreviated(const Seq& s, Num n);
```

为把三个等价写法放在同一片段中，后两项分别加名称后缀；原书都叫 sum。Sequence、Number、Arithmetic 定义见 §8.2.4。原书保留整个算术概念，使日后可将 += 改写为 + 和 =；下方 Summable 又按实际解引用表达式补充可执行性检查。


`typename` 只要求实参是类型。
概念进一步说明它应具有的操作和领域含义。
接口约束让不合适的调用在候选筛选阶段被拒绝。

分别用 Sequence 和 Number 约束两种类型还不够。
还需说明序列元素与累加器能够共同进行数值运算。
原书用双参数 `Arithmetic` 表达这种关系。

本例的 Number 检查算术、复合赋值、复制赋值和零值。
Arithmetic 要求两个方向都符合这些操作。
这组领域约束允许把 `+=` 改写为 `+` 与赋值的组合。

实际求和还检查 const 范围及解引用表达式上的 `+=`。
程序使用 ranges 的 `begin`、`end` 定制点对象（CPO）。
约束与函数体使用同一套遍历接口。

可移动累加器保证函数的返回构造有效。

仅检查值类型不能涵盖代理引用等实际解引用结果。
具名参数在表达式中是左值，不能替代可能产生临时值的解引用结果。
因此，要直接检查迭代器解引用表达式 `result += *position`。

| 约束记法 | 含义 |
|---|---|
| `template<Sequence Seq>` | 约束参数 `Seq` |
| `template<typename Seq> requires Sequence<Seq>` | 上一写法的显式形式 |
| `requires Arithmetic<Num, Element>` | 说明两个类型的关系 |
| `template<Arithmetic<Element> Num>` | 展开为 `Arithmetic<Num, Element>` |

简写把被约束参数插入概念实参列表的第一位。
使用不对称概念时，必须核对参数方向，不能随意交换参数。
C++20 前可用名称、注释表达意图，但不会检查概念。

部分约束有助于逐步设计，未覆盖的操作仍在实例化时检查。
成熟接口应明确所有实际要求，并优先使用有语义的概念。
本例拒绝字符串、指针数值，并接受适当的复数累加。

完整补充示例：[源文件](../examples/08_concepts_and_generic_programming/08_02_01_related_numeric_ranges_and_accumulators_cpp20.cpp)。
完整模块补充：C++23；不含模块导入时的最低标准为 C++20。

```cpp
// 对应《A Tour of C++》第三版 §8.2.1，书第 104 页起。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20；主题：使用概念。
#include <cassert>
import std;

template<typename T, typename U = T>
concept Number = std::movable<T> && requires(T& value, const T& copy, const U& other) {
    { value + other } -> std::convertible_to<T>;
    { value - other } -> std::convertible_to<T>;
    { value * other } -> std::convertible_to<T>;
    { value / other } -> std::convertible_to<T>;
    { value += other } -> std::same_as<T&>;
    { value -= other } -> std::same_as<T&>;
    { value *= other } -> std::same_as<T&>;
    { value /= other } -> std::same_as<T&>;
    { value = copy } -> std::same_as<T&>;
    { value = 0 } -> std::same_as<T&>;
};

template<typename T, typename U = T>
concept Arithmetic = Number<T, U> && Number<U, T>;

template<typename Seq, typename Num>
concept Summable = std::ranges::input_range<const Seq> && std::movable<Num>
    && Arithmetic<Num, std::ranges::range_value_t<const Seq>>
    && requires(Num& result, std::ranges::iterator_t<const Seq>& position) {
        { result += *position } -> std::same_as<Num&>;
    };

template<typename Seq, typename Num> requires Summable<Seq, Num>
Num sum(const Seq& sequence, Num result)
{
    // CPO 与约束一致；保留解引用结果的实际值类别，不假设其一定是 value_type&。
    auto iterator = std::ranges::begin(sequence);
    const auto sentinel = std::ranges::end(sequence);
    for (; iterator != sentinel; ++iterator) result += *iterator;
    return result;
}

int main()
{
    static_assert(Summable<std::vector<int>, double>);
    static_assert(!Summable<std::vector<std::string>, double>);
    static_assert(!Summable<std::vector<int*>, int>);
    static_assert(Summable<std::vector<std::complex<double>>, std::complex<double>>);
    std::vector<int> values{1, 2, 3};
    std::vector<std::complex<double>> complex_values{{1, 2}, {3, 4}};
    const auto integer_result = sum(values, 0);
    const auto complex_result = sum(complex_values, std::complex<double>{});
    assert(integer_result == 6);
    std::cout << "integer=" << integer_result << " complex=" << complex_result << '\n';
}
```

实际输出：

```text
integer=6 complex=(4,6)
```

### 8.2.2 基于概念的重载（Concept-based Overloading）

书第 106 页起；PDF 第 119 页起。

**原书片段与必要补全**（书第106页）。

```cpp
template<forward_iterator Iter>
void advance(Iter p, int n) { while (n--) ++p; }
template<random_access_iterator Iter>
void advance(Iter p, int n) { p += n; }
// vip: vector<int>::iterator；lsp: list<string>::iterator。
advance(vip,10);
advance(lsp,10);
```

原书两个重载都按值接收 p，调用者迭代器不变；n=10 必须在有效范围内。forward 版本的 n 应非负；负数会走向无效访问和溢出。完整程序使用引用让位置变化可观察，并拒绝负距离，属于接口补充。list 实际提供双向迭代器，也满足前向要求。


同名模板可以按约束重载。
前向迭代器通过多次 `++` 前进；随机访问迭代器可用 `+=`。
标准概念的包含关系让随机访问版本成为更具体的候选。

| 单参数候选情况 | 选择结果 |
|---|---|
| 不满足约束 | 排除该候选 |
| 只满足一个候选 | 选择该候选 |
| 同时满足且一个约束包含另一个 | 选择更受约束的候选 |
| 同时满足但无法确定优先关系 | 可能产生歧义 |

约束包含依据规范化后的原子约束关系判断。
编译器不会证明任意布尔表达式的数学蕴含关系。
复用同一个具名概念，可保留原子约束的身份，便于比较约束的包含关系。

多个参数还要结合普通重载规则判断。
候选应对所有参数有效，比较时还需在至少一项上更优。
不能只凭某一个参数的约束更强就断言最终选择。

本例对 vector 选择随机访问路径，对 list 选择前向路径。
原书按值传递迭代器，只改变局部副本。
本例改为引用，调用后可观察新的位置。

前向路径拒绝负距离；范围内有效前进仍由调用者保证。
随机访问路径允许负距离，也不能越过有效范围。
选择候选发生在编译期，不依赖运行期类型分派。

完整补充示例：[源文件](../examples/08_concepts_and_generic_programming/08_02_02_iterator_category_overload_selection_cpp20.cpp)。
完整模块补充：C++23；不含模块导入时的最低标准为 C++20。

```cpp
// 对应《A Tour of C++》第三版 §8.2.2，书第 106 页起。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20；主题：基于概念的重载。
#include <cassert>
import std;

template<std::forward_iterator Iter>
void advance_position(Iter& position, std::iter_difference_t<Iter> distance)
{
    if (distance < 0) throw std::invalid_argument{"negative forward distance"};
    while (distance > 0) { ++position; --distance; }
    std::cout << "forward\n";
}

template<std::random_access_iterator Iter>
void advance_position(Iter& position, std::iter_difference_t<Iter> distance)
{
    // 该标准概念包含 forward_iterator 的要求，重载更受约束。
    position += distance;
    std::cout << "random access\n";
}

int main()
{
    std::vector<int> vector{1, 2, 3};
    std::list<int> list{4, 5, 6};
    auto vector_position = vector.begin();
    auto list_position = list.begin();
    advance_position(vector_position, 2);
    advance_position(list_position, 1);
    assert(*vector_position == 3 && *list_position == 5);
    std::cout << *vector_position << ' ' << *list_position << '\n';
}
```

实际输出：

```text
random access
forward
3 5
```

### 8.2.3 有效代码（Valid Code）

书第 106 页起；PDF 第 119 页起。

**原书片段与必要补全**（书第106—107页）。

```cpp
template<forward_iterator Iter>
    requires requires(Iter p, int i) { p[i]; p+i; }
void advance(Iter p, int n) { p += n; }
```

这是原书故意不完整的约束：满足 p[i]/p+i 不保证支持 p+=n。不能据此声称模板函数体已被概念检查证明。下方 IndexAndAdd/Offsettable 是拆开具名检查的补充；原书推荐直接用 random_access_iterator。


requires 表达式检查一组使用方式是否有效，结果为 bool。
表达式中的操作不在运行期执行。
局部形参只为检查提供上下文，不要求构造这些对象。

`requires requires(...) { ... }` 可以合法出现。
第一个 requires 引出约束子句，第二个引出 requires 表达式。
但把检查提取成具名概念通常更清楚。

原例检查 `p[i]`、`p+i`，函数体却调用 `p+=n`。
由于检查遗漏了 `+=` 和操作结果类型，实例化时仍可能失败。
下例构造只满足前两项的类型，展示这两种检查的区别。

复合要求中的 `->` 后面写概念，检查表达式结果类型。
具名要求应同时表达所需操作及其领域语义。

需要随机访问迭代器时，优先用 `std::random_access_iterator`。
仅列出下标和加法，不能证明完整迭代器或复杂度要求。
requires 表达式适合实现概念，不宜散布在普通调用代码中。

完整补充示例：[源文件](../examples/08_concepts_and_generic_programming/08_02_03_named_expression_requirements_cpp20.cpp)。
完整模块补充：C++23；不含模块导入时的最低标准为 C++20。

```cpp
// 对应《A Tour of C++》第三版 §8.2.3，书第 106 页起。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20；主题：有效代码。
#include <cassert>
import std;

template<typename Iter>
concept IndexAndAdd = requires(Iter position, int distance) {
    position[distance];
    position + distance;
};

template<typename Iter>
concept Offsettable = IndexAndAdd<Iter> && requires(Iter& position, int distance) {
    { position += distance } -> std::same_as<Iter&>;
    { position + distance } -> std::same_as<Iter>;
};

struct IncompleteOffset {
    int operator[](int) const { return 0; }
    IncompleteOffset operator+(int) const { return {}; }
    // 故意省略 +=；虽能通过不完整检查，但无法实例化前进函数体。
};

template<std::random_access_iterator Iter>
void advance_position(Iter& position, std::iter_difference_t<Iter> distance)
{
    position += distance;
}

int main()
{
    static_assert(IndexAndAdd<IncompleteOffset>);
    static_assert(!Offsettable<IncompleteOffset>);
    static_assert(Offsettable<int*>);
    int values[]{4, 5, 6};
    int* position = values;
    advance_position(position, 2);
    assert(*position == 6);
    std::cout << "weak=true complete=false\n";
    std::cout << "advanced=" << *position << '\n';
}
```

实际输出：

```text
weak=true complete=false
advanced=6
```

### 8.2.4 定义概念（Definition of Concepts）

书第 107 页起；PDF 第 120 页起。

**原书片段与必要补全**（书第107—109页）。

```cpp
template<typename T, typename T2 = T>
concept Equality_comparable = requires(T a, T2 b) {
    { a == b } -> Boolean; { a != b } -> Boolean;
    { b == a } -> Boolean; { b != a } -> Boolean;
};
template<typename T, typename U = T>
concept Number = requires(T x, U y) {
    x+y; x-y; x*y; x/y;
    x+=y; x-=y; x*=y; x/=y;
    x=x;
    x=0;
};
template<typename T, typename U = T>
concept Arithmetic = Number<T,U> && Number<U,T>;
// 原书的成员式 Sequence，修正 PDF 第122页的迭代器值类型笔误。
template<typename S>
concept Sequence = requires(S a) {
    typename ranges::range_value_t<S>;
    typename ranges::iterator_t<S>;
    { a.begin() } -> same_as<ranges::iterator_t<S>>;
    { a.end() } -> same_as<ranges::iterator_t<S>>;
    requires input_iterator<ranges::iterator_t<S>>;
    requires same_as<ranges::range_value_t<S>,iter_value_t<ranges::iterator_t<S>>>;
};
```

Boolean 的含义是可用于条件，完整例给出实现。Number 原书没有返回类型要求；下方版本的 movable、convertible_to、same_as 是新增要求。原书成员式 Sequence 要求同型首尾，不接受数组或异型哨兵；下方 ranges 定制点版本是扩展对照。原书也给出直接 `concept Sequence = ranges::input_range<S>` 的简化。PDF 第122页另把通用值类型名写为 value_type_t；当前标准名称为 ranges::range_value_t。


概念是编译期布尔谓词，用于规定类型的使用方式。
自定义概念常用首字母大写；标准库概念使用小写名称。
优先使用可靠库中的概念，再定义领域所需的概念。

requires 表达式可包含四类要求。

| 形式 | 检查对象 |
|---|---|
| 简单要求 `x + y;` | 表达式是否有效 |
| 类型要求 `typename T::value_type;` | 名称是否表示类型 |
| 复合要求 `{ x == y } -> Boolean;` | 表达式及结果的类型要求 |
| 嵌套要求 `requires predicate<T>;` | 另一个布尔约束 |

原书的 Boolean 表示结果可用于条件判断。
标准库没有公开同名的 boolean 概念。
本例用条件运算符检查上下文布尔转换，允许显式 `operator bool`。

相等比较要求同时存在 `==`、`!=`。
异质比较还需检查两个方向；第二个类型默认与第一个类型相同。
普通 struct 不会自动生成相等操作；可在 C++20 中显式默认化。

原书的 Equality_comparable 是教学近似。
`std::equality_comparable` 还有布尔测试及等价关系语义要求。
异质标准概念也要求共同引用等条件，不能视为完全相同。

Number 检查加减乘除、复合赋值、复制赋值及赋零值。
Arithmetic 要求两个类型在两个方向都满足 Number。
原书没有约束所有结果类型，复杂算法可能需要补充。

下面要求算术结果可以转换到左侧类型。
它仍只检查接口，不能证明数值运算满足数学定律。
例如除零的运行期前提仍由具体数值类型决定。

序列应有元素类型、迭代器及有效的输入遍历。
`range_value_t<S>` 与 `iterator_t<S>` 是标准关联类型。
解引用的引用类型可能与元素值类型不同。

书第 109 页的原例写成了 `iter_value_t<S>`。
若要比较迭代器值类型，应写 `iter_value_t<iterator_t<S>>`。
本例保留关联类型检查，并采用标准 ranges 定制点。

序列的 end 可以是哨兵，其类型不必与 begin 相同。
原例只调用成员 `begin`、`end`，也排除了内建数组。
`std::ranges::input_range<S>` 更完整，通常直接使用它即可。

`typename S::value_type` 别名可简化受限接口。
但它不能代表没有这个成员的内建数组等范围。
通用范围接口宜使用 `std::ranges::range_value_t<S>`。

完整补充示例：[源文件](../examples/08_concepts_and_generic_programming/08_02_04_equality_arithmetic_and_sequence_concepts_cpp20.cpp)。
完整模块补充：C++23；不含模块导入时的最低标准为 C++20。

```cpp
// 对应《A Tour of C++》第三版 §8.2.4，书第 107 页起。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20；主题：定义概念。
import std;

template<typename T>
concept Boolean = requires(const T& result) {
    // 条件运算符执行上下文布尔转换；这里仅检查，不实际执行。
    { result ? true : false } -> std::same_as<bool>;
};

template<typename T, typename U = T>
concept EqualityComparable = requires(const T& first, const U& second) {
    { first == second } -> Boolean;
    { first != second } -> Boolean;
    { second == first } -> Boolean;
    { second != first } -> Boolean;
};

template<typename T, typename U = T>
concept Number = std::movable<T> && requires(T& first, const T& copy, const U& second) {
    { first + second } -> std::convertible_to<T>;
    { first - second } -> std::convertible_to<T>;
    { first * second } -> std::convertible_to<T>;
    { first / second } -> std::convertible_to<T>;
    { first += second } -> std::same_as<T&>;
    { first -= second } -> std::same_as<T&>;
    { first *= second } -> std::same_as<T&>;
    { first /= second } -> std::same_as<T&>;
    { first = copy } -> std::same_as<T&>;
    { first = 0 } -> std::same_as<T&>;
};

template<typename T, typename U = T>
concept Arithmetic = Number<T, U> && Number<U, T>;

template<typename S>
concept Sequence = std::ranges::input_range<S> && requires(S& sequence) {
    typename std::ranges::range_value_t<S>;
    typename std::ranges::iterator_t<S>;
    { std::ranges::begin(sequence) } -> std::same_as<std::ranges::iterator_t<S>>;
    { std::ranges::end(sequence) } -> std::same_as<std::ranges::sentinel_t<S>>;
    requires std::input_iterator<std::ranges::iterator_t<S>>;
    requires std::same_as<std::ranges::range_value_t<S>,
                          std::iter_value_t<std::ranges::iterator_t<S>>>;
};

struct Plain { int value; };
struct ExplicitBool { explicit operator bool() const { return true; } };

int main()
{
    static_assert(Boolean<ExplicitBool>);
    static_assert(EqualityComparable<int> && EqualityComparable<int, double>);
    static_assert(!EqualityComparable<Plain> && !EqualityComparable<int, std::string>);
    static_assert(Arithmetic<int, double> && !Number<std::string>);
    static_assert(Sequence<int[3]> && Sequence<std::vector<int>>);
    int values[]{1, 2, 3};
    auto sequence = std::ranges::subrange(values, std::unreachable_sentinel);
    static_assert(Sequence<decltype(sequence)>);
    // 哨兵类型不同也能满足范围概念；此范围没有可达终点，因此不遍历。
    std::cout << "equality: int=true Plain=false\n";
    std::cout << "arithmetic=true array=true distinct sentinel=true\n";
}
```

实际输出：

```text
equality: int=true Plain=false
arithmetic=true array=true distinct sentinel=true
```

#### 8.2.4.1 定义检查（Definition Checking）

书第 109 页起；PDF 第 122 页起。

**原书片段与必要补全**（书第109—110页）。

```cpp
template<equality_comparable T>
bool cmp(T a, T b) { return a < b; }
bool b1 = cmp(2,3);
```

原书失败调用是 `cmp(cout,cerr)`（不满足接口）和 `cmp(2+3i,3+4i)`（原书本意为接口满足、函数体没有 <）。该复数调用还需先将整数写成 `2.0+3i`、`3.0+4i`，避免在调用 cmp 前因混合标量类型失败。完整例保留 weak_compare 的弱约束，真正成功调用使用更完整的 LessComparable；不执行非法实例。


概念检查模板实参，但不会预先证明函数体只使用了约束中声明的操作。
模板函数体仍需在具体实例化时进行检查。
这允许逐步完善约束，也可能造成错误较晚出现。

原例约束 `equality_comparable`，函数体却使用 `<`。
整数同时有两种比较，因此能够通过。
复数有相等比较，却没有顺序比较，在实例化时失败。

流对象不支持相等比较，会先被接口约束拒绝。
下例用静态检查展示复数满足较弱的接口约束，却不支持实际操作。
真正调用的函数采用包含 `<` 的具名概念。

这种延迟检查允许开发中暂时使用不完整的概念。
也便于加入调试、追踪和统计代码，减少接口变动。
代价是遗漏的要求仍可能在深层实例化时引发错误。

增加诊断代码时，仍可能影响模板的可用性。
新增代码仍须对相关实例有效，接口也应反映必要要求。
原书三类失败情形已在完整上下文中独立编译验证。

完整补充示例：[源文件](../examples/08_concepts_and_generic_programming/08_02_04_01_interface_constraints_and_body_instantiation_cpp20.cpp)。
完整模块补充：C++23；不含模块导入时的最低标准为 C++20。

```cpp
// 对应《A Tour of C++》第三版 §8.2.4.1，书第 109 页起。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20；主题：定义检查。
#include <cassert>
import std;

// 故意保留原例的不完整接口，供编译失败验证使用。
template<std::equality_comparable T>
bool weak_compare(T first, T second) { return first < second; }

template<typename T>
concept LessComparable = std::equality_comparable<T> && requires(const T& first, const T& second) {
    { first < second } -> std::convertible_to<bool>;
};

template<LessComparable T>
bool compare(const T& first, const T& second) { return first < second; }

int main()
{
    static_assert(std::equality_comparable<std::complex<double>>);
    static_assert(!LessComparable<std::complex<double>>);
    const bool result = compare(2, 3);
    assert(result);
    std::cout << std::boolalpha << "int less=" << result << '\n';
    std::cout << "complex: equality=true less=false\n";
}
```

实际输出：

```text
int less=true
complex: equality=true less=false
```

### 8.2.5 概念与 auto（Concepts and auto）

书第 110 页起；PDF 第 123 页起。

**原书片段与必要补全**（书第110—111页）。

```cpp
auto g() { return 99; }
auto twice(Arithmetic auto x) { return x+x; }
auto thrice(auto x) { return x+x+x; }
auto x1 = twice(7);
string s{"Hello "}; // PDF第124页遗漏初始化符号，此处补齐。
auto x3 = thrice(s);
// open_channel("foo") 和 fct 是应用所提供的操作。
auto ch1 = open_channel("foo");
Channel auto ch3 = open_channel("foo");
Number auto some_function(int x) { return fct(x); }
```

原书 `twice(s)` 因字符串不满足 Arithmetic 而失败；给通道返回值加 Arithmetic 约束也失败。完整例用内建数值 Number 缩小算术领域，LocalChannel 的无参工厂补出 Channel 操作，不表示原书定义了这些应用接口。


变量中的 `auto` 从初始化表达式推导类型。
函数返回类型中的 `auto` 从 return 推导类型，自 C++14 起可用。
C++20 允许用 `auto` 形参声明简写函数模板。

不同 `auto` 形参各自对应独立模板参数。
如果要求两者同型，必须另外表达这个关系。
原书把 auto 称为最少约束的概念，这是设计层面的说法。

`auto` 不是用户定义的 `concept`，也不能无视函数体要求。
例如 thrice 的形参虽未约束，仍必须支持所用的加法。

在 auto 前加概念，可以约束形参、变量或推导返回类型。
下例的 twice 接受数值，thrice 也接受字符串。
通道对象应使用 Channel 约束，而非数值约束。

| 位置 | 示例的检查目标 |
|---|---|
| `Number auto x` | 初始化表达式推导的类型 |
| `twice(Number auto x)` | 调用实参推导的类型 |
| `Number auto result(...)` | return 表达式推导的类型 |

返回约束让错误更容易定位到产生结果的位置。
也可先用受约束局部变量检查，但可能引入额外对象。
这里的变量和返回约束均为 C++20 用法。

完整补充示例：[源文件](../examples/08_concepts_and_generic_programming/08_02_05_abbreviated_templates_and_constrained_results_cpp20.cpp)。
完整模块补充：C++23；不含模块导入时的最低标准为 C++20。

```cpp
// 对应《A Tour of C++》第三版 §8.2.5，书第 110 页起。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20；主题：概念与 auto。
#include <cassert>
import std;

template<typename T>
concept Number = std::integral<T> || std::floating_point<T>;

auto twice(Number auto value) { return value + value; }
auto thrice(auto value) { return value + value + value; }
// 返回约束检查 return 表达式推导的类型，错误定位在结果产生处。
Number auto number_result(int value) { return twice(value); }

struct LocalChannel {
    bool open() const { return true; }
};

template<typename T>
concept Channel = requires(const T& value) {
    { value.open() } -> std::same_as<bool>;
};

LocalChannel open_channel() { return {}; }

int main()
{
    Number auto number = number_result(7);
    // 受约束变量检查初始化结果的类型，不检查通道运行期状态。
    Channel auto channel = open_channel();
    const auto text = thrice(std::string{"Hello "});
    static_assert(std::is_same_v<decltype(number), int>);
    assert(number == 14 && channel.open() && text == "Hello Hello Hello ");
    std::cout << number << '\n' << text << '\n';
    std::cout << std::boolalpha << "channel=" << channel.open() << '\n';
}
```

实际输出：

```text
14
Hello Hello Hello 
channel=true
```

### 8.2.6 概念与类型（Concepts and Types）

书第 111 页起；PDF 第 124 页起。

**原书片段与必要补全**（书第111—112页）。

```cpp
// Sortable 是概念而不是类型。
void sort(Sortable auto&);
```

原书对照 `void sort(Sortable&);` 是编译错误；概念须修饰 auto 占位类型。下方 Sized 是为运行演示新增的具体接口。


类型与概念都能描述可用操作，但作用不同。
概念描述使用方式，不决定对象的内存布局。
多个不同类型可满足同一个概念。

| 比较项 | 类型 | 单参数概念 |
|---|---|---|
| 可用操作 | 由类型声明和语言规则确定 | 由要求中的使用模式表达 |
| 检查依据 | 声明与语言规则 | 表达式、关联类型与语言规则 |
| 对象布局 | 有具体布局规则 | 不规定布局 |
| 接受对象 | 指定类型及允许的转换 | 可满足要求的一组类型 |

多参数概念还能表达不同类型之间的关系。
这样，接口既保留具体类型信息，又能接受多种表示。
原书期待更多函数使用概念约束模板，这是设计愿景。

概念名称不能直接当作参数类型。
应写 `Sized auto&`，不能把 `Sized&` 当作普通类型。
这个失败写法已独立编译验证。

完整补充示例：[源文件](../examples/08_concepts_and_generic_programming/08_02_06_layout_independent_operation_constraints_cpp20.cpp)。
完整模块补充：C++23；不含模块导入时的最低标准为 C++20。

```cpp
// 对应《A Tour of C++》第三版 §8.2.6，书第 111 页起。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20；主题：概念与类型。
#include <cassert>
import std;

template<typename T>
concept Sized = requires(const T& object) {
    { object.size() } -> std::convertible_to<std::size_t>;
};

// 两个对象布局不同；约束只要求这里实际使用的接口。
std::size_t extent(const Sized auto& object)
{
    return static_cast<std::size_t>(object.size());
}

int main()
{
    std::vector<int> dynamic{1, 2};
    std::array<int, 3> fixed{1, 2, 3};
    const auto dynamic_size = extent(dynamic);
    const auto fixed_size = extent(fixed);
    assert(dynamic_size == 2 && fixed_size == 3);
    std::cout << dynamic_size << ' ' << fixed_size << '\n';
}
```

实际输出：

```text
2 3
```

## 8.3 泛型编程（Generic Programming）

书第 112 页起；PDF 第 125 页起。

C++ 的泛型编程通常从具体而有效的算法出发。
去除无关的表示细节后，同一算法就能用于多种数据结构。
基本操作和数据结构的要求用概念表达。

下例以整数领域和输入范围约束求和。
`vector` 与 `list` 的存储方式不同，遍历与相加意图相同。
两者共用算法，而不是转换成统一的存储类型。

原书参考 Stepanov 的 *Elements of Programming*（2009）。
泛化应保留可评估的性能；不能仅凭模板语法保证效率。

完整补充示例：[源文件](../examples/08_concepts_and_generic_programming/08_03_one_algorithm_multiple_representations_cpp20.cpp)。
完整模块补充：C++23；不含模块导入时的最低标准为 C++20。

```cpp
// 对应《A Tour of C++》第三版 §8.3，书第 112 页起。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20；主题：泛型编程。
#include <cassert>
import std;

template<typename R>
// 检查实际的解引用表达式；代理临时值不能先命名成左值来替代。
concept IntegerRange = std::ranges::input_range<const R>
    && std::integral<std::ranges::range_value_t<const R>>
    && requires(long long& total, std::ranges::iterator_t<const R>& position) {
        { total += *position } -> std::same_as<long long&>;
    };

long long total(const IntegerRange auto& values)
{
    long long result = 0;
    auto position = std::ranges::begin(values);
    const auto sentinel = std::ranges::end(values);
    // CPO 与约束使用同一接口，解引用结果保留其真实值类别。
    for (; position != sentinel; ++position) result += *position;
    return result;
}

int main()
{
    const std::vector<int> vector{1, 2, 3};
    const std::list<int> list{1, 2, 3};
    const auto first = total(vector);
    const auto second = total(list);
    assert(first == 6 && second == first);
    std::cout << "vector=" << first << " list=" << second << '\n';
}
```

实际输出：

```text
vector=6 list=6
```

### 8.3.1 使用概念（Use of Concepts）

书第 112 页起；PDF 第 125 页起。

有用的概念通常来自应用领域已有的基本规律。
整数、浮点数、序列、环和向量空间都是这类例子。
原书在这里以经典 C 的整数与浮点数为例，并引用 [Kernighan,1978]；泛型算法的背景引用 [Stepanov,2009]。
识别这些要求并将其形式化，比随意拼接几个操作更有价值。

正规类型（regular type）具有通常的值语义。
它可以默认构造、拷贝构造、拷贝赋值及相等比较。
拷贝得到独立且起初相等的对象。

本例复制字符串后修改副本，再检查原值是否保持不变。
`int`、`std::string`、适当元素类型的 `vector` 都可具有这种性质。
具体容器性质仍受元素类型和实际操作要求约束。

`std::totally_ordered` 还要求 `<`、`<=`、`>`、`>=`。
原书同时提及 `<=>`；这个概念本身并不要求三路比较。
不能认为满足 totally_ordered 的类型都提供了 `<=>`。

编译器检查要求的语法，但不能证明所有领域定律。
数值 `+` 不应被实现成除法，否则违背数值概念的语义。
通过语法检查称为“满足约束”；同时符合语义要求，才是“建模概念”。

不要把孤立的 Addable、Subtractable 当作完整领域抽象。
局部表达式检查可作实现工具，公共接口仍应表达领域含义。
默认构造和拷贝等性质也应具有正常、可维护的语义。

完整补充示例：[源文件](../examples/08_concepts_and_generic_programming/08_03_01_regular_values_and_semantic_laws_cpp20.cpp)。
完整模块补充：C++23；不含模块导入时的最低标准为 C++20。

```cpp
// 对应《A Tour of C++》第三版 §8.3.1，书第 112 页起。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20；主题：使用概念。
#include <cassert>
import std;

// 概念表达式用于接口检查；运行时另行检查这次拷贝的值语义。
template<std::regular T>
T copied_value(const T& value) { return value; }

int main()
{
    static_assert(std::regular<std::string>);
    static_assert(std::totally_ordered<std::string>);
    const std::string original = "value";
    auto copy = copied_value(original);
    assert(copy == original);
    copy[0] = 'V';
    assert(original == "value" && copy == "Value");
    std::cout << original << ' ' << copy << '\n';
    std::cout << std::boolalpha << "ordered=" << (copy < original) << '\n';
}
```

实际输出：

```text
value Value
ordered=true
```

### 8.3.2 用模板抽象（Abstraction Using Templates）

书第 112 页起；PDF 第 125 页起。

**原书片段与必要补全**（书第112—114页）。

```cpp
double sum(const vector<int>& v)
{
    double res = 0;
    for (auto x : v) res += x;
    return res;
}
template<forward_iterator Iter, Arithmetic<iter_value_t<Iter>> Val>
Val accumulate(Iter first, Iter last, Val res)
{
    for (auto p = first; p != last; ++p) res += *p;
    return res;
}
template<ranges::forward_range R, Arithmetic<ranges::range_value_t<R>> Val>
Val accumulate(const R& r, Val res = 0)
{
    for (auto x : r) res += x;
    return res;
}
```

范围值类型使用当前正确名称，原书 PDF 第127页写为 value_type_t<R>。保留默认初值 `=0`，但省略初值通常无法推导 Val。原书调用先对 vector<int> 用 `0.0` 累加，再将结果作为 list<double> 的初值；完整例保留继续累加，也另外演示整数与非零初值。


好的抽象来自一个或多个真实、具体的实例。
先实现、调试、测试和测量，再替换无关的具体类型。
不要提前为所有想象中的需求构造通用机制。

原例固定为 `vector<int>`，以 `double` 从零累加。
可以逐项检查哪些限制与算法本身无关。

| 原例限制 | 泛化方向 |
|---|---|
| 只接受 `int` | 元素类型由迭代器或范围确定 |
| 只接受 `vector` | 使用迭代器对或范围 |
| 累加器固定为 `double` | 把累加器类型作为参数 |
| 总是从零开始 | 初值由调用者提供 |
| 只做加法 | 进一步把合并操作作为参数，见 §17.3 |

这种从具体实现提升到通用算法的过程称 lifting。
迭代器接口适合子范围和通用组合；范围接口简化常见调用。
本例保留两种接口，并与具体实现比较结果。

累加器必须与实际解引用表达式兼容。
检查时直接使用 `result += *position`，保留代理结果的值类别。
范围版本接受 const 范围，并用同样的 ranges CPO 遍历。

可移动结果类型保证返回构造成立。

原书使用前向迭代器和算术关系作为领域要求。
本例保留前向要求，并明确输入数值与累加器为内建算术类型。
更宽的领域类型可采用 §8.2.1 的 Number、Arithmetic 定义。

初值也决定累加器类型，默认函数实参不会帮助推导这个类型。
省略初值时需有另外的可推导来源，或显式指定模板实参。
标准算法 `accumulate` 一样让调用者提供初值。

原书指出具体与泛化实例可生成同等效率的代码。
具体效果需要通过测量确认，标准并不保证生成的机器指令一致。

完整补充示例：[源文件](../examples/08_concepts_and_generic_programming/08_03_02_lifting_accumulation_from_concrete_code_cpp20.cpp)。
完整模块补充：C++23；不含模块导入时的最低标准为 C++20。

```cpp
// 对应《A Tour of C++》第三版 §8.3.2，书第 112 页起。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20；主题：用模板抽象。
#include <cassert>
import std;

template<typename T>
concept Scalar = std::integral<T> || std::floating_point<T>;

double concrete_sum(const std::vector<int>& values)
{
    double result = 0;
    for (int value : values) result += value;
    return result;
}

template<typename Iter, typename Val>
concept Accumulation = std::forward_iterator<Iter> && Scalar<std::iter_value_t<Iter>>
    && Scalar<Val> && std::movable<Val>
    && requires(Val& result, Iter& position) {
        { result += *position } -> std::same_as<Val&>;
    };

template<typename Iter, typename Val> requires Accumulation<Iter, Val>
Val accumulate_values(Iter first, Iter last, Val result)
{
    for (; first != last; ++first) result += *first;
    return result;
}

template<typename R, typename Val>
    requires std::ranges::forward_range<const R>
        && Accumulation<std::ranges::iterator_t<const R>, Val>
Val accumulate_values(const R& values, Val result)
{
    auto position = std::ranges::begin(values);
    const auto sentinel = std::ranges::end(values);
    // CPO 与约束使用同一接口，解引用结果保留其真实值类别。
    for (; position != sentinel; ++position) result += *position;
    return result;
}

int main()
{
    std::vector<int> vector{1, 2, 3};
    std::list<double> list{0.5, 1.5};
    const auto concrete = concrete_sum(vector);
    const auto iterator_result = accumulate_values(vector.begin(), vector.end(), 0);
    const auto range_result = accumulate_values(vector, 10);
    const auto continued = accumulate_values(list, concrete);
    assert(iterator_result == 6 && range_result == 16);
    // 浮点输出核对本次结果，不用精确相等断言。
    std::cout << "concrete=" << concrete << " iterator=" << iterator_result << '\n';
    std::cout << "range with initial=" << range_result << " continued=" << continued << '\n';
}
```

实际输出：

```text
concrete=6 iterator=6
range with initial=16 continued=8
```

## 8.4 可变参数模板（Variadic Templates）

书第 114 页起；PDF 第 127 页起。

**原书片段与必要补全**（书第114—115页）。

```cpp
template<typename T>
concept Printable = requires(T t) { cout << t; };
void print() {}
template<Printable T, Printable... Tail>
void print(T head, Tail... tail)
{
    cout << head << ' ';
    print(tail...);
}
// 原书调用；字面量后缀来自 string_literals。
print("first: ",1,2.2,"hello\n"s);
print("\nsecond: ",0.2,'c',"yuck!"s,0,1,2,'\n');
```

print 会在每个实参后写空格，包括已有空格或换行的实参；原书行尾注释是内容示意。完整例把换行集中到调用之后，便于核对输出，保留 yuck!；第二个版本以 if constexpr(sizeof...(tail)>0) 终止。


可变参数模板（variadic template）接收数量可变的模板实参。
各个参数可以具有不同类型，并保留各自的类型信息。
带 `...` 的参数称参数包（parameter pack）。

类型参数包描述一组类型，函数参数包则表示相应的一组参数。
在表达式中用 `tail...` 展开这组值。
`sizeof...(tail)` 得到元素个数。

原例每次处理第一个参数，再递归处理余下部分。
末尾需要无参重载作为递归终点。
也可用 `if constexpr` 避免生成最后的空调用。

下例保留两种终止方式。
Printable 按函数体实际使用的 const 引用检查输出操作。
检查不会在运行期写入流。

| 局限 | 影响 |
|---|---|
| 递归实现容易出错 | 需要明确终止条件 |
| 接口检查可能复杂 | 多个参数的要求要一致 |
| 自定义检查可能零散 | 应优先使用可复用的具名概念 |
| 递归实例化耗时和内存 | 大参数包可能增加编译成本 |

可变参数模板在标准库中很常见。
只有需要数量可变、类型不同的参数时才使用它，不应为统一接口而滥用。
参数包自 C++11 起可用，本例加概念约束所以最低为 C++20。

完整补充示例：[源文件](../examples/08_concepts_and_generic_programming/08_04_recursive_parameter_packs_and_empty_cases_cpp20.cpp)。
完整模块补充：C++23；不含模块导入时的最低标准为 C++20。

```cpp
// 对应《A Tour of C++》第三版 §8.4，书第 114 页起。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20；主题：可变参数模板。
import std;

template<typename T>
concept Printable = requires(std::ostream& output, const T& value) {
    { output << value } -> std::same_as<std::ostream&>;
};

void print_recursive() {}

template<Printable Head, Printable... Tail>
void print_recursive(const Head& head, const Tail&... tail)
{
    std::cout << head << ' ';
    print_recursive(tail...);
}

template<Printable Head, Printable... Tail>
void print_nonempty(const Head& head, const Tail&... tail)
{
    std::cout << head << ' ';
    // 不生成空参数调用，因此不需要同名的无参重载。
    if constexpr (sizeof...(tail) > 0) print_nonempty(tail...);
}

int main()
{
    print_recursive("first:", 1, 2.2, std::string{"hello"});
    std::cout << '\n';
    print_nonempty("second:", 0.2, 'c', std::string{"yuck!"}, 0, 1, 2);
    std::cout << '\n';
    print_recursive();
}
```

实际输出：

```text
first: 1 2.2 hello 
second: 0.2 c yuck! 0 1 2 
```

### 8.4.1 折叠表达式（Fold Expressions）

书第 115 页起；PDF 第 128 页起。

**原书片段与必要补全**（书第115—116页）。

```cpp
template<Number... T>
int sum(T... v) { return (v + ... + 0); }
template<Number... T>
int sum2(T... v) { return (0 + ... + v); }
int x = sum(1,2,3,4,5);
int y = sum('a',2.4,x);
```

原书的结果是 x=15，在其 ASCII 环境中 y=114；返回 int 会截断浮点结果。下方 book_sum 实际执行原调用（显式转换标明截断），auto sum 保留混合结果，是单独的现代对照。两个折叠表达式的分组与实参求值顺序不能混为一谈。


折叠表达式（fold expression）自 C++17 起可用。
它按指定结合方式展开参数包，减少递归模板代码。
括号是语法的一部分。

| 形式 | 三个参数时的分组 |
|---|---|
| `(v op ...)` | `v1 op (v2 op v3)`，一元右折叠 |
| `(... op v)` | `(v1 op v2) op v3`，一元左折叠 |
| `(v op ... op init)` | `v1 op (v2 op (v3 op init))` |
| `(init op ... op v)` | `((init op v1) op v2) op v3` |

初值为零的二元加法折叠可以处理空参数包。
空一元折叠只为 `&&`、`||`、逗号规定了单位结果。
其他空一元折叠无效。

左右分组对减法、浮点数等操作可能产生不同结果。
这种分组并不保证所有运算符的实参求值顺序都确定。
求值顺序仍由所用运算符的规则决定。

原书的 sum 返回 `int`，混合浮点总和在返回时截断。
字符 `'a'` 的数值取决于执行字符编码，不能固定断言为 97。
本例用数字展示混合类型，并用 auto 保留表达式的结果类型。

折叠也可用于流输出，不限于数值计算。
`(std::cout << ... << args)` 是以输出流为初值的左折叠。
它与序列累积思想相近，但这里展开的是编译期参数包。

完整补充示例：[源文件](../examples/08_concepts_and_generic_programming/08_04_01_fold_direction_result_types_and_streams.cpp)。
完整模块补充：C++23；不含模块导入时的最低标准为 C++17。

```cpp
// 对应《A Tour of C++》第三版 §8.4.1，书第 115 页起。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++17；主题：折叠表达式。
#include <cassert>
import std;

template<typename... Values>
auto sum(Values... values) { return (values + ... + 0); }

template<typename... Values>
auto subtract_right(Values... values) { return (values - ... - 0); }

template<typename... Values>
auto subtract_left(Values... values) { return (0 - ... - values); }

template<typename... Values>
void print(const Values&... values)
{
    // 左折叠把输出流作为初值；每个插入操作仍遵循 << 的规则。
    (std::cout << ... << values) << '\n';
}

template<typename... Values>
int book_sum(Values... values) { return static_cast<int>((values + ... + 0)); }

int main()
{
    const auto integers = sum(1, 2, 3, 4, 5);
    const int book_x = book_sum(1, 2, 3, 4, 5);
    const int book_y = book_sum('a', 2.4, book_x);
    // 字符编码由实现决定；不把 ASCII 的 114 作为标准断言。
    std::cout << "book sum=" << book_x << " character sum=" << book_y << '\n';
    const auto mixed = sum(1, 2.5);
    static_assert(std::is_same_v<decltype(sum(1, 2.5)), double>);
    assert(integers == 15 && sum() == 0);
    assert(subtract_right(1, 2, 3) == 2);
    assert(subtract_left(1, 2, 3) == -6);
    print("sum=", integers, " mixed=", mixed, " empty=", sum());
    print("right=", subtract_right(1, 2, 3), " left=", subtract_left(1, 2, 3));
    print("Hello!", ' ', "World ", 2017);
}
```

实际输出：

```text
book sum=15 character sum=114
sum=15 mixed=3.5 empty=0
right=2 left=-6
Hello! World 2017
```

### 8.4.2 转发实参（Forwarding Arguments）

书第 116 页起；PDF 第 129 页起。

**原书片段与必要补全**（书第116页）。

```cpp
// 编译错误：原书构造片段的 Transport::Args 不是已声明的构造模板参数包。
template<concepts::InputTransport Transport>
class InputChannel {
public:
    InputChannel(Transport::Args&&... transportArgs)
        : _transport(std::forward<TransportArgs>(transportArgs)...) {}
    Transport _transport;
};
```

PDF 第129页确认这两个包名不一致。可运行更正是另加 `template<typename... Args>` 构造模板，并用 `Args&&...` 与 `forward<Args>(args)...`；完整例展示这种补齐。


通用包装器常需把未知数量、未知类型的实参传给成员构造函数。
包装器只依赖传输对象的共同接口，不预先知道构造参数。
可变参数模板和 `std::forward` 适合这个场景。

构造函数自身声明 `template<typename... Args>`。
推导得到的 `Args&&` 是转发引用（forwarding reference）。
具名参数在表达式中是左值，必须显式恢复原值类别。

`std::forward<Args>(args)...` 保留调用者的左值、右值类别。
不能用无条件 `std::move` 替代，否则会把左值也转为右值。
转发不等于保证零拷贝，最终行为由目标构造函数决定。

书第 116 页的原片段使用了不一致的参数包名称。
构造函数也缺少可推导的模板参数包声明。
本例补全构造模板，并用 `constructible_from` 检查成员构造。

InputTransport 只规定读取接口，构造要求另按本次 Args 检查。
约束还排除了单个自身类型实参，避免转发构造函数抢占包装器的拷贝构造。
基础库常用这种方式，在保持具体类型的同时通用地转交参数。

演示使用本地传输对象，不依赖网络、外部服务或线程调度。
转发引用和 forward 自 C++11 起可用，约束写法需要 C++20。

完整补充示例：[源文件](../examples/08_concepts_and_generic_programming/08_04_02_constrained_transport_constructor_forwarding_cpp20.cpp)。
完整模块补充：C++23；不含模块导入时的最低标准为 C++20。

```cpp
// 对应《A Tour of C++》第三版 §8.4.2，书第 116 页起。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20；主题：转发实参。
#include <cassert>
import std;

struct MemoryTransport {
    std::string text;
    std::string construction;
    explicit MemoryTransport(const std::string& value) : text(value), construction("lvalue") {}
    explicit MemoryTransport(std::string&& value) : text(std::move(value)), construction("rvalue") {}
    const std::string& read() const { return text; }
};

template<typename T>
concept InputTransport = requires(const T& transport) {
    { transport.read() } -> std::same_as<const std::string&>;
};

template<InputTransport Transport>
class InputChannel {
public:
    template<typename... Args>
        requires std::constructible_from<Transport, Args&&...>
            && (!(sizeof...(Args) == 1 && (std::same_as<std::remove_cvref_t<Args>, InputChannel> && ...)))
    explicit InputChannel(Args&&... args) : transport_(std::forward<Args>(args)...) {}
    const Transport& transport() const { return transport_; }
private:
    Transport transport_;
};

int main()
{
    std::string source = "kept";
    InputChannel<MemoryTransport> copied{source};
    InputChannel<MemoryTransport> moved{std::string{"temporary"}};
    // 显式复制包装器不会被转发构造函数截获。
    auto copied_channel = copied;
    assert(source == "kept" && copied.transport().read() == "kept");
    assert(moved.transport().read() == "temporary" && copied_channel.transport().read() == "kept");
    std::cout << copied.transport().construction << ' ' << moved.transport().construction << '\n';
    std::cout << copied.transport().read() << ' ' << moved.transport().read() << '\n';
}
```

实际输出：

```text
lvalue rvalue
kept temporary
```

## 8.5 模板编译模型（Template Compilation Model）

书第 117 页起；PDF 第 130 页起。

模板使用点先检查约束；其余相关操作在实例化时检查。
实例化将模板定义与具体参数类型的信息结合起来。
遗漏约束可能使错误远离最初调用，诊断也更复杂。

未约束模板按所用表达式检查类型，不必要求共同基类。
原书称其为编译期 duck typing，指根据支持的操作使用类型。
具体操作含义仍由操作数类型和相应声明决定。

编译期类型和值计算不等于运行期对象操作。
`constexpr` 函数也可在常量求值中创建并操作局部对象。
这些局部对象仍有类型、作用域和生命周期规则。

采用传统头文件组织时，需要隐式实例化的模板定义通常写在头文件中。
仅包含声明，一般不足以在另一翻译单元中生成所需实例。
显式实例化、显式特化等组织方式需要另作配套安排。

下例把定义放在单文件中，使用时完整可见。
声明缺少定义的链接失败也已独立验证。
不能把“必须可见”理解为任意上下文都必须重读源文本。

C++20 模块可让模板定义在导入后可达。
模块保存作用域、类型等信息与符号索引，便于快速导入。
它并不取消实例化，也不保证所有实现以相同内部格式保存。

模块和头文件的具体编译方式见第 3 章及附录 A。
本节完整补充保留标准库模块入口；头文件兼容方式需单独启用，见上述章节。

完整补充示例：[源文件](../examples/08_concepts_and_generic_programming/08_05_definition_visibility_and_instantiation_cpp20.cpp)。
完整模块补充：C++23；不含模块导入时的最低标准为 C++20。

```cpp
// 对应《A Tour of C++》第三版 §8.5，书第 117 页起。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20；主题：模板编译模型。
#include <cassert>
import std;

// 模板定义在实例化前可见；每个类型单独检查所使用的加法。
template<typename T>
constexpr T doubled(T value) { return value + value; }

constexpr int compile_time_sum(int count)
{
    int result = 0;
    for (int value = 1; value <= count; ++value) result += value;
    return result;
}

template<std::integral T>
constexpr T constrained_doubled(T value) { return value + value; }

int main()
{
    constexpr auto result = compile_time_sum(4);
    static_assert(result == 10);
    static_assert(constrained_doubled(3) == 6);
    const auto text = doubled(std::string{"type"});
    assert(text == "typetype");
    std::cout << "constexpr=" << result << " text=" << text << '\n';
}
```

实际输出：

```text
constexpr=10 text=typetype
```

## 8.6 建议（Advice）

书第 117 页起；PDF 第 130 页起。

下面的 18 条建议按原书顺序排列。

1. 模板是通用的编译期编程机制；见 §8.1。
2. 设计模板时，仔细考虑实参的概念和要求；见 §8.3.2。
3. 先用具体版本实现、调试和测量，再泛化；见 §8.3.2。
4. 把概念作为设计工具；见 §8.2.1。
5. 用概念表达模板实参的约束；见 §8.2。 [CG: T.10]
6. 尽量使用具名概念，尤其是标准库概念；见 §8.2.4、§14.5。 [CG: T.11]
7. 只使用一次的短函数对象可以用 lambda 表达；见 §7.3.2。
8. 用模板表达容器和范围；见 §8.3.2。 [CG: T.3]
9. 避免没有明确语义的“概念”；见 §8.2。 [CG: T.20]
10. 概念应要求完整的操作集合；见 §8.2。 [CG: T.21]
11. 使用具名概念；见 §8.2.3。
12. 避免把 `requires requires` 直接散布在接口中；见 §8.2.3。
13. auto 表达最少约束的推导，仍须满足实际使用要求；见 §8.2.5。
14. 参数数量和类型可变时使用可变参数模板；见 §8.4。
15. 模板支持按操作要求进行编译期类型检查；见 §8.5。
16. 用头文件时，使用模板的翻译单元应包含所需定义；见 §8.5。
17. 使用模板时，保证所需定义可达，而不只是有声明；见 §8.5。
18. 未约束模板也按实际支持的操作进行编译期检查；见 §8.5。

第 15、18 条在原书中的侧重点相近，均与编译期类型检查有关。
下例用 regular 约束具有值语义的类型，并展示拷贝得到的独立副本。
泛型遍历、转发及参数包分别见对应独立示例。

完整补充示例：[源文件](../examples/08_concepts_and_generic_programming/08_06_named_constraints_and_generic_value_semantics_cpp20.cpp)。
完整模块补充：C++23；不含模块导入时的最低标准为 C++20。

```cpp
// 对应《A Tour of C++》第三版 §8.6，书第 117 页起。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20；主题：建议。
#include <cassert>
import std;

template<std::regular T>
std::pair<T, T> duplicate(const T& value)
{
    // 具名标准概念表达常规值语义；函数体仍在具体实例化时检查。
    return {value, value};
}

int main()
{
    auto pair = duplicate(std::string{"generic"});
    assert(pair.first == pair.second);
    pair.second = "changed";
    assert(pair.first == "generic");
    std::cout << pair.first << ' ' << pair.second << '\n';
}
```

实际输出：

```text
generic changed
```

编译与运行方式：在本教程根目录执行。
以下命令把临时产物放在被忽略的 `.agents/` 中。
替换源文件名即可运行本章其他示例。

```bash
cmake -B build
cmake --build build --target 08_01_compile_time_values_types_and_templates
ctest --test-dir build --output-on-failure -R "^(08_01_compile_time_values_types_and_templates)$"
```

验证：模块程序使用 LLVM 20；显式头文件兼容程序使用 Apple Clang 21，均启用严格警告。
声明的最低标准也逐一编译、运行，输出与 C++23 一致。
浮点显示值只表示当前运行结果，不作为精确相等断言。
