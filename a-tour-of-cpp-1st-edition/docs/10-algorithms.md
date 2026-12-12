# 第 10 章 算法（Algorithms）

> 原书题辞：Do not multiply entities beyond necessity.
> —— William Occam

来源：*A Tour of C++*（2014，C++11），PDF 第 118—127 页。
正文保留原书 C++11 的教学主线；标准规则补充与后续版本单独标明。
每节完整源码与对应文件一致，输出来自实际运行。

## 10.1 引言（Introduction）

原书第 107—108 页；PDF 第 118—119 页。

容器本身只负责存储和基本访问。
程序还需要排序、输出、提取子集、删除和查找等操作，因此标准库配套提供常见容器和算法。

原书的电话簿例子先对 `vector<Entry>` 排序，
再用 `unique_copy` 把相邻不相等的条目复制到 `list<Entry>`。
排序采用 `operator<`，原书按姓名比较；`unique_copy` 默认还需要相等比较。

完整示例补上 `operator==`，按姓名和号码判断条目相等。

**范围（range）是半开区间 `[first, last)`。**
两个迭代器分别表示首元素与尾后位置；`last` 不属于输入，不能解引用。
当 `first == last` 时范围为空。

二者必须共同表示一个有效范围，不能随意混合来自不同容器的位置。
从 `first` 逐步前进必须能到达 `last`。
原书把半开区间也记作 `[b:e)`，本文采用常见的 `[b, e)`。

算法操作的是范围，不必是整个容器。
`sort(vec.begin(), vec.end())` 恰好选择整个 `vector`。
输出算法传统上只接收输出起点；每写一个元素，就推进这个位置。

若传入 `lst.begin()`，目标链表必须已有足够多的元素供算法覆盖。
普通迭代器不会自动增加节点。
原书正文明确说明了这一前提。

目标为空或大小未知时，使用 `back_inserter(result)`。
这个输出迭代器把赋值转换为容器的 `push_back`，按需扩展目标。
因此，容器配合插入迭代器可代替手工计算容量和 C 风格的 `realloc`。

结果按值返回，可利用拷贝消除或 C++11 的移动构造，避免深复制较大的链表。
若迭代器对的写法重复，可提供容器级包装，见 §10.7。

`unique_copy` 只跳过相邻重复值，不自动查找全局重复。
本例同名条目号码一致，按姓名排序已让重复条目相邻。
若允许同名不同号码，应让排序关系与完整去重目标协调，例如同时按姓名和号码排序。

`sort` 本身不保证等价元素的原有次序。

**原书片段与补全。** 原书先覆盖已有链表元素，再给出返回新链表的版本。依赖 `<algorithm>`、`<vector>`、`<list>`、`<iterator>`，以及完整示例中的 `Entry`、`<` 和补齐的 `==`。第一种形式必须预先有足够的目标元素。

```cpp
void f(std::vector<Entry>& vec, std::list<Entry>& lst)
{
    std::sort(vec.begin(), vec.end());
    std::unique_copy(vec.begin(), vec.end(), lst.begin());
}
std::list<Entry> f(std::vector<Entry>& vec)
{
    std::list<Entry> res;
    std::sort(vec.begin(), vec.end());
    std::unique_copy(vec.begin(), vec.end(), std::back_inserter(res));
    return res;
}
```

示例：[10_01_sort_unique_copy_and_output_insertion.cpp](../examples/10_algorithms/10_01_sort_unique_copy_and_output_insertion.cpp)。最低标准：C++11。

```cpp
// 最低标准：C++11
// 对应《A Tour of C++》§10.1，原书第 107—108 页。
// 区分排序与相邻去重的判定，并用插入迭代器提供输出空间。
#include <algorithm>
#include <cassert>
#include <iostream>
#include <iterator>
#include <list>
#include <string>
#include <vector>

struct Entry {
    std::string name;
    int number;
};

// 排序关系只比较姓名，并满足严格弱序；不能用 <= 代替这里的 <。
bool operator<(const Entry& left, const Entry& right)
{
    return left.name < right.name;
}

// 同名不同号按 < 等价，却不满足这里的 ==；比较等价和元素相等是两种判定。
bool operator==(const Entry& left, const Entry& right)
{
    return left.name == right.name && left.number == right.number;
}

std::list<Entry> unique_entries(std::vector<Entry>& entries)
{
    // 输入是 [begin, end) 半开范围；sort 改变元素顺序，但不改变元素数，也不保证稳定排序。
    std::sort(entries.begin(), entries.end());
    std::list<Entry> result;
    // unique_copy 用 == 只跳过相邻重复项；本例数据排序后，重复项相邻。
    // 空链表的 begin 不能提供可覆盖的输出元素；back_inserter 把赋值转为 push_back。
    // 若同名不同号码的重复项可能交错，仅按姓名排序不能保证完整去重。
    std::unique_copy(entries.begin(), entries.end(), std::back_inserter(result));
    // 按值返回独立容器，允许拷贝消除或移动；不会返回指向局部链表的引用。
    return result;
}

int main()
{
    // 此数据中同名条目的号码相同，按姓名排序即可使重复条目相邻。
    std::vector<Entry> entries{{"Grace", 456}, {"Ada", 123}, {"Ada", 123}};
    const auto result = unique_entries(entries);
    // 源容器仍有三个元素；去重只选择输出项，不会从源容器删除节点。
    assert(entries.size() == 3 && result.size() == 2);
    for (const auto& entry : result)
        std::cout << entry.name << ": " << entry.number << '\n';
    std::cout << "source size: " << entries.size()
              << ", result size: " << result.size() << '\n';
}
```

实际输出：

```text
Ada: 123
Grace: 456
source size: 3, result size: 2
```

## 10.2 迭代器的使用（Use of Iterators）

原书第 108—111 页；PDF 第 119—122 页。

容器可通过 `begin`、`end` 提供位置，算法也常返回位置。
`find(first, last, value)` 返回第一个满足 `*p == value` 的迭代器。
未找到时返回传入的 `last`。

因此查询字符串是否含字符，可以直接比较 `find` 的结果和 `s.end()`，无需额外的 `if/else`。
返回位置后，要先判断是否为尾后位置，再解引用。

若要找出全部字符，可逐个迭代，把匹配位置保存到 `vector<string::iterator>`。
为了让调用者修改找到的字符，输入字符串必须是非 `const` 对象。
`++p` 前进，`*p` 读写当前字符；原书只验证找到的位置，示例额外将四个 `'a'` 改为 `'A'`。

结果容器按值返回，可利用拷贝消除或移动构造。

同样的方法可泛化为 `find_all(Container&, Value)`：容器提供迭代器，值提供相等比较。结果保存容器的迭代器类型。
依赖类型 `Container::iterator` 前需要 `typename`，以表明它是类型，而不是某个静态成员的值。别名模板 `Iterator<Container>` 可集中隐藏这项书写细节。

原书依次用字符串、`list<double>`、`vector<string>` 验证泛化。
还通过迭代器把全部 `green` 改成 `vert`。
这里保留原书 `list<double>{1.1, 2.2, 3.3, 1.1}` 与六个颜色；返回的两个数值位置通过节点身份和数量验证。

搜索浮点字面值仍使用原书的相等条件；这与断言浮点计算结果精确相等不同。

| 使用返回的迭代器 | 必须满足的条件 |
|---|---|
| 解引用、修改 | 仍指向实际存在的元素，且元素允许修改 |
| 输入对象生命周期 | 容器或字符串仍然存在 |
| 输入结构变化 | 没有发生使这些迭代器失效的扩容、插入或删除 |

返回装有迭代器的容器，并不会转移所指元素的所有权。
本例只改变字符和字符串元素的值，不改变外层容器结构。
保存这些位置之后，不能再随意执行会使它们失效的操作。

这种接口把算法和存储分离：算法经迭代器操作元素，不用知道它们存于链表、动态数组还是字符串。
容器提供位置，不用知道随后会运行哪个算法。

**原书片段与补全。** 原书先写字符串专用版本，才推广为容器模板。依赖 `<string>`、`<vector>`；返回值保存借用位置。原例只检查 Mary 字符串的位置，完整示例将大写修改标为附加演示，并恢复浮点链表及六个颜色。

```cpp
std::vector<std::string::iterator> find_all(std::string& s, char c)
{
    std::vector<std::string::iterator> res;
    for (auto p = s.begin(); p != s.end(); ++p)
        if (*p == c) res.push_back(p);
    return res;
}
```

示例：[10_02_generic_find_all_and_mutable_iterators.cpp](../examples/10_algorithms/10_02_generic_find_all_and_mutable_iterators.cpp)。最低标准：C++11。

```cpp
// 最低标准：C++11
// 对应《A Tour of C++》§10.2，原书第 108—111 页。
// 泛型查找返回借用的元素位置，算法通过迭代器与容器分离。
#include <algorithm>
#include <cassert>
#include <iostream>
#include <list>
#include <string>
#include <vector>

// typename 指明依赖名字 iterator 是类型；别名模板避免反复书写这项限定。
template<typename Container>
using Iterator = typename Container::iterator;

// 本版本接收可写容器，返回其可写迭代器；只读版本需采用 const_iterator。
// 算法只要求相应迭代、相等操作，不必了解容器内部布局。
template<typename Container, typename Value>
std::vector<Iterator<Container>> find_all(Container& container, const Value& value)
{
    // result 保存借用的位置，不复制或拥有被查找元素；源容器必须活得更久。
    std::vector<Iterator<Container>> result;
    // != end 保证不解引用尾后位置；++ 只从有效元素推进，未找到时结果为空。
    for (auto position = container.begin(); position != container.end(); ++position)
        if (*position == value)
            result.push_back(position);
    return result;
}

bool has_c(const std::string& text, char character)
{
    // find 返回首个匹配位置；未找到用传入范围的末尾表示，不返回空指针。
    return std::find(text.begin(), text.end(), character) != text.end();
}

int main()
{
    std::string text{"Mary had a little lamb"};
    // 返回结果容器时，移动或拷贝消除不会延长 text 的生命周期，也不能防止其迭代器失效。
    const auto matches = find_all(text, 'a');
    assert(matches.size() == 4 && !has_c(text, 'z'));
    // 只修改字符值，不插入、删除或扩容，因此这些字符串迭代器仍可继续使用。
    for (auto position : matches) {
        assert(*position == 'a');
        *position = 'A'; // 只改字符值，不改变字符串大小。
    }
    std::cout << text << '\n';
    std::cout << "matches: " << matches.size() << '\n';

    // 原书浮点链表保留原值；find_all 的相等比较是搜索条件，不是浮点计算误差断言。
    std::list<double> numbers{1.1, 2.2, 3.3, 1.1};
    const auto number_matches = find_all(numbers, 1.1);
    // 验证匹配的是首尾两个节点，不对浮点运算结果做精确相等断言。
    assert(number_matches.size() == 2);
    assert(number_matches.front() == numbers.begin());
    auto last = numbers.end();
    --last;
    assert(number_matches.back() == last);
    for (double value : numbers)
        std::cout << value << ' ';
    std::cout << '\n';

    std::vector<std::string> colors{"red", "blue", "green", "green", "orange", "green"};
    // 修改 vector 的 string 元素值，不修改外层 vector 的大小或容量。
    // 若改为向 vector 追加并重新分配，已返回的位置便不能继续解引用。
    for (auto position : find_all(colors, "green"))
        *position = "vert";
    assert(find_all(colors, "green").empty());
    for (const auto& color : colors)
        std::cout << color << ' ';
    std::cout << '\n';
}
```

实际输出：

```text
MAry hAd A little lAmb
matches: 4
1.1 2.2 3.3 1.1 
red blue vert vert orange vert 
```

## 10.3 迭代器类型（Iterator Types）

原书第 111—112 页；PDF 第 122—123 页。

每个迭代器都是某种类型的对象，但不同容器可以采用不同表示。
`vector` 的元素连续，迭代器可实现为普通指针；也可保存容器位置和索引，以支持调试边界检查。
标准不保证 `vector::iterator` 就是裸指针。

链表元素本身通常不记录下一元素地址；链接在节点结构中。
`list` 迭代器可保存节点或链接指针，再经链接找到下一个元素。
这些布局仅用于说明可能的实现，容器不必公开其内部结构。

共同点是操作名称和语义：有效位置的 `*p` 访问元素，对尚可前进的位置使用 `++p`，会推进到下一个位置。满足相应规则的类型就能充当迭代器。
原书这里的 Iterator “concept” 指模板对类型的语义要求，并非 C++20 的 `concept` 声明语法。

容器按约定提供 `iterator` 与 `const_iterator` 类型。
后者禁止通过它修改元素，即使原容器本身不是 `const`。
一般使用 `auto` 或容器声明的类型，不需要了解其内部表示。

输出迭代器等特殊种类只支持其用途需要的操作，不能把所有迭代器都当成可随意读写、前后移动的指针。

| C++11 迭代器类别 | 主要能力 | 例子 |
|---|---|---|
| 输入（input） | 单遍读取，向前推进 | `istream_iterator` |
| 输出（output） | 单遍写入，向前推进 | `ostream_iterator`、`back_insert_iterator` |
| 前向（forward） | 多遍读取，向前推进 | `forward_list` |
| 双向（bidirectional） | 前向能力，另可 `--p` 后退 | `list`、`map`、`set` |
| 随机访问（random access） | 双向能力，另可偏移、距离与排序比较 | `vector`、`deque`、数组指针 |

选择算法时，需要注意各迭代器类别的能力限制。
例如 `std::sort` 要求随机访问，不能直接接受 `list` 迭代器。
尾后位置不能解引用；对非空双向范围可以从 `end()` 后退到最后一个元素。

示例用同一遍历函数处理原图的 `vector`（Piet Hein 字符）和 `list`（Piet 字符），并增加原生数组对照，不假定迭代器布局。

示例：[10_03_iterator_categories_and_generic_traversal.cpp](../examples/10_algorithms/10_03_iterator_categories_and_generic_traversal.cpp)。最低标准：C++11。

```cpp
// 最低标准：C++11
// 对应《A Tour of C++》§10.3，原书第 111—112 页。
// 共同迭代操作与不同类别的能力；不依赖迭代器内部布局。
#include <cassert>
#include <iostream>
#include <iterator>
#include <list>
#include <string>
#include <type_traits>
#include <vector>

// 这里只用读取、比较和前进能力，指针和不同容器迭代器均可参与。
// 原书的 Iterator concept 是语义要求，不是 C++20 的 concept 声明。
template<typename Iterator>
void print_sequence(Iterator first, Iterator last)
{
    // first/last 按值复制的是位置，不是元素；二者必须表示同一有效半开范围。
    for (; first != last; ++first)
        std::cout << *first;
    std::cout << '\n';
}

int main()
{
    // vector 迭代器可能用指针或带检查的包装实现；代码不依赖具体表示。
    const std::vector<char> vector{'P', 'i', 'e', 't', 'H', 'e', 'i', 'n'};
    const std::list<char> list{'P', 'i', 'e', 't'};
    const char array[]{'P', 'i', 'e', 't'};
    // cbegin/cend 提供只读迭代器；统一的迭代接口不意味着各类别能力相同。
    print_sequence(vector.cbegin(), vector.cend());
    print_sequence(list.cbegin(), list.cend());
    // 原生数组也能形成指针范围；end 位于最后一个元素之后，不参与读取。
    print_sequence(std::begin(array), std::end(array));
    // iterator_traits 在编译期查询类别；随机访问能力包括偏移与距离，不是在测量速度。
    static_assert(std::is_same<
        std::iterator_traits<std::vector<char>::iterator>::iterator_category,
        std::random_access_iterator_tag>::value, "vector supports random access");
    // list 非空且提供双向迭代器，才可以从 end 后退一次到最后元素。
    // 通用 sort 要求随机访问；list 排序应使用其成员 sort。
    auto last = list.end();
    --last; // list 的双向迭代器可以后退，不能做 last + 1。
    assert(*last == 't');
    // 偏移下标只适用于随机访问且位置合法；索引 2 对原图八个元素有效。
    std::cout << "vector offset: " << vector.cbegin()[2]
              << ", list last: " << *last << '\n';
}
```

实际输出：

```text
PietHein
Piet
Piet
vector offset: e, list last: t
```

## 10.4 流迭代器（Stream Iterators）

原书第 112—113 页；PDF 第 123—124 页。

序列也可以来自输入流，或写入输出流，不必预先存于容器。
流迭代器让流的输入输出也能使用同一套算法接口。

构造 `ostream_iterator<T>` 时指定输出流和元素类型。
对 `*iterator` 赋值，相当于把这个值写入流。
递增这个迭代器没有实际效果，只是为了符合输出迭代器的通用操作形式。

还可指定分隔字符串，算法每次输出后都会附加它。

构造 `istream_iterator<T>` 时指定输入流和要解析的类型。
默认构造的输入迭代器表示输入结束；当读取失败或遇到文件结束时，读取位置变为结束状态。
输入迭代器是单遍的：读取会推进流，不能像容器位置那样反复回退读取。

它通常作为算法或容器构造函数的输入范围。

原书的文件流程依次读取源、目标文件名，打开 `ifstream` 和 `ofstream`。
随后用字符串输入迭代器建立 `vector`，排序，再用 `unique_copy` 将去重结果写入目标流。
`ifstream` 是关联文件的输入流，`ofstream` 是关联文件的输出流。

输出迭代器的第二个参数 `"\n"` 让每个单词单独成行。
按空白解析字符串，不能保留源文件的原空格或行布局。

若直接用 `set<string>` 从同一输入范围构造，集合在接收时就保持有序并消除重复。
之后只需 `copy` 输出。
下面并列执行两种流程，并断言结果完全相同。

为了独立运行并避免覆盖用户文件，示例用 `istringstream`、`ostringstream` 代替文件流。
迭代器和算法步骤保持一致。

| 两种流程 | 步骤与存储 |
|---|---|
| `vector` | 收集全部单词 → 排序 → `unique_copy`；暂存重复词 |
| `set` | 边收集边按序保留唯一词 → `copy` |

原书再把只使用一次的流迭代器变量内联到构造和算法调用中。
是否内联取决于阅读习惯，命名中间变量往往便于说明和诊断。
两种流程的实际性能需要测量，不能仅凭代码行数决定。

原书通过 `!is.eof() || !os` 返回读写错误状态。实际文件程序还应检查文件名输入和文件打开状态。
必要时，应在关闭或刷新后检查写入状态，避免遗漏缓冲数据写入时才报告的失败。本例核对输入已达 EOF、输出流有效，并在非预期状态返回失败。

**原书片段与补全。** 原书文件名来自 `cin`，然后从文件读词并写到另一个文件。下例保留该流程，补检查输入、打开及关闭；依赖 `<iostream>`、`<fstream>`、`<iterator>`、`<algorithm>`、`<string>`、`<vector>`。两个文件必须不同，以免输出打开时截断输入。该片段不独立执行以免覆盖用户文件，文件隔离版用于实际运行。

```cpp
int deduplicate_files()
{
    std::string from, to;
    if (!(std::cin >> from >> to) || from == to) return 1;
    std::ifstream is{from};
    if (!is) return 1;
    std::ofstream os{to};
    if (!os) return 1;
    std::istream_iterator<std::string> ii{is}, eos{};
    std::ostream_iterator<std::string> oo{os,"\n"};
    std::vector<std::string> b{ii,eos};
    std::sort(b.begin(),b.end());
    std::unique_copy(b.begin(),b.end(),oo);
    os.close();
    return !is.eof() || is.bad() || !os;
}
```

示例：[10_04_stream_iterators_and_word_deduplication.cpp](../examples/10_algorithms/10_04_stream_iterators_and_word_deduplication.cpp)。最低标准：C++11。

```cpp
// 最低标准：C++11
// 对应《A Tour of C++》§10.4，原书第 112—113 页。
// 流迭代器把单遍输入和输出接入容器与算法。
#include <algorithm>
#include <cassert>
#include <iostream>
#include <iterator>
#include <set>
#include <sstream>
#include <string>
#include <vector>

int main()
{
    std::ostringstream greeting;
    // 输出迭代器保存输出流；对 *writer 赋值会写流，不是改写一个容器元素。
    std::ostream_iterator<std::string> writer{greeting};
    *writer = "Hello, ";
    // ostream_iterator 的递增没有效果，只是满足算法统一的输出迭代器操作形式。
    ++writer;
    *writer = "world!\n";
    assert(greeting.str() == "Hello, world!\n");
    std::cout << greeting.str();

    // 用内存流验证书中的文件流流程，输入固定，运行无需交互。
    const std::string words{"pear apple pear banana apple"};
    std::istringstream vector_input{words};
    // 这是迭代器范围构造；输入迭代器读取空白分隔的字符串，默认迭代器表示结束。
    // 输入是单遍的，推进会消费流；不能把它当作能任意回退的容器位置。
    std::vector<std::string> buffer{
        std::istream_iterator<std::string>{vector_input},
        std::istream_iterator<std::string>{}
    };
    // 先排序使相等字符串相邻；unique_copy 自身不会寻找非相邻的重复词。
    std::sort(buffer.begin(), buffer.end());
    std::ostringstream vector_output;
    // 输出流无需预先存在可覆盖的容器元素；分隔参数让每个输出词后都带有换行。
    std::unique_copy(buffer.begin(), buffer.end(),
                     std::ostream_iterator<std::string>{vector_output, "\n"});

    // 重新建立独立输入流，避免重复使用已消费到末尾的单遍输入。
    std::istringstream set_input{words};
    // set 在接收时保留按比较关系有序且唯一的键，随后只需 copy，不必再排序去重。
    const std::set<std::string> unique_words{
        std::istream_iterator<std::string>{set_input},
        std::istream_iterator<std::string>{}
    };
    std::ostringstream set_output;
    std::copy(unique_words.begin(), unique_words.end(),
              std::ostream_iterator<std::string>{set_output, "\n"});
    // 比较两条处理路径的完整文本，包括分隔符；这不证明两者性能相同。
    assert(vector_output.str() == set_output.str());
    // 固定输入读至 EOF 是正常结束，末次提取可同时设置 failbit；输出失败仍要报告。
    if (!vector_input.eof() || !set_input.eof() || !vector_output || !set_output)
        return 1;
    std::cout << "vector == set: true\n" << set_output.str();
}
```

实际输出：

```text
Hello, world!
vector == set: true
apple
banana
pear
```

**实际文件验证与 C++17 文件路径补充。**

下面执行原书的 `ifstream` → `set` → `ofstream` 流程。
读取、去重和输出算法仍是 C++11 接口；只有隔离临时目录使用 C++17 的 `filesystem`。

程序先创建本节专用的独占临时目录，并写入固定输入。输出后关闭文件、检查状态，再读回结果。
目录拥有者禁止复制和移动，用不抛异常的 `path::swap()` 接管目录。离开作用域时尽力清理本次创建的目录。

析构函数会捕获清理异常；清理失败时，文件和目录可能残留。
固定输出不包含临时路径，不依赖系统目录名。


示例：[10_04_cpp17_file_word_deduplication_and_raii.cpp](../examples/10_algorithms/10_04_cpp17_file_word_deduplication_and_raii.cpp)。最低标准：C++17。

```cpp
// 最低标准：C++17；filesystem 仅用于隔离临时文件。
// 对应《A Tour of C++》§10.4，原书第 112—113 页。
// 执行原书文件流算法；隔离目录使用 C++17 filesystem 补充，非原书 API。
#include <algorithm>
#include <cassert>
#include <exception>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <iterator>
#include <set>
#include <stdexcept>
#include <string>
#include <system_error>
#include <type_traits>

// 用 RAII 限定本次文件的目录生命周期；这是文件管理补充，不改变原书的流算法。
class TemporaryDirectory {
public:
    TemporaryDirectory()
    {
        const auto parent = std::filesystem::temp_directory_path();
        for (int index = 0; index < 100; ++index) {
            auto candidate = parent / ("cpp-tour-10-04-" + std::to_string(index));
            std::error_code error;
            // 只接管成功新建的目录；已存在的目录不属于本对象，换一个名字重试。
            if (std::filesystem::create_directory(candidate, error)) {
                // swap 不抛异常，创建成功后立即接管清理责任。
                path_.swap(candidate);
                return;
            }
            if (error)
                throw std::filesystem::filesystem_error{"create directory", candidate, error};
        }
        throw std::runtime_error{"no temporary directory available"};
    }
    // 清理尽力执行；error_code 重载仍可能因分配等原因抛异常。
    ~TemporaryDirectory() noexcept
    {
        try {
            std::error_code ignored;
            std::filesystem::remove_all(path_, ignored);
        } catch (...) {
            // 析构不传播清理异常；失败时目录可能残留。
        }
    }
    // 目录只由本对象清理；本例不提供复制或转移所有权。
    TemporaryDirectory(const TemporaryDirectory&) = delete;
    TemporaryDirectory& operator=(const TemporaryDirectory&) = delete;
    TemporaryDirectory(TemporaryDirectory&&) = delete;
    TemporaryDirectory& operator=(TemporaryDirectory&&) = delete;
    const std::filesystem::path& path() const { return path_; }
private:
    std::filesystem::path path_;
};

int main()
try {
    // 先建立目录拥有者，后建立文件流；逆序析构使文件流先关闭，再删除目录。
    static_assert(!std::is_copy_constructible_v<TemporaryDirectory>);
    static_assert(!std::is_move_constructible_v<TemporaryDirectory>);
    static_assert(std::is_nothrow_destructible_v<TemporaryDirectory>);
    TemporaryDirectory temporary;
    const auto source = temporary.path() / "10_04_input.txt";
    const auto target = temporary.path() / "10_04_output.txt";
    {
        std::ofstream file{source};
        if (!file)
            throw std::runtime_error{"cannot open input fixture"};
        file << "pear apple pear banana apple";
        // 显式关闭后检查最终状态，以发现缓冲数据提交时才出现的写入失败。
        file.close();
        if (!file)
            throw std::runtime_error{"cannot write input fixture"};
    }
    std::ifstream input{source};
    std::ofstream output{target};
    // 构造流不保证打开成功；在交给流迭代器之前检查，避免空输入掩盖打开失败。
    if (!input || !output)
        throw std::runtime_error{"cannot open files"};
    // 输入迭代器按空白提取字符串，set 保持有序唯一键；不会保留原文件的空格布局。
    const std::set<std::string> words{
        std::istream_iterator<std::string>{input},
        std::istream_iterator<std::string>{}
    };
    // 有序集合已排除重复；copy 只输出已有词，每个词后附加换行。
    std::copy(words.begin(), words.end(),
              std::ostream_iterator<std::string>{output, "\n"});
    // 正常耗尽应到 EOF；badbit 表示底层读取错误，即使同时到 EOF 也不能当作成功。
    if (!input.eof() || input.bad())
        throw std::runtime_error{"input failure"};
    output.close(); // 关闭后检查，包含缓冲写入状态。
    if (!output)
        throw std::runtime_error{"output failure"};
    std::ifstream check{target};
    if (!check)
        throw std::runtime_error{"cannot reopen output"};
    // 字符缓冲迭代器保留换行，不进行空白跳过；完整读回验证实际落盘文本。
    const std::string result{std::istreambuf_iterator<char>{check},
                              std::istreambuf_iterator<char>{}};
    assert(result == "apple\nbanana\npear\n");
    std::cout << "file result:\n" << result;
    std::cout << "readback verified: true\n";
}
catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 1;
}
```

实际输出：

```text
file result:
apple
banana
pear
readback verified: true
```

## 10.5 谓词（Predicates）

原书第 113—114 页；PDF 第 124—125 页。

算法常通过参数指定对元素执行的操作。
`find` 比较一个指定值；更通用的 `find_if` 用谓词（predicate）判断元素是否满足条件。
谓词是可调用对象，返回可作为布尔值使用的结果。

原书示例在 `map<string, int>` 中找第一个映射值大于 42 的元素。
`map` 可作为键值对序列遍历，这里按键序检查映射值。
这不是按映射值做树搜索，也不会选出所有满足条件的项。

函数对象 `GreaterThan` 保存阈值，在 `operator()` 中进行比较。
也可以用 lambda 把同一个条件直接写在算法调用旁。
函数对象便于命名和复用，lambda 适合局部条件；二者都可交给同一个算法。

**类型补充：**键不可修改，映射值可修改。
类型关系如下：

| 容器成员类型 | 实际类型 |
|---|---|
| `map<string, int>::value_type` | `pair<const string, int>` |
原书的谓词参数写成 `const pair<string, int>&`，可接受由元素转换得到的临时对象，
但这可能产生不必要的键复制。
这里改用准确的 `value_type` 引用。

函数对象的调用运算符也声明为 `const`。

谓词不得修改传入的元素，否则可能破坏算法要求或容器不变量。
阈值保存在函数对象中，不需要写进元素。
找到结果后先检查是否等于输入末尾，再访问姓名和分数。

**原书片段与补全。** 原书 `Greater_than` 接收 `pair<string,int>`，会从 `map` 元素转换出临时键值对。该接口合法；完整示例的 `value_type` 是减少复制的对照，不能称为修复编译错误。依赖 `<string>`、`<utility>`。

```cpp
struct Greater_than {
    int val;
    explicit Greater_than(int v) : val{v} {}
    bool operator()(const std::pair<std::string,int>& r)
    {
        return r.second > val;
    }
};
```

示例：[10_05_find_if_with_functor_and_lambda.cpp](../examples/10_algorithms/10_05_find_if_with_functor_and_lambda.cpp)。最低标准：C++11。

```cpp
// 最低标准：C++11
// 对应《A Tour of C++》§10.5，原书第 113—114 页。
// 以只读谓词选择首个匹配元素，阈值可由函数对象保存。
#include <algorithm>
#include <cassert>
#include <iostream>
#include <map>
#include <string>

// map 元素是 pair<const string, int>；用 value_type 精确接收可避免临时键值对转换。
using Scores = std::map<std::string, int>;

class GreaterThan {
public:
    // 函数对象按值保存阈值，不借用构造参数，也不需要修改容器元素。
    explicit GreaterThan(int threshold) : threshold_{threshold} {}
    // 谓词只读地判断映射值；调用运算符为 const，也不修改自身保存的阈值。
    bool operator()(const Scores::value_type& entry) const
    {
        return entry.second > threshold_;
    }
private:
    int threshold_;
};

int main()
{
    const Scores scores{{"Ada", 40}, {"Grace", 50}, {"Linus", 60}};
    // find_if 按迭代次序线性检查；map 的键序决定首个结果，不是按分数做树查询。
    const auto object_result = std::find_if(scores.begin(), scores.end(),
                                            GreaterThan{42});
    // lambda 表达同一局部条件；标准算法接收的是可调用对象，不限定函数对象写法。
    const auto lambda_result = std::find_if(scores.begin(), scores.end(),
        [](const Scores::value_type& entry) { return entry.second > 42; });
    // 先验证找到再使用 ->；两个位置相等说明两种谓词在此输入选择同一个首匹配元素。
    assert(object_result != scores.end() && object_result == lambda_result);
    if (object_result == scores.end() || object_result != lambda_result) return 1;
    std::cout << "first above 42: " << object_result->first
              << ' ' << object_result->second << '\n';
    const auto absent = std::find_if(scores.begin(), scores.end(), GreaterThan{100});
    // 没有满足条件的元素时返回输入末尾；不会创建一个空条目。
    assert(absent == scores.end());
    if (absent != scores.end()) return 1;
    std::cout << "above 100: not found\n";
}
```

实际输出：

```text
first above 42: Grace 50
above 100: not found
```

## 10.6 算法概览（Algorithm Overview）

原书第 114—115 页；PDF 第 125—126 页。

Knuth 将算法定义为解决一类问题的有限规则集合，
具有有穷性、明确性、输入、输出和有效性五项特征。
出处：*The Art of Computer Programming*（1968），§1.1。

在标准库语境中，算法通常是作用于元素序列的函数模板。

标准库提供数十种算法，位于命名空间 `std`，主要在 `<algorithm>` 中声明。
下面保留原书列出的全部调用形式。
`[b, e)` 表示输入半开范围，`out` 是输出起点，`p` 通常表示返回的输出尾后位置。

| 调用 | 行为与要求 |
|---|---|
| `p = find(b, e, x)` | 找到第一个 `*p == x`；没有则返回 `e` |
| `p = find_if(b, e, f)` | 找到第一个使 `f(*p)` 为真的元素；没有则返回 `e` |
| `n = count(b, e, x)` | 统计等于 `x` 的元素数 |
| `n = count_if(b, e, f)` | 统计 `f(*q)` 为真的元素数 |
| `replace(b, e, v, v2)` | 将等于 `v` 的元素替换为 `v2` |
| `replace_if(b, e, f, v2)` | 将满足谓词的元素替换为 `v2` |
| `p = copy(b, e, out)` | 将输入复制到 `[out, p)` |
| `p = copy_if(b, e, out, f)` | 只复制满足谓词的元素 |
| `p = move(b, e, out)` | 将输入元素移动到 `[out, p)`；C++11 引入 |
| `p = unique_copy(b, e, out)` | 复制并跳过相邻相等元素 |
| `sort(b, e)` | 按 `<` 排序；要求随机访问迭代器 |
| `sort(b, e, f)` | 按比较器 `f` 排序；要求严格弱序和随机访问迭代器 |
| `equal_range(b, e, v)` | 返回按比较关系与 `v` 等价的半开子范围，即 `!comp(x, v) && !comp(v, x)`；本章用法先按同一比较关系排序 |
| `p = merge(b, e, b2, e2, out)` | 把两个按同一比较关系排序的范围归并到输出范围 |

`equal_range` 通过比较关系判断等价，不使用 `operator==`；默认比较关系是 `<`。
例如本章 `Entry` 的 `<` 只比较姓名，`==` 同时比较姓名和号码：同名但不同号码的条目按排序关系等价，却不满足 `==`。

**原文勘正：**书第 114 页（PDF 第 125 页）的 `count_if` 行写成 `f(*q, x)`。
核对原页后确认多印了这个参数；该算法的谓词应为一元调用 `f(*q)`。

算法可应用于容器、字符串和原生数组，只要迭代器与元素满足所用操作要求。
数值算法还见 §12.3。
`sort`、`replace` 等可以改变元素值，但传统迭代器算法不直接改变容器元素数。

它们只知道位置，不知道底层容器如何增加节点或容量。增加元素时，可用关联目标容器的 `back_inserter`。需要直接增删元素时，也可显式调用容器的 `push_back`、`erase`。
`remove` 一类算法也不自行减少容器 `size()`，其名称不能理解为直接删节点。

普通输出迭代器要求目标已经有足够元素，`reserve` 只增加容量，不能代替 `resize`。
对 `copy`、`copy_if`、`move`、`unique_copy`、`merge` 应遵守各自的重叠限制。
本例全部使用独立输出容器，避免依赖重叠区间行为。

比较器要满足严格弱序，例如不能用 `<=` 代替排序用的 `<`。

三参数 `std::move` 是移动元素的算法；单参数 `std::move` 则转换表达式，使其可用于移动。
本例移动 `unique_ptr`，其源指针移动后保证为空。
其他类型及容器移动后的状态未必如此。

标准算法通常经过比临时手写循环更充分的设计、规范与实现检查。
先了解已有算法，再决定是否需要自行写循环。
下面逐一运行清单中的各类操作，输出用于核对范围和值，而不评估速度。

示例：[10_06_search_copy_move_sort_and_merge.cpp](../examples/10_algorithms/10_06_search_copy_move_sort_and_merge.cpp)。最低标准：C++11。

```cpp
// 最低标准：C++11
// 对应《A Tour of C++》§10.6，原书第 114—115 页。
// 对半开序列执行查找、计数、替换、复制、移动、排序与归并。
#include <algorithm>
#include <cassert>
#include <functional>
#include <iostream>
#include <iterator>
#include <memory>
#include <string>
#include <vector>

// 统一迭代接口可用于不同容器；只读引用不复制全部元素。
template<typename Container>
void print_values(const char* label, const Container& values)
{
    std::cout << label;
    for (const auto& value : values)
        std::cout << value << ' ';
    std::cout << '\n';
}

int main()
{
    std::vector<int> values{3, 1, 2, 2};
    // find 使用 ==，find_if 使用一元谓词；二者只返回首匹配，不收集所有位置。
    const auto found = std::find(values.begin(), values.end(), 2);
    const auto found_if = std::find_if(values.begin(), values.end(),
                                     [](int value) { return value > 2; });
    // 搜索失败返回输入末尾；解引用前的检查是访问位置的前提。
    assert(found != values.end() && found_if != values.end());
    std::cout << "find: " << *found << ", find_if: " << *found_if << '\n';
    // count_if 对每个元素调用一次一元谓词；不要照原书表格笔误额外传入比较值。
    std::cout << "count: " << std::count(values.begin(), values.end(), 2)
              << ", count_if: " << std::count_if(values.begin(), values.end(),
                    [](int value) { return value % 2 == 0; }) << '\n';
    // replace 系列修改元素值，不改变 vector 的大小或结构，也不替容器增删元素。
    std::replace(values.begin(), values.end(), 1, 4);
    std::replace_if(values.begin(), values.end(),
                    [](int value) { return value > 2; }, 9);
    print_values("replaced: ", values);

    // 普通输出迭代器需要足够的已构造元素；reserve 只有容量，不能替代这里的尺寸构造。
    std::vector<int> copied(values.size());
    const auto copy_end = std::copy(values.begin(), values.end(), copied.begin());
    // copy 返回最后写入位置之后的迭代器，这里恰好填满目标。
    assert(copy_end == copied.end());
    if (copy_end != copied.end()) return 1;
    // 目标数量未知且初始为空，back_inserter 请求 push_back，免去估算输出空间。
    std::vector<int> selected;
    std::copy_if(values.begin(), values.end(), std::back_inserter(selected),
                 [](int value) { return value == 2; });
    print_values("copy: ", copied);
    print_values("copy_if: ", selected);

    // 三参数 move 是算法；unique_ptr 移动后明确保证源指针为空。
    std::vector<std::unique_ptr<int>> owners;
    owners.push_back(std::unique_ptr<int>{new int{7}});
    std::vector<std::unique_ptr<int>> moved(1);
    // 三参数 move 逐元素转移所有权，源 vector 仍有一个元素，只是该 unique_ptr 变空。
    // 单参数 std::move 是表达式类别转换；一般类型的移动后状态不能统一断言为空。
    const auto move_end = std::move(owners.begin(), owners.end(), moved.begin());
    assert(!owners[0] && moved[0] && move_end == moved.end());
    if (owners[0] || !moved[0] || move_end != moved.end()) return 1;
    std::cout << "moved value: " << *moved[0] << ", source null: true\n";

    // sort 需要随机访问和严格弱序；先按 < 排序，把相等 int 放到相邻位置。
    std::sort(copied.begin(), copied.end());
    std::vector<int> unique;
    // unique_copy 用 == 跳过相邻重复值，源 copied 中的重复元素仍在，size 也不变。
    std::unique_copy(copied.begin(), copied.end(), std::back_inserter(unique));
    print_values("sorted: ", copied);
    print_values("unique_copy: ", unique);
    // equal_range 返回按比较关系等价的 [first, second)。
    // 判定为 !(x < 2) && !(2 < x)。
    // 它不调用 ==；整数在此两种关系一致，用户类型可能像 Entry 那样存在区别。
    // 查找使用的比较关系必须与准备此范围的排序关系协调。
    const auto equal = std::equal_range(copied.begin(), copied.end(), 2);
    assert(std::distance(equal.first, equal.second) == 2);
    std::cout << "equal_range count: " << std::distance(equal.first, equal.second)
              << '\n';
    // greater 给出严格的降序比较；排序后若再二分查找，也应改用相同的比较关系。
    std::sort(copied.begin(), copied.end(), std::greater<int>{});
    print_values("descending: ", copied);

    // 这两个新输入各自已按 < 排序，merge 可线性归并；不会替未排序输入先排序。
    const std::vector<int> left{1, 3};
    const std::vector<int> right{2, 4};
    std::vector<int> merged;
    // 输入与输出容器独立，不依赖重叠写入；输出插入迭代器负责扩展目标。
    std::merge(left.begin(), left.end(), right.begin(), right.end(),
               std::back_inserter(merged));
    assert((merged == std::vector<int>{1, 2, 3, 4}));
    print_values("merge: ", merged);
}
```

实际输出：

```text
find: 2, find_if: 3
count: 2, count_if: 2
replaced: 9 9 2 2 
copy: 9 9 2 2 
copy_if: 2 2 
moved value: 7, source null: true
sorted: 2 2 9 9 
unique_copy: 2 9 
equal_range count: 2
descending: 9 9 2 2 
merge: 1 2 3 4 
```

## 10.7 容器级算法（Container Algorithms）

原书第 115—115 页；PDF 第 126—126 页。

迭代器对使算法可处理整个容器或任意有效子范围。
但调用常常只针对整个容器，重复写 `begin`、`end` 会显得冗长。
原书因此提供容器级 `sort(container)` 以及带比较器的重载。

把这些包装放在独立命名空间 `Estd`（extended std），避免干扰其他代码对 `std` 的使用。
示例显式调用 `std::sort`，既不向 `std` 添加函数，
也不使用全局 `using namespace std`。

包装只缩短调用写法，底层算法的要求仍然适用。
`Estd::sort` 不能因此用于 `list`，因为它的迭代器不支持随机访问。
需要处理子范围时，直接调用接收迭代器对的版本更明确。

先给出原书 C++11 风格的两种包装。

示例：[10_07_container_sort_wrappers_and_comparators.cpp](../examples/10_algorithms/10_07_container_sort_wrappers_and_comparators.cpp)。最低标准：C++11。

```cpp
// 最低标准：C++11
// 对应《A Tour of C++》§10.7，原书第 115 页。
// 自有命名空间中的容器级包装不改变底层算法要求。
#include <algorithm>
#include <cassert>
#include <functional>
#include <iostream>
#include <vector>

// 包装放入自有命名空间，不向 std 添加声明；限定 std::sort 避免递归调用包装。
namespace Estd {
    // 只把整个容器展开成半开范围；仍需随机访问迭代器，不能因此用于 list。
    template<typename Container>
    void sort(Container& container)
    {
        std::sort(container.begin(), container.end());
    }

    // 比较器按值传给算法，要满足严格弱序；命名为 Predicate 不代表可用任意布尔条件。
    template<typename Container, typename Predicate>
    void sort(Container& container, Predicate predicate)
    {
        std::sort(container.begin(), container.end(), predicate);
    }
}

int main()
{
    std::vector<int> values{3, 1, 2};
    // 引用允许算法修改原元素顺序；包装不创建副本，也不改变容器元素数。
    Estd::sort(values);
    assert((values == std::vector<int>{1, 2, 3}));
    for (int value : values)
        std::cout << value << ' ';
    std::cout << '\n';
    // 此次显式传递降序关系；前后断言验证的是完整元素顺序，不是算法稳定性或速度。
    Estd::sort(values, std::greater<int>{});
    assert((values == std::vector<int>{3, 2, 1}));
    for (int value : values)
        std::cout << value << ' ';
    std::cout << '\n';
}
```

实际输出：

```text
1 2 3 
3 2 1 
```

**后续标准补充：C++20 ranges。**

C++20 的 `std::ranges::sort`、`std::ranges::find` 可直接接收范围，
也可接收迭代器与哨兵（sentinel）。
哨兵类型不必与迭代器类型相同。

这属于 C++20 标准库，不是原书 C++11 就有的接口。

投影（projection）允许算法先取出成员，再比较或查找。
下面以 `Entry::name` 为投影，无需为了这一次排序给整个类型定义 `<`。
范围重载仍有对应迭代器和元素要求，并不让链表获得随机访问能力。

对临时的非借用范围，某些返回位置的范围算法会返回 `dangling`，防止结果被误当成可继续使用的迭代器。
本例使用持续存在的左值容器。


示例：[10_07_cpp20_ranges_member_projection_sort_and_find.cpp](../examples/10_algorithms/10_07_cpp20_ranges_member_projection_sort_and_find.cpp)。最低标准：C++20。

```cpp
// 最低标准：C++20；本例是原书 C++11 内容之后的补充。
// 对应《A Tour of C++》§10.7，原书第 115 页。
// C++20 ranges 与成员投影补充；原书 C++11 没有这些接口。
#include <algorithm>
#include <cassert>
#include <iostream>
#include <ranges>
#include <string>
#include <vector>

struct Entry {
    std::string name;
    int number;
};

int main()
{
    std::vector<Entry> entries{{"Grace", 456}, {"Ada", 123}};
    // C++20 范围重载直接接收左值 vector；{} 选择默认 ranges 比较器。
    // 投影先取姓名再比较，因此不要求 Entry 自己定义 <；排序仍要求随机访问。
    std::ranges::sort(entries, {}, &Entry::name); // 按成员投影排序。
    assert(entries.front().name == "Ada");
    for (const auto& entry : entries)
        std::cout << entry.name << ": " << entry.number << '\n';
    // find 也先投影姓名，但用相等比较查找，与 sort 的比较等价判定不同。
    // 结果位置借用 entries 的元素；左值容器仍存在且之后未做使迭代器失效的修改。
    // 临时的非借用范围可能使结果类型变为 dangling，不能照此解引用。
    const auto found = std::ranges::find(entries, std::string{"Grace"}, &Entry::name);
    // 范围算法仍以末尾表示未找到，范围接口没有取消解引用前的边界判断。
    assert(found != entries.end());
    std::cout << "found: " << found->number << '\n';
}
```

实际输出：

```text
Ada: 123
Grace: 456
found: 456
```

## 10.8 建议（Advice）

原书第 115—116 页；PDF 第 126—127 页。

以下保留原书的 10 条建议。详细说明见下列参考书。

| 项目 | 内容 |
|---|---|
| 作者 | Bjarne Stroustrup |
| 书名 | *The C++ Programming Language* |
| 版本 | 4th edition |
| 出版年份 | 2013 |
| 对应章节 | 第 32 章 |

1. 本章内容对应上述参考书第 32 章的更详细说明。
2. STL 算法操作一个或多个元素序列；见 §10.1。
3. 输入序列是由一对迭代器定义的半开范围；见 §10.1。
4. 搜索算法通常以输入范围的末尾表示未找到；见 §10.2。
5. 算法不直接向参数序列添加或删除元素；见 §10.2、§10.6。
6. 写循环前，考虑能否表达为通用算法；见 §10.2。
7. 用谓词和其他函数对象扩展标准算法的用途；见 §10.5、§10.6。
8. 谓词不得修改传入的元素；见 §10.5。
9. 熟悉标准算法，并优先使用它们，减少手写循环；见 §10.6。
10. 迭代器对的写法重复时，可引入容器或范围级算法；见 §10.7。

第 4 条中的末尾是传入范围的末尾，不一定是整个容器的 `end()`。
第 5 条针对传统迭代器接口：插入迭代器可以转而请求目标容器增加元素。
C++20 的范围算法见上一节独立补充，不属于原书 C++11 的库接口。

下面只处理容器中间的半开范围 `[begin()+1, end()-1)`。
只读谓词选取偶数，插入迭代器将结果写入新容器。
未找到 5 时返回这个子范围的 `last`，原容器的大小保持为五。

示例：[10_08_half_open_subranges_and_filtered_copy.cpp](../examples/10_algorithms/10_08_half_open_subranges_and_filtered_copy.cpp)。最低标准：C++11。

```cpp
// 最低标准：C++11
// 对应《A Tour of C++》§10.8，原书第 115—116 页。
// 结合半开子范围、只读谓词和插入迭代器，落实算法使用建议。
#include <algorithm>
#include <cassert>
#include <iostream>
#include <iterator>
#include <vector>

int main()
{
    const std::vector<int> input{1, 2, 3, 4, 5};
    // 半开子区间 [begin()+1, end()-1) 只包含 2、3、4。
    // 偏移操作依赖 vector 的随机访问迭代器；本例五个元素足以构成此子范围。
    const auto first = input.begin() + 1;
    // last 指向容器中的 5，却是本次输入范围的尾后界限，算法不读取它。
    const auto last = input.end() - 1;
    std::vector<int> even;
    // 只读谓词选择 2 和 4；插入迭代器扩展 even，输入容器并未增加或减少元素。
    std::copy_if(first, last, std::back_inserter(even),
                 [](int value) { return value % 2 == 0; });
    assert((even == std::vector<int>{2, 4}));
    // 未找到标记是传入的 last，不一定为 input.end；不能把这个标记当匹配结果读取。
    assert(std::find(first, last, 5) == last);
    // distance 计算半开输入包含的三项，而非整个容器的五项。
    std::cout << "subrange size: " << std::distance(first, last) << '\n';
    for (int value : even)
        std::cout << value << ' ';
    std::cout << "\n5 in subrange: false\n";
    std::cout << "source size: " << input.size() << ", result size: " << even.size()
              << '\n';
}
```

实际输出：

```text
subrange size: 3
2 4 
5 in subrange: false
source size: 5, result size: 2
```

**编译与运行。**

以下命令从 `a-tour-of-cpp-1st-edition/` 目录执行。
所有本章示例都启用常见警告并把警告视为错误。

```bash
mkdir -p /tmp/cpp-tour-examples
for source in examples/10_algorithms/*.cpp; do
    name="$(basename "$source" .cpp)"
    clang++ -std=c++23 -Wall -Wextra -Wpedantic -Wshadow -Werror -pthread \
        "$source" -o "/tmp/cpp-tour-examples/$name"
    "/tmp/cpp-tour-examples/$name"
done
```

验证：本章 8 个基础示例均通过 C++23 和 C++11 编译，每次运行均检查退出码，并设置五秒超时。
C++20 ranges 补充示例另通过 C++20 与 C++23 编译运行。
C++17 文件补充示例另通过 C++17 与 C++23 编译运行。

流示例验证两条内存流路径；文件补充示例创建隔离临时文件、关闭检查并读回，随后清理。
