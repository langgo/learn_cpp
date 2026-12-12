# 第 13 章 算法（Algorithms）

> 原书题辞：Do not multiply entities beyond necessity. — William Occam

来源：*A Tour of C++* 第三版，2022 年出版，2023 年版权。

本章对应原书第 173—184 页；PDF 第 186—197 页。

正文保留原书 C++20 主线；后续补充明确标记版本。
完整代码使用显式标准头文件，按 C++23 实际编译运行。
输出为本机实际结果；源文件与代码块内容一致。

原书片段保留类型、任务和数据；省略的应用接口在相邻文字中说明。
除显式头文件或完整程序外，标准库片段以 `import std;`、`using namespace std;` 为上下文；字面量后缀需另引入相应子命名空间。
下方完整补充示例用于补全输入、资源管理或展示边界，不等于逐字原书实现。

## 13.1 引言（Introduction）

原书第 173—175 页；PDF 第 186—188 页。

**原书片段与必要补全**（书第173—175页）。

```cpp
bool operator<(const Entry& x, const Entry& y) { return x.name < y.name; }
// 原书未给==；此处按姓名判等，明确补齐与姓名排序相同的去重键。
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

首个版本要求 lst 预先有足够元素；第二个版本用 back_inserter 追加。原书只按姓名定义 <，不能擅自改成按姓名及号码排序。完整例按姓名去重，同名不同号码留哪一项不由 sort 保证，因此只输出姓名。按姓名和号码整体去重是一项另外的任务。


数据结构需要配合操作才能发挥作用。
除了容器提供的增删和访问，常用操作还有排序、查找和提取子集。
标准库提供这些通用算法。

序列通常用首元素位置和尾后位置表示为半开区间 `[first,last)`。
尾后位置可比较，但不能解引用。
空序列的首尾位置相同。

原书先排序电话簿，再把相邻不同条目复制到链表。
`sort` 使用排序关系，`unique_copy` 默认使用相等关系。
`Entry` 因此需要合适的 `<` 和 `==`。

原书只按姓名定义排序，并省略 `==` 的实现。
本例明确补为按姓名判等；同名条目去重后只输出姓名。
同名条目中的号码由哪一项保留不固定，不应编造固定输出。
按姓名和号码整体去重需要另一种排序与相等规则，属于不同任务。

`unique_copy` 只跳过相邻重复项。
在未排序的序列中，不相邻的重复项不会全部被去除。
只有当排序关系能使待去重的等价项相邻，排序才适合用于全局去重。

只提供目标首迭代器时，算法无法得知目标容量。
写多个元素会覆盖该位置及后续位置。
空链表的 `begin()` 不能用作普通输出目标。

使用 `back_inserter` 可在赋值时调用 `push_back`。
容器会扩展存储空间，避免手写 C 风格内存管理。
按值返回结果可利用拷贝消除或移动。

原书还展示教学用 `Checked_iter`，到达尾后时抛异常。
它用于说明写入检查机制，并不是达到标准库质量要求的完整迭代器。
补充示例通过合法的默认状态和容器一致性检查实现这一意图。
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
    // 原书未定义 ==；这里按姓名判等，与原书按姓名排序的任务一致。
    bool operator==(const Entry& other) const { return name == other.name; }
};
bool operator<(const Entry& left, const Entry& right)
{
    // 保留原书只按姓名排序；并未增加号码排序键。
    return left.name < right.name;
}
std::list<Entry> sorted_unique(std::vector<Entry>& entries)
{
    std::sort(entries.begin(), entries.end());
    std::list<Entry> result;
    // 输出迭代器负责扩展容器；不能把空链表的 begin 当作可写元素。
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

检查迭代器必须在解引用和递增时检查末尾。
默认构造应产生可比较的空状态，避免访问不存在的容器。
比较不同容器的底层迭代器前，先检查容器身份。

本例只演示固定容量检查。
超过容量时，已经写入的内容不会回滚；该操作不具有事务性。
容器扩容等外部修改仍可使迭代器失效。

补充示例：[13_01_cpp20_checked_output_iterator.cpp](../examples/13_algorithms/13_01_cpp20_checked_output_iterator.cpp)。完整模块补充：C++23；不含模块导入：C++20。

```cpp
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20。
// 对应《A Tour of C++》第三版 §13.1，原书第 173—175 页。
#include <cassert>
import std;

template<class C>
class CheckedIter {
public:
    using value_type = typename C::value_type;
    using difference_type = std::ptrdiff_t;
    using iterator_concept = std::forward_iterator_tag;
    using iterator_category = std::forward_iterator_tag;
    CheckedIter() = default;
    explicit CheckedIter(C& container) : container_{&container}, position_{container.begin()} {}
    value_type& operator*() const { check(); return *position_; }
    CheckedIter& operator++() { check(); ++position_; return *this; }
    CheckedIter operator++(int) { auto old = *this; ++*this; return old; }
    friend bool operator==(const CheckedIter& left, const CheckedIter& right)
    {
        if (left.container_ != right.container_) return false;
        return !left.container_ || left.position_ == right.position_;
    }
private:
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
    std::vector<int> target(2);
    bool caught = false;
    try {
        std::ranges::copy(source, CheckedIter{target});
    } catch (const std::out_of_range&) {
        caught = true;
        std::cout << "checked output exhausted\n";
    }
    // 错误在第三次写入前报告；前两次写入仍然生效。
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

指针版本加 _ptr 后缀便于并列；原书都叫 find_all。PDF 第189页字符串专用版本声明返回 vector<string::iterator>，局部却是 vector<char*>，不能保证这两种类型相同；应统一为迭代器并 push_back(p)，或把返回类型也改为 vector<char*>。完整例保留 Mary、链表数据和 red/green/vert 修改任务；指针方案要求真实左值元素。


`begin`、`end` 提供容器边界，许多算法还会返回元素位置。
`find` 返回首个匹配元素；未找到时返回输入范围的末尾。
必须先确认返回值不等于末尾，再将其解引用。

`has_c` 可用 `find(...) != end()` 表达。
需要所有匹配位置时，可收集一组迭代器再按值返回。
若要修改这些位置上的元素，输入容器必须是非 const 对象。

原书用字符串中所有 `a` 的位置说明这一机制。
返回的位置引用原字符串，不拥有该字符串。
原字符串必须仍存在，且不能发生使迭代器失效的修改。

泛型版本用 `typename C::iterator` 命名依赖类型。
`typename` 告诉编译器该成员是类型而不是值。
`ranges::iterator_t<C>` 也可用于没有成员类型的范围。

另一个版本用范围 for 收集元素地址。
`ranges::range_value_t<C>` 表示范围的值类型。
简化别名需写成 `typename T::value_type`；数组没有该成员。

取地址的方案要求元素访问返回真正的左值引用。
`vector<bool>` 等代理引用不能直接套用普通元素指针版本。
示例保留通用迭代器方案，再演示字符串地址方案。

这些方案可作用于字符串、链表和字符串向量。
示例把全部 `green` 原地改为 `vert`。
修改元素值与改变容器结构不同，但仍须核对相应的失效规则。

迭代器把存储与算法分开。
算法通过迭代器访问元素，不需知道节点或连续内存布局。
容器只需提供迭代器，无需知道具体运行哪个算法。

补充示例：[13_02_find_all_iterators_and_mutable_locations.cpp](../examples/13_algorithms/13_02_find_all_iterators_and_mutable_locations.cpp)。完整模块补充：C++23；不含模块导入：C++20。

```cpp
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20。
// 对应《A Tour of C++》第三版 §13.2，原书第 175—178 页。
#include <cassert>
import std;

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
    // 原容器未扩容或删除元素，保存的迭代器仍可访问对应字符串对象。
    for (auto position : find_all(colors, std::string{"green"})) *position = "vert";
    for (const auto& color : colors) std::cout << color << '\n';
    std::vector<std::ranges::range_value_t<std::string>*> pointers;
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

迭代器是对象，其内部表示取决于容器和用途。
连续容器的迭代器可能是指针，也可能包含容器和位置索引。
后者便于实现调试检查；标准不规定必须采用哪一种。

链表迭代器通常保存节点位置。
节点链接提供下一个元素的位置，仅有元素地址不足以遍历链表。
迭代器的表示可以不同，操作名和语义保持一致。

`++` 前进，`*` 访问当前位置。
遵守相应规则的对象即可形成某类迭代器。
`forward_iterator`、`random_access_iterator` 等概念用于区分迭代能力。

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
    // 数组没有 iterator 成员类型，但 iterator_t 仍可取得指针类型。
    using ArrayIterator = std::ranges::iterator_t<int[3]>;
    static_assert(std::same_as<ArrayIterator, int*>);
    auto vector_position = contiguous.begin() + 2;
    auto list_position = linked.begin();
    std::advance(list_position, 2);
    assert(*vector_position == 'e' && *list_position == 'e');
    std::cout << "vector=" << *vector_position << " list=" << *list_position << '\n';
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
// 原书文件任务；补齐import、限定范围算法及打开/关闭失败检查。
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

此程序会写入用户指定目标文件，验证时只使用任务临时目录的文件。原书还给出 `set<string> b{ii,eos}; ranges::copy(b,oo);`，以及在构造/调用处直接写流迭代器的更短版本。下方内存流和自清理文件程序是固定输入的完整对照，保留两种收集算法。PDF 第193页 `using ranges::copy(v,oo);` 是非法using声明，正确写法为 `using ranges::copy;`。


序列不仅可以由容器提供。
输入流产生值序列，输出流接收值序列。
流迭代器让算法处理这些序列。

`ostream_iterator<T>` 指定流与输出值类型。
向 `*out` 赋值会输出值；递增仅维持输出迭代器接口。
可提供分隔符，让每次赋值附带换行或空格。

`istream_iterator<T>{input}` 从流提取值。
默认构造的输入流迭代器表示输入结束。
这种迭代器是单遍输入迭代器，不能要求重复遍历。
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

两种方式输出相同，但插入、排序和内存成本不同。
直接在调用处构造迭代器，可省去只用一次的名字；是否更清晰取决于上下文。
范围版本显式写 `std::ranges::copy`，避免命名查找混淆。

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
    ++greeting;
    *greeting = "world!\n";
    std::istringstream input{"pear apple pear banana apple"};
    // 结束迭代器不连接流；首次构造输入迭代器即提取第一个单词。
    std::vector<std::string> words{std::istream_iterator<std::string>{input},
                                   std::istream_iterator<std::string>{}};
    assert(input.eof());
    std::ranges::sort(words);
    std::ostringstream vector_output;
    std::ranges::unique_copy(words, std::ostream_iterator<std::string>{vector_output, "\n"});
    std::istringstream second_input{"pear apple pear banana apple"};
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

只清理本例明确创建成功的目录。
清理采用尽力而为的策略，包括分配异常在内的异常都不应传播出析构函数。

补充示例：[13_03_01_cpp20_file_word_sort_and_cleanup.cpp](../examples/13_algorithms/13_03_01_cpp20_file_word_sort_and_cleanup.cpp)。完整模块补充：C++23；不含模块导入：C++20。

```cpp
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20。
// 对应《A Tour of C++》第三版 §13.3.1，原书第 179—181 页。
#include <cassert>
import std;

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
    ~TaskDirectory() noexcept
    {
        // error_code 只接收文件系统错误；分配异常也不能传播出析构函数。
        try {
            std::error_code error;
            std::filesystem::remove_all(path_, error);
        } catch (...) {
            // 仅尽力清理自己的目录，失败不覆盖正在传播的异常。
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
    std::ranges::sort(words);
    std::ofstream output{target};
    if (!output) throw std::runtime_error{"output open failed"};
    std::ranges::unique_copy(words, std::ostream_iterator<std::string>{output, "\n"});
    output.close();
    if (!output) throw std::runtime_error{"output failed"};
    std::ifstream result{target};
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


谓词（predicate）表示元素是否满足条件。
`find` 查找指定值；`find_if` 查找首个使谓词为真的元素。
未找到匹配元素时，`find_if` 同样返回末尾。

谓词可以是保存状态的函数对象，也可以是 lambda。
原书示例在 `map<string,int>` 中找映射值大于 42 的条目。
遍历顺序由键决定，与映射整数的大小无关。

`map` 的元素是 `pair<const string,int>`。
函数对象参数应匹配这一类型，或使用通用引用参数。
这样就不必为检查创建键值对的临时副本。

示例中函数对象保存阈值，lambda 捕获同一阈值。
谓词只读取参数，不修改被检查的元素。
排序谓词另有严格弱序的语义要求，见 §14.5.1。

补充示例：[13_04_predicate_object_lambda_and_map_values.cpp](../examples/13_algorithms/13_04_predicate_object_lambda_and_map_values.cpp)。完整模块补充：C++23；不含模块导入：C++20。

```cpp
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20。
// 对应《A Tour of C++》第三版 §13.4，原书第 181—181 页。
#include <cassert>
import std;

struct GreaterThan {
    int threshold;
    bool operator()(const std::pair<const std::string, int>& entry) const
    {
        // 参数匹配 map 的实际 value_type，避免复制键字符串。
        return entry.second > threshold;
    }
};

int main()
{
    const std::map<std::string, int> values{{"alpha", 10}, {"beta", 50}, {"gamma", 100}};
    const auto object_result = std::ranges::find_if(values, GreaterThan{42});
    const int threshold = 42;
    const auto lambda_result = std::ranges::find_if(values, [threshold](const auto& entry) {
        return entry.second > threshold;
    });
    assert(object_result != values.end() && object_result == lambda_result);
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
标准库算法是作用于元素序列的函数模板。

主要头文件为 `<algorithm>` 和 `<numeric>`。
传统算法位于 `std`；受概念约束的范围算法位于 `std::ranges`。
范围算法声明也需要相应算法头文件，不能只依赖传递包含。

| 原书算法清单 | 行为 |
|---|---|
| `for_each(b,e,f)` | 对每个元素调用函数，传统版本返回函数对象 |
| `find(b,e,x)` | 查找首个等于 x 的元素 |
| `find_if(b,e,f)` | 查找首个满足谓词的元素 |
| `count(b,e,x)` | 统计等于 x 的元素数量 |
| `count_if(b,e,f)` | 统计满足谓词的元素数量 |
| `replace(b,e,x,y)` | 把等于 x 的元素替换为 y |
| `replace_if(b,e,f,y)` | 把满足谓词的元素替换为 y |
| `copy(b,e,out)` | 复制到输出序列，返回输出尾后位置 |
| `copy_if(b,e,out,f)` | 复制满足谓词的元素 |
| `move(b,e,out)` | 移动到输出序列 |
| `unique_copy(b,e,out)` | 复制并跳过相邻相等项 |
| `sort(b,e)` | 使用默认顺序排序 |
| `sort(b,e,f)` | 使用严格弱序比较器排序 |
| `equal_range(b,e,x)` | 在已按同一关系分区的序列中取得等价子区间 |
| `merge(b,e,b2,e2,out)` | 合并两个已按默认关系排序的序列 |
| `merge(b,e,b2,e2,out,f)` | 按相同比较器合并两个已排序序列 |

范围版本可直接接收范围，返回值常为结构化结果。
`ranges::copy` 返回输入和输出位置，不只输出位置。

`ranges::equal_range` 返回子范围。
其常见用途是在按同一比较关系排序的序列中查找等价项。

算法可作用于容器、字符串和内置数组。
`replace`、`sort` 等改变元素值，但不直接改变容器大小。
增删需要容器操作，或 `back_inserter` 等了解容器的适配器。

算法 `move` 与表示右值转换的 `std::move(x)` 是不同重载。
移动后的源元素仍然存在，其状态遵循元素类型的移动规则。
输出目标必须有足够空间，或使用插入迭代器。

原书先将向量中的每个元素平方，再对前三个元素取平方根。
浮点结果转整数会截断，本例用显式转换说明这一点。
示例不依赖浮点精确相等的断言。

标准算法通常经过更充分的设计和验证。
写循环前，先检查能否用通用算法表达。
使用时仍须满足范围、比较关系和输出容量的前置条件。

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
    std::ranges::merge(input, more, std::back_inserter(merged));
    const auto equal = std::ranges::equal_range(merged, 2);
    assert(std::ranges::distance(equal) == 3 && even.size() == 3);
    // 预先构造足够的输出元素；算法 move 不删除源容器中的元素。
    std::vector<std::string> source{"red", "blue"}, target(source.size());
    std::ranges::move(source, target.begin());
    assert(source.size() == 2 && target[0] == "red" && target[1] == "blue");
    auto descending = merged;
    std::ranges::sort(descending, std::greater<>{});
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
// v是支持随机访问的序列；执行策略来自execution。
sort(v.begin(),v.end());
sort(execution::seq,v.begin(),v.end());
sort(execution::par,v.begin(),v.end());
sort(execution::par_unseq,v.begin(),v.end());
void sort_range(auto pol, ranges::random_access_range auto& r)
{
    sort(pol,r.begin(),r.end());
}
```

原书包装器叫 sort；这里加名称后缀以免与标准排序名称混淆。random_access_range 不保证首尾同型、成员 begin/end 或 sortable；完整例另加 common_range、sortable 及策略检查，并用 ranges 定制点满足实际传统重载要求。


数据项之间的计算独立时，可请求并行或向量化执行。
并行可使用多个线程；向量化可在一个线程中使用 SIMD。
SIMD 表示单指令多数据。

| 缩写 | 英文全称 |
|---|---|
| SIMD | Single Instruction, Multiple Data |

| `<execution>` 中的策略 | 语义 | 引入版本 |
|---|---|---|
| `execution::seq` | 顺序执行 | C++17 |
| `execution::par` | 允许并行 | C++17 |
| `execution::unseq` | 允许非顺序的向量化执行 | C++20 |
| `execution::par_unseq` | 允许并行和非顺序执行 | C++17 |

不带策略的 `sort` 为普通顺序版本。
策略规定允许的执行方式，不保证一定使用多个线程或 SIMD。
实现可选择顺序执行；不能用排序成功证明发生了并行。

是否值得并行，取决于算法、数据量、硬件和当前负载。
性能收益必须测量，不能只根据策略名称推断。
本例只断言排序结果，不在输出中声明执行线程数。

C++23 没有带执行策略的标准范围算法重载。
可写受约束包装，再调用传统迭代器版本。
本例要求随机访问、同型首尾和 `sortable`，与实际调用的接口一致。

原书清单中的多种算法支持执行策略。
`equal_range` 未提供策略重载；不要统一套用策略。
数值归约另见 §17.3.1。

并行回调应避免数据竞争和死锁。
非顺序执行策略下，还须避免互斥锁等向量化不安全操作。

“非顺序”描述调用之间的求值关系，不改变 sort 的排序任务。
使用这些策略时，用户回调抛出的异常通常会触发 `terminate`，不会按普通方式传播。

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

template<class Policy, std::ranges::random_access_range R>
    requires std::is_execution_policy_v<std::remove_cvref_t<Policy>>
          && std::ranges::common_range<R>
          && std::sortable<std::ranges::iterator_t<R>>
void policy_sort(Policy&& policy, R& range)
{
    // 传统策略重载需要同型首尾迭代器及随机访问能力。
    std::sort(std::forward<Policy>(policy), std::ranges::begin(range), std::ranges::end(range));
}

int main()
{
    const std::vector<int> input{5, 1, 4, 2, 3};
    auto sequential = input, parallel = input, unsequenced = input, both = input;
    policy_sort(std::execution::seq, sequential);
    policy_sort(std::execution::par, parallel);
    policy_sort(std::execution::unseq, unsequenced);
    policy_sort(std::execution::par_unseq, both);
    assert(std::ranges::is_sorted(sequential));
    assert(parallel == sequential && unsequenced == sequential && both == sequential);
    // 结果不依赖执行顺序，也不据此推断实际使用多个线程。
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

1. STL 算法作用于一个或多个元素序列。
2. 输入序列通常由迭代器对定义半开区间。
3. 可以为特殊需求定义自己的迭代器。
4. 许多算法也可作用于输入和输出流。
5. 搜索未匹配时，通常返回输入范围的末尾。
6. 算法不直接增加或删除输入容器的元素。
7. 写循环时，先考虑通用算法能否表达该操作。
8. 用类型别名简化复杂的类型拼写。
9. 通过谓词和函数对象扩展标准算法的用途。
10. 谓词不得修改它所检查的参数。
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
    std::ranges::copy_if(values, std::back_inserter(selected), [](int value) {
        // 谓词只读取值，输出迭代器负责构造新元素。
        return value % 2 == 0;
    });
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
