# 第 12 章 容器（Containers）

> 原书题辞：It was new. It was singular. It was simple. It must succeed! — H. Nelson

来源：*A Tour of C++* 第三版，2022 年出版，2023 年版权。

本章对应原书第 157—172 页；PDF 第 170—185 页。

正文保留原书 C++20 主线；后续补充明确标记版本。
完整代码使用显式标准头文件，按 C++23 实际编译运行。
输出为本机实际结果；源文件与代码块内容一致。

原书片段保留类型、任务和数据；省略的应用接口在相邻文字中说明。
除显式头文件或完整程序外，标准库片段以 `import std;`、`using namespace std;` 为上下文；字面量后缀需另引入相应子命名空间。
下方完整补充示例用于补全输入、资源管理或展示边界，不等于逐字原书实现。

## 12.1 引言（Introduction）

原书第 157—158 页；PDF 第 170—171 页。

大多数计算先建立值的集合，再处理其中的值。
读入字符形成字符串，再输出字符串，就是一个例子。
以保存对象为主要目的的类称为容器（container）。

选择适合任务的容器并为其提供基本操作，是程序设计的基础。
本章以电话簿比较保存方式、访问方式和修改成本。
`Entry` 沿用 §11.5 的姓名与号码结构。

用 `int` 保存号码只是为了简化教学。
实际电话号码可能超过 32 位，还可能包含前导零和区号。
实际业务通常应以字符串表示号码。

补充示例：[12_01_phone_book_values_and_traversal.cpp](../examples/12_containers/12_01_phone_book_values_and_traversal.cpp)。完整模块补充：C++23；不含模块导入：C++11。

```cpp
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11。
// 对应《A Tour of C++》第三版 §12.1，原书第 157—158 页。
#include <cassert>
import std;

// 条目按值保存姓名；整数号码仅用于容器教学。
struct Entry {
    std::string name;
    int number;
};

int main()
{
    const std::vector<Entry> phone_book{
        {"David Hume", 123456}, {"Karl Popper", 234567},
        {"Bertrand Arthur William Russell", 345678}};
    assert(phone_book.size() == 3);
    // 通过 const 引用遍历，不复制字符串，也不修改条目。
    for (const auto& entry : phone_book)
        std::cout << entry.name << ": " << entry.number << '\n';
}
```

实际输出：

```text
David Hume: 123456
Karl Popper: 234567
Bertrand Arthur William Russell: 345678
```

运行方式（在本教程根目录执行）：

```bash
cmake -B build
cmake --build build --target 12_01_phone_book_values_and_traversal
ctest --test-dir build --output-on-failure -R "^(12_01_phone_book_values_and_traversal)$"
```

## 12.2 vector（vector）

原书第 158—160 页；PDF 第 171—173 页。

**原书片段与必要补全**（书第158—160页）。

```cpp
vector<Entry> phone_book{
    {"David Hume",123456}, {"Karl Popper",234567},
    {"Bertrand Arthur William Russell",345678}
};
void input()
{
    for (Entry e; cin >> e;) phone_book.push_back(e);
}
// 原书Vector<T>的push_back；reserve负责容量管理。
template<typename T>
void Vector<T>::push_back(const T& t)
{
    if (capacity() <= size()) reserve(size() == 0 ? 8 : 2*size());
    construct_at(space,t);
    ++space;
}
```

Entry 的输入输出协议见 §11.5；原书存储含 allocator<T> alloc 和 T* elem/space/last，size=space-elem，capacity=last-elem。这里保留泛型原机制；完整 IntBuffer 只处理 int，并补上释放和增长限制，不能当成原书 Vector 的完整实现。若 t 引用自身元素，reserve 可能使其失效，通用实现须先保护该值。


默认选择 `std::vector<T>` 保存元素序列。
普通 `vector<T>` 连续存储元素，支持快速下标访问。
`vector<bool>` 特殊化不具备普通元素引用和连续存储接口。

原书展示的典型布局记录三个位置：
首元素、已构造元素的尾后位置、已分配空间的末端。
实现也可以用指针和偏移量表示；标准不保证具体布局。

对象还保存分配器（allocator），负责申请和释放存储。
简单的无状态分配器可能不占用独立成员空间。
默认分配器使用通用动态存储机制。

| 写法或操作 | 含义 |
|---|---|
| `vector<int>{1,2,3,4}` | 四个给定元素 |
| `vector<string>{}` | 空序列 |
| `vector<Shape*>(23)` | 23 个空指针元素 |
| `vector<double>(32,9.9)` | 32 个元素，每个为 9.9 |
| `size()` | 已构造元素数 |
| `capacity()` | 当前存储可容纳的元素数 |
| `reserve(n)` | 需要时扩容，不改变元素数 |
| `resize(n)` | 改变元素数，构造或销毁元素 |
| `push_back(x)` | 在末尾复制或移动构造元素 |

尺寸放在圆括号中，元素列表放在花括号中。
按尺寸构造但未给出填充值时，元素采用值初始化。
数值类型初始化为零，指针为空指针，类对象遵循其构造规则。

有效下标为 `[0,size())`。
原书给出下标循环和范围 `for` 两种遍历。
这里采用范围 `for`，避免比较有符号数与容器尺寸。

输入循环先成功解析一个完整条目，再追加到容器。
遇到输入结束或格式错误就停止。
示例用固定输入的内存流展示这一行为。

教学版 `Vector` 在容量用完时扩容，再构造新元素。
原书使用 `construct_at` 在未初始化槽位构造对象。
示意策略在容器为空时分配八个槽位，之后将容量加倍。

这一策略说明了末尾追加为何具有摊还常数复杂度。
标准不保证八个槽位或固定扩容倍数。
单次重新分配仍需移动或复制已有元素。

| 修改 | 迭代器、指针和引用 |
|---|---|
| 发生重新分配 | 全部失效，包括旧 `end()` |
| `reserve` 未重新分配 | 保持有效 |
| 容量足够时追加 | 原有元素有效，旧 `end()` 失效 |
| 无重新分配的中间插入 | 插入位置及其后失效 |
| 删除 | 删除位置及其后失效 |
| 扩大 `resize`，未重新分配 | 原有元素有效，旧 `end()` 失效 |
| 缩小 `resize` | 删除元素及旧尾后位置失效 |

在取得地址之前预留容量，可减少扩容造成的失效。
预留容量不能保证中间插入或删除后的位置仍然有效。
不得再通过失效的迭代器访问元素。

原书指出，凭猜测预留容量，效果往往不如库的增长策略。
性能收益需要测量；作者预留容量主要是为了保持元素地址。
容量不足时，后续追加仍会重新分配。

复制初始化或赋值会复制元素，形成独立的容器。
复制大量元素可能成本较高。
只需访问时传引用；转移资源时可移动；按值返回可消除复制。

通用容器移动后处于有效但未指定的状态。
不能断言所有容器移动后都为空。
若因效率改用其他容器，应先测量相同任务。

补充示例：[12_02_vector_initialization_capacity_and_copy.cpp](../examples/12_containers/12_02_vector_initialization_capacity_and_copy.cpp)。完整模块补充：C++23；不含模块导入：C++11。

```cpp
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11。
// 对应《A Tour of C++》第三版 §12.2，原书第 158—160 页。
#include <cassert>
import std;

int main()
{
    std::vector<int> values{1, 2, 3, 4};
    const std::vector<std::string> empty;
    const std::vector<const int*> pointers(23);
    const std::vector<double> filled(32, 9.9);
    const std::vector<int> sizes(4, 2);
    const std::vector<int> elements{4, 2};
    assert(empty.empty() && pointers[0] == nullptr && filled.size() == 32);
    std::cout << "parentheses=" << sizes.size() << " braces=" << elements.size() << '\n';

    // reserve 只预留存储空间；应在取得元素地址之前调用。
    values.reserve(16);
    int* first = &values.front();
    const auto old_size = values.size();
    values.push_back(5);
    assert(values.size() == old_size + 1 && first == &values.front());
    std::cout << "address retained=" << std::boolalpha << (first == &values.front()) << '\n';
    values.resize(7);
    assert(values[5] == 0 && values[6] == 0);

    // 复制得到独立的元素；修改副本不会修改原元素。
    auto copy = values;
    copy[0] = 99;
    assert(values[0] == 1);
    std::istringstream input{"8 9 stop 10"};
    for (int value; input >> value;)
        values.push_back(value);
    for (std::size_t index = 0; index < values.size(); ++index)
        std::cout << (index == 0 ? "" : " ") << values[index];
    std::cout << '\n';
}
```

实际输出：

```text
parentheses=4 braces=2
address retained=true
1 2 3 4 5 0 0 8 9
```

运行方式（在本教程根目录执行）：

```bash
cmake -B build
cmake --build build --target 12_02_vector_initialization_capacity_and_copy
ctest --test-dir build --output-on-failure -R "^(12_02_vector_initialization_capacity_and_copy)$"
```

补充示例：

补充示例区分“已分配槽位”和“已构造元素”。
`allocator::allocate` 取得存储，`construct_at` 创建对象。
销毁对象后，再通过同一分配器释放存储。

这个类只保存整数，初始容量为八个槽位，随后加倍。
它演示原书的增长机制，不代表标准 vector 的实现或增长保证。
类禁用复制和移动，避免裸资源句柄被复制后重复释放。

补充示例：[12_02_cpp20_allocator_slots_and_geometric_growth.cpp](../examples/12_containers/12_02_cpp20_allocator_slots_and_geometric_growth.cpp)。完整模块补充：C++23；不含模块导入：C++20。

```cpp
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20。
// 对应《A Tour of C++》第三版 §12.2，原书第 158—160 页。
#include <cassert>
import std;

class IntBuffer {
public:
    IntBuffer() = default;
    IntBuffer(const IntBuffer&) = delete;
    IntBuffer& operator=(const IntBuffer&) = delete;
    ~IntBuffer()
    {
        if (size_ != 0) std::destroy_n(elements_, size_);
        if (elements_) allocator_.deallocate(elements_, capacity_);
    }
    void reserve(std::size_t requested)
    {
        if (requested <= capacity_) return;
        // 先取得新存储；分配失败时旧存储仍由本对象拥有。
        int* replacement = allocator_.allocate(requested);
        for (std::size_t index = 0; index < size_; ++index)
            std::construct_at(replacement + index, elements_[index]);
        // int 的构造不抛异常；全部构造完成后再换用新存储。
        if (size_ != 0) std::destroy_n(elements_, size_);
        if (elements_) allocator_.deallocate(elements_, capacity_);
        elements_ = replacement;
        capacity_ = requested;
    }
    void push_back(int value)
    {
        if (size_ == capacity_) {
            const auto maximum = std::allocator_traits<std::allocator<int>>::max_size(allocator_);
            if (capacity_ > maximum / 2) throw std::length_error{"growth exceeds allocator limit"};
            reserve(capacity_ == 0 ? 8 : 2 * capacity_);
        }
        // 只有初始化成功后，该槽位才计入 size。
        std::construct_at(elements_ + size_, value);
        ++size_;
    }
    std::size_t size() const { return size_; }
    std::size_t capacity() const { return capacity_; }
    int at(std::size_t index) const
    {
        if (index >= size_) throw std::out_of_range{"buffer index"};
        return elements_[index];
    }
private:
    std::allocator<int> allocator_;
    int* elements_{};
    std::size_t size_{};
    std::size_t capacity_{};
};

int main()
{
    IntBuffer values;
    values.push_back(0);
    assert(values.size() == 1 && values.capacity() == 8);
    std::cout << "size=" << values.size() << " capacity=" << values.capacity() << '\n';
    for (int value = 1; value < 9; ++value) values.push_back(value);
    assert(values.size() == 9 && values.capacity() == 16);
    for (std::size_t index = 0; index < values.size(); ++index)
        assert(values.at(index) == static_cast<int>(index));
    std::cout << "size=" << values.size() << " capacity=" << values.capacity() << '\n';
}
```

实际输出：

```text
size=1 capacity=8
size=9 capacity=16
```

运行方式（在本教程根目录执行）：

```bash
cmake -B build
cmake --build build --target 12_02_cpp20_allocator_slots_and_geometric_growth
ctest --test-dir build --output-on-failure -R "^(12_02_cpp20_allocator_slots_and_geometric_growth)$"
```

### 12.2.1 元素（Elements）

原书第 160—161 页；PDF 第 173—174 页。

标准容器按值保存其元素类型 `T` 的对象。
插入整数 7 后，容器保存的是值为 7 的整数对象。
这个对象不是对外部整数的隐式引用。

元素可以是内置类型、用户类型、嵌套容器或指针。
具体操作仍要求元素支持相应的构造、移动或赋值。
按值存储较紧凑，能减少访问时的间接寻址。

需要通过虚函数保留类层次的多态行为时，应保存指针。
按值保存基类对象可能发生切片，丢失派生类部分。
若基类是抽象类，则不能直接构造该类型的元素。

| 形式 | 行为 |
|---|---|
| `vector<Shape>` | 不能完整保存不同派生对象 |
| `vector<Shape*>` | 保留动态类型，需另行管理所有权 |
| `vector<unique_ptr<Shape>>` | 保留动态类型并自动释放对象 |

示例使用 C++14 的 `make_unique`。
`unique_ptr` 在 C++11 已提供。
基类析构函数为虚函数，确保经基类指针正确销毁派生对象。

补充示例：[12_02_01_value_elements_and_polymorphic_ownership.cpp](../examples/12_containers/12_02_01_value_elements_and_polymorphic_ownership.cpp)。完整模块补充：C++23；不含模块导入：C++14。

```cpp
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++14。
// 对应《A Tour of C++》第三版 §12.2.1，原书第 160—161 页。
#include <cassert>
import std;

struct Shape {
    virtual ~Shape() = default;
    virtual int sides() const = 0;
};
struct Triangle : Shape {
    int sides() const override { return 3; }
};
struct Square : Shape {
    int sides() const override { return 4; }
};

int main()
{
    int source = 7;
    std::vector<int> values;
    values.push_back(source);
    source = 99;
    assert(values[0] == 7);
    std::cout << "stored=" << values[0] << " source=" << source << '\n';
    // 容器拥有智能指针，智能指针拥有完整的派生对象。
    std::vector<std::unique_ptr<Shape>> shapes;
    shapes.push_back(std::make_unique<Triangle>());
    shapes.push_back(std::make_unique<Square>());
    assert(shapes[0]->sides() == 3 && shapes[1]->sides() == 4);
    for (const auto& shape : shapes)
        std::cout << "sides=" << shape->sides() << '\n';
}
```

实际输出：

```text
stored=7 source=99
sides=3
sides=4
```

运行方式（在本教程根目录执行）：

```bash
cmake -B build
cmake --build build --target 12_02_01_value_elements_and_polymorphic_ownership
ctest --test-dir build --output-on-failure -R "^(12_02_01_value_elements_and_polymorphic_ownership)$"
```

### 12.2.2 范围检查（Range Checking）

原书第 161—162 页；PDF 第 174—175 页。

**原书片段与必要补全**（书第161—162页）。

```cpp
// Checked_iter依赖§13.1的教学检查迭代器。
template<typename T>
struct Vec : vector<T> {
    using vector<T>::vector;
    T& operator[](int i) { return vector<T>::at(i); }
    const T& operator[](int i) const { return vector<T>::at(i); }
    auto begin() { return Checked_iter<vector<T>>{*this}; }
    auto end() { return Checked_iter<vector<T>>{*this,vector<T>::end()}; }
};
```

保留原书下标与遍历两类适配。完整例只适配下标，检查输出迭代器另在 §13.1；该简化不代表原书删去了 begin/end。原书用 Vec<Entry> 测试 `book[book.size()]={"Joe",999999}`，此调用应抛异常；完整例用 int 展示同一边界，属于补充输入。


需要保证范围检查时，使用 `vector::at`。
`operator[]` 不保证检查；访问 `book[book.size()]` 越界。
在本章采用的 C++23 中，这种越界访问具有未定义行为。

`at(i)` 在越界时抛出 `std::out_of_range`。
原书的 `Vec` 继承 `vector`，把下标转发给 `at`。
它还通过教学用的 `Checked_iter` 改写遍历接口。

这里保留下标适配的意图；检查输出迭代器见 §13.1。
`Vec` 是教学适配，不能视为完整的容器调试实现。
原书返回 `T&` 的下标版本要求真实元素引用，不适用于 `vector<bool>` 的代理引用。
标准容器没有虚析构函数，不应经基类指针删除适配对象。

调用处可以捕获异常，并给出范围错误信息。
函数 `try` 块可在 `main` 的最外层统一处理异常。
未捕获的异常会调用 `std::terminate`，不等同于越界访问。

原书估计全面检查可能有约 10% 开销。
这是经验数据，随硬件、优化和使用方式变化。
不应把它当成标准规定或当前测量结果。

对有效范围使用范围 `for` 和库算法，可避免手写下标导致的越界。
容器在遍历期间仍必须保持迭代器有效。
直接使用 `at` 无需 `Vec`；库的调试模式可提供更全面检查。

补充示例：[12_02_02_at_checked_access_and_exception_handlers.cpp](../examples/12_containers/12_02_02_at_checked_access_and_exception_handlers.cpp)。完整模块补充：C++23；不含模块导入：C++11。

```cpp
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11。
// 对应《A Tour of C++》第三版 §12.2.2，原书第 161—162 页。
#include <cassert>
import std;

// 此教学适配只改变下标访问；不通过基类指针管理其所有权。
template<class T>
struct Vec : std::vector<T> {
    using std::vector<T>::vector;
    T& operator[](std::size_t index) { return this->at(index); }
    const T& operator[](std::size_t index) const { return this->at(index); }
};

int main()
try {
    Vec<int> values{1, 2, 3};
    const Vec<int>& read_only = values;
    assert(read_only[1] == 2);
    bool caught = false;
    try {
        values[values.size()] = 99;
    } catch (const std::out_of_range&) {
        caught = true;
        std::cout << "range error\n";
    }
    assert(caught && values.size() == 3);
    for (int value : values)
        std::cout << value << '\n';
    return 0;
} catch (const std::out_of_range&) {
    std::cerr << "unhandled range error\n";
    return 1;
} catch (...) {
    std::cerr << "unknown exception\n";
    return 1;
}
```

实际输出：

```text
range error
1
2
3
```

运行方式（在本教程根目录执行）：

```bash
cmake -B build
cmake --build build --target 12_02_02_at_checked_access_and_exception_handlers
ctest --test-dir build --output-on-failure -R "^(12_02_02_at_checked_access_and_exception_handlers)$"
```

## 12.3 list（list）

原书第 162—164 页；PDF 第 175—177 页。

**原书片段与必要补全**（书第162—164页）。

```cpp
list<Entry> phone_book{
    {"David Hume",123456}, {"Karl Popper",234567},
    {"Bertrand Arthur William Russell",345678}
};
int get_number(const string& s)
{
    for (const auto& x : phone_book) if (x.name == s) return x.number;
    return 0;
}
int get_number_iter(const string& s)
{
    for (auto p=phone_book.begin(); p!=phone_book.end(); ++p)
        if (p->name == s) return p->number;
    return 0;
}
void f(const Entry& ee, list<Entry>::iterator p, list<Entry>::iterator q)
{
    phone_book.insert(p,ee);
    phone_book.erase(q);
}
```

为在同一片段并列两种查找，迭代器版本加后缀；原书都叫 get_number。完整例保留完整姓名与号码，Frege 插入和删除操作是为观察节点稳定性补出的具体数据。


`std::list<T>` 是双向链表。
节点通过前向和后向链接相连，元素不要求连续存储。
适用于需要插入、删除而不移动其他元素的情况。

链表不提供下标访问。
查找姓名要从首节点逐个比较，直到匹配或到达末尾。

范围 `for` 和显式迭代器循环都能完成同样的遍历。
原书返回号码零表示未找到；真实业务需避免与有效值混淆。

`begin()` 指向首元素，`end()` 指向尾后位置。
`*p` 取得元素，`++p` 前进，`p->m` 相当于 `(*p).m`。
不能解引用尾后位置。

`insert(p,x)` 在 `p` 前插入；`p` 可以是 `end()`。
`erase(p)` 销毁并移除 `p` 所指元素；`p` 不能是 `end()`。
删除仅使被删除元素的迭代器和引用失效。

同类操作也能用 `vector` 表达。
找到位置后，链表插入删除为常数时间；查找位置仍需遍历。
通过节点间接访问元素，遍历成本通常高于连续存储。

若序列较短、元素较小，`vector` 的插入和删除也可能更快。
比较排序和查找性能时，应测量完整任务，不能只看局部操作的复杂度。
`std::sort` 不能用于链表；链表有成员 `sort`。

补充示例：[12_03_list_search_insert_erase_and_stable_elements.cpp](../examples/12_containers/12_03_list_search_insert_erase_and_stable_elements.cpp)。完整模块补充：C++23；不含模块导入：C++11。

```cpp
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11。
// 对应《A Tour of C++》第三版 §12.3，原书第 162—164 页。
#include <cassert>
import std;

struct Entry { std::string name; int number; };

int main()
{
    std::list<Entry> book{{"David Hume", 123456}, {"Karl Popper", 234567}, {"Bertrand Arthur William Russell", 345678}};
    auto found = std::find_if(book.begin(), book.end(), [](const Entry& entry) {
        return entry.name == "Karl Popper";
    });
    assert(found != book.end());
    // 插入节点不移动已有元素，found 仍标识原条目。
    const Entry* retained = &*found;
    book.insert(found, Entry{"Frege", 456789});
    book.erase(book.begin());
    assert(retained == &*found && found->number == 234567);
    for (auto position = book.begin(); position != book.end(); ++position)
        std::cout << position->name << ": " << position->number << '\n';
    book.erase(found);
    // 被删除节点的迭代器已失效，此后不再使用 found 或 retained。
    assert(book.size() == 2);
}
```

实际输出：

```text
Frege: 456789
Karl Popper: 234567
Bertrand Arthur William Russell: 345678
```

运行方式（在本教程根目录执行）：

```bash
cmake -B build
cmake --build build --target 12_03_list_search_insert_erase_and_stable_elements
ctest --test-dir build --output-on-failure -R "^(12_03_list_search_insert_erase_and_stable_elements)$"
```

## 12.4 forward_list（forward_list）

原书第 164—164 页；PDF 第 177—177 页。

`std::forward_list<T>` 是单向链表，只支持向前遍历。
它省去每个节点的前驱指针，以节约空间。
原书用一个指针描述空链表；具体对象大小由实现决定。

`forward_list` 不提供 `size()`。
需要计算长度时，必须遍历计数。
若不能承担计数成本，应考虑其他容器。

插入和删除采用 `insert_after`、`erase_after`。
`before_begin()` 提供首节点前的位置。
因此，首部插入和删除也能使用统一的“之后”接口。

补充示例：[12_04_forward_list_insert_after_and_count.cpp](../examples/12_containers/12_04_forward_list_insert_after_and_count.cpp)。完整模块补充：C++23；不含模块导入：C++11。

```cpp
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11。
// 对应《A Tour of C++》第三版 §12.4，原书第 164—164 页。
#include <cassert>
import std;

int main()
{
    std::forward_list<int> values{2, 3};
    // 单链表需要前驱位置，before_begin 表示首元素之前。
    values.insert_after(values.before_begin(), 1);
    const auto count = std::distance(values.begin(), values.end());
    assert(count == 3);
    std::cout << "count=" << count << '\n';
    values.erase_after(values.before_begin());
    for (int value : values)
        std::cout << value << '\n';
}
```

实际输出：

```text
count=3
2
3
```

运行方式（在本教程根目录执行）：

```bash
cmake -B build
cmake --build build --target 12_04_forward_list_insert_after_and_count
ctest --test-dir build --output-on-failure -R "^(12_04_forward_list_insert_after_and_count)$"
```

## 12.5 map（map）

原书第 164—165 页；PDF 第 177—178 页。

**原书片段与必要补全**（书第164—165页）。

```cpp
map<string,int> phone_book{
    {"David Hume",123456}, {"Karl Popper",234567},
    {"Bertrand Arthur William Russell",345678}
};
int get_number(const string& s) { return phone_book[s]; }
```

保留原书三条记录与下标查找。完整例另用 Joe 演示缺失键默认插入和 at 更新，不借缩写姓名改变原始数据集。


`std::map<K,V>` 保存键和值的配对。
也称关联数组或字典，适合查找和插入。
通常采用平衡二叉搜索树，常见实现为红黑树。

标准保证有序遍历和对数复杂度，不规定树的具体种类。
元素类型为 `pair<const K,V>`；键不能原地修改。
排序比较器默认使用 `std::less<K>`。

`phone_book[name]` 取得姓名对应的号码。
键不存在时，插入该键并值初始化映射值；整数值为零。
因此下标查找会修改容器，不能用于 `const map`。

不希望查找时插入新元素，就使用 `find` 或 `at`。
`find` 用 `end()` 表示缺失；`at` 抛出 `out_of_range`。
需要增加条目时，再显式调用插入操作。

键是否重复由比较器等价关系决定，不一定由 `==` 决定。
若两个方向的比较都返回假，这两个键就被视为等价。
比较器必须满足严格弱序，详见 §14.5.1。

补充示例：[12_05_map_lookup_insertion_and_order.cpp](../examples/12_containers/12_05_map_lookup_insertion_and_order.cpp)。完整模块补充：C++23；不含模块导入：C++11。

```cpp
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11。
// 对应《A Tour of C++》第三版 §12.5，原书第 164—165 页。
#include <cassert>
import std;

int main()
{
    std::map<std::string, int> book{{"David Hume", 123456}, {"Karl Popper", 234567},
                                          {"Bertrand Arthur William Russell", 345678}};
    const auto before = book.size();
    const auto missing = book.find("Joe");
    assert(missing == book.end() && book.size() == before);
    // 下标查找缺失键时插入映射值零。
    const int number = book["Joe"];
    assert(number == 0 && book.size() == before + 1);
    std::cout << "inserted default=" << number << '\n';
    book.at("Joe") = 345678;
    for (const auto& entry : book)
        std::cout << entry.first << ": " << entry.second << '\n';
}
```

实际输出：

```text
inserted default=0
Bertrand Arthur William Russell: 345678
David Hume: 123456
Joe: 345678
Karl Popper: 234567
```

运行方式（在本教程根目录执行）：

```bash
cmake -B build
cmake --build build --target 12_05_map_lookup_insertion_and_order
ctest --test-dir build --output-on-failure -R "^(12_05_map_lookup_insertion_and_order)$"
```

## 12.6 unordered_map（unordered_map）

原书第 165—167 页；PDF 第 178—180 页。

**原书片段与必要补全**（书第165—167页）。

```cpp
unordered_map<string,int> phone_book{
    {"David Hume",123456}, {"Karl Popper",234567},
    {"Bertrand Arthur William Russell",345678}
};
int get_number(const string& s) { return phone_book[s]; }
struct Record { string name; int product_code; };
bool operator==(const Record& x, const Record& y)
{ return x.name == y.name && x.product_code == y.product_code; }
struct Rhash {
    size_t operator()(const Record& r) const
    { return hash<string>()(r.name) ^ hash<int>()(r.product_code); }
};
unordered_set<Record,Rhash> my_set;
```

原书 == 函数体省略；这里明确补为两个字段都相等，与散列字段一致。完整例保留电话簿，Record 的 bolt/7/8 为补出的验证数据。原书 hash 特化还定义 argument_type/result_type，当前接口不要求这些历史别名。


`unordered_map` 采用散列查找，不要求键有自然顺序。
`map` 查找为对数复杂度；百万元素约对应二十级比较。
这只是对规模的说明，不保证每次都精确比较二十次。

散列表把键的散列值映射到桶，桶内再比较键是否相等。
散列分布良好时，查询的平均复杂度为常数。
散列分布较差时，最坏情况下的查询可能退化为线性复杂度。

电话簿初始化和下标接口与 `map` 相似。
缺失键的下标访问同样会插入值初始化的映射值。
字符串及许多内置、标准类型已有 `std::hash`。

用户类型可提供散列函数对象，并显式作为模板参数。
也可以按标准规则为程序定义的类型特化 `std::hash`。
不要向 `std` 添加普通函数或任意新类型。

原书通过异或组合姓名和产品代码的散列值。
必须满足：相等的键获得相同散列值。
散列值相同并不要求键相等；冲突由相等比较处理。

异或组合的质量要按实际数据测试。
相关字段未必增加区分能力，同类型字段直接异或还会丢失顺序。
示例保留原书的组合方式，但不保证适合所有负载。

| 容器 | 键要求 | 遍历 | 查找复杂度 |
|---|---|---|---|
| `map` | 严格弱序比较 | 按比较器顺序 | 对数 |
| `unordered_map` | 散列与相等比较一致 | 未指定顺序 | 平均常数，最坏线性 |

重新散列会使迭代器失效，但保留元素的指针和引用。
删除使被删除元素的指针和引用失效。
不要把当前散列值、桶数或遍历次序作为可移植输出。

补充示例：[12_06_unordered_lookup_and_record_hash.cpp](../examples/12_containers/12_06_unordered_lookup_and_record_hash.cpp)。完整模块补充：C++23；不含模块导入：C++20。

```cpp
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20。
// 对应《A Tour of C++》第三版 §12.6，原书第 165—167 页。
#include <cassert>
import std;

struct Record {
    std::string name;
    int product_code;
    bool operator==(const Record&) const = default;
};
struct RecordHash {
    std::size_t operator()(const Record& record) const
    {
        // 相等对象各字段相等，因而组合结果相等；质量仍需实测。
        return std::hash<std::string>{}(record.name) ^ std::hash<int>{}(record.product_code);
    }
};

int main()
{
    std::unordered_map<std::string, int> book{{"David Hume", 123456}, {"Karl Popper", 234567},
                                                    {"Bertrand Arthur William Russell", 345678}};
    const int missing = book["Joe"];
    assert(missing == 0 && book.size() == 4);
    std::unordered_set<Record, RecordHash> records;
    const auto first = records.insert(Record{"bolt", 7});
    const auto second = records.insert(Record{"bolt", 7});
    const auto third = records.insert(Record{"bolt", 8});
    assert(first.second && !second.second && third.second);
    assert(RecordHash{}(Record{"bolt", 7}) == RecordHash{}(Record{"bolt", 7}));
    std::cout << "phone entries=" << book.size() << '\n';
    std::cout << "distinct records=" << records.size() << '\n';
}
```

实际输出：

```text
phone entries=4
distinct records=2
```

运行方式（在本教程根目录执行）：

```bash
cmake -B build
cmake --build build --target 12_06_unordered_lookup_and_record_hash
ctest --test-dir build --output-on-failure -R "^(12_06_unordered_lookup_and_record_hash)$"
```

补充示例：

补充示例展示如何为程序定义的类型特化 `std::hash`。
特化必须出现在首次实例化相关容器之前。
原书的 `argument_type` 和 `result_type` 别名并非必需。

补充示例：[12_06_cpp11_std_hash_specialization.cpp](../examples/12_containers/12_06_cpp11_std_hash_specialization.cpp)。完整模块补充：C++23；不含模块导入：C++11。

```cpp
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11。
// 对应《A Tour of C++》第三版 §12.6，原书第 165—167 页。
#include <cassert>
import std;

struct Record { std::string name; int product_code; };
bool operator==(const Record& left, const Record& right)
{
    return left.name == right.name && left.product_code == right.product_code;
}
namespace std {
// 针对程序定义类型的标准模板特化是允许的扩展点。
template<> struct hash<Record> {
    std::size_t operator()(const Record& record) const
    {
        return hash<std::string>{}(record.name) ^ hash<int>{}(record.product_code);
    }
};
}

int main()
{
    std::unordered_set<Record> records;
    const auto inserted = records.insert(Record{"bolt", 7});
    const auto repeated = records.insert(Record{"bolt", 7});
    assert(inserted.second && !repeated.second && records.size() == 1);
    std::cout << "default hash records=" << records.size() << '\n';
}
```

实际输出：

```text
default hash records=1
```

运行方式（在本教程根目录执行）：

```bash
cmake -B build
cmake --build build --target 12_06_cpp11_std_hash_specialization
ctest --test-dir build --output-on-failure -R "^(12_06_cpp11_std_hash_specialization)$"
```

## 12.7 分配器（Allocators）

原书第 167—168 页；PDF 第 180—181 页。

**原书片段与必要补全**（书第167—168页）。

```cpp
struct Event { vector<int> data = vector<int>(512); };
list<shared_ptr<Event>> q;
// m为mutex，cv为condition_variable，LOTS为事件数。
void producer()
{
    for (int n=0; n!=LOTS; ++n) {
        lock_guard lk{m};
        q.push_back(make_shared<Event>());
        cv.notify_one();
    }
}
```

原书先给出普通分配版本，再改用池。PDF 第180—181页池版本有错误：普通 vector/list 不接收 memory_resource*；allocate_shared 必须传分配器实参；资源标准名与虚函数见下文更正。下面完整例用 pmr::vector/list 和 allocate_shared 补齐正确接口，并顺序验证资源归属；没有模拟 16生产者/4消费者的原系统或其性能。


默认分配器通过通用动态存储管理任意大小和寿命的对象。
这种通用性可能带来时间、空间和碎片开销。
容器允许使用专用分配器，以满足特殊需求。

应用包括内存池、安全清零、线程专属分配和非均匀内存。
非均匀内存还可能需要匹配特定地址空间的指针类型。
采用这些技术，通常应有明确的测量依据或需求。

原书案例用 `list<shared_ptr<Event>>` 保存事件。
每个事件有 512 个整数；最后一个共享拥有者释放事件。
生产者在互斥保护下追加，并通知条件变量。

案例报告指出，十万次事件传递后，内存占用超过 6 GB。
当时有 16 个生产者和 4 个消费者。
改用内存池后，占用低于 3 MB，约减少两千倍。

这些数据来自原书系统的实测，本例不重现其性能结果。
减少的是分配碎片，实际活跃对象所需空间并未减少。
原书称此后内存稳定，系统可持续运行数月。

池资源按大小类别批量取得内存块，再复用这些块。
`std::pmr` 表示多态内存资源（polymorphic memory resource）。
`polymorphic_allocator<T>` 在运行期转发到资源对象。

| 标准资源名（C++17） | 用途与条件 |
|---|---|
| `synchronized_pool_resource` | 内存池，资源操作可多线程调用 |
| `unsynchronized_pool_resource` | 无内部同步的内存池；并发访问需外部同步 |
| `monotonic_buffer_resource` | 单调分配，逐次释放不回收；整体 `release` 或析构释放 |

资源的线程安全性不会使容器自动具备线程安全性。
共享队列仍须互斥；事件内容共享修改也须同步。
无同步资源不必始终由同一个线程使用，但并发访问必须有同步保护。

资源的寿命必须长于所有使用它的对象。
`shared_ptr` 控制块也可能在最后一个弱引用销毁时才释放。
因此，最后一个强引用销毁后，资源仍不一定可以销毁。

示例分别让事件数组、链表节点和共享控制块使用同一池。
为突出分配机制，示例顺序执行生产和消费，不加入并发协议。
条件变量队列的完整协议见 §18.4。

**原书修正（已核对 PDF 第 180–181 页）：**
传资源指针的容器须使用 `pmr::vector` 和 `pmr::list`。

`allocate_shared` 是函数调用，分配器是函数实参。
资源名应为表中标准名称，而非 `*_polymorphic_resource`。

自定义资源应派生自 `memory_resource`，
并重写 `do_allocate`、`do_deallocate`、`do_is_equal`。
公开的 `allocate` 等接口负责转发，供分配器统一使用。

补充示例：[12_07_pmr_event_pool_and_resource_lifetime.cpp](../examples/12_containers/12_07_pmr_event_pool_and_resource_lifetime.cpp)。完整模块补充：C++23；不含模块导入：C++17。

```cpp
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++17。
// 对应《A Tour of C++》第三版 §12.7，原书第 167—168 页。
#include <cassert>
import std;

struct Event {
    std::pmr::vector<int> data;
    explicit Event(std::pmr::memory_resource* resource) : data(512, resource) {}
};

int main()
{
    // 先构造池，后构造使用者；逆序析构保证资源仍存在。
    std::pmr::synchronized_pool_resource pool;
    std::pmr::list<std::shared_ptr<Event>> queue{&pool};
    for (int sequence = 0; sequence < 3; ++sequence) {
        auto event = std::allocate_shared<Event>(
            std::pmr::polymorphic_allocator<Event>{&pool}, &pool);
        event->data[0] = sequence;
        queue.push_back(event);
    }
    assert(queue.get_allocator().resource() == &pool);
    int sum = 0;
    while (!queue.empty()) {
        auto event = queue.front();
        queue.pop_front();
        assert(event->data.size() == 512 && event->data.get_allocator().resource() == &pool);
        sum += event->data[0];
        // 本轮结束后最后一个共享拥有者销毁事件；池可复用存储。
    }
    assert(sum == 3 && queue.empty());
    std::cout << "events=3 elements per event=512 sum=" << sum << '\n';
    std::cout << "queue drained=" << std::boolalpha << queue.empty() << '\n';
}
```

实际输出：

```text
events=3 elements per event=512 sum=3
queue drained=true
```

运行方式（在本教程根目录执行）：

```bash
cmake -B build
cmake --build build --target 12_07_pmr_event_pool_and_resource_lifetime
ctest --test-dir build --output-on-failure -R "^(12_07_pmr_event_pool_and_resource_lifetime)$"
```

## 12.8 容器概览（Container Overview）

原书第 168—170 页；PDF 第 181—183 页。

**原书片段与必要补全**（书第168—170页）。

```cpp
vector<pair<int,string>> v;
v.push_back(pair{1,"copy or move"});
v.emplace_back(1,"build in place");
```

保留原书相同键 1 的两种插入。pair{1,"copy or move"} 经转换后进入 pair<int,string>；构造临时与原地构造任务一致。下方适配器、三路比较与 array/bitset 为补充。


了解标准容器，再按访问与修改需求选择。
标准容器的同类操作尽量采用相似的拼写和语义。
只有能够合理且有效实现的操作，才会出现在该容器接口中。

| 容器 | 含义 |
|---|---|
| `vector<T>` | 可变大小的连续序列 |
| `list<T>` | 双向链表 |
| `forward_list<T>` | 单向链表 |
| `deque<T>` | 双端队列，支持随机访问，整体不连续 |
| `map<K,V>` | 有序键值容器，键唯一 |
| `multimap<K,V>` | 有序键值容器，键可重复 |
| `unordered_map<K,V>` | 散列键值容器，键唯一 |
| `unordered_multimap<K,V>` | 散列键值容器，键可重复 |
| `set<T>` | 有序键集合，键唯一 |
| `multiset<T>` | 有序键集合，键可重复 |
| `unordered_set<T>` | 散列键集合，键唯一 |
| `unordered_multiset<T>` | 散列键集合，键可重复 |

这些类型位于 `std`，分别由 `<vector>`、`<map>` 等头文件提供。
适配器还包括 `queue`、`stack` 和 `priority_queue`。
类似容器的专用类型还包括 `array<T,N>` 和 `bitset<N>`。

| 操作（并非所有容器都有） | 含义 |
|---|---|
| `value_type` | 元素类型 |
| `begin()` / `cbegin()` | 首元素迭代器／只读迭代器 |
| `end()` / `cend()` | 尾后迭代器／只读迭代器 |
| `size()` | 元素数；`forward_list` 不提供 |
| `empty()` | 是否为空 |
| `capacity()` | 无重新分配时可容纳的元素数 |
| `reserve(k)` | 扩容；`vector` 中不超过当前容量时无操作 |
| `resize(k)` | 改变元素数；新增元素通常值初始化 |
| `c[k]` | 序列下标或关联键访问，不保证范围检查 |
| `at(k)` | 检查下标或键；越界或缺失抛异常 |
| `push_back(x)` | 在末尾复制或移动构造元素 |
| `emplace_back(args...)` | 用构造实参在末尾直接构造元素 |
| `insert(p,x)` | 在支持此操作的序列中，于指定位置之前插入 |
| `erase(p)` | 删除元素；返回值取决于容器接口 |
| `c=c2` | 复制赋值，复制元素内容 |
| `c==c2` | 比较元素内容是否相等 |
| `c<=>c2` | 支持时按字典序三路比较，C++20 |

关联容器的下标是键访问，不是第 `k` 个元素。
无序容器支持相等比较，但不提供按字典序的 `<=>`。
`==` 通常不会从 `<=>` 自动生成；默认化比较另有专门规则。

统一接口使算法可以独立于具体容器实现。
用户容器也可遵循相同接口，如原书的检查版 `Vector`。
但统一拼写不意味着所有操作都有相同的成本。

`vector` 易于遍历和下标访问，中间修改会移动后续元素。
`list` 保留未删除节点的位置，遍历需要间接访问。
序列较短、对象较小时，通常先选 `vector`，再根据测量调整。

原书指出，典型实现中空 `forward_list` 占一个字，空 `vector` 占三个字。
这是典型实现说明，不是标准对象大小保证。
空序列和极短序列很常见，可影响选择。

`push_back(pair{...})` 先构造临时对象，再复制或移动。
`emplace_back(...)` 直接把实参转发给元素构造函数。
简单情形经过优化后，两者性能可能相同，不能保证原地构造总是更快。

补充示例：[12_08_container_operations_and_adaptors.cpp](../examples/12_containers/12_08_container_operations_and_adaptors.cpp)。完整模块补充：C++23；不含模块导入：C++20。

```cpp
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20。
// 对应《A Tour of C++》第三版 §12.8，原书第 168—170 页。
#include <cassert>
import std;

int main()
{
    std::vector<std::pair<int, std::string>> entries;
    entries.push_back(std::pair{1, std::string{"copy or move"}});
    // 参数直接转发给 pair 的构造函数，无需显式临时 pair。
    entries.emplace_back(1, "build in place");
    for (const auto& [key, value] : entries)
        std::cout << key << ": " << value << '\n';
    const std::vector<int> left{1, 2}, right{1, 3};
    assert((left <=> right) < 0);
    std::deque<int> ends{2};
    ends.push_front(1);
    ends.push_back(3);
    std::queue<int> fifo;
    std::stack<int> lifo;
    std::priority_queue<int> priority;
    for (int value : ends) { fifo.push(value); lifo.push(value); priority.push(value); }
    assert(fifo.front() == 1 && lifo.top() == 3 && priority.top() == 3);
    std::cout << "queue=" << fifo.front() << " stack=" << lifo.top()
              << " priority=" << priority.top() << '\n';
    const std::array<int, 3> fixed{1, 2, 3};
    const std::bitset<4> bits{5};
    assert(fixed.size() == 3 && bits.count() == 2);
    std::cout << "array size=" << fixed.size() << " bits=" << bits << '\n';
}
```

实际输出：

```text
1: copy or move
1: build in place
queue=1 stack=3 priority=3
array size=3 bits=0101
```

运行方式（在本教程根目录执行）：

```bash
cmake -B build
cmake --build build --target 12_08_container_operations_and_adaptors
ctest --test-dir build --output-on-failure -R "^(12_08_container_operations_and_adaptors)$"
```

## 12.9 建议（Advice）

原书第 170—172 页；PDF 第 183—185 页。

| 序号 | 原书建议 |
|---|---|
| 1 | STL 容器提供可遍历的元素序列。 |
| 2 | STL 容器是资源句柄，负责管理其拥有的资源。 |
| 3 | 默认选择 vector；改选其他容器应有理由。 [CG: SL.con.2] |
| 4 | 简单遍历使用范围 for，或 begin/end 迭代器对。 |
| 5 | 在取得元素地址前 reserve，减少后续扩容导致的失效。 |
| 6 | 未经测量，不要假定 reserve 能带来性能收益。 |
| 7 | 使用容器的 push_back 或 resize，避免对数组手工 realloc。 |
| 8 | vector 改变尺寸后，重新核对迭代器有效性。 [CG: ES.65] |
| 9 | 不要假设下标操作会检查范围。 |
| 10 | 需要保证范围检查时，使用 at。 [CG: SL.con.3] |
| 11 | 对有效范围使用范围 for 和库算法，避免手写下标错误。 |
| 12 | 容器按值保存元素，插入可以复制元素。 |
| 13 | 保留多态行为时保存指针，拥有对象时优先智能指针。 |
| 14 | vector 的 insert 和 push_back 往往比直觉预期更高效。 |
| 15 | 序列通常为空时，可考虑 forward_list。 |
| 16 | 性能应测量，不能只相信直觉。 |
| 17 | map 通常使用红黑树实现；具体树结构不由标准规定。 |
| 18 | unordered_map 是散列表。 |
| 19 | 容器通常按引用传参、按值返回。 |
| 20 | 用圆括号指定初始尺寸，用花括号指定初始元素序列。 |
| 21 | 优先考虑紧凑、连续的数据结构。 |
| 22 | list 的遍历成本通常较高。 |
| 23 | 大量数据需快速键查找时，考虑无序容器。 |
| 24 | 需要有序遍历时，选择 map、set 等有序容器。 |
| 25 | 键没有合适自然顺序时，可选无序容器。 |
| 26 | 需要元素地址稳定时，考虑 map 或 list 等节点容器。 |
| 27 | 通过实验检查散列函数是否适合实际数据。 |
| 28 | 可以通过异或组合已有散列函数，组合质量仍须验证。 |
| 29 | 熟悉并优先使用标准容器，而非手写数据结构。 |
| 30 | 若性能受内存影响，减少动态分配或考虑专用分配器。 |

第 8 条应结合实际失效规则理解；并非所有 resize 都会使保留元素失效。
第 26 条原书把 list 并列在“关联容器”中；list 实际是序列容器。
地址稳定仍受删除、资源寿命等条件限制。

补充示例：[12_09_container_choice_and_stability_checks.cpp](../examples/12_containers/12_09_container_choice_and_stability_checks.cpp)。完整模块补充：C++23；不含模块导入：C++11。

```cpp
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11。
// 对应《A Tour of C++》第三版 §12.9，原书第 170—172 页。
#include <cassert>
import std;

int main()
{
    std::vector<int> sequence{1, 2};
    sequence.reserve(8);
    const int* first = &sequence.front();
    sequence.push_back(3);
    assert(first == &sequence.front());
    std::map<int, int> indexed{{1, 10}};
    const int* mapped = &indexed.at(1);
    indexed.emplace(2, 20);
    assert(mapped == &indexed.at(1));
    // 只访问未失效的地址；预留不保护中间插入和删除的位置。
    std::cout << "reserved first=" << *first << '\n';
    std::cout << "stable mapped=" << *mapped << '\n';
}
```

实际输出：

```text
reserved first=1
stable mapped=10
```

运行方式（在本教程根目录执行）：

```bash
cmake -B build
cmake --build build --target 12_09_container_choice_and_stability_checks
ctest --test-dir build --output-on-failure -R "^(12_09_container_choice_and_stability_checks)$"
```
