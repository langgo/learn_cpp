# 第 9 章 容器（Containers）

> 原书题辞：
> It was new. It was singular.
> It was simple. It must succeed!
> —— H. Nelson

来源：*A Tour of C++*（2014，C++11），PDF 第 106—117 页。
正文保留原书 C++11 的教学主线；标准规则补充与后续版本单独标明。
每节完整源码与对应文件一致，输出来自实际运行。

## 9.1 引言（Introduction）

原书第 95—96 页；PDF 第 106—107 页。

大多数计算都先收集一组值，再处理这些值。
把字符读入字符串、再输出字符串，就是一个例子。
以保存对象为主要用途的类称为容器（container）。

选择合适的容器，并提供访问、插入和删除等基本操作，是程序设计的基础。

本章用电话簿比较不同容器。
每个 `Entry` 保存姓名和号码，沿用 §8.5 的条目结构。
这个结构刻意简化了现实问题：电话号码可能超过 32 位整数的范围，还可能包含前导零、区号和符号。

示例使用 `int` 只是为了讲解容器；实际电话号码通常更适合用字符串表示。

同一批 `Entry` 可以放入 `vector`、`list` 或关联容器。
保存方式影响访问和修改的成本，也影响迭代器在修改后是否仍有效。

示例：[09_01_vector_phone_book_traversal.cpp](../examples/09_containers/09_01_vector_phone_book_traversal.cpp)。最低标准：C++11。

```cpp
// 最低标准：C++11
// 对应《A Tour of C++》§9.1，原书第 95 页。
// 用电话簿说明容器保存对象、遍历处理对象的职责。
#include <cassert>
#include <iostream>
#include <string>
#include <vector>

// 每个条目按值拥有姓名和号码；int 只是教学简化，不覆盖真实号码格式。
struct Entry {
    std::string name;
    int number;
};

int main()
{
    // 普通 vector<Entry> 连续保存条目，并在自身析构时销毁元素、释放存储。
    // 对顺序遍历先选择 vector；改用其他容器应有具体需求或测量依据。
    const std::vector<Entry> phone_book{
        {"David Hume", 123456},
        {"Karl Popper", 234567},
        {"Bertrand Arthur William Russell", 345678}
    };
    // size 统计已构造的元素，不是分配容量；三个初始化条目形成三个元素。
    assert(phone_book.size() == 3);
    // 容器保存对象，遍历负责处理这些对象。
    // const 引用避免复制 Entry 及其字符串，也禁止在遍历中通过 entry 修改元素。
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

## 9.2 vector

原书第 96—98 页；PDF 第 107—109 页。

`std::vector<T>` 是大小可变的元素序列，也是本书推荐的默认容器。
普通 `vector<T>` 连续存放元素，适合按下标访问和顺序遍历。
`vector<bool>` 是压缩位表示的特殊化，不具有普通 `vector<T>` 的全部元素访问性质。

原书用三个位置说明典型表示：首元素、已构造元素的尾后位置、已分配空间的末端。
它们也可以用指针加偏移量表示。
对象还保存分配器（allocator），负责申请和释放元素存储。

默认分配器通过 `new`/`delete` 一类机制管理内存；标准并未规定容器必须采用上述成员布局。

| 操作或初始化 | 含义 |
|---|---|
| `vector<int>{1, 2, 3, 4}` | 四个给定元素 |
| `vector<string>{}` | 空序列 |
| `vector<Shape*>(23)` | 23 个元素，指针值初始化为 `nullptr` |
| `vector<double>(32, 9.9)` | 32 个元素，每个为 9.9 |
| `vector<int>(4, 2)` 与 `vector<int>{4, 2}` | 前者四个 2；后者两个元素 4、2 |
| `size()` | 已有元素数 |
| `capacity()` | 当前存储最多能容纳的元素数 |
| `reserve(n)` | 需要时增加容量；不增加元素数 |
| `push_back(value)` | 在末尾构造一个元素，大小增加一 |
| `resize(n)` | 改变元素数；扩展时构造元素，缩小时销毁元素 |

按大小构造且未提供填充值时，元素会进行值初始化。
数字得到 0，指针得到 `nullptr`，类对象按相应的构造规则初始化。
构造出的元素数与预留容量是不同概念。

下标从零开始，有效范围是 `[0, size())`。
范围 `for` 使用 `const auto&`，可以遍历电话簿而不复制条目。
原书也给出整数下标循环；这里用范围 `for`，避免将有符号 `int` 与 `size_type` 比较。

输入循环每次先解析一个完整的 `Entry`，成功后再调用 `push_back`。
遇到输入结束或格式错误就停止；示例用固定的内存流替代交互输入。

原书的教学版 `Vector` 在空间用完时先扩容，再在未初始化的槽位中构造新元素。
示意策略是：空容器先分配八个元素位置，之后将容量加倍。
`push_back(const T&)` 复制，`push_back(T&&)` 可移动。

标准库不保证采用八个位置或加倍策略，只保证末尾追加的摊还常数复杂度。
扩容时需要将已有元素移动或复制到新存储，因此单次扩容的成本仍可能较高。

`reserve` 可在取得元素地址之前预留空间，减少之后扩容造成的失效。
原书记录了作者的经验：凭性能猜测手动预留容量，往往不如库自身的策略。
因此作者主要在需要稳定元素地址时使用预留；性能收益仍须测量。

| `vector` 修改 | 迭代器、指针和引用的有效性 |
|---|---|
| 发生重新分配 | 全部失效，包括原来的 `end()` |
| `reserve(n)` 未重新分配 | 原有迭代器、指针和引用仍有效 |
| 容量足够时 `push_back` | 原有元素的迭代器、指针和引用仍有效；原 `end()` 失效 |
| 无重新分配的中间插入 | 插入位置及其后的迭代器、指针和引用失效 |
| `erase` | 删除位置及其后的迭代器、指针和引用失效 |
| 扩大 `resize`，未重新分配 | 原有元素仍有效；原 `end()` 失效 |
| 缩小 `resize` | 被删除元素及尾后位置失效；保留下来的元素仍有效 |

预留容量不能保护中间插入或删除之后的元素位置。
不能通过失效的地址和迭代器继续访问元素；示例只验证未发生重新分配的合法情形。

复制初始化或复制赋值会形成独立的元素副本。
元素很多时，表面简短的容器复制也可能昂贵。
只需读取容器时传引用；需要转移资源时使用移动；按值返回时可利用拷贝消除或移动。

一般移动后的容器处于有效但未指定的状态，不能统一断言它为空。

除非有具体理由，优先选 `vector`。
如果理由是效率，应测量相同任务的实际成本；容器性能很容易误判。

**原书片段与补全。** 原书依次给出下标遍历、`Entry` 输入追加、独立复制与教学版扩容。下例依赖 `<vector>`、`<iostream>` 和 §8.5 的 `Entry` 及流操作符；下标循环把 `int` 改为 `size_t`，避免有符号比较警告。

```cpp
std::vector<Entry> phone_book{
    {"David Hume",123456}, {"Karl Popper",234567},
    {"Bertrand Arthur William Russell",345678}
};
void print_book(const std::vector<Entry>& book)
{
    for (std::size_t i = 0; i != book.size(); ++i)
        std::cout << book[i] << '\n';
}
void input()
{
    for (Entry e; std::cin >> e; ) phone_book.push_back(e);
}
std::vector<Entry> book2 = phone_book;
```

**原书片段与补全。** 教学 `Vector` 用 `elem`、`space`、`last` 分别表示首元素、首个未构造槽位与分配区末端。`size()` 为 `space-elem`，`capacity()` 为 `last-elem`；`reserve`、析构及移动版本在原书中省略。下面保留原页的关键语句及勘正，不把省略实现的类当作完整容器。

```cpp
// 编译错误：原书第 97 页 new(space){t} 缺少 new 的类型。
// 原页：if (capacity() < size()+1) reserve(size()==0 ? 8 : 2*size());
// 原页：new(space){t};
// 原页：++space;
// 对应的构造表达式应为 new(space) T{t}，需 <new>。
// space 必须指向适当对齐、足够且尚未构造的存储；reserve 必须正确迁移对象。
```

**原书片段与补全。** 下面列出原书教学容器的成员与两个 `push_back` 重载，并更正构造表达式缺少 `T` 的笔误。依赖 `<new>`；尺寸、容量、扩容、析构与移动实现仍是原书省略部分，不能据此使用这个类。该教学片段还省略元素别名与扩容异常的完整处理，标准 `vector` 的实现不能只照此拼接。

```cpp
template<typename T>
class Vector {
    T* elem;
    T* space;
    T* last;
public:
    int size();
    int capacity();
    void reserve(int newsz);
    void push_back(const T& t);
    void push_back(T&& t);
};
template<typename T>
void Vector<T>::push_back(const T& t)
{
    if (capacity() < size()+1) reserve(size() == 0 ? 8 : 2*size());
    new(space) T{t}; // 原页 new(space){t} 缺少类型。
    ++space;
}
```

示例：[09_02_vector_initialization_capacity_and_copy.cpp](../examples/09_containers/09_02_vector_initialization_capacity_and_copy.cpp)。最低标准：C++11。

```cpp
// 最低标准：C++11
// 对应《A Tour of C++》§9.2，原书第 96—98 页。
// vector 的连续存储、大小与容量、追加失效规则及独立复制。
#include <cassert>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

struct Shape; // 原书的指针元素类型；这里只存空指针，不需要完整定义。

struct Entry {
    std::string name;
    int number;
};

// 补齐 §8.5 的输入接口；失败不提交部分结果。
std::istream& operator>>(std::istream& input, Entry& entry)
{
    char character = '\0';
    if (input >> character && character == '{' &&
        input >> character && character == '"') {
        std::string name;
        bool closed = false;
        while (input.get(character)) {
            if (character == '"') { closed = true; break; }
            name += character;
        }
        int number = 0;
        if (closed && input >> character && character == ',' &&
            input >> number >> character && character == '}') {
            entry = {name, number};
            return input;
        }
    }
    input.setstate(std::ios_base::failbit);
    return input;
}

int main()
{
    // 普通 vector 连续保存元素；库可以采用不同增长策略，不保证固定扩容倍数。
    std::vector<int> values{1, 2, 3, 4};
    std::vector<std::string> empty;
    // 尺寸构造会创建 23 个元素；指针值初始化为 nullptr，而非未初始化地址。
    std::vector<Shape*> pointers(23);
    std::vector<double> repeated(32, 9.9);
    // 圆括号选择数量与填充值；花括号优先选择元素列表，两个结果大小不同。
    std::vector<int> sizes(4, 2);
    std::vector<int> elements{4, 2};
    assert(pointers.front() == nullptr);
    std::cout << "initial sizes: " << values.size() << ' ' << empty.size()
              << ' ' << pointers.size() << ' ' << repeated.size() << '\n';
    std::cout << "parentheses: " << sizes.size()
              << ", braces: " << elements.size() << '\n';

    // 先预留，再取得元素地址；容量足够时追加不移动原元素。
    // reserve 只增容量，不创建元素；若重新分配，之前保存的所有元素位置都会失效。
    values.reserve(8);
    // first 是观察指针，不拥有存储；vector 析构或后续重新分配后不能继续访问它。
    const int* first = &values.front();
    values.push_back(5);
    // 这次追加只把大小从 4 改为 5；原元素地址有效，但旧 end 仍会失效。
    // 中间插入、删除可能使其后位置失效，不能把本断言推广到所有修改。
    assert(first == &values.front() && *first == 1);
    std::cout << "size: " << values.size() << ", first: " << *first << '\n';

    std::vector<Entry> phone_book{
        {"David Hume", 123456}, {"Karl Popper", 234567},
        {"Bertrand Arthur William Russell", 345678}
    };
    // 沿用 §8.5 的带引号 Entry 格式，姓名中的空格不能被拆成单词。
    std::istringstream input{R"({"John Marwood Cleese",123456})"};
    for (Entry entry{}; input >> entry; )
        phone_book.push_back(entry);
    // 复制形成独立的 Entry 和 string；随后修改副本不会修改原条目。
    // 大容器复制可能昂贵；只读参数用 const 引用，需要转移资源时再考虑移动。
    auto copy = phone_book;
    copy[0].number = 999;
    assert(phone_book[0].number == 123456);
    std::cout << "original: " << phone_book[0].number
              << ", copy: " << copy[0].number << '\n';
    for (const auto& entry : phone_book)
        std::cout << entry.name << ": " << entry.number << '\n';
}
```

实际输出：

```text
initial sizes: 4 0 23 32
parentheses: 4, braces: 2
size: 5, first: 1
original: 123456, copy: 999
David Hume: 123456
Karl Popper: 234567
Bertrand Arthur William Russell: 345678
John Marwood Cleese: 123456
```

### 9.2.1 元素（Elements）

原书第 98—98 页；PDF 第 109—109 页。

容器的元素类型 `T` 可以是内置类型、用户定义类型或指针。
原书列出的例子包括：

| 类别 | 元素类型示例 |
|---|---|
| 数值 | `char`、`int`、`double` |
| 用户类型与嵌套容器 | `string`、`Entry`、`list<int>`、`Matrix<double, 2>` |
| 指针 | `const char*`、`Shape*`、`double*` |

这里的 `Matrix` 是原书提到的用户类型，并非标准库类型。
类型还必须满足所用操作的要求；例如复制容器要求元素能够复制。
把整数 7 插入容器后，容器中的元素就是一个独立的 7，不是指向原整数的引用或指针。

修改原整数，不会改变容器中的这个元素。
按值保存有助于形成紧凑的数据布局，减少间接访问。
C++11 也支持移动插入；`unique_ptr` 一类只能移动的类型仍可作为元素。

依赖虚函数的类层次应通过指针保存多态对象。
若按基类值保存派生对象，会发生对象切片（object slicing），丢失派生部分。
若基类是抽象类，则不能创建这样的基类元素。

| 保存方式 | 性质 |
|---|---|
| `vector<Shape>` | 抽象基类不能实例化；非抽象基类可能切片 |
| `vector<Shape*>` | 保留动态类型；必须另行管理所有权与释放 |
| `vector<unique_ptr<Shape>>` | 保留动态类型，并由容器元素拥有对象 |

通过基类指针销毁派生对象时，基类需要虚析构函数。
下面立即把 `new` 的结果交给 `unique_ptr`，使示例在 C++11 中也能运行。
C++14 之后可用 `make_unique` 简化对象创建。

示例：[09_02_01_value_elements_and_polymorphic_ownership.cpp](../examples/09_containers/09_02_01_value_elements_and_polymorphic_ownership.cpp)。最低标准：C++11。

```cpp
// 最低标准：C++11
// 对应《A Tour of C++》§9.2.1，原书第 98 页。
// 按值插入与通过拥有型指针保留多态对象。
#include <cassert>
#include <iostream>
#include <memory>
#include <vector>

class Shape {
public:
    // unique_ptr<Shape> 经基类指针删除派生对象，需要虚析构函数完成派生部分析构。
    virtual ~Shape() = default;
    // Shape 是抽象类，不能按 Shape 值创建元素；非抽象基类按值存派生对象也会切片。
    virtual int sides() const = 0;
};

class Triangle : public Shape {
public:
    int sides() const override { return 3; }
};

class Square : public Shape {
public:
    int sides() const override { return 4; }
};

int main()
{
    int number = 7;
    std::vector<int> values;
    // 左值插入复制整数值；容器元素不引用 number，后面的赋值只改变原整数。
    values.push_back(number);
    number = 9;
    assert(values[0] == 7);
    std::cout << "source: " << number << ", element: " << values[0] << '\n';

    // C++11 没有 make_unique；unique_ptr 立即接管 new 创建的对象。
    // 容器连续保存的是 unique_ptr 包装，不要求各个派生对象地址连续。
    // 每个包装拥有对象；raw Shape* 也能保留多态，但不会自动负责释放。
    std::vector<std::unique_ptr<Shape>> shapes;
    // 临时 unique_ptr 以移动方式插入；容器销毁包装时会释放对应形状对象。
    // 后续 C++14 可用 make_unique 创建拥有者；本例保留 C++11 写法。
    shapes.push_back(std::unique_ptr<Shape>{new Triangle});
    shapes.push_back(std::unique_ptr<Shape>{new Square});
    // 引用避免复制不可复制的 unique_ptr；虚调用按对象动态类型选择实现。
    for (const auto& shape : shapes)
        std::cout << "sides: " << shape->sides() << '\n';
}
```

实际输出：

```text
source: 9, element: 7
sides: 3
sides: 4
```

### 9.2.2 边界检查（Range Checking）

原书第 98—100 页；PDF 第 109—111 页。

C++11 的 `vector::operator[]` 不保证检查边界。
对大小为 `n` 的容器，`book[n]` 已经越界，不能作为读取“随机值”的可靠方式。
这种访问违反前提，产生未定义行为；不能用某次运行结果验证它。

需要标准保证的边界检查时，直接使用 `at(index)`。
越界时它抛出 `std::out_of_range`，可由调用者捕获。

原书给出 `Vec` 适配类：它继承 `vector`，沿用构造函数，并将可修改和只读两种 `operator[]` 都转交给 `at`。示例沿用这一教学结构，但使用容器的 `size_type`。
捕获异常时使用 `const std::out_of_range&`，避免复制异常对象。`Vec` 只用于演示检查式接口。`vector` 不是带虚析构函数的多态基类。

不能通过 `vector<T>*` 删除动态创建的 `Vec<T>` 对象。
常规使用直接选择 `vector::at` 即可。

如果异常未被捕获，程序会调用 `std::terminate`；不会继续执行越界访问而触发未定义行为。
原书建议在 `main` 中使用函数 `try` 块，对已知异常和其他异常提供兜底处理，
并通过标准错误流 `cerr` 输出诊断。

下面保留这种组织方式；遇到意外异常返回失败状态。

一些实现还提供带检查的库版本或调试选项。
它们是实现工具，不能把普通 `operator[]` 的检查能力当作 C++11 标准保证。

**原书片段与补全。** 原书在电话簿上演示失败赋值，不能用整数替代例掩盖 `Entry` 的赋值任务。依赖本节 `Vec`、§8.5 的 `Entry` 和 `<stdexcept>`、`<iostream>`；这条下标由 `at` 检查，不执行未定义越界访问。

```cpp
void checked(Vec<Entry>& book)
{
    try {
        book[book.size()] = {"Joe",999999};
    } catch (const std::out_of_range&) {
        std::cout << "range error\n";
    }
}
```

示例：[09_02_02_checked_subscripts_and_exception_handling.cpp](../examples/09_containers/09_02_02_checked_subscripts_and_exception_handling.cpp)。最低标准：C++11。

```cpp
// 最低标准：C++11
// 对应《A Tour of C++》§9.2.2，原书第 98—99 页。
// 用 at 构成检查式下标，区分异常处理与未定义行为。
#include <cassert>
#include <exception>
#include <iostream>
#include <stdexcept>
#include <vector>

// 这是原书的检查式适配，不是多态继承用途；不能经 vector<T>* 删除 Vec<T>。
template<typename T>
class Vec : public std::vector<T> {
    using Base = std::vector<T>;
public:
    // C++11 继承构造函数沿用 vector 的尺寸、填值、初始化列表等构造方式。
    using Base::Base;
    // typename 标明依赖名字是类型；采用容器自己的下标类型，避免另设 int 接口。
    using Size = typename Base::size_type;
    // 两个重载都用 at 保证检查；const 对象只能获得 const T&，不能通过它改元素。
    // 普通 vector 的 operator[] 不提供这一 C++11 检查保证。
    T& operator[](Size index) { return Base::at(index); }
    const T& operator[](Size index) const { return Base::at(index); }
};

// 函数 try 块提供兜底诊断；意外异常返回失败，不能误报验证成功。
int main()
try {
    Vec<int> values{7, 8};
    const Vec<int>& read_only = values;
    assert(read_only[0] == 7);
    std::cout << "valid: " << read_only[0] << '\n';
    try {
        // size() 是尾后位置，不属于有效下标。
        // 此处先由 at 抛出 out_of_range，赋值不会发生；没有执行未定义的越界访问。
        values[values.size()] = 9;
    }
    // 按 const 引用捕获避免复制异常；捕获后可以继续正常退出。
    // 若异常逃出程序且无人捕获，会调用 terminate，不是容器返回一个任意元素。
    catch (const std::out_of_range&) {
        std::cout << "range error\n";
    }
}
catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 1;
}
catch (...) {
    std::cerr << "unknown exception\n";
    return 1;
}
```

实际输出：

```text
valid: 7
range error
```

## 9.3 list

原书第 100—101 页；PDF 第 111—112 页。

`std::list<T>` 是双向链表。
每个节点保存元素以及前后链接；插入或删除节点不必移动其他元素。
因此，当已掌握位置且需要稳定元素地址时，链表可能合适。

链表电话簿可以沿用 `vector` 的条目初始化列表。链表不提供数字下标。
查找姓名时通常从头逐项检查：找到后返回号码；到末尾仍未找到，则返回示例约定的 0。线性查找的成本随元素数增长。

范围 `for` 和显式迭代器循环都能表达这个过程。

每个标准容器都提供 `begin()` 和 `end()`。
前者指向首元素，后者表示尾后位置。
容器为空时，`begin()` 与 `end()` 相等。

迭代器 `p` 支持 `*p` 访问元素，`++p` 前进。
对有成员 `m` 的元素，`p->m` 等价于 `(*p).m`。
范围 `for` 的基本遍历过程也通过这些操作完成。

| 操作 | 规则 |
|---|---|
| `insert(p, value)` | 在 `p` 前复制插入元素；`p == end()` 表示末尾插入 |
| `erase(p)` | 删除并销毁 `p` 指向的元素；返回其后元素的迭代器 |
| 插入后的旧位置 | 原有元素的迭代器、引用和指针仍有效 |
| 删除后的旧位置 | 只有指向被删除元素的迭代器、引用和指针失效 |

**原文勘正：** 书第 101 页（PDF 第 112 页）说上述两种操作都能使用尾后迭代器。
原页视觉核对确认该说法出现在正文中。
准确规则是：单元素 `erase(end())` 不合法，因为尾后位置没有可删除的元素。

`insert(end(), value)` 合法。
区间重载也允许空区间 `erase(end(), end())`。
示例只删除已找到的实际元素。

链表插入和删除的优势以已找到位置为前提。
为找到位置而遍历链表，成本仍可能很高；每个节点还会带来链接和分配开销。
对于由小元素组成的短序列，连续存储的 `vector` 常常连插入、删除都更快。

顺序遍历、查找、计数以及排序、二分搜索通常也更适合 `vector`。
通用 `std::sort` 需要随机访问迭代器；链表排序使用 `list::sort`。
选择容器时应测量完整工作负载，而不能只比较一次已定位的节点操作。

**原书片段与补全。** 显式迭代器查找与范围 `for` 等价。原书全局电话簿仍是三位哲学家的记录。依赖 `<list>`、`<string>` 及 `Entry`；后面的完整程序增加插入、删除和位置稳定性的验证。

```cpp
std::list<Entry> phone_book{
    {"David Hume",123456}, {"Karl Popper",234567},
    {"Bertrand Arthur William Russell",345678}
};
int get_number(const std::string& s)
{
    for (auto p = phone_book.begin(); p != phone_book.end(); ++p)
        if (p->name == s) return p->number;
    return 0;
}
void f(const Entry& ee, std::list<Entry>::iterator p,
       std::list<Entry>::iterator q)
{
    phone_book.insert(p, ee); // p 可为 end()。
    phone_book.erase(q);     // q 必须指向实际元素。
}
```

示例：[09_03_list_insertion_erasure_and_iterator_stability.cpp](../examples/09_containers/09_03_list_insertion_erasure_and_iterator_stability.cpp)。最低标准：C++11。

```cpp
// 最低标准：C++11
// 对应《A Tour of C++》§9.3，原书第 100—101 页。
// 链表查找仍需遍历；已定位的节点插入、删除保留其他元素位置。
#include <cassert>
#include <iostream>
#include <list>
#include <string>

struct Entry {
    std::string name;
    int number;
};

// list 没有数字下标；按姓名查询仍是从头检查的线性遍历。
// 只读引用不复制链表；返回 0 只是本例约定的未找到标记。
int get_number(const std::list<Entry>& book, const std::string& name)
{
    for (const auto& entry : book)
        if (entry.name == name)
            return entry.number;
    return 0;
}

int main()
{
    // 双向链表适合保留未删除节点的位置；短小序列仍可能由 vector 遍历得更快。
    std::list<Entry> phone_book{
        {"David Hume", 123456}, {"Karl Popper", 234567},
        {"Bertrand Arthur William Russell", 345678}
    };
    auto kept = phone_book.begin();
    // 在 kept 指向的 David Hume 之前插入；插入不搬动 David Hume，kept 仍指向原节点。
    phone_book.insert(kept, {"John Marwood Cleese", 123456});
    // end 是尾后位置：可作为插入位置表示追加，不能作为单元素 erase 的目标。
    phone_book.insert(phone_book.end(), {"Linus", 234});
    // 比较尾后标记之后才使用 -> 访问条目；不解引用 end，也不递增 end。
    for (auto position = phone_book.begin(); position != phone_book.end();
         ++position) {
        if (position->name == "Karl Popper") {
            // 删除会销毁该节点，只使指向它的迭代器、指针与引用失效。
            phone_book.erase(position);
            break; // 不再使用刚刚失效的迭代器。
        }
    }
    // 验证其他节点插入、删除后，已保存的位置仍有效；不据此断言链表的内存布局。
    assert(kept->name == "David Hume");
    assert(phone_book.size() == 4);
    std::cout << "found: " << get_number(phone_book, "David Hume")
              << ", missing: " << get_number(phone_book, "Unknown") << '\n';
    for (const auto& entry : phone_book)
        std::cout << entry.name << ": " << entry.number << '\n';
}
```

实际输出：

```text
found: 123456, missing: 0
John Marwood Cleese: 123456
David Hume: 123456
Bertrand Arthur William Russell: 345678
Linus: 234
```

## 9.4 map

原书第 101—102 页；PDF 第 112—113 页。

在条目序列中反复手写姓名查找，既重复又容易出错。除很短的序列外，逐项线性查找也可能不够高效。
`std::map<Key, Value>` 是支持按键查询的关联容器，也常称为关联数组（associative array）或字典（dictionary）。

它保存键值对，按键的比较关系排列。原书用平衡二叉树和红黑树说明实现，红黑树也是常见实现。
标准规定有序语义和复杂度要求，并不强制采用这种内部树结构。查找成本为对数复杂度 `O(log n)`。

初始化列表仍写作一组 `{姓名, 号码}`。
第一个类型参数指定键（key）的类型，第二个指定映射值（mapped value）的类型。
`phone_book[name]` 在键存在时返回其号码的引用。

键不存在时，该操作先插入键及值初始化的映射值；`int` 因而得到 0。
原书恰好把 0 约定为无效电话号码，但真实应用不应让只读查询悄悄创建条目。

| 接口 | 键缺失时的行为 |
|---|---|
| `operator[]` | 插入值初始化的映射值；不能用于 `const map` |
| `find(key)` | 返回 `end()`，不插入 |
| `at(key)` | 抛出 `out_of_range`，不插入 |
| `insert({key, value})` | 尝试插入；已有等价键时保留原值 |

需要避免生成无效号码时，用 `find` 查询，用 `insert` 明确添加条目。
每个元素的实际类型为 `pair<const Key, Value>`；键不可直接修改，否则会破坏排序。
插入不使已有元素迭代器失效，删除只使被删除元素的位置失效。

遍历按比较器定义的键序进行，而不是按插入顺序。

**原书片段与补全。** 原书直接以姓名下标查询；下面保留初始化和 `get_number`。依赖 `<map>`、`<string>`，完整程序再对照无插入副作用的查询。

```cpp
std::map<std::string,int> phone_book{
    {"David Hume",123456}, {"Karl Popper",234567},
    {"Bertrand Arthur William Russell",345678}
};
int get_number(const std::string& s) { return phone_book[s]; }
```

示例：[09_04_map_lookup_insertion_and_key_order.cpp](../examples/09_containers/09_04_map_lookup_insertion_and_key_order.cpp)。最低标准：C++11。

```cpp
// 最低标准：C++11
// 对应《A Tour of C++》§9.4，原书第 101—102 页。
// 有序键查询与会插入缺失键的下标操作。
#include <cassert>
#include <iostream>
#include <map>
#include <string>

int main()
{
    // map 按键比较关系组织唯一键，查询为 O(log n)；红黑树是常见实现而非标准布局。
    // 元素类型为 pair<const string, int>，键不可直接修改，映射值可以修改。
    std::map<std::string, int> phone_book{
        {"David Hume", 123456}, {"Karl Popper", 234567},
        {"Bertrand Arthur William Russell", 345678}
    };
    const auto before = phone_book.size();
    // find 不插入；未找到返回 end，不能解引用这个返回位置。
    const auto missing = phone_book.find("Unknown");
    // 同时验证未找到和容器大小不变，区别于下面具有插入副作用的下标查询。
    assert(missing == phone_book.end() && phone_book.size() == before);
    if (missing != phone_book.end() || phone_book.size() != before) return 1;
    std::cout << "find size: " << phone_book.size() << '\n';
    // 下标访问缺失键时，会插入值初始化的 int，即 0。
    std::cout << "subscript missing: " << phone_book["Unknown"] << '\n';
    // insert 明确请求添加；已有等价键时保留原映射值，插入不使已有元素位置失效。
    phone_book.insert({"Linus", 789});
    assert(phone_book.size() == 5);
    // 遍历服从键的比较顺序，因此 Bertrand Arthur William Russell 排在 David Hume 之前，与初始化时的插入顺序无关。
    for (const auto& entry : phone_book)
        std::cout << entry.first << ": " << entry.second << '\n';
}
```

实际输出：

```text
find size: 3
subscript missing: 0
Bertrand Arthur William Russell: 345678
David Hume: 123456
Karl Popper: 234567
Linus: 789
Unknown: 0
```

## 9.5 unordered_map

原书第 102—103 页；PDF 第 113—114 页。

`map` 的对数查找已较快：原书以一百万个元素估算约二十层比较与间接访问。
这是量级示意，不是标准保证每次恰好二十次比较。
若不需要按键排序，可以用哈希查询降低平均成本。

标准库将这类容器称为无序容器（unordered container），因为它们不要求提供键的排序函数。

`unordered_map<Key, Value>` 位于 `std`，采用哈希表。
使用它需要包含 `<unordered_map>`。
初始化和下标写法与 `map` 相同；缺失键的 `operator[]` 也会插入默认映射值。

按键查找的平均复杂度为常数，最坏情况可退化为线性，取决于碰撞和哈希质量。

无序不等于随机。
标准没有规定迭代次序；不要假定它符合键序、插入序或某次运行观察到的顺序。
示例先复制键并排序，输出只验证内容，不把无序容器的遍历次序固化为期望值。

标准库为字符串、整数等多种类型提供 `std::hash`。
用户类型通常需要提供自己的哈希函数对象。
原书的 `Record` 用姓名和产品编号作键，`Rhash` 用异或 `^` 合并两个已有哈希。

完整示例还要定义相等比较。
这里把类型名写成 `RecordHash`，并提供 `operator==`。

相等的键必须产生相同哈希值；哈希相同的键不一定相等。
发生哈希碰撞时，容器再通过相等比较区分键。
原书认为异或组合常有良好效果，但组合质量仍需实验检查，不能一概保证。

例如同类型字段直接异或会丢失字段顺序信息；复杂键可选更合适的组合方法。

| 修改 | 无序容器的位置有效性 |
|---|---|
| `rehash`，或引起重哈希的 `reserve`、插入 | 迭代器失效；指向已有元素的引用和指针仍有效 |
| 不引起重哈希的插入 | 已有迭代器、引用和指针仍有效 |
| 删除元素 | 指向被删除元素的位置失效 |

用自定义类型建立 `unordered_set<Record, RecordHash>`，可以只保存键，不附加映射值。
示例重复插入相同记录，验证唯一键语义。

**原书片段与补全。** 原书的 `unordered_map` 使用同一组三条数据与 `phone_book[s]`。自定义键的结构如下；依赖 `<functional>`、`<string>`、`<unordered_set>`。补齐相等比较后才能按默认键相等关系查找。完整程序的 `RecordHash` 就是这里的 `Rhash`。

```cpp
struct Record { std::string name; int product_code; };
bool operator==(const Record& a, const Record& b)
{
    return a.name == b.name && a.product_code == b.product_code;
}
struct Rhash {
    std::size_t operator()(const Record& r) const
    {
        return std::hash<std::string>{}(r.name)
             ^ std::hash<int>{}(r.product_code);
    }
};
std::unordered_set<Record,Rhash> my_set;
```

示例：[09_05_unordered_lookup_and_custom_record_hash.cpp](../examples/09_containers/09_05_unordered_lookup_and_custom_record_hash.cpp)。最低标准：C++11。

```cpp
// 最低标准：C++11
// 对应《A Tour of C++》§9.5，原书第 102—103 页。
// 哈希与相等比较的契约，以及无序遍历和唯一键。
#include <algorithm>
#include <cassert>
#include <cstddef>
#include <functional>
#include <iostream>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

struct Record {
    std::string name;
    int product_code;
};

// 相等由两个字段共同决定；被存为键之后，不能修改影响哈希或相等结果的字段。
bool operator==(const Record& left, const Record& right)
{
    return left.name == right.name && left.product_code == right.product_code;
}

struct RecordHash {
    std::size_t operator()(const Record& record) const
    {
        // 相等记录的两个字段都相等，因此组合哈希也相同；这是哈希容器要求的必要契约。
        // 哈希相同不代表记录相等，容器还会调用相等比较区分碰撞。
        // 异或组合沿用原书演示；碰撞质量需要测量，不保证分布或具体数值。
        return std::hash<std::string>{}(record.name)
             ^ std::hash<int>{}(record.product_code);
    }
};

int main()
{
    // 哈希查找的平均复杂度为常数，最坏为线性；不要求键排序，也不保证遍历次序随机。
    std::unordered_map<std::string, int> phone_book{
        {"David Hume", 123456}, {"Karl Popper", 234567},
        {"Bertrand Arthur William Russell", 345678}
    };
    // at 查询已有键而不插入；缺失时抛出 out_of_range。
    assert(phone_book.at("David Hume") == 123456);
    std::cout << "David Hume: " << phone_book.at("David Hume") << '\n';
    // 下标会插入缺失键及值初始化的 0；插入若引起重哈希，旧迭代器会失效。
    // 重哈希保留指向已有元素的指针和引用；本例不保存跨修改使用的迭代器。
    std::cout << "missing: " << phone_book["Unknown"] << '\n';
    // 无序容器不保证遍历次序；只把键的副本排序后输出。
    std::vector<std::string> keys;
    for (const auto& entry : phone_book)
        keys.push_back(entry.first);
    // 只排序副本以固定显示结果；不会改变原哈希容器的迭代次序。
    std::sort(keys.begin(), keys.end());
    for (const auto& key : keys)
        std::cout << key << ": " << phone_book.at(key) << '\n';

    std::unordered_set<Record, RecordHash> records;
    // unordered_set 按相等比较保留唯一记录；再次插入相同记录不会增加大小。
    records.insert({"part", 7});
    records.insert({"part", 7});
    records.insert({"part", 8});
    // 验证元素相等语义，不要求不同记录的哈希值互不相同。
    assert(records.size() == 2 && records.count({"part", 7}) == 1);
    std::cout << "distinct records: " << records.size() << '\n';
}
```

实际输出：

```text
David Hume: 123456
missing: 0
Bertrand Arthur William Russell: 345678
David Hume: 123456
Karl Popper: 234567
Unknown: 0
distinct records: 2
```

## 9.6 容器概览（Container Overview）

原书第 103—104 页；PDF 第 114—115 页。

标准库提供多种通用容器，便于按应用需求选型。
下面保留原书的完整容器清单；无序容器都使用哈希查询。
所有类型位于命名空间 `std`，需包含对应头文件。

| 容器 | 用途或性质 | 头文件 |
|---|---|---|
| `vector<T>` | 大小可变的连续序列 | `<vector>` |
| `list<T>` | 双向链表 | `<list>` |
| `forward_list<T>` | 单向链表；C++11 引入 | `<forward_list>` |
| `deque<T>` | 双端队列；支持随机访问，存储不要求整体连续 | `<deque>` |
| `set<T>` | 有序且键唯一的集合；只有键，没有独立映射值 | `<set>` |
| `multiset<T>` | 有序集合；允许等价键重复 | `<set>` |
| `map<K, V>` | 有序键值对；键唯一 | `<map>` |
| `multimap<K, V>` | 有序键值对；允许等价键重复 | `<map>` |
| `unordered_map<K, V>` | 哈希键值对；键唯一；C++11 引入 | `<unordered_map>` |
| `unordered_multimap<K, V>` | 哈希键值对；允许等价键重复；C++11 引入 | `<unordered_map>` |
| `unordered_set<T>` | 哈希集合；键唯一；C++11 引入 | `<unordered_set>` |
| `unordered_multiset<T>` | 哈希集合；允许等价键重复；C++11 引入 | `<unordered_set>` |

还有三种容器适配器（container adaptor），根据特定访问规则封装底层容器：

| 适配器 | 访问规则 | 头文件 |
|---|---|---|
| `queue<T>` | 先进先出，访问队首 | `<queue>` |
| `stack<T>` | 后进先出，访问栈顶 | `<stack>` |
| `priority_queue<T>` | 优先访问比较关系下的最高优先级元素；默认是最大元素 | `<queue>` |

具有容器性质的专用类型包括固定大小的 `array<T, N>`（C++11，见 §11.3.1），
以及固定长度的位集合 `bitset<N>`（见 §11.3.2）。
适配器不提供普通容器的完整迭代接口，不应把下面的统一接口要求机械套到适配器上。

标准容器在写法和语义上尽量保持一致：

| 接口 | 共同含义与限制 |
|---|---|
| `begin()`、`end()` | 首位置与尾后位置，表示半开序列 |
| `push_back()` | 末尾追加；适用于 `vector`、`list`、`deque` 等序列容器 |
| `size()` | 返回元素数；`forward_list` 不提供该成员 |

只有当操作的语义合理且能高效实现时，容器才提供该操作。
一致的接口使自定义容器也能采用相同用法，并让算法独立于具体容器。
本书前面实现的 `Vector` 和 §9.2.2 的检查式适配说明了这种方法。

一致接口不代表相同成本。`vector` 的下标访问和遍历很方便，但插入或删除时常需移动后续元素。`list` 能保留其他节点的位置，却不支持下标。
对于由小元素组成的短序列，`vector` 通常更高效，应作为默认序列类型。

原书特别推荐 `forward_list` 用于通常为空或只有少量元素的序列。
它只保存单向链接，可以减少节点和空对象的开销。
“空序列仅占一个机器字”是原书讨论的实现布局，不是标准的大小保证。

`forward_list` 用 `insert_after`、`erase_after` 在指定位置之后操作元素，也不提供常数时间的 `size()` 接口。
示例以 `distance` 计算其长度，这需要线性遍历。

示例：[09_06_container_duplicates_and_adaptor_access.cpp](../examples/09_containers/09_06_container_duplicates_and_adaptor_access.cpp)。最低标准：C++11。

```cpp
// 最低标准：C++11
// 对应《A Tour of C++》§9.6，原书第 103—104 页。
// 并列比较序列、有序及无序关联容器、适配器和专用类型。
#include <array>
#include <cassert>
#include <bitset>
#include <deque>
#include <forward_list>
#include <iostream>
#include <iterator>
#include <list>
#include <map>
#include <queue>
#include <set>
#include <stack>
#include <unordered_map>
#include <unordered_set>
#include <vector>

int main()
{
    // 序列容器保留三个元素及其顺序，包括重复值；vector 的普通元素连续存储。
    const std::vector<int> vector{2, 1, 2};
    // list 是双向链表；forward_list 是 C++11 的单向链表，适合较少元素的序列。
    // 链表的空对象大小与节点布局取决于实现，不断言原书示意的一个机器字。
    const std::list<int> list{2, 1, 2};
    const std::forward_list<int> forward_list{2, 1, 2};
    // deque 支持随机访问和两端增长，但不保证所有元素连续。
    const std::deque<int> deque{2, 1, 2};
    // set/multiset 按比较关系排列键；set 去除等价键，multiset 保留重复键。
    // 此处整数的比较等价与 == 一致，一般用户类型却不一定一致。
    const std::set<int> set{2, 1, 2};
    const std::multiset<int> multiset{2, 1, 2};
    // map/multimap 另保存映射值，是否重复只看键；multi 版本允许同键不同值。
    const std::map<int, int> map{{1, 10}, {2, 20}};
    const std::multimap<int, int> multimap{{1, 10}, {1, 11}, {2, 20}};
    // 无序系列用哈希与相等比较，不维持键序；multi 版本保留相等键的多个元素。
    const std::unordered_map<int, int> unordered_map{{1, 10}, {2, 20}};
    const std::unordered_multimap<int, int> unordered_multimap{
        {1, 10}, {1, 11}, {2, 20}
    };
    const std::unordered_set<int> unordered_set{2, 1, 2};
    const std::unordered_multiset<int> unordered_multiset{2, 1, 2};
    // forward_list 不提供 size；distance 必须逐节点前进，计算长度为线性成本。
    std::cout << "sequence sizes: " << vector.size() << ' ' << list.size()
              << ' ' << std::distance(forward_list.begin(), forward_list.end())
              << ' ' << deque.size() << '\n';
    std::cout << "ordered sizes: " << set.size() << ' ' << multiset.size()
              << ' ' << map.size() << ' ' << multimap.size() << '\n';
    std::cout << "unordered sizes: " << unordered_map.size() << ' '
              << unordered_multimap.size() << ' ' << unordered_set.size()
              << ' ' << unordered_multiset.size() << '\n';
    assert(set.size() == 2 && multiset.count(2) == 2);

    // 适配器只暴露特定访问规则：queue 先进先出，stack 后进先出。
    // priority_queue 默认访问最大值；这里的输出不是完整排序结果。
    std::queue<int> queue;
    std::stack<int> stack;
    std::priority_queue<int> priority_queue;
    for (int value : {2, 1, 3}) {
        queue.push(value);
        stack.push(value);
        priority_queue.push(value);
    }
    std::cout << "adaptor access: " << queue.front() << ' ' << stack.top()
              << ' ' << priority_queue.top() << '\n';
    // array 长度是类型的一部分，不能动态增长；bitset 表示固定数量的位而非 int 元素。
    // bitset<4>{5} 把整数 5 的低四位显示为 0101，最低位的下标是 0。
    const std::array<int, 3> array{{2, 1, 2}};
    const std::bitset<4> bits{5};
    std::cout << "array size: " << array.size() << ", bits: " << bits << '\n';
}
```

实际输出：

```text
sequence sizes: 3 3 3 3
ordered sizes: 2 3 2 3
unordered sizes: 2 3 2 3
adaptor access: 2 3 3
array size: 3, bits: 0101
```

## 9.7 建议（Advice）

原书第 104—106 页；PDF 第 115—117 页。

以下保留原书的 28 条建议及其指向。详细说明见下列参考书。

| 项目 | 内容 |
|---|---|
| 作者 | Bjarne Stroustrup |
| 书名 | *The C++ Programming Language* |
| 版本 | 4th edition |
| 出版年份 | 2013 |
| 对应章节 | 第 31 章 |

1. 本章内容对应上述参考书第 31 章的更详细说明。
2. STL 容器定义可遍历的元素序列；见 §9.2。
3. STL 容器是资源句柄，负责其存储资源的生命周期；见 §9.2—§9.5。
4. 把 `vector` 作为默认容器；见 §9.2、§9.6。
5. 普通遍历使用范围 `for`，或 `begin`/`end` 迭代器对；见 §9.2、§9.3。
6. 用 `reserve` 避免重新分配使元素指针和迭代器失效；见 §9.2。
7. 未经测量，不假定 `reserve` 带来性能收益；见 §9.2。
8. 对容器用 `push_back` 或 `resize`，不对对象数组手工 `realloc`；见 §9.2。
9. 原书给出保守建议：不要继续使用改变大小前取得的 `vector` 迭代器；见 §9.2。
10. 不假定 `operator[]` 检查范围；见 §9.2。
11. 需要保证边界检查时使用 `at`；见 §9.2。
12. 元素的值被复制进容器；C++11 还支持移动插入；见 §9.2.1。
13. 为保留元素的多态行为，保存指针，优先用合适的智能指针表达所有权；见 §9.2.1。
14. `vector` 的 `insert`、`push_back` 常常比直觉预期更高效；见 §9.3。
15. 通常为空的序列可考虑 `forward_list`；见 §9.6。
16. 讨论性能时要测量，不依赖直觉；见 §9.2。
17. `map` 通常以红黑树实现；见 §9.4。
18. `unordered_map` 使用哈希表；见 §9.5。
19. 按引用传递容器，按值返回容器；见 §9.2。
20. 用圆括号指定大小，用花括号指定元素列表；见 §4.2.3、§9.2。
21. 优先选择紧凑、连续的数据结构；见 §9.3。
22. 遍历链表的成本相对较高；见 §9.3。
23. 大量数据需要快速按键查询时，考虑无序容器；见 §9.5。
24. 需要按键序遍历时，使用 `map`、`set` 等有序关联容器；见 §9.4。
25. 元素没有自然顺序或没有合适的 `<` 时，可使用无序容器；见 §9.4。
26. 通过实验确认哈希函数质量可以接受；见 §9.5。
27. 将已有字段的哈希值用异或组合，常可形成可用的哈希函数；仍须检查碰撞情况；见 §9.5。
28. 熟悉标准容器，并优先使用它们，减少手写数据结构；见 §9.6。

第 6 条不保证中间插入、删除后的地址稳定，也不能保护原 `end()`。
第 9 条是保守使用建议；准确的失效条件见 §9.2 的表格。
第 17 条说明常见实现，第 27 条说明经验，二者都不是标准保证。

下面将几条建议用于同一任务：按只读引用接收容器，用 `reserve` 与 `push_back` 建立结果，并按值返回。
随后用 `resize` 调整大小，用 `at` 检查访问边界。

不检查任意移动后容器的大小，也不对性能收益作未经测量的断言。

示例：[09_07_vector_reference_input_and_value_return.cpp](../examples/09_containers/09_07_vector_reference_input_and_value_return.cpp)。最低标准：C++11。

```cpp
// 最低标准：C++11
// 对应《A Tour of C++》§9.7，原书第 104—105 页。
// 落实按引用接收、按值返回，以及用容器管理容量和大小的建议。
#include <cassert>
#include <iostream>
#include <vector>

// const 引用借用输入，禁止通过该接口修改输入，也不会复制整个容器。
std::vector<int> doubled(const std::vector<int>& input)
{
    std::vector<int> result;
    // 结果数量已知，先预留容量；此时 result.size() 仍为 0，不能下标写入。
    // push_back 负责创建元素和增加大小；不需要手动 realloc 或管理对象析构。
    result.reserve(input.size());
    for (int value : input)
        result.push_back(value * 2);
    // 命名局部结果允许 NRVO；未消除时可移动，不需要显式 std::move(result)。
    return result; // 按值返回，允许消除拷贝或移动。
}

int main()
{
    const std::vector<int> input{1, 2, 3};
    auto result = doubled(input);
    // 验证独立结果的元素序列，不对容量增长策略或移动后源容器状态作假设。
    assert((result == std::vector<int>{2, 4, 6}));
    // resize 与 reserve 不同：扩展到四个实际元素，新 int 值初始化为 0。
    // resize 可能重新分配，不能无条件沿用此前保存的元素迭代器。
    result.resize(4);
    // at 保证边界检查；下标 3 在 resize 之后才属于有效范围。
    assert(result.at(3) == 0);
    std::cout << "input size: " << input.size() << '\n';
    for (int value : result)
        std::cout << value << ' ';
    std::cout << '\n';
}
```

实际输出：

```text
input size: 3
2 4 6 0 
```

**编译与运行。**

以下命令从 `a-tour-of-cpp-1st-edition/` 目录执行。
所有本章示例都启用常见警告并把警告视为错误。

```bash
mkdir -p /tmp/cpp-tour-examples
for source in examples/09_containers/*.cpp; do
    name="$(basename "$source" .cpp)"
    clang++ -std=c++23 -Wall -Wextra -Wpedantic -Wshadow -Werror -pthread \
        "$source" -o "/tmp/cpp-tour-examples/$name"
    "/tmp/cpp-tour-examples/$name"
done
```

验证：本章 9 个基础示例均通过 C++23 和 C++11 编译，每次运行均检查退出码，并设置五秒超时。
未执行越界访问，也未解引用失效迭代器。
没有把容器布局、哈希遍历顺序或性能经验写成标准保证。
