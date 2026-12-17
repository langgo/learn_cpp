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

模板可以在编译时使用类型和值来计算。
实参可以是 `int` 这样的类型、`3` 这样的值，也可以是 `vector` 这样的模板。
编译器知道具体类型后，有机会把函数内联并优化，但是否这样做由实现决定。

把调用处给出的类型和值代入模板，得到对应的具体类或函数，这个过程叫实例化。
值模板实参可参与编译期计算。
类类型还可以同时包含数据和可调用的代码。

同一个算法可以处理多种类型，只要这些类型提供算法需要的操作，这种写法叫泛型编程。
模板让类型成为参数，概念说明并检查这些类型要满足什么要求。

代码相同，类型由编译期实参决定，这也叫编译期参数多态（parametric polymorphism）。
效率依赖具体算法和实现，不保证自动达到最佳性能。
下例同时传递类型、固定大小和容器模板。

完整补充示例：[源文件](../examples/08_concepts_and_generic_programming/08_01_compile_time_values_types_and_templates.cpp)。
完整模块补充：C++23；不含模块导入时的最低标准为 C++17。

```cpp
// 对应《A Tour of C++》第三版 §8.1，书第 103 页起。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++17；主题：引言。
#include <cassert>

import std;

// Container 接收 vector 这样的模板；Container<T> 必须能用 (N,value) 创建 N 个元素，然后返回这个新容器。
template<typename T, std::size_t N, template<typename...> class Container>
Container<T> repeat(const T& value)
{
    // 值参数 N 参与具体实例的构造，不需要保存运行期类型标签。
    return Container<T>(N, value);
}

// 按 size_t 计算三角数；N+1 和中间乘积不能超出 size_t 的范围，否则会发生无符号回绕，结果不再是数学上的三角数。
template<std::size_t N>
constexpr std::size_t triangle() { return N * (N + 1) / 2; }

int main()
{
    constexpr auto total = triangle<4>();

    static_assert(total == 10);

    // 数量 3 是模板实参，但 vector 的内存分配发生在这次运行期构造中。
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

概念把模板对参数类型的要求写出来，让编译器检查。
求和函数要求序列可以遍历，累加器可以接受元素的加法。
序列要能逐项读取；读出的元素还要能加进累加器，不能只检查其中一边。

范围 for 依赖适当的 `begin()`、`end()`。
`vector`、`list`、`map` 都是序列，但元素类型并不相同。
`map` 的元素是键值对，不能仅因“可遍历”就按数值相加。

整数、浮点数及适当定义的 Matrix 都可能有数值操作。
要用于求和，实际的 `accumulator += element` 也必须成立。
因此，同一个求和算法既可以换容器，也可以换元素和累加器的数值类型。

下例先使用未约束模板，将要求写在代码旁的注释中。
后续小节把要求变为 C++20 可以检查的概念。

完整补充示例：[源文件](../examples/08_concepts_and_generic_programming/08_02_sequence_and_accumulator_requirements.cpp)。
完整模块补充：C++23；不含模块导入时的最低标准为 C++11。

```cpp
// 对应《A Tour of C++》第三版 §8.2，书第 104 页起。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11；主题：概念。
#include <cassert>

import std;

// const 序列必须能遍历，result += 元素必须能编译，最后也必须能创建 Value 返回结果。
// 没有把这些要求写成概念；传入的类型做不到时，会在生成这个类型的具体函数时编译失败。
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

    // 起点是已算出的 6，而非固定从零开始，所以第二次结果包含两段序列的总和。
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
概念再检查类型要提供哪些操作，例如能否遍历、能否复制。
编译器选择函数候选时就会排除不满足约束的调用，而不是先进入函数体再试。

分别用 Sequence 和 Number 约束两种类型还不够。
还需说明序列元素与累加器能够共同进行数值运算。
原书用双参数 `Arithmetic` 表达这种关系。

本例的 Number 检查算术、复合赋值、复制赋值和零值。
Arithmetic 要求两个方向都符合这些操作。
这些要求不只检查 `+=`，还检查 `+` 和赋值，因此以后把累加改成先相加再赋值时，仍有相应检查。

实际求和还检查 const 范围及解引用表达式上的 `+=`。
程序统一调用 `std::ranges::begin/end`；这两个定制点对象（CPO）会按规则选择适合该范围的遍历接口。
约束检查和真正执行时都用它们，避免检查通过的接口与执行的接口不一致。

累加器能移动，因此 `return result` 可以创建返回结果对象。

迭代器的值类型不一定就是 `*position` 的结果类型；解引用也可能返回代理对象。
如果先给代理临时值取名字，再用这个名字检查，表达式会变成左值，可能选中另一组重载。
所以直接检查算法实际使用的 `result += *position`，不能拿另一个表达式代替。

| 约束记法 | 含义 |
|---|---|
| `template<Sequence Seq>` | 约束参数 `Seq` |
| `template<typename Seq> requires Sequence<Seq>` | 上一写法的显式形式 |
| `requires Arithmetic<Num, Element>` | 检查 Num 与 Element 能否一起计算 |
| `template<Arithmetic<Element> Num>` | 展开为 `Arithmetic<Num, Element>` |

简写中的被约束类型会成为概念的第一个实参，例如 `Arithmetic<Element> Num` 检查 `Arithmetic<Num,Element>`。
使用不对称概念时，必须核对参数方向，不能随意交换参数。
C++20 前可用名称、注释表达意图，但不会检查概念。

部分约束有助于逐步设计，未覆盖的操作仍在实例化时检查。
对外提供的接口要说明实际使用的全部操作；优先使用含义清楚、已有规则的概念。
本例拒绝字符串和指针元素，并接受适当的复数累加。

完整补充示例：[源文件](../examples/08_concepts_and_generic_programming/08_02_01_related_numeric_ranges_and_accumulators_cpp20.cpp)。
完整模块补充：C++23；不含模块导入时的最低标准为 C++20。

```cpp
// 对应《A Tour of C++》第三版 §8.2.1，书第 104 页起。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20；主题：使用概念。
#include <cassert>

import std;

// 检查能否移动、计算和转换类型；不检查实际数值是否溢出，也不保证转换后精度不变。
template<typename T, typename U = T>
concept Number = std::movable<T> && requires(T& value, const T& copy, const U& other) {
    { value + other } -> std::convertible_to<T>;
    { value - other } -> std::convertible_to<T>;
    { value * other } -> std::convertible_to<T>;

    // requires 中的除法不求值，不会真的除以某个数；结果可转换也不意味着转换没有信息损失。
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

// const 序列必须能遍历；Num 要能与元素类型一起计算，而且 result += *position 必须有效。
// *position 可能返回代理对象，而不是元素引用；只检查 range_value_t 不足以证明这条累加语句能用。
template<typename Seq, typename Num>
concept Summable = std::ranges::input_range<const Seq> && std::movable<Num>
    && Arithmetic<Num, std::ranges::range_value_t<const Seq>>
    && requires(Num& result, std::ranges::iterator_t<const Seq>& position) {
        { result += *position } -> std::same_as<Num&>;
    };

// 从传入的 result 开始累加，返回 Num 结果；序列必须能安全遍历到终点，累加时还要避免溢出等所用数值类型不允许的情况。
template<typename Seq, typename Num> requires Summable<Seq, Num>
Num sum(const Seq& sequence, Num result)
{
    // 检查和执行都使用 ranges::begin/end；直接使用 *iterator 的结果，不假定它一定返回普通元素引用。
    auto iterator = std::ranges::begin(sequence);
    const auto sentinel = std::ranges::end(sequence);

    // 迭代器与哨兵只需可比较，终点类型不必与迭代器相同；不会解引用终点。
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

原书两个重载都按值接收 p，调用者迭代器不变；n=10 必须在有效范围内。forward 版本的 n 应非负；负数会导致无效访问和溢出。完整程序使用引用让位置变化可观察，并拒绝负距离，属于接口补充。list 实际提供双向迭代器，也满足前向要求。


同名模板可以写不同约束，让编译器选择适合参数类型的版本。
前向迭代器通过多次 `++` 前进；随机访问迭代器可用 `+=`。
随机访问概念已经包含前向概念的要求，因此两者都满足时，随机访问版本更具体。

| 单参数候选情况 | 选择结果 |
|---|---|
| 不满足约束 | 排除该候选 |
| 只满足一个候选 | 选择该候选 |
| 同时满足且一个约束包含另一个 | 选择更受约束的候选 |
| 同时满足但无法确定优先关系 | 可能产生歧义 |

编译器会把约束按规则拆成基本检查项，称为原子约束，再判断一组检查是否包含另一组，这叫约束包含。
它不会替任意布尔表达式证明数学上的蕴含关系。
重复使用同一个具名概念，能保留这些检查项的身份，方便编译器识别包含关系。

多个参数还要结合普通重载规则判断。
先比较所有参数的转换是否更合适。转换不分高下时，还可能按模板和约束规则选择；不能只凭某一个参数的约束更强就断言最终选择。

本例对 `vector` 选择随机访问路径，对 `list` 选择前向路径。
原书按值传递迭代器，只改变局部副本。
本例改为引用，调用后可观察新的位置。

前向路径拒绝负距离；范围内有效前进仍由调用者保证。
随机访问路径允许负距离，也不能越过有效范围。
编译时就选好对应版本，运行时不用再判断迭代器属于哪种类型。

完整补充示例：[源文件](../examples/08_concepts_and_generic_programming/08_02_02_iterator_category_overload_selection_cpp20.cpp)。
完整模块补充：C++23；不含模块导入时的最低标准为 C++20。

```cpp
// 对应《A Tour of C++》第三版 §8.2.2，书第 106 页起。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20；主题：基于概念的重载。
#include <cassert>

import std;

// 向前移动指定步数；步数为负就抛 invalid_argument，非负步数也不能越过有效序列范围。
template<std::forward_iterator Iter>
void advance_position(Iter& position, std::iter_difference_t<Iter> distance)
{
    if (distance < 0) throw std::invalid_argument{"negative forward distance"};

    // 前向版本靠反复递增迭代器前进。
    while (distance > 0) { ++position; --distance; }

    std::cout << "forward\n";
}

// 可以前进或后退，但新位置必须还在同一个序列的有效范围内；本函数不会检查是否越界。
// random_access_iterator 已包含 forward_iterator 的要求，所以两者都能用时，优先选择这个要求更多的重载。
template<std::random_access_iterator Iter>
void advance_position(Iter& position, std::iter_difference_t<Iter> distance)
{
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

    // list 迭代器支持双向遍历但不是随机访问，因此它只匹配这里的 forward 候选。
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


requires 表达式检查这些操作能否编译，结果是 `true` 或 `false`。
它不会真的执行这些操作；括号中的局部形参只用来说明类型，不需要创建实际对象。

`requires requires(...) { ... }` 可以合法出现。
第一个 requires 引出约束子句，第二个引出 requires 表达式。
但把检查提取成具名概念通常更清楚。

原例检查 `p[i]`、`p+i`，函数体却调用 `p+=n`。
由于检查遗漏了 `+=` 和操作结果类型，实例化时仍可能失败。
下例构造只满足前两项的类型，展示这两种检查的区别。

复合要求中的 `->` 后面写概念，检查表达式结果类型。
给检查起名字时，还要说明操作该做什么，不能只列出几个能编译的运算符。

需要随机访问迭代器时，优先用 `std::random_access_iterator`。
只检查下标和加法，还不能证明它符合随机访问迭代器的全部规则，也不能证明这些操作具有要求的复杂度。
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
    // 这里只检查能不能写下标表达式，不检查返回类型，也不能证明它符合迭代器的全部规则。
    position[distance];
    position + distance;
};

template<typename Iter>
concept Offsettable = IndexAndAdd<Iter> && requires(Iter& position, int distance) {
    // same_as<Iter&> 要求 += 的结果必须正好是 Iter&，不能只要求它能转换成这个类型。
    { position += distance } -> std::same_as<Iter&>;
    { position + distance } -> std::same_as<Iter>;
};

// 仅实现 [] 与 +：通过 IndexAndAdd，但不满足 Offsettable 或标准随机访问迭代器概念。
struct IncompleteOffset {
    int operator[](int) const { return 0; }
    IncompleteOffset operator+(int) const { return {}; }

};

// 移动后的位置必须还在同一个序列的有效范围内；概念只检查类型，不知道当前指向哪里。
template<std::random_access_iterator Iter>
void advance_position(Iter& position, std::iter_difference_t<Iter> distance)
{
    // 实际前进使用 +=，因此仅具备下标和 + 的类型不足以支持这个函数体。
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
// 原书通过成员 begin/end 检查 Sequence；这里修正 PDF 第122页写错的迭代器值类型。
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

Boolean 的含义是可用于条件，完整例给出实现。Number 原书没有返回类型要求；下方版本的 movable、convertible_to、same_as 是新增要求。原书成员式 Sequence 要求同型首尾，不接受数组或异型哨兵；下方 ranges 定制点版本是扩展对照。原书也给出直接 `concept Sequence = ranges::input_range<S>` 的简化。PDF 第 122 页另把通用值类型名写为 value_type_t；当前标准名称为 ranges::range_value_t。


概念在编译时判断类型是否满足一组要求，用来规定这个类型能怎样使用。
自定义概念常用首字母大写；标准库概念使用小写名称。
优先使用可靠库中已有的概念；已有概念不能描述所需规则时，再自己定义。

requires 表达式可包含四类要求。

| 形式 | 检查对象 |
|---|---|
| 简单要求 `x + y;` | 表达式是否有效 |
| 类型要求 `typename T::value_type;` | 这个名称是不是类型名 |
| 复合要求 `{ x == y } -> Boolean;` | 表达式能否编译，结果类型是否符合要求 |
| 嵌套要求 `requires predicate<T>;` | 另一个布尔约束 |

原书的 Boolean 表示结果可用于条件判断。
标准库没有公开同名的 boolean 概念。
本例检查结果能否放进 `条件 ? 真分支 : 假分支`，这种上下文布尔转换也接受显式 `operator bool`。

相等比较要求同时存在 `==`、`!=`。
比较两个不同类型时，要同时检查 `a == b` 和 `b == a` 等两个方向；没有指定第二个类型时，默认与第一个相同。
普通 struct 不会自动生成相等操作；可在 C++20 中显式默认化。

原书的 Equality_comparable 是教学近似。
`std::equality_comparable` 还要求结果能用于布尔测试，并且相等比较遵守等价关系的规则。
异质标准概念也要求共同引用等条件，不能视为完全相同。

Number 检查加减乘除、复合赋值、复制赋值及赋零值。
Arithmetic 要求两个类型在两个方向都满足 Number。
原书没有约束所有结果类型，复杂算法可能需要补充。

下面要求算术结果可以转换到左侧类型。
编译器仍只检查能否运算、结果类型是否合适，不能证明运算实现符合所有数学定律。
例如除零的运行期前提仍由具体数值类型决定。

序列要能给出元素类型、迭代器，并支持逐项读取。
`range_value_t<S>` 取得元素值类型，`iterator_t<S>` 取得迭代器类型。
但 `*iterator` 的结果可能是引用或代理对象，不能直接用元素值类型代替它。

书第 109 页的原例写成了 `iter_value_t<S>`。
若要比较迭代器值类型，应写 `iter_value_t<iterator_t<S>>`。
本例保留关联类型检查，并采用标准 ranges 定制点。

范围的 `end` 可以用另一个类型来判断何时停止，这个终点对象叫哨兵；它不必与 `begin` 返回的迭代器同型。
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
    // 检查 result 能不能作为条件判断，这叫上下文布尔转换；不会真的调用转换函数。
    { result ? true : false } -> std::same_as<bool>;
};

template<typename T, typename U = T>
concept EqualityComparable = requires(const T& first, const U& second) {
    // Boolean 约束作用于相等表达式的结果类型，而不是 first 或 second 的类型。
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

// 同时检查 T 与 U、U 与 T 两个方向能否计算；检查通过也不保证数值转换不会丢失精度。
template<typename T, typename U = T>
concept Arithmetic = Number<T, U> && Number<U, T>;

template<typename S>
concept Sequence = std::ranges::input_range<S> && requires(S& sequence) {
    typename std::ranges::range_value_t<S>;
    typename std::ranges::iterator_t<S>;
    { std::ranges::begin(sequence) } -> std::same_as<std::ranges::iterator_t<S>>;
    { std::ranges::end(sequence) } -> std::same_as<std::ranges::sentinel_t<S>>;
    requires std::input_iterator<std::ranges::iterator_t<S>>;

    // 这条 requires 要求两个类型相同；前面的 typename 只检查类型名是否存在。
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

    // 不可达哨兵永远不等于迭代器，若继续遍历会越过数组；本例只验证类型能力。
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


概念先检查传入的类型，但不会证明函数体里只用了概念已经检查过的操作。
为这个类型生成具体函数时，编译器仍会检查函数体；概念漏掉某项要求，错误就可能到这里才出现。

原例约束 `equality_comparable`，函数体却使用 `<`。
整数同时有两种比较，因此能够通过。
复数有相等比较，却没有顺序比较，在实例化时失败。

流对象不支持相等比较，会先被接口约束拒绝。
下例用静态检查展示复数满足较弱的接口约束，却不支持实际操作。
真正调用的函数采用包含 `<` 的具名概念。

这种延迟检查允许开发中暂时使用不完整的概念。
也便于加入调试、追踪和统计代码，减少接口变动。
但遗漏的要求可能等到生成多层模板代码时才报错，离最初调用更远。

增加诊断代码时，仍可能影响模板的可用性。
新增代码也必须能用于相关类型；如果需要新的操作，就要在接口中补出对应要求。
原书三类失败情形已在完整上下文中独立编译验证。

完整补充示例：[源文件](../examples/08_concepts_and_generic_programming/08_02_04_01_interface_constraints_and_body_instantiation_cpp20.cpp)。
完整模块补充：C++23；不含模块导入时的最低标准为 C++20。

```cpp
// 对应《A Tour of C++》第三版 §8.2.4.1，书第 109 页起。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20；主题：定义检查。
#include <cassert>

import std;

// 故意保留原例的不完整接口，供编译失败验证使用。
// 这份模板定义可以编译，但传入 complex 后再生成具体函数时，会发现函数体中的 < 不能用。
template<std::equality_comparable T>
bool weak_compare(T first, T second) { return first < second; }

template<typename T>
concept LessComparable = std::equality_comparable<T> && requires(const T& first, const T& second) {
    // 直接检查 first < second 能不能用、结果能不能转成 bool；不能从支持相等比较推断出支持小于比较。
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

两个参数都写 `auto`，编译器会分别推导它们，可以得到不同类型。
如果要求类型相同，就要另加约束，不能只靠两个 `auto`。
原书把 `auto` 称为最少约束的概念，这是设计层面的说法。

`auto` 不是用户定义的 `concept`；即使没有写约束，函数体中用到的操作也必须能编译。
例如 thrice 的形参虽未约束，仍必须支持所用的加法。

在 `auto` 前加概念，可以约束形参、变量或推导返回类型。
下例的 twice 接受数值，thrice 也接受字符串。
通道对象应使用 Channel 约束，而非数值约束。

| 位置 | 示例的检查目标 |
|---|---|
| `Number auto x` | 初始化表达式推导的类型 |
| `twice(Number auto x)` | 调用实参推导的类型 |
| `Number auto result(...)` | return 表达式推导的类型 |

返回类型不满足概念时，会在产生返回结果的位置报错，更容易找到问题。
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

// 返回 value+value 的结果，类型也由这条加法确定；有符号加法不能溢出，Number 不会检查具体数值。
auto twice(Number auto value) { return value + value; }

// auto 参数使它成为函数模板；虽然没有写概念，传入具体类型后仍会检查该类型能否连续做两次 + 运算。
auto thrice(auto value) { return value + value + value; }

// 先从 return 确定返回类型，再检查 Number；传入整数时，翻倍的有符号加法仍不能溢出。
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

    // Channel 只检查返回类型有没有规定的接口，不会替调用者确认通道当前是否打开。
    Channel auto channel = open_channel();

    // string 的 + 表示连接，因此同一表达式结构也能生成重复文本。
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
// Sortable 检查类型要求，不能直接拿它当作参数类型。
void sort(Sortable auto&);
```

原书对照 `void sort(Sortable&);` 是编译错误；这里要在 `auto` 前写概念，不能直接把概念名当作类型。下方 Sized 是为运行演示新增的具体接口。


类型与概念都能描述可用操作，但作用不同。
概念检查对象能提供哪些操作，不规定数据在内存里怎样排列。
例如 `vector` 和 `array` 内部结构不同，但都可以满足“能调用 size()”的要求。

| 比较项 | 类型 | 单参数概念 |
|---|---|---|
| 可用操作 | 由类型声明和语言规则确定 | 由概念列出的操作要求检查 |
| 检查依据 | 声明与语言规则 | 表达式、关联类型与语言规则 |
| 对象布局 | 有具体布局规则 | 不规定布局 |
| 接受对象 | 指定类型及允许的转换 | 可满足要求的一组类型 |

多参数概念还能表达不同类型之间的关系。
这样，函数仍知道参数的具体类型，又能接受保存方式不同的对象。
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

// 检查能否对 const 对象调用 size()，以及结果能否转成 size_t；不规定对象内部怎样存储数据。
template<typename T>
concept Sized = requires(const T& object) {
    { object.size() } -> std::convertible_to<std::size_t>;
};

// 调用对象自己的 size() 并返回 size_t 结果，不需要知道对象内部怎样存储。
std::size_t extent(const Sized auto& object)
{
    return static_cast<std::size_t>(object.size());
}

int main()
{
    std::vector<int> dynamic{1, 2};
    std::array<int, 3> fixed{1, 2, 3};
    const auto dynamic_size = extent(dynamic);

    // array 与 vector 不靠继承共享接口，分别实例化后都调用自己的 size()。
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
把不影响算法步骤的具体容器和元素类型改成参数，同一算法就能用于多种数据结构。
再用概念写清楚：这些类型必须提供哪些基本操作。

下例要求输入能逐项读取、元素属于整数类型，然后用同一个循环求和。
`vector` 与 `list` 的存储方式不同，遍历与相加意图相同。
两者共用算法，而不是转换成统一的存储类型。

原书参考 Stepanov 的 *Elements of Programming*（2009）。
把算法改成通用版本后，仍要测量性能；写成模板不代表一定更快或与原来一样快。

完整补充示例：[源文件](../examples/08_concepts_and_generic_programming/08_03_one_algorithm_multiple_representations_cpp20.cpp)。
完整模块补充：C++23；不含模块导入时的最低标准为 C++20。

```cpp
// 对应《A Tour of C++》第三版 §8.3，书第 112 页起。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20；主题：泛型编程。
#include <cassert>

import std;

// 直接检查 total += *position；若 *position 返回代理临时值，不能先给它取名字变成左值，再用那个表达式代替检查。
template<typename R>
concept IntegerRange = std::ranges::input_range<const R>
    && std::integral<std::ranges::range_value_t<const R>>
    && requires(long long& total, std::ranges::iterator_t<const R>& position) {
        { total += *position } -> std::same_as<long long&>;
    };

// 从 0 开始逐项累加并返回 long long；范围必须能完整遍历，每一步总和都不能超出 long long 的范围。
long long total(const IntegerRange auto& values)
{
    long long result = 0;
    auto position = std::ranges::begin(values);
    const auto sentinel = std::ranges::end(values);

    // 检查和执行都使用 ranges::begin/end；直接使用 *position，不假定它返回普通元素引用。
    for (; position != sentinel; ++position) result += *position;
    return result;
}

int main()
{
    const std::vector<int> vector{1, 2, 3};

    // list 的元素不连续，算法仅前进和解引用，因而无需改写来适配这种存储。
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

有用的概念通常来自已经清楚的数学或业务规则，而不是临时拼出几个操作。
整数、浮点数、序列、环和向量空间都是这类例子。
原书在这里以经典 C 的整数与浮点数为例，并引用 [Kernighan,1978]；泛型算法的背景引用 [Stepanov,2009]。
先弄清这些类型共有的规则，再把规则写成概念，比随意列几个运算符更有用。

正规类型（regular type）应像常见的值一样使用：能够创建、复制和比较。
它可以默认构造、拷贝构造、拷贝赋值及相等比较。
复制会创建另一个对象，初始值应与原对象相等。

本例复制字符串后修改副本，再检查原值是否保持不变。
`int`、`std::string`、适当元素类型的 `vector` 都可具有这种性质。
具体容器性质仍受元素类型和实际操作要求约束。

`std::totally_ordered` 还要求 `<`、`<=`、`>`、`>=`。
原书同时提及 `<=>`；但 `std::totally_ordered` 本身并不要求三路比较，满足它的类型不一定提供 `<=>`。

编译器能检查这些表达式是否有效，但不能证明所有数学或业务规则都被正确实现。
数值 `+` 不应被实现成除法，否则就不再符合数值加法的含义。
表达式检查通过，叫“满足约束”；操作的实际含义也遵守规定，例如复制后相等，才叫“建模概念”。

能相加的 Addable、能相减的 Subtractable，只说明个别操作能用，不能代替完整的数值类型规则。
这些小检查可以用于实现内部；公共接口仍要说明算法需要的整体规则。
默认构造要得到可以使用的对象，复制要保持规定的值关系，不能只有函数名而没有正确行为。

完整补充示例：[源文件](../examples/08_concepts_and_generic_programming/08_03_01_regular_values_and_semantic_laws_cpp20.cpp)。
完整模块补充：C++23；不含模块导入时的最低标准为 C++20。

```cpp
// 对应《A Tour of C++》第三版 §8.3.1，书第 112 页起。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20；主题：使用概念。
#include <cassert>

import std;

// 概念先检查复制和相等比较等操作能不能用；运行时再确认这次字符串复制是否保持原值。
// 复制传入对象，返回一个 T 对象；不是返回原对象的引用。
template<std::regular T>
T copied_value(const T& value) { return value; }

int main()
{
    static_assert(std::regular<std::string>);
    static_assert(std::totally_ordered<std::string>);

    const std::string original = "value";
    auto copy = copied_value(original);

    assert(copy == original);

    // 修改副本后检查原字符串没变；这只验证当前例子，不能证明任意 regular 类型的实现都正确。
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

范围值类型使用当前正确名称，原书 PDF 第 127 页写为 value_type_t<R>。保留默认初值 `=0`，但省略初值通常无法推导 Val。原书调用先对 `vector<int>` 用 `0.0` 累加，再将结果作为 `list<double>` 的初值；完整例保留继续累加，也另外演示整数与非零初值。


先把一个真实例子写对、调试好，并测量性能，再把与算法无关的具体类型改成参数。
不要先为所有想象中的需求写一大套通用代码。

原例固定为 `vector<int>`，以 `double` 从零累加。
可以逐项检查哪些限制与算法本身无关。

| 原例限制 | 泛化方向 |
|---|---|
| 只接受 `int` | 元素类型由迭代器或范围确定 |
| 只接受 `vector` | 使用迭代器对或范围 |
| 累加器固定为 `double` | 把累加器类型作为参数 |
| 总是从零开始 | 初值由调用者提供 |
| 只做加法 | 进一步把合并操作作为参数，见 §17.3 |

先有具体实现，再把其中可变化的类型和操作提取成参数，这个过程称 lifting。
迭代器接口适合子范围和通用组合；范围接口简化常见调用。
本例保留两种接口，并与具体实现比较结果。

累加器必须能直接接收 `*position` 的实际结果，不能只检查元素值类型。
检查时直接使用 `result += *position`，保留代理结果的值类别。
范围版本读取 `const` 范围，检查和执行都调用同样的 ranges 遍历接口（CPO）。

本例要求结果类型可移动，让 return result 能用已有结果创建返回对象。其他设计也可以用复制返回；C++17 起直接返回同类型纯右值时，还可以直接创建结果，不调用复制或移动构造。

原书要求迭代器可以向前遍历，元素与累加器可以一起做算术运算。
本例保留前向要求，并明确输入数值与累加器为内建算术类型。
如果还要支持复数等更广的数值类型，可以采用 §8.2.1 的 Number、Arithmetic 定义。

编译器从初值确定累加器类型；省略初值时，不会根据默认函数实参去推导这个类型，需要另外的可推导来源，或显式指定模板实参。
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

// first 和 last 必须来自同一段有效区间且类型相同；对 [first, last) 从 result 开始累加，返回 Val。
// 每次加法和转回 Val 都要满足对应类型的数值规则，例如有符号整数不能溢出。
// 概念检查类型和表达式，不检查实际传入的数值。
template<typename Iter, typename Val> requires Accumulation<Iter, Val>
Val accumulate_values(Iter first, Iter last, Val result)
{
    for (; first != last; ++first) result += *first;
    return result;
}

// 读取 const 范围，所以检查的也是 const R；范围必须能安全遍历到终点，初值和数值限制与上面的版本相同。
template<typename R, typename Val>
    requires std::ranges::forward_range<const R>
        && Accumulation<std::ranges::iterator_t<const R>, Val>
Val accumulate_values(const R& values, Val result)
{
    auto position = std::ranges::begin(values);
    const auto sentinel = std::ranges::end(values);

    // 实际遍历和约束检查都使用 ranges::begin/end；直接累加 *position，不先把代理临时值转成另一个左值。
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

    // 由 double 初值决定 Val 的类型和起点；容器换成 list，累加逻辑不变。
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

print 会在每个实参后写空格，包括已有空格或换行的实参；原书行尾注释是内容示意。完整例把换行集中到调用之后，便于核对输出，并保留 yuck! 这个实参；第二个版本以 if constexpr(sizeof...(tail)>0) 终止。


可变参数模板（variadic template）接收数量可变的模板实参。
一次调用可以传入整数、浮点数和字符串，编译器分别保留每个参数的类型。
带 `...` 的参数称参数包（parameter pack）。

类型参数包包含这些类型；函数参数包包含对应的函数参数。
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
| 接口检查可能复杂 | 必须检查每一个参数都满足所需操作 |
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

// 剩下的参数都打印完后，会调用这个无参函数结束递归；调用者也可以一开始就不传参数。
void print_recursive() {}

template<Printable Head, Printable... Tail>
void print_recursive(const Head& head, const Tail&... tail)
{
    std::cout << head << ' ';

    // 省略号展开剩余参数；最后一个 Head 打印后，Tail 可以为空。
    print_recursive(tail...);
}

// 调用时至少要有一个能输出的实参；内部不会发起无参调用，但外部仍不能无参调用这个版本。
template<Printable Head, Printable... Tail>
void print_nonempty(const Head& head, const Tail&... tail)
{
    std::cout << head << ' ';

    // 还有剩余参数才继续调用自己；最后一次不会调用无参版本。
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
它把参数包按指定的左右分组展开成表达式，不必手写一层层递归模板。
括号是语法的一部分。

| 形式 | 三个参数时的分组 |
|---|---|
| `(v op ...)` | `v1 op (v2 op v3)`，一元右折叠 |
| `(... op v)` | `(v1 op v2) op v3`，一元左折叠 |
| `(v op ... op init)` | `v1 op (v2 op (v3 op init))` |
| `(init op ... op v)` | `((init op v1) op v2) op v3` |

初值为零的二元加法折叠可以处理空参数包。
没有参数的一元折叠，仅 `&&`、`||` 和逗号有标准规定的结果。
其他空一元折叠无效。

左右分组对减法、浮点数等操作可能产生不同结果。
括号决定先怎样组合运算，不代表所有运算符都会按同一个顺序读取实参。
求值顺序仍由所用运算符的规则决定。

原书的 sum 返回 `int`，混合浮点总和在返回时截断。
字符 `'a'` 的数值取决于执行字符编码，不能固定断言为 97。
本例用数字展示混合类型，并用 auto 保留表达式的结果类型。

折叠也可用于流输出，不限于数值计算。
`(std::cout << ... << args)` 是以输出流为初值的左折叠。
它也会把多个值依次合起来，但这里展开的是编译期参数包，不是在运行时遍历容器。

完整补充示例：[源文件](../examples/08_concepts_and_generic_programming/08_04_01_fold_direction_result_types_and_streams.cpp)。
完整模块补充：C++23；不含模块导入时的最低标准为 C++17。

```cpp
// 对应《A Tour of C++》第三版 §8.4.1，书第 115 页起。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++17；主题：折叠表达式。
#include <cassert>

import std;

// 从右边分组，最后接上初值 0；没有传参数时，结果就是 int 类型的 0。
template<typename... Values>
auto sum(Values... values) { return (values + ... + 0); }

// 三个值时展开为 a - (b - (c - 0))，不是从左到右连续相减。
template<typename... Values>
auto subtract_right(Values... values) { return (values - ... - 0); }

// 三个值时展开为 ((0 - a) - b) - c；本例与右折叠产生不同结果。
template<typename... Values>
auto subtract_left(Values... values) { return (0 - ... - values); }

template<typename... Values>
void print(const Values&... values)
{
    // 先从 cout 开始，再依次插入各个参数；这里是左折叠，执行顺序仍按 << 的规则。
    (std::cout << ... << values) << '\n';
}

// 与原书一样返回 int；求和值必须能转换成 int，浮点数去掉小数部分后的结果不能超出 int 的范围。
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
// 编译错误：没有声明这个构造函数的模板参数包，不能直接写 Transport::Args&&...。
template<concepts::InputTransport Transport>
class InputChannel {
public:
    InputChannel(Transport::Args&&... transportArgs)
        : _transport(std::forward<TransportArgs>(transportArgs)...) {}
    Transport _transport;
};
```

PDF 第 129 页确认这两个包名不一致。可运行的更正是另加 `template<typename... Args>` 构造模板，并用 `Args&&...` 与 `forward<Args>(args)...`；完整例展示这种补齐。


包装器需要把调用者传来的参数交给成员的构造函数，但事先不知道会有几个参数、分别是什么类型。
可以用可变参数模板接收它们，再用 `std::forward` 保留原来的传入方式。

构造函数自身声明 `template<typename... Args>`。
推导得到的 `Args&&` 是转发引用（forwarding reference）。
参数有了名字，直接使用这个名字就会当作左值；想保留调用者传来的左值或右值区别，需要显式转发。

`std::forward<Args>(args)...` 保留调用者的左值、右值类别。
不能直接把所有参数都写成 `std::move`，否则调用者传来的左值也会被当成右值。
转发只保留传入方式，不保证完全没有复制；最终仍由成员的构造函数决定。

书第 116 页的原片段使用了不一致的参数包名称。
构造函数也缺少可推导的模板参数包声明。
本例补全构造模板，并用 `constructible_from` 检查成员构造。

InputTransport 只规定读取接口，构造要求另按本次 Args 检查。
如果只传来一个包装器对象，约束会排除转发构造，让正常的拷贝或移动构造处理它。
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

// text 自己保存字符串；read 返回这个成员的引用，不创建副本，成员销毁后不能继续使用返回的引用。
struct MemoryTransport {
    std::string text;
    std::string construction;

    explicit MemoryTransport(const std::string& value) : text(value), construction("lvalue") {}

    // value 虽然声明为右值引用，但有了名字，直接使用仍是左值；这里用 std::move 才会移动字符串。
    explicit MemoryTransport(std::string&& value) : text(std::move(value)), construction("rvalue") {}

    const std::string& read() const { return text; }
};

template<typename T>
concept InputTransport = requires(const T& transport) {
    { transport.read() } -> std::same_as<const std::string&>;
};

// 通道把 Transport 保存为自己的成员；Transport 必须提供 InputTransport 规定的只读接口。
template<InputTransport Transport>
class InputChannel {
public:
    // 传入的参数必须能创建 Transport；如果只传入一个 InputChannel 对象，就让普通复制或移动构造处理，不使用这个转发构造。
    // args 有名字，直接使用它们会当作左值；std::forward 根据推导的 Args 恢复调用者原来传入的左值或右值。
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
约束漏掉操作要求时，错误可能等到生成具体模板代码才出现，离最初的调用更远，也更难读。

未约束模板按所用表达式检查类型，不必要求共同基类。
原书称其为编译期 duck typing，指根据支持的操作使用类型。
具体操作含义仍由操作数类型和相应声明决定。

在编译时计算类型和值，与程序运行时操作对象是两回事。
`constexpr` 函数也可在常量求值中创建并操作局部对象。
这些局部对象仍有类型、作用域和生命周期规则。

采用传统头文件组织时，需要隐式实例化的模板定义通常写在头文件中。
另一个 `.cpp` 如果只看到声明，一般无法生成所需的模板实例，还需要找到定义。
显式实例化、显式特化等组织方式需要另作配套安排。

下例把定义放在单文件中，使用时完整可见。
声明缺少定义的链接失败也已独立验证。
不能把“必须可见”理解为任意上下文都必须重读源文本。

C++20 模块导入后，编译器可以访问其中可达的模板定义。
模块保存作用域、类型等信息与符号索引，便于快速导入。
导入模块后仍需要为具体实参实例化模板；各个编译器保存这些信息的内部格式也可以不同。

模块和头文件的具体编译方式见第 3 章及附录 A。
本节完整补充保留标准库模块入口；头文件兼容方式需单独启用，见上述章节。

完整补充示例：[源文件](../examples/08_concepts_and_generic_programming/08_05_definition_visibility_and_instantiation_cpp20.cpp)。
完整模块补充：C++23；不含模块导入时的最低标准为 C++20。

```cpp
// 对应《A Tour of C++》第三版 §8.5，书第 117 页起。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20；主题：模板编译模型。
#include <cassert>

import std;

// 这里先给出完整定义；传入 int 时检查整数加法，传入 string 时检查字符串连接。
template<typename T>
constexpr T doubled(T value) { return value + value; }

// count 不大于 0 就返回 0；为正时，循环中的递增和累加不能超出 int 范围。
constexpr int compile_time_sum(int count)
{
    int result = 0;
    for (int value = 1; value <= count; ++value) result += value;
    return result;
}

// 参数先按整数相加，结果再转回 T；有符号加法不能溢出，std::integral 只约束类型。
template<std::integral T>
constexpr T constrained_doubled(T value) { return value + value; }

int main()
{
    // constexpr 变量的初始化要求常量表达式，所以这次循环求和必须在常量求值中完成。
    constexpr auto result = compile_time_sum(4);

    static_assert(result == 10);
    static_assert(constrained_doubled(3) == 6);

    // constexpr 函数也可以在运行期按普通函数调用；string 实例的 + 执行连接而非整数加法。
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

1. 模板让类型、值和模板本身成为编译期参数；见 §8.1。
2. 设计模板时，先写清楚参数类型必须能做哪些操作；见 §8.3.2。
3. 先写对具体例子，调试并测量后，再改成通用版本；见 §8.3.2。
4. 用概念帮助整理算法对类型的要求；见 §8.2.1。
5. 把模板对参数类型的要求写成概念；见 §8.2。 [CG: T.10]
6. 尽量使用具名概念，尤其是标准库概念；见 §8.2.4、§14.5。 [CG: T.11]
7. 只使用一次的短函数对象可以用 lambda 表达；见 §7.3.2。
8. 用模板表达容器和范围；见 §8.3.2。 [CG: T.3]
9. 概念除了检查能否编译，还要有清楚的操作规则；见 §8.2。 [CG: T.20]
10. 概念要覆盖它所代表的类型或算法真正需要的全部操作；见 §8.2。 [CG: T.21]
11. 使用具名概念；见 §8.2.3。
12. 避免把 `requires requires` 直接散布在接口中；见 §8.2.3。
13. auto 让编译器推导类型，但推导后的类型仍要支持实际使用的操作；见 §8.2.5。
14. 参数数量和类型可变时使用可变参数模板；见 §8.4。
15. 模板会在编译时检查参数类型能否执行所用操作；见 §8.5。
16. 用头文件时，使用模板的翻译单元应包含所需定义；见 §8.5。
17. 使用模板时，让编译器能够找到所需定义，不能只提供声明；见 §8.5。
18. 未约束模板也按实际支持的操作进行编译期检查；见 §8.5。

第 15、18 条在原书中的侧重点相近，均与编译期类型检查有关。
下例用 regular 检查常规值操作，再复制字符串、修改副本，确认原字符串没有变化。
泛型遍历、转发及参数包分别见对应独立示例。

完整补充示例：[源文件](../examples/08_concepts_and_generic_programming/08_06_named_constraints_and_generic_value_semantics_cpp20.cpp)。
完整模块补充：C++23；不含模块导入时的最低标准为 C++20。

```cpp
// 对应《A Tour of C++》第三版 §8.6，书第 117 页起。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20；主题：建议。
#include <cassert>

import std;

// 把传入值复制到 pair 的两个成员中，再返回 pair；regular 检查常规值操作，具体函数体仍按传入类型检查。
template<std::regular T>
std::pair<T, T> duplicate(const T& value)
{
    // 两个成员各复制一份传入的 T，不把参数本身的引用存进 pair。
    return {value, value};
}

int main()
{
    // 临时字符串活到整条初始化表达式结束；函数把字符值复制进 pair，不保存参数引用。
    auto pair = duplicate(std::string{"generic"});

    assert(pair.first == pair.second);

    // 两个 string 成员分别拥有自己的值，修改 second 不改变 first。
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
以下命令把编译结果放在 `build` 目录中。
替换源文件名即可运行本章其他示例。

```bash
cmake -B build
cmake --build build --target 08_01_compile_time_values_types_and_templates
ctest --test-dir build --output-on-failure -R "^(08_01_compile_time_values_types_and_templates)$"
```

验证：模块程序使用 LLVM 20；显式头文件兼容程序使用 Apple Clang 21，均启用严格警告。
声明的最低标准也逐一编译、运行，输出与 C++23 一致。
浮点显示值只表示当前运行结果，不作为精确相等断言。
