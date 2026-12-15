# 第 13 章 算法（Algorithms）

> 原书题辞：Do not multiply entities beyond necessity. — William Occam

来源：*A Tour of C++* 第三版，2022 年出版，2023 年版权。

本章对应原书第 173—184 页；PDF 第 186—197 页。

正文保留原书 C++20 主线；后续补充明确标记版本。
完整示例保留 import std，按 C++23 标准库模块编译运行。宏仍用对应头文件；头文件兼容方式需要在构建配置中另行开启。
输出为本机实际结果；源文件与代码块内容一致。

原书片段保留类型、任务和数据；省略的应用接口在相邻文字中说明。
除显式头文件或完整程序外，标准库片段以 `import std;`、`using namespace std;` 为上下文；字面量后缀需另引入相应子命名空间。
下方完整补充示例用于补全输入、资源管理或展示边界，不等于逐字原书实现。

## 13.1 引言（Introduction）

原书第 173—175 页；PDF 第 186—188 页。

**原书片段与必要补全**（书第173—175页）。

```cpp
bool operator<(const Entry& x, const Entry& y) { return x.name < y.name; }
// 原书没写 ==；这里也只比较姓名，让排序和去重都使用姓名。
bool operator==(const Entry& x, const Entry& y) { return x.name == y.name; }
void f(vector<Entry>& vec, list<Entry>& lst)
{
    sort(vec.begin(),vec.end());
    unique_copy(vec.begin(),vec.end(),lst.begin());
}
list<Entry> f(vector<Entry>& vec)
{
    list<Entry> res;
    sort(vec.begin(),vec.end());
    unique_copy(vec.begin(),vec.end(),back_inserter(res));
    return res;
}
```

第一个版本要求 lst 已经有足够多的元素可写；第二个版本用 back_inserter 逐个追加。
原书的 < 只比较姓名，不能改成“先比姓名、再比号码”。完整例也只按姓名去重。sort 不保证同名条目的顺序，所以不能固定留下哪个号码，这里只输出姓名。
如果姓名和号码都要参与去重，那是另一项任务。


把数据存进容器以后，常常还要排序、查找或筛出一部分。
这些操作不必每次都自己写循环，标准库提供了通用算法。

传统算法从 first 开始处理，到 last 之前停止，不处理 last。这个范围叫半开区间 `[first,last)`。
last 不属于本次处理范围，算法到它之前就停止。只有 last 是容器 end 等尾后位置时，那里才没有元素可读。空范围的 first 和 last 相同。

原书先按姓名排列电话簿，再把每个相邻重复组的一条记录复制到链表。
`sort` 用 < 决定谁在前面，`unique_copy` 默认用 == 判断谁重复，所以 Entry 要提供对应的比较。

原书只按姓名定义排序，并省略 `==` 的实现。
本例明确补为按姓名判等；同名条目去重后只输出姓名。
同名条目中的号码由哪一项保留不固定，不应编造固定输出。
按姓名和号码整体去重需要另一种排序与相等规则，属于不同任务。

`unique_copy` 只跳过相邻重复项。
在未排序的序列中，不相邻的重复项不会全部被去除。
想借排序去掉所有重复项，排序规则必须能把要去重的项放到一起。

只给出输出起点，算法不知道后面有多少个可写元素。
复制会从这个位置起逐个赋值，所以目标必须先有足够元素。
空链表的 begin 等于 end，没有元素可以写。

用 `back_inserter` 接收输出时，每次赋值都会调用容器的 push_back，逐个增加元素。
容器会自己管理空间，不用手工重新申请数组。
按值返回新容器时，可以直接创建返回结果或移动它，避免不必要的复制。

原书的教学 `Checked_iter` 在到末尾后继续写时抛异常。
它说明怎样检查写入位置，不是可以直接替代标准库迭代器的完整实现。
补充例让默认构造得到安全的空状态，并先检查两个位置是否属于同一个容器。
PDF 第187页的默认构造函数虽然写成抛 Missing_container，
却先以 `p=pc->begin()` 初始化成员，而 pc 为空指针，已经触发未定义行为。
因此原默认构造片段不可执行；补充版本先建立合法空状态。

原书的二参数 `copy(v,out)` 应写成 `ranges::copy(v,out)`。
传统版本需要 `copy(first,last,out)`。
范围算法和范围 for 都可减少首尾位置配错的机会。

补充示例：[13_01_sort_unique_copy_and_output_capacity.cpp](../examples/13_algorithms/13_01_sort_unique_copy_and_output_capacity.cpp)。完整模块补充：C++23；不含模块导入：C++20。

```cpp
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20。
// 对应《A Tour of C++》第三版 §13.1，原书第 173—175 页。
#include <cassert>

import std;

struct Entry {
    std::string name;
    int number;

    // 原书没写 ==；这里只比较姓名，和原书只按姓名排序的任务对应。
    bool operator==(const Entry& other) const { return name == other.name; }
};

// 这里只按姓名决定先后，不再比较号码。
bool operator<(const Entry& left, const Entry& right)
{
    return left.name < right.name;
}

// 函数会重新排列 entries，再把每个姓名的一条记录复制到新的链表中返回。
// sort 不保证同名条目的原顺序，所以留下哪个号码不能预先确定。
std::list<Entry> sorted_unique(std::vector<Entry>& entries)
{
    std::sort(entries.begin(), entries.end());
    std::list<Entry> result;

    // back_inserter 会向链表追加元素；空链表的 begin 没有元素可写。
    std::unique_copy(entries.begin(), entries.end(), std::back_inserter(result));
    return result;
}

int main()
{
    std::vector<Entry> entries{{"Popper", 2}, {"Hume", 1}, {"Hume", 1}, {"Hume", 3}};
    const auto result = sorted_unique(entries);

    assert(result.size() == 2);

    for (const auto& entry : result)
        std::cout << entry.name << '\n';

    const std::vector<int> separated{1, 2, 1};
    std::vector<int> adjacent_unique;

    // 两个 1 中间还有 2，不算相邻重复；unique_copy 不会先排序，所以三个值都会留下。
    std::ranges::unique_copy(separated, std::back_inserter(adjacent_unique));

    assert(adjacent_unique.size() == 3);

    std::cout << "separated duplicates retained=" << adjacent_unique.size() << '\n';
}
```

实际输出：

```text
Hume
Popper
separated duplicates retained=3
```

运行方式（从本目录根部执行）：

```bash
cmake -B build
cmake --build build --target 13_01_sort_unique_copy_and_output_capacity
ctest --test-dir build --output-on-failure -R "^(13_01_sort_unique_copy_and_output_capacity)$"
```

补充示例：

执行 * 访问当前位置或 ++ 前进之前，检查是否已经到末尾。
默认构造时还没有容器，应保持可比较的空状态，不能去访问空指针。
两个迭代器如果属于不同容器，就不能直接比较它们的底层位置；先比较容器指针。

本例只检查是否写到了目标已有元素之外。
写第三项时报错，前两项仍然已经改掉，不会自动恢复原值。
外部代码如果让容器扩容，保存的迭代器仍可能失效，本类不能修复。

补充示例：[13_01_cpp20_checked_output_iterator.cpp](../examples/13_algorithms/13_01_cpp20_checked_output_iterator.cpp)。完整模块补充：C++23；不含模块导入：C++20。

```cpp
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20。
// 对应《A Tour of C++》第三版 §13.1，原书第 173—175 页。
#include <cassert>

import std;

// 使用 C 的现有元素，不负责释放它们。迭代器要能重复向前遍历，并返回 value_type&。
// 使用期间 C 必须还在，保存的迭代器也必须仍有效。
// 这里只检查有没有容器、是否到末尾；外部修改使旧迭代器失效时，本类无法检测。
template<class C>
class CheckedIter {
public:
    using value_type = typename C::value_type;
    using difference_type = std::ptrdiff_t;
    using iterator_concept = std::forward_iterator_tag;
    using iterator_category = std::forward_iterator_tag;

    CheckedIter() = default;
    explicit CheckedIter(C& container) : container_{&container}, position_{container.begin()} {}

    // 没有关联容器或已经到 end 时，执行 * 或 ++ 都会抛出 out_of_range。
    value_type& operator*() const { check(); return *position_; }
    CheckedIter& operator++() { check(); ++position_; return *this; }
    CheckedIter operator++(int) { auto old = *this; ++*this; return old; }

    friend bool operator==(const CheckedIter& left, const CheckedIter& right)
    {
        if (left.container_ != right.container_) return false;
        return !left.container_ || left.position_ == right.position_;
    }

private:
    // 保存的位置必须仍有效；没有容器或已到末尾时，抛出 out_of_range。
    void check() const
    {
        if (!container_ || position_ == container_->end())
            throw std::out_of_range{"checked iterator exhausted"};
    }

    C* container_{};
    typename C::iterator position_{};
};

static_assert(std::forward_iterator<CheckedIter<std::vector<int>>>);
static_assert(std::output_iterator<CheckedIter<std::vector<int>>, int>);

int main()
{
    const std::vector<int> source{1, 2, 3};

    // target(2) 创建了两个可写整数；仅 reserve(2) 只是准备空间，没有可写元素。
    std::vector<int> target(2);
    bool caught = false;
    try {
        std::ranges::copy(source, CheckedIter{target});
    } catch (const std::out_of_range&) {
        caught = true;
        std::cout << "checked output exhausted\n";
    }

    // 第三项没有写入；发生异常也不会把前两项恢复成原值。
    assert(caught && target[0] == 1 && target[1] == 2);

    std::cout << target[0] << ' ' << target[1] << '\n';
}
```

实际输出：

```text
checked output exhausted
1 2
```

运行方式（从本目录根部执行）：

```bash
cmake -B build
cmake --build build --target 13_01_cpp20_checked_output_iterator
ctest --test-dir build --output-on-failure -R "^(13_01_cpp20_checked_output_iterator)$"
```

## 13.2 迭代器的使用（Use of Iterators）

原书第 175—178 页；PDF 第 188—191 页。

**原书片段与必要补全**（书第175—178页）。

```cpp
bool has_c(const string& s, char c) { return ranges::find(s,c) != s.end(); }
template<typename C, typename V>
vector<typename C::iterator> find_all(C& c, V v)
{
    vector<typename C::iterator> res;
    for (auto p=c.begin(); p!=c.end(); ++p) if (*p==v) res.push_back(p);
    return res;
}
template<typename C, typename V>
auto find_all_ptr(C& c, V v)
{
    vector<ranges::range_value_t<C>*> res;
    for (auto& x : c) if (x==v) res.push_back(&x);
    return res;
}
```

这里给指针版本加 _ptr 后缀，便于与迭代器版本并列；原书都叫 find_all。
PDF 第189页的字符串版本声明返回 vector<string::iterator>，局部变量却是 vector<char*>，不能保证两种类型相同。可以统一保存迭代器并 push_back(p)，或者把返回类型也改成 vector<char*>。
完整例保留 Mary、链表数据和把 green 改成 vert 的任务。保存指针时，访问结果必须真正引用元素对象。


begin/end 给出从哪里开始、到哪里结束。find 会返回第一个匹配元素的位置，找不到就返回 end。
先检查结果不是 end，才能用 * 读取元素。

`has_c` 可用 `find(...) != end()` 表达。
需要所有匹配位置时，可收集一组迭代器再按值返回。
若要修改这些位置上的元素，输入容器必须是非 const 对象。

原书找出字符串里所有 a，并保存它们的位置。
结果只记住位置，不另外保存字符串，也不负责释放它。
再次通过结果读字符时，原字符串必须还在，这些位置也必须仍有效。

模板里的 C 还没确定，编译器不能自行判断 C::iterator 是类型还是值，所以写 `typename C::iterator`。
这叫依赖类型。想兼容没有 iterator 成员类型的范围，还可以用 `ranges::iterator_t<C>`。

另一个版本用范围 for 收集元素地址。
`ranges::range_value_t<C>` 表示范围的值类型。
简化别名需写成 `typename T::value_type`；数组没有该成员。

要保存元素指针，访问元素时必须真正得到那个对象的引用。
`vector<bool>` 的访问结果是代理对象，不是普通 bool 引用，不能直接套用这个指针版本。
示例先保存迭代器，再用字符串演示保存字符地址。

这些方案可作用于字符串、链表和字符串向量。
示例把全部 `green` 原地改为 `vert`。
给现有 string 赋新值，没有插删 vector 的元素；仍要区分 string 内部字符地址和 vector 元素位置各自是否有效。

算法只按迭代器的接口读元素，不用管数据在链表节点里还是连续数组里。
容器也只需提供这些访问位置，不用知道调用者要排序还是查找。

补充示例：[13_02_find_all_iterators_and_mutable_locations.cpp](../examples/13_algorithms/13_02_find_all_iterators_and_mutable_locations.cpp)。完整模块补充：C++23；不含模块导入：C++20。

```cpp
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20。
// 对应《A Tour of C++》第三版 §13.2，原书第 175—178 页。
#include <cassert>

import std;

// 从头到尾找出等于 value 的所有元素，返回它们的位置；C 要提供 iterator 类型，并支持重复遍历。
// 元素要能与 value 比较；查找过程中不能插删元素，也不能让比较操作修改元素。
// 结果只保存迭代器，不负责保存或释放原元素；原容器销毁或位置失效后，这些结果不能再用。
template<class C, class V>
std::vector<typename C::iterator> find_all(C& container, const V& value)
{
    std::vector<typename C::iterator> positions;
    for (auto position = container.begin(); position != container.end(); ++position)
        if (*position == value) positions.push_back(position);
    return positions;
}

int main()
{
    std::string text{"Mary had a little lamb"};
    const auto positions = find_all(text, 'a');

    assert(positions.size() == 4);

    std::cout << "a positions:";

    for (auto position : positions) {
        assert(*position == 'a');
        std::cout << ' ' << std::distance(text.begin(), position);
    }

    std::cout << '\n';

    assert(std::ranges::find(text, 'z') == text.end());

    std::list<int> numbers{1, 2, 3, 1, -11, 2};
    const auto ones = find_all(numbers, 1);

    assert(ones.size() == 2);

    std::vector<std::string> colors{"red", "blue", "green", "green", "orange", "green"};

    // 这里只改每个 string 的内容，没有插删 vector 元素，所以找到的位置仍然可用。
    for (auto position : find_all(colors, std::string{"green"})) *position = "vert";

    for (const auto& color : colors) std::cout << color << '\n';

    std::vector<std::ranges::range_value_t<std::string>*> pointers;

    // 保存字符地址以后不再改变 text 的长度，避免换一块字符串存储后旧地址不能再用。
    for (char& character : text)
        if (character == 'a') pointers.push_back(std::addressof(character));
    assert(pointers.size() == positions.size());

    std::cout << "list matches=" << ones.size() << " pointer matches=" << pointers.size() << '\n';
}
```

实际输出：

```text
a positions: 1 6 9 19
red
blue
vert
vert
orange
vert
list matches=2 pointer matches=4
```

运行方式（从本目录根部执行）：

```bash
cmake -B build
cmake --build build --target 13_02_find_all_iterators_and_mutable_locations
ctest --test-dir build --output-on-failure -R "^(13_02_find_all_iterators_and_mutable_locations)$"
```

## 13.3 迭代器类型（Iterator Types）

原书第 178—179 页；PDF 第 191—192 页。

迭代器记住一个访问位置，但内部不一定只是指针。
连续容器的迭代器也可能保存容器指针和下标，便于检查是否越界。
标准不规定必须用哪一种成员布局。

链表迭代器通常记住节点，再沿节点链接找到下一项。只有元素地址，还不够走完整个链表。
内部保存的东西可以不同，但都用 ++ 前进、用 * 访问当前位置。

如果一个对象提供这些操作，并遵守对应的使用规则，就可以作为迭代器。
有的只能逐项读，有的能重复走，有的能直接跳到指定位置。
`forward_iterator`、`random_access_iterator` 等概念用来区分这些能力。

容器通常公开 `iterator` 和 `const_iterator` 成员类型。
前者可用于读写允许修改的元素，后者用于只读访问。
用户通常用 `auto` 接收迭代器，无需依赖其具体内部类型。

通用代码可用 `ranges::iterator_t<R>` 取得迭代器类型。
它适用于内置数组等没有成员 `iterator` 的范围。
每个算法仍有相应的迭代能力要求；需要随机访问的算法不能用于链表。

补充示例：[13_03_iterator_categories_and_container_interfaces.cpp](../examples/13_algorithms/13_03_iterator_categories_and_container_interfaces.cpp)。完整模块补充：C++23；不含模块导入：C++20。

```cpp
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20。
// 对应《A Tour of C++》第三版 §13.3，原书第 178—179 页。
#include <cassert>

import std;

int main()
{
    std::vector<char> contiguous{'P', 'i', 'e', 't'};
    std::list<char> linked{'P', 'i', 'e', 't'};

    static_assert(std::contiguous_iterator<decltype(contiguous.begin())>);
    static_assert(std::bidirectional_iterator<decltype(linked.begin())>);
    static_assert(!std::random_access_iterator<decltype(linked.begin())>);

    // 数组没有名为 iterator 的成员类型；iterator_t 仍能得到它用于遍历的 int*。
    using ArrayIterator = std::ranges::iterator_t<int[3]>;

    static_assert(std::same_as<ArrayIterator, int*>);

    auto vector_position = contiguous.begin() + 2;
    auto list_position = linked.begin();

    // list 的 advance 要走两步；vector 的 +2 能直接到达目标位置，这就是随机访问。
    std::advance(list_position, 2);

    assert(*vector_position == 'e' && *list_position == 'e');

    std::cout << "vector=" << *vector_position << " list=" << *list_position << '\n';

    // read_only 引用 const 容器，所以通过它的 begin 只能读取字符。
    const auto& read_only = contiguous;

    static_assert(std::same_as<decltype(*read_only.begin()), const char&>);

    std::cout << "array iterator is pointer=" << std::boolalpha
              << std::is_pointer_v<ArrayIterator> << '\n';
}
```

实际输出：

```text
vector=e list=e
array iterator is pointer=true
```

运行方式（从本目录根部执行）：

```bash
cmake -B build
cmake --build build --target 13_03_iterator_categories_and_container_interfaces
ctest --test-dir build --output-on-failure -R "^(13_03_iterator_categories_and_container_interfaces)$"
```

### 13.3.1 流迭代器（Stream Iterators）

原书第 179—181 页；PDF 第 192—194 页。

**原书片段与必要补全**（书第179—181页）。

```cpp
// 保留原书的文件任务；补上 import、范围算法名称以及打开和关闭后的错误检查。
import std;
using namespace std;
int main()
{
    string from,to;
    if (!(cin >> from >> to)) return 1;
    ifstream is{from};
    if (!is) return 1;
    istream_iterator<string> ii{is}, eos{};
    ofstream os{to};
    if (!os) return 1;
    ostream_iterator<string> oo{os,"\n"};
    vector<string> b{ii,eos};
    ranges::sort(b);
    ranges::unique_copy(b,oo);
    os.close();
    return !is.eof() || is.bad() || !os;
}
```

这个程序会写入用户指定的目标文件；验证时只使用任务临时目录里的文件。

原书还给出 `set<string> b{ii,eos}; ranges::copy(b,oo);`，以及把流迭代器直接写在构造或调用处的短版本。下面用固定输入的内存流和自清理文件程序，对照两种收集算法。

PDF 第193页的 `using ranges::copy(v,oo);` 不能编译。using 声明只引入名称，应写成 `using ranges::copy;`。


算法处理的值不一定先放在容器里。
输入流可以不断读出值，输出流可以不断接收值；流迭代器把这些读写操作接到算法上。

`ostream_iterator<T>` 记住向哪个流输出哪种类型。
给 `*out` 赋值时才会输出，++out 本身不写任何内容。
构造时可以提供分隔符，让每次输出后再写换行或空格。

`istream_iterator<T>{input}` 用 >> 从流里读 T。
不关联流的默认迭代器代表结束。
每前进一步就读走新数据，不能回头重读同一批值，所以它是单遍输入迭代器。
原书还把 `vector<string>{"Hello", ", ", "World!\n"}` 交给输出迭代器，
用 `ranges::copy(v,oo)` 输出；这是直接赋值输出后的算法用法。

原书的文件程序先读取源文件名和目标文件名，
再从 `ifstream` 收集单词，排序、去重后写入 `ofstream`。
应检查打开失败、输入非正常结束和输出失败。

本例使用固定输入的内存流，展示同样的算法组合。
完整文件变体见补充例；它在临时目录中清理自己创建的文件。
确认输出成功之前，不能仅凭流对象存在就认定写入成功。

原书给出两种收集方式。
`vector` 先排序，再用 `unique_copy` 去相邻重复。
`set` 在收集时就保持有序且不保留重复项，随后用 `copy` 输出。

两种做法输出相同，但申请空间、插入和排序所花的时间可能不同。
只用一次的迭代器也可以直接写在调用里；是否容易读，要看具体代码。
范围版本写全 `std::ranges::copy`，让读者和编译器都明确调用的是哪个算法。

合法引入写法是 `using std::ranges::copy;`。
原书把调用实参写进 using 声明，不能照搬。
传统的 `std::copy` 仍需要两个输入迭代器和一个输出迭代器。

补充示例：[13_03_01_stream_iterator_word_sort_and_set.cpp](../examples/13_algorithms/13_03_01_stream_iterator_word_sort_and_set.cpp)。完整模块补充：C++23；不含模块导入：C++20。

```cpp
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20。
// 对应《A Tour of C++》第三版 §13.3.1，原书第 179—181 页。
#include <cassert>

import std;

int main()
{
    std::ostream_iterator<std::string> greeting{std::cout};
    *greeting = "Hello, ";

    // ++greeting 不会输出文字；给 *greeting 赋字符串时才会写到 cout。
    ++greeting;
    *greeting = "world!\n";
    std::istringstream input{"pear apple pear banana apple"};

    // 默认迭代器代表结束，不连接输入流；连接 input 的迭代器一创建就读取第一个单词。
    std::vector<std::string> words{std::istream_iterator<std::string>{input},
                                   std::istream_iterator<std::string>{}};
    assert(input.eof());

    std::ranges::sort(words);
    std::ostringstream vector_output;
    std::ranges::unique_copy(words, std::ostream_iterator<std::string>{vector_output, "\n"});
    std::istringstream second_input{"pear apple pear banana apple"};

    // set 直接按字符串顺序收集单词，相同单词只留一份，所以输出与前面的排序去重一致。
    const std::set<std::string> unique_words{std::istream_iterator<std::string>{second_input},
                                             std::istream_iterator<std::string>{}};
    std::ostringstream set_output;
    std::ranges::copy(unique_words, std::ostream_iterator<std::string>{set_output, "\n"});

    assert(vector_output.str() == set_output.str());
    assert(vector_output.str() == "apple\nbanana\npear\n");

    std::cout << vector_output.str();
}
```

实际输出：

```text
Hello, world!
apple
banana
pear
```

运行方式（从本目录根部执行）：

```bash
cmake -B build
cmake --build build --target 13_03_01_stream_iterator_word_sort_and_set
ctest --test-dir build --output-on-failure -R "^(13_03_01_stream_iterator_word_sort_and_set)$"
```

补充示例：

文件补充示例使用标准文件流，并检查输入和输出状态。
任务目录由程序创建，退出时用 RAII 清理。

程序只删除自己成功创建的目录。
退出时尝试清理，清理失败也不抛出新异常；包括可能的分配异常，都在析构函数内接住。

补充示例：[13_03_01_cpp20_file_word_sort_and_cleanup.cpp](../examples/13_algorithms/13_03_01_cpp20_file_word_sort_and_cleanup.cpp)。完整模块补充：C++23；不含模块导入：C++20。

```cpp
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20。
// 对应《A Tour of C++》第三版 §13.3.1，原书第 179—181 页。
#include <cassert>

import std;

// 本类负责清理自己成功创建的临时目录，禁止复制；对象销毁时尝试删除目录及其内容。
class TaskDirectory {
public:
    TaskDirectory()
    {
        const auto stamp = std::chrono::steady_clock::now().time_since_epoch().count();
        path_ = std::filesystem::temp_directory_path() / ("tour_cpp_13_3_1_" + std::to_string(stamp));
        if (!std::filesystem::create_directory(path_)) throw std::runtime_error{"task directory exists"};
    }

    TaskDirectory(const TaskDirectory&) = delete;
    TaskDirectory& operator=(const TaskDirectory&) = delete;

    // 只尝试清理自己的目录；清理失败也不抛出新异常，以免干扰原来正在处理的错误。
    ~TaskDirectory() noexcept
    {
        // 文件系统错误放进 error_code；其他可能抛出的异常也由 catch 接住。
        try {
            std::error_code error;
            std::filesystem::remove_all(path_, error);
        } catch (...) {
        }
    }

    const std::filesystem::path& path() const { return path_; }

private:
    std::filesystem::path path_;
};

int main()
try {
    TaskDirectory task;
    const auto source = task.path() / "input.txt";
    const auto target = task.path() / "output.txt";
    { std::ofstream fixture{source}; fixture << "pear apple pear banana"; fixture.close();
      if (!fixture) throw std::runtime_error{"fixture write failed"}; }
    std::ifstream input{source};
    if (!input) throw std::runtime_error{"input open failed"};
    std::vector<std::string> words{std::istream_iterator<std::string>{input},
                                  std::istream_iterator<std::string>{}};
    if (!input.eof() || input.bad()) throw std::runtime_error{"input failed"};

    // 先把所有单词存进 vector 再排序；读取流的迭代器不能直接跳到任意单词，不能交给 sort。
    std::ranges::sort(words);
    std::ofstream output{target};
    if (!output) throw std::runtime_error{"output open failed"};
    std::ranges::unique_copy(words, std::ostream_iterator<std::string>{output, "\n"});

    // 关闭时还会把缓冲内容写入文件，可能在这时失败，所以 close 后继续检查。
    output.close();
    if (!output) throw std::runtime_error{"output failed"};
    std::ifstream result{target};

    // 逐字符读回文件，连换行一起检查，确认文件里实际写了什么。
    const std::string content{std::istreambuf_iterator<char>{result}, std::istreambuf_iterator<char>{}};

    assert(content == "apple\nbanana\npear\n");

    std::cout << content;
} catch (const std::exception& error) {
    std::cerr << error.what() << '\n';

    return 1;
}
```

实际输出：

```text
apple
banana
pear
```

运行方式（从本目录根部执行）：

```bash
cmake -B build
cmake --build build --target 13_03_01_cpp20_file_word_sort_and_cleanup
ctest --test-dir build --output-on-failure -R "^(13_03_01_cpp20_file_word_sort_and_cleanup)$"
```

## 13.4 谓词的使用（Use of Predicates）

原书第 181—181 页；PDF 第 194—194 页。

**原书片段与必要补全**（书第181页）。

```cpp
struct Greater_than {
    int val;
    Greater_than(int v) : val{v} {}
    bool operator()(const pair<string,int>& r) const { return r.second > val; }
};
// m: map<string,int>。
auto p = ranges::find_if(m,Greater_than{42});
auto p2 = ranges::find_if(m,[](const auto& r){ return r.second > 42; });
```

保留原书 pair<string,int> 参数；map 实际元素为 pair<const string,int>，它可以转换生成临时副本，但会复制键。下方 GreaterThan 改为实际元素类型，避免该拷贝。两种谓词仍查找映射值大于 42 的首项。


要查找“值大于 42”，可以写一个返回 true/false 的检查，这叫谓词（predicate）。
find 查指定值，find_if 则逐个调用检查，返回第一个得到 true 的位置。
找不到时，find_if 也返回 end。

谓词可以是保存状态的函数对象，也可以是 lambda。
原书示例在 `map<string,int>` 中找映射值大于 42 的条目。
遍历顺序由键决定，与映射整数的大小无关。

`map` 的元素是 `pair<const string,int>`。
函数对象参数应匹配这一类型，或使用通用引用参数。
这样就不必为检查创建键值对的临时副本。

示例的函数对象用成员保存 42，lambda 用捕获保存同一个阈值。
检查时只能读取元素，不能顺便修改它。
用于排序的比较还必须遵守严格弱序规则，见 §14.5.1。

补充示例：[13_04_predicate_object_lambda_and_map_values.cpp](../examples/13_algorithms/13_04_predicate_object_lambda_and_map_values.cpp)。完整模块补充：C++23；不含模块导入：C++20。

```cpp
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20。
// 对应《A Tour of C++》第三版 §13.4，原书第 181—181 页。
#include <cassert>

import std;

// 保存 threshold，用它检查条目的值是否更大；不修改条目的姓名或整数。
struct GreaterThan {
    int threshold;

    // 参数类型和 map 的实际条目一致；用引用读取，不复制姓名字符串。
    bool operator()(const std::pair<const std::string, int>& entry) const
    {
        return entry.second > threshold;
    }
};

int main()
{
    const std::map<std::string, int> values{{"alpha", 10}, {"beta", 50}, {"gamma", 100}};

    // map 按姓名顺序遍历，beta 是首个值大于 42 的条目；这不表示整数值已经排序。
    const auto object_result = std::ranges::find_if(values, GreaterThan{42});
    const int threshold = 42;
    const auto lambda_result = std::ranges::find_if(values, [threshold](const auto& entry) {
        return entry.second > threshold;
    });

    assert(object_result != values.end() && object_result == lambda_result);

    // 先确认确实找到条目，再用 -> 读取姓名和整数。
    std::cout << object_result->first << ": " << object_result->second << '\n';

    assert(std::ranges::find_if(values, GreaterThan{200}) == values.end());

    std::cout << "missing threshold found=false\n";
}
```

实际输出：

```text
beta: 50
missing threshold found=false
```

运行方式（从本目录根部执行）：

```bash
cmake -B build
cmake --build build --target 13_04_predicate_object_lambda_and_map_values
ctest --test-dir build --output-on-failure -R "^(13_04_predicate_object_lambda_and_map_values)$"
```

## 13.5 算法概览（Algorithm Overview）

原书第 181—183 页；PDF 第 194—196 页。

通常所说的算法，是解决问题的一组有限、明确的操作规则。
原书引用 Knuth 的五项特征：有限、确定、输入、输出和有效。
该定义出自 [Knuth,1968,§1.1]；effectiveness 指每步可按有限的基本操作有效执行。
标准库把这些通用操作写成函数模板，传入一段元素就能调用。

主要头文件为 `<algorithm>` 和 `<numeric>`。
传首尾迭代器的传统算法位于 `std`；能接收整段范围、并在编译时检查使用要求的范围算法位于 `std::ranges`。
使用头文件方式时，范围算法也要包含对应算法头文件，不能只靠别的头文件恰好间接包含它。

| 原书算法清单 | 行为 |
|---|---|
| `for_each(b,e,f)` | 对每个元素调用函数，传统版本返回函数对象 |
| `find(b,e,x)` | 查找首个等于 x 的元素 |
| `find_if(b,e,f)` | 从头调用 f，查找第一个返回 true 的元素 |
| `count(b,e,x)` | 统计等于 x 的元素数量 |
| `count_if(b,e,f)` | 统计 f 返回 true 的元素数量 |
| `replace(b,e,x,y)` | 把等于 x 的元素替换为 y |
| `replace_if(b,e,f,y)` | 把 f 返回 true 的元素改成 y |
| `copy(b,e,out)` | 从 out 起逐项赋值，返回最后写入位置之后 |
| `copy_if(b,e,out,f)` | 只复制 f 返回 true 的元素 |
| `move(b,e,out)` | 移动到输出序列 |
| `unique_copy(b,e,out)` | 逐项复制，相邻值相同时只复制一项 |
| `sort(b,e)` | 使用默认顺序排序 |
| `sort(b,e,f)` | 用 f 决定先后；f 必须遵守严格弱序规则 |
| `equal_range(b,e,x)` | 找出与 x 比较等价的一段；输入要满足同一比较关系的分区条件 |
| `merge(b,e,b2,e2,out)` | 合并两个已按默认关系排序的序列 |
| `merge(b,e,b2,e2,out,f)` | 按相同比较器合并两个已排序序列 |

范围版本通常能直接接收容器等范围对象，有些返回值里会同时记录多个结果。
例如 ranges::copy 同时返回输入和输出走到的位置，不只是输出末尾。

`ranges::equal_range` 返回子范围。
通常先按同一比较器排好序，再用它查找等价项。
完整排序不是 equal_range 的唯一可用条件：相对 x 满足所需分区也可以，即排在 x 前的项、与 x 等价的项、排在 x 后的项依次集中在一起。

算法可作用于容器、字符串和内置数组。
`replace`、`sort` 等改变元素值，但不直接改变容器大小。
增删需要容器操作，或 `back_inserter` 等了解容器的适配器。

算法 move 会逐个把元素内容移动到目标；单参数 `std::move(x)` 只是转换表达式，作用不同。
移动完，源元素还在，具体剩下什么内容要看该类型的移动规则。
目标要先有足够可写元素，或者用插入迭代器逐个追加。

原书先将向量中的每个元素平方，再对前三个元素取平方根。
浮点结果转整数会截断，本例用显式转换说明这一点。
示例不依赖浮点精确相等的断言。

标准算法通常经过较充分的设计和验证。写循环前，先找有没有现成算法。
但仍要给对范围、按要求提供比较器，并确保目标有足够元素可写。库算法不会自动修复这些错误。

补充示例：[13_05_algorithm_inventory_and_sequence_mutation.cpp](../examples/13_algorithms/13_05_algorithm_inventory_and_sequence_mutation.cpp)。完整模块补充：C++23；不含模块导入：C++20。

```cpp
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20。
// 对应《A Tour of C++》第三版 §13.5，原书第 181—183 页。
#include <cassert>

import std;

int main()
{
    std::vector<int> values{0, 1, 2, 3, 4, 5};
    std::ranges::for_each(values, [](int& value) { value *= value; });

    // 这里只处理下标 0、1、2，不包含下标 3；后三项仍保留平方值。
    std::for_each(values.begin(), values.begin() + 3, [](int& value) {
        value = static_cast<int>(std::sqrt(static_cast<double>(value)));
    });

    assert(values.size() == 6);

    for (std::size_t index = 0; index < values.size(); ++index)
        std::cout << (index == 0 ? "" : " ") << values[index];
    std::cout << '\n';

    const std::vector<int> input{1, 2, 2, 3, 4};

    assert(std::ranges::count(input, 2) == 2);
    assert(std::ranges::count_if(input, [](int value) { return value % 2 == 0; }) == 3);

    auto replaced = input;
    std::ranges::replace(replaced, 2, 20);
    std::ranges::replace_if(replaced, [](int value) { return value > 10; }, 2);

    assert(replaced == input);

    std::vector<int> even;
    std::ranges::copy_if(input, std::back_inserter(even), [](int value) { return value % 2 == 0; });
    std::vector<int> merged;
    const std::vector<int> more{0, 2, 5};

    // 两份输入都已升序排列；merge 合并后仍是升序，也保留重复的 2，后面才能按这个顺序查找。
    std::ranges::merge(input, more, std::back_inserter(merged));
    const auto equal = std::ranges::equal_range(merged, 2);

    assert(std::ranges::distance(equal) == 3 && even.size() == 3);

    // 先给 target 创建两个字符串供赋值；move 不会把 source 的两个元素删掉。
    std::vector<std::string> source{"red", "blue"}, target(source.size());
    std::ranges::move(source, target.begin());

    // 源字符串移动后还能正常销毁或重新赋值，但内容未指定；不假定它们一定变空。
    assert(source.size() == 2 && target[0] == "red" && target[1] == "blue");

    auto descending = merged;
    std::ranges::sort(descending, std::greater<>{});

    // 前面按 greater 排成降序，这里也用 greater 检查，不能按默认升序检查。
    assert(std::ranges::is_sorted(descending, std::greater<>{}));

    std::cout << "even count=" << even.size() << " equal twos=" << std::ranges::distance(equal) << '\n';
    std::cout << "sum=" << std::accumulate(input.begin(), input.end(), 0) << '\n';
}
```

实际输出：

```text
0 1 2 9 16 25
even count=3 equal twos=3
sum=12
```

运行方式（从本目录根部执行）：

```bash
cmake -B build
cmake --build build --target 13_05_algorithm_inventory_and_sequence_mutation
ctest --test-dir build --output-on-failure -R "^(13_05_algorithm_inventory_and_sequence_mutation)$"
```

## 13.6 并行算法（Parallel Algorithms）

原书第 183—183 页；PDF 第 196—196 页。

**原书片段与必要补全**（书第183页）。

```cpp
// v 要能直接跳到指定位置；execution 提供执行策略。
sort(v.begin(),v.end());
sort(execution::seq,v.begin(),v.end());
sort(execution::par,v.begin(),v.end());
sort(execution::par_unseq,v.begin(),v.end());
void sort_range(auto pol, ranges::random_access_range auto& r)
{
    sort(pol,r.begin(),r.end());
}
```

原书包装器叫 sort；这里加名称后缀，避免和标准排序重名。
random_access_range 只说明可以直接跳到某个位置，不保证 begin/end 类型相同，也不保证元素能排序。完整例另外检查 common_range、sortable 和策略类型。
它用 ranges 的 begin/end 取得访问位置，不要求范围一定有成员 begin/end。


各项计算互不依赖时，可以允许实现同时处理多项。
并行执行可以让多个线程工作；向量化可以让一个线程的一条指令处理多份数据，叫 SIMD（单指令多数据）。

| 缩写 | 英文全称 |
|---|---|
| SIMD | Single Instruction, Multiple Data |

| `<execution>` 中的策略 | 语义 | 引入版本 |
|---|---|---|
| `execution::seq` | 顺序执行 | C++17 |
| `execution::par` | 允许多个线程同时工作，但不保证实际创建线程 | C++17 |
| `execution::unseq` | 允许同一线程中的调用非顺序执行，可用于向量化 | C++20 |
| `execution::par_unseq` | 允许多个线程工作，各线程中的调用还可非顺序执行 | C++17 |

不传策略的 sort 是普通顺序版本。
传 par 只是允许并行，传 unseq 只是允许非顺序执行；实现仍可能顺序运行，也不保证使用 SIMD。
排序结果正确，不能证明真的创建了多个线程。

是否值得并行，取决于算法、数据量、硬件和当前负载。
性能收益必须测量，不能只根据策略名称推断。
本例只断言排序结果，不在输出中声明执行线程数。

C++23 的标准范围算法还不能直接接收执行策略。
需要时，可以先写一个接收范围的包装函数，在里面调用带策略的传统 sort。
本例检查随机访问、begin/end 同型和 sortable，确保实际调用能成立。

原书清单中的多种算法支持执行策略。
`equal_range` 未提供策略重载；不要统一套用策略。
数值归约另见 §17.3.1。

并行调用的函数不能未经同步同时修改共享数据，也不能形成互相等待的死锁。
使用 unseq 或 par_unseq 时，调用还可能在同一线程中交错执行，不能使用互斥锁等向量化不安全操作。

“非顺序”说的是各次函数调用如何执行，不是让 sort 输出乱序结果。
使用标准执行策略时，用户函数抛异常会调用 terminate 终止程序，不会像普通算法那样把异常交给外层 catch。
算法申请空间失败仍可能抛出 bad_alloc。

**本机支持条件：**
本机 LLVM 20 和 Apple Clang 21 的 libc++ 实验策略接口均需 `-fexperimental-library`。

它启用标准库组件，本例无需第三方 TBB。
当前实现允许顺序后端；测试不要求多线程执行。

补充示例：[13_06_execution_policies_and_constrained_sort.cpp](../examples/13_algorithms/13_06_execution_policies_and_constrained_sort.cpp)。完整模块补充：C++23；不含模块导入：C++20。

```cpp
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20。
// 对应《A Tour of C++》第三版 §13.6，原书第 183—183 页。
#include <cassert>

import std;

// 函数会把 range 改成升序；begin/end 要是同一类型，迭代器还要能直接跳到任意位置。
// 使用标准执行策略时，用户操作抛异常会调用 terminate 终止程序；申请空间失败仍可能抛出 bad_alloc。
template<class Policy, std::ranges::random_access_range R>
    requires std::is_execution_policy_v<std::remove_cvref_t<Policy>>
          && std::ranges::common_range<R>
          && std::sortable<std::ranges::iterator_t<R>>
void policy_sort(Policy&& policy, R& range)
{
    std::sort(std::forward<Policy>(policy), std::ranges::begin(range), std::ranges::end(range));
}

int main()
{
    const std::vector<int> input{5, 1, 4, 2, 3};
    auto sequential = input, parallel = input, unsequenced = input, both = input;
    policy_sort(std::execution::seq, sequential);

    // par 允许多个线程工作，但实现也可以只顺序执行；这里的数据量只适合检查排序结果。
    policy_sort(std::execution::par, parallel);
    policy_sort(std::execution::unseq, unsequenced);

    policy_sort(std::execution::par_unseq, both);

    assert(std::ranges::is_sorted(sequential));
    assert(parallel == sequential && unsequenced == sequential && both == sequential);

    // 四种结果应该一致；结果一致不说明实现真的用了多个线程。
    for (std::size_t index = 0; index < parallel.size(); ++index)
        std::cout << (index == 0 ? "" : " ") << parallel[index];
    std::cout << "\nall four policy results agree\n";
}
```

实际输出：

```text
1 2 3 4 5
all four policy results agree
```

运行方式（从本目录根部执行）：

```bash
cmake -B build
cmake --build build --target 13_06_execution_policies_and_constrained_sort
ctest --test-dir build --output-on-failure -R "^(13_06_execution_policies_and_constrained_sort)$"
```

## 13.7 建议（Advice）

原书第 183—184 页；PDF 第 196—197 页。

1. STL 算法处理一段或多段元素。
2. 传统算法通常从 first 处理到 last 之前，不处理 last。
3. 可以为特殊需求定义自己的迭代器。
4. 许多算法也可作用于输入和输出流。
5. 查找不到时，通常返回 end；先检查再读取结果。
6. 算法可以改变元素值，但不会自己插删输入容器的元素。
7. 写循环时，先考虑通用算法能否表达该操作。
8. 用类型别名简化复杂的类型拼写。
9. 把检查条件写成谓词或函数对象，就能让标准算法处理自己的条件。
10. 检查条件时不要修改正在检查的元素。
11. 熟悉标准算法，并优先使用它们，减少手工编写循环。

补充示例：[13_07_algorithm_search_and_insert_output.cpp](../examples/13_algorithms/13_07_algorithm_search_and_insert_output.cpp)。完整模块补充：C++23；不含模块导入：C++20。

```cpp
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20。
// 对应《A Tour of C++》第三版 §13.7，原书第 183—184 页。
#include <cassert>

import std;

int main()
{
    const std::vector<int> values{1, 2, 3, 4};
    std::vector<int> selected;

    // lambda 只检查是否为偶数；back_inserter 负责向 selected 追加新元素。
    std::ranges::copy_if(values, std::back_inserter(selected), [](int value) {
        return value % 2 == 0;
    });

    // 找不到 9 时返回 end；后面只检查这个结果，不能用 *missing 读取元素。
    const auto missing = std::ranges::find(values, 9);

    assert(missing == values.end() && selected == std::vector<int>({2, 4}));

    std::cout << selected[0] << ' ' << selected[1] << '\n';
    std::cout << "not found=" << std::boolalpha << (missing == values.end()) << '\n';
}
```

实际输出：

```text
2 4
not found=true
```

运行方式（从本目录根部执行）：

```bash
cmake -B build
cmake --build build --target 13_07_algorithm_search_and_insert_output
ctest --test-dir build --output-on-failure -R "^(13_07_algorithm_search_and_insert_output)$"
```
