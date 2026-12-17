# 第 12 章 容器（Containers）

> 原书题辞：It was new. It was singular. It was simple. It must succeed! — H. Nelson

来源：*A Tour of C++* 第三版，2022 年出版，2023 年版权。

本章对应原书第 157—172 页；PDF 第 170—185 页。

正文保留原书 C++20 主线；后续补充明确标记版本。
完整示例保留 import std，按 C++23 标准库模块编译运行。宏仍用对应头文件；头文件兼容方式需要在构建配置中另行开启。
输出为本机实际结果；源文件与代码块内容一致。

原书片段保留类型、任务和数据；省略的应用接口在相邻文字中说明。
除显式头文件或完整程序外，标准库片段以 `import std;`、`using namespace std;` 为上下文；字面量后缀需另引入相应子命名空间。
下方完整补充示例用于补全输入、资源管理或展示边界，不等于逐字原书实现。

## 12.1 引言（Introduction）

原书第 157—158 页；PDF 第 170—171 页。

程序常常先收集数据，再逐个处理。
例如，读入一串字符存成字符串，再把它输出。
专门用来保存一组对象的类，叫容器（container）。

选容器时，先看需要怎么读、怎么增加和删除数据。
本章用电话簿比较这些操作，说明同一份数据放在不同容器里有什么影响。
`Entry` 沿用 §11.5 的姓名与号码结构。

用 `int` 保存号码只是为了简化教学。
实际电话号码可能超过 32 位，还可能包含前导零和区号。
实际业务通常用字符串保存号码，才能保留这些信息。

补充示例：[12_01_phone_book_values_and_traversal.cpp](../examples/12_containers/12_01_phone_book_values_and_traversal.cpp)。完整模块补充：C++23；不含模块导入：C++11。

```cpp
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11。
// 对应《A Tour of C++》第三版 §12.1，原书第 157—158 页。
#include <cassert>

import std;

// 每条记录保存自己的姓名字符串；这里用整数号码只是为了讲解容器。
struct Entry {
    std::string name;
    int number;
};

int main()
{
    // 电话簿是 const 对象，所以循环里只能读取记录。
    const std::vector<Entry> phone_book{
        {"David Hume", 123456}, {"Karl Popper", 234567},
        {"Bertrand Arthur William Russell", 345678}};
    assert(phone_book.size() == 3);

    // entry 引用当前记录，不复制姓名；const 禁止通过它修改记录。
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

**原书片段与必要补全**（书第 158—160 页）。

```cpp
vector<Entry> phone_book{
    {"David Hume",123456}, {"Karl Popper",234567},
    {"Bertrand Arthur William Russell",345678}
};
void input()
{
    for (Entry e; cin >> e;) phone_book.push_back(e);
}
// 这是原书 Vector<T> 的 push_back；空间不够时由 reserve 准备更多空间。
template<typename T>
void Vector<T>::push_back(const T& t)
{
    if (capacity() <= size()) reserve(size() == 0 ? 8 : 2*size());
    construct_at(space,t);
    ++space;
}
```

Entry 怎么读入和输出，见 §11.5。原书用 allocator<T> alloc 管理空间，用 T* elem/space/last 记录三个位置：size=space-elem，capacity=last-elem。
这里保留原书处理任意 T 的写法；完整 IntBuffer 只处理 int，并补上释放和增长限制，所以不能当成原书 Vector 的完整实现。
如果 t 引用容器自身的元素，reserve 可能搬走该元素，让 t 不能再用。处理任意 T 的实现要先保存好这个值。


通常先用 `std::vector<T>` 保存一串元素。
普通 `vector<T>` 把元素连续放在内存里，可以直接用下标访问。
`vector<bool>` 的特化比较特殊：它不提供普通元素引用，也没有普通 vector 的连续存储接口。

原书用三个位置说明 vector 怎么区分元素和空余空间：
第一个元素、最后一个已创建元素之后、整块空间的末端。
实现也可以保存指针加偏移量。标准不规定必须保存哪几个成员。

vector 还使用分配器（allocator）申请和释放空间。
分配器如果没有自己的状态，实现可能不需要给它单独占一个成员的空间。
默认分配器负责从通用动态存储中申请空间。

| 写法或操作 | 含义 |
|---|---|
| `vector<int>{1,2,3,4}` | 四个给定元素 |
| `vector<string>{}` | 空序列 |
| `vector<Shape*>(23)` | 23 个空指针元素 |
| `vector<double>(32,9.9)` | 32 个元素，每个为 9.9 |
| `size()` | 已经创建的元素个数 |
| `capacity()` | 不换存储空间时最多能放多少个元素 |
| `reserve(n)` | 空间不够时申请更大空间，不增加元素 |
| `resize(n)` | 把元素数改为 n，多出的销毁，缺少的创建 |
| `push_back(x)` | 在末尾复制或移动构造元素 |

想指定元素个数，用圆括号；想列出每个元素的值，用花括号。
只指定个数、没有给出填充值时，会进行值初始化：数值是零，指针是空指针，类对象按自己的构造规则创建。

下标从 0 开始，必须小于 size，写成区间就是 `[0,size())`。
原书分别用下标循环和范围 `for` 读元素。
这里用范围 `for`，不用自己管理下标，也不用比较有符号整数和容器的无符号大小。

输入循环先成功解析一个完整条目，再追加到容器。
遇到输入结束或格式错误就停止。
示例用固定输入的内存流展示这一行为。

教学版 `Vector` 的空间用完后，先申请更大的空间，再创建新元素。
原书用 `construct_at` 在空余位置创建对象。
示例规定第一次准备八个位置，以后把容量翻倍。

这样多数追加只需写入新值，偶尔扩容时才要移动或复制全部旧元素。
把多次追加的工作量平均到每次，就是摊还常数复杂度。
标准不保证第一次分配八个位置，也不保证固定翻倍。某一次扩容仍可能花较长时间。

| 修改 | 迭代器、指针和引用 |
|---|---|
| 发生重新分配 | 元素搬到新空间，旧位置全部不能再用，包括旧 `end()` |
| `reserve` 未重新分配 | 保持有效 |
| 容量足够时追加 | 旧元素位置还能用，但旧 `end()` 不能再用 |
| 无重新分配的中间插入 | 插入处和后面的元素会挪动，这些旧位置不能再用 |
| 删除 | 被删位置及后面的旧位置不能再用 |
| 扩大 `resize`，未重新分配 | 旧元素位置还能用，旧 `end()` 不能再用 |
| 缩小 `resize` | 被删元素和旧尾后位置不能再用 |

先 reserve、再保存元素地址，可以减少后续扩容让旧地址不能再用的情况。
但即使空间够，中间插入或删除仍会影响相关位置。
迭代器一旦失效，就不能再通过它访问元素。

原书指出，凭猜测选择 reserve 的数量，效果往往不如库自己安排增长。
是否更快要测量；作者主要用 reserve 避免元素地址改变。
追加超过预留容量时，仍会申请新空间并搬走元素。

复制容器会得到另一份元素，改副本不会改原容器。元素多时，复制也可能花较多时间。
只想访问数据时传引用；想把数据交给另一个对象时可以移动。按值返回时，编译器有时能直接创建结果，省掉复制。

容器被移动后仍是有效对象，可以销毁或按接口重新使用，但内容可能未指定。
不能统一认定所有容器移动后都为空。
如果想换容器提高速度，先比较同一个任务的实际耗时。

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

    // (4, 2) 构造四个值为 2 的元素，{4, 2} 则构造两个元素，值分别是 4 和 2。
    const std::vector<int> sizes(4, 2);
    const std::vector<int> elements{4, 2};

    assert(empty.empty() && pointers[0] == nullptr && filled.size() == 32);

    std::cout << "parentheses=" << sizes.size() << " braces=" << elements.size() << '\n';

    // 先 reserve，再保存元素地址；这样本次追加不需要换一块存储空间。
    values.reserve(16);
    int* first = &values.front();
    const auto old_size = values.size();

    // 空间还够，原元素不会搬走，所以 first 还能用；之前取得的 end() 迭代器已不再指向末尾。
    values.push_back(5);

    assert(values.size() == old_size + 1 && first == &values.front());

    std::cout << "address retained=" << std::boolalpha << (first == &values.front()) << '\n';

    values.resize(7);

    assert(values[5] == 0 && values[6] == 0);

    // copy 保存另一份元素；改 copy[0] 不会改 values[0]。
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

申请了空间，不代表每个位置都已经有元素。
`allocator::allocate` 只准备存储；`construct_at` 才在指定位置创建对象。
释放前先销毁对象，再用同一个分配器归还空间。

这个类只保存整数，第一次准备八个位置，以后翻倍。
它说明原书怎样管理空间，不代表标准 vector 一定这样实现。
类不允许复制或移动，避免多个对象误拿同一指针，最后重复释放空间。

补充示例：[12_02_cpp20_allocator_slots_and_geometric_growth.cpp](../examples/12_containers/12_02_cpp20_allocator_slots_and_geometric_growth.cpp)。完整模块补充：C++23；不含模块导入：C++20。

```cpp
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20。
// 对应《A Tour of C++》第三版 §12.2，原书第 158—160 页。
#include <cassert>

import std;

// 本类负责释放整数存储，禁止复制。size_ 不能超过 capacity_，只有前 size_ 个位置能当作元素使用。
// 这里只有 int；换成复制时可能抛异常的类型，还要清理新空间里已创建的对象。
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

    // 让空间至少能放 requested 个整数，但不增加元素数；申请失败时原空间和原值还在。
    void reserve(std::size_t requested)
    {
        if (requested <= capacity_) return;

        // 先申请新空间；申请失败时旧空间仍然有效，仍由本类释放。
        int* replacement = allocator_.allocate(requested);
        for (std::size_t index = 0; index < size_; ++index)
            std::construct_at(replacement + index, elements_[index]);

        // 复制 int 不会抛异常；把原值全部复制过去后，才释放旧空间并改用新空间。
        if (size_ != 0) std::destroy_n(elements_, size_);
        if (elements_) allocator_.deallocate(elements_, capacity_);
        elements_ = replacement;
        capacity_ = requested;
    }

    // 在末尾加一个整数；超过增长限制或申请失败时，原值和元素数都不变。
    void push_back(int value)
    {
        if (size_ == capacity_) {
            const auto maximum = std::allocator_traits<std::allocator<int>>::max_size(allocator_);
            if (capacity_ > maximum / 2) throw std::length_error{"growth exceeds allocator limit"};

            // 这里规定容量翻倍；不能据此认定标准 vector 也总是翻倍。
            reserve(capacity_ == 0 ? 8 : 2 * capacity_);
        }

        // 先在这个位置创建整数，再把它算进元素数。
        std::construct_at(elements_ + size_, value);
        ++size_;
    }

    std::size_t size() const { return size_; }
    std::size_t capacity() const { return capacity_; }

    // 返回指定整数的副本；index >= size_ 时抛出 out_of_range，不能读取尚未创建元素的位置。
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

把整数 7 插入容器，容器里就有自己的一个整数 7。
以后修改外面的整数，不会跟着改变容器里的值。这就是按值保存 `T` 对象。

元素可以是整数、自定义类型、另一个容器，也可以是指针。
做插入、移动或赋值时，元素类型必须支持对应操作。
直接保存对象通常比较紧凑；不必先读一个指针再找到对象。

想让三角形和正方形各自执行自己的虚函数，就保存指向它们的指针。
如果把派生对象复制成基类值，可能只剩基类部分，派生部分被丢掉，这叫对象切片。
抽象基类本身不能创建对象，所以也不能直接作为要创建的元素。

| 形式 | 行为 |
|---|---|
| `vector<Shape>` | 不能完整保存不同派生对象 |
| `vector<Shape*>` | 虚调用能执行实际形状的方法，但谁负责删除要另行安排 |
| `vector<unique_ptr<Shape>>` | 虚调用能执行实际形状的方法，unique_ptr 负责删除对象 |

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
    // 最后会通过 Shape* 删除形状；虚析构函数确保派生对象也正确销毁。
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

    // 这里复制 source 的值；以后改 source 不会改到容器里的整数。
    values.push_back(source);
    source = 99;

    assert(values[0] == 7);

    std::cout << "stored=" << values[0] << " source=" << source << '\n';

    // 容器销毁时会销毁 unique_ptr，再由它删除对应的派生对象。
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

**原书片段与必要补全**（书第 161—162 页）。

```cpp
// Checked_iter 是 §13.1 讲解的教学检查迭代器。
template<typename T>
struct Vec : vector<T> {
    using vector<T>::vector;
    T& operator[](int i) { return vector<T>::at(i); }
    const T& operator[](int i) const { return vector<T>::at(i); }
    auto begin() { return Checked_iter<vector<T>>{*this}; }
    auto end() { return Checked_iter<vector<T>>{*this,vector<T>::end()}; }
};
```

原书既改写了下标访问，也改写了遍历接口。完整例只给下标加检查，输出迭代器的检查放在 §13.1；原书的 begin/end 仍保留在片段中。
原书用 Vec<Entry> 测试 `book[book.size()]={"Joe",999999}`，访问下标 size 应抛异常。完整例用 int 演示这个边界，是补充输入。


需要检查下标时，用 `vector::at`。
普通 `operator[]` 不保证检查；size 是元素数，合法下标必须小于它，所以 `book[book.size()]` 已经越界。
在本章采用的 C++23 中，这种越界访问是未定义行为，不能根据一次运行结果判断它是否安全。

`at(i)` 在越界时抛出 `std::out_of_range`。
原书的 `Vec` 继承 `vector`，把下标转发给 `at`。
它还通过教学用的 `Checked_iter` 改写遍历接口。

这里保留给下标加检查的做法；检查输出迭代器见 §13.1。
Vec 只是教学类，不是完整的容器调试工具。
它的下标返回 T&，必须能真正引用元素；vector<bool> 返回代理对象，不能用这个版本。
标准容器没有虚析构函数，不能把 Vec 当成 vector 基类对象，通过基类指针来删除。

调用 at 后，可以用 catch 接住异常并报告下标错误。
也可以给 main 加函数 `try` 块，处理里面没有接住的异常。
异常一直没人处理，会调用 `std::terminate` 终止程序；这和未经检查的越界访问是两回事。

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

// 这个教学类只给下标访问加检查；不能通过 vector<T>* 删除 Vec 对象。
template<class T>
struct Vec : std::vector<T> {
    using std::vector<T>::vector;

    // 下标小于 size 才能取得元素；否则抛出 out_of_range，不执行后面的赋值。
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
        // 等于 size 的下标在最后一个元素之后；at 先抛异常，所以 99 不会写进容器。
        values[values.size()] = 99;
    } catch (const std::out_of_range&) {
        caught = true;
        std::cout << "range error\n";
    }

    assert(caught && values.size() == 3);

    for (int value : values)
        std::cout << value << '\n';

    return 0;

// 内层 catch 已处理的异常不会到达这里；外层 catch 处理内层未处理的异常。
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

**原书片段与必要补全**（书第 162—164 页）。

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

这里给迭代器版本加名称后缀，便于并列展示两种查找；原书都叫 get_number。
完整例保留原姓名和号码，另加入 Frege，并安排插入和删除，检查没有删除的节点位置是否仍可用。


`std::list<T>` 把元素放在一个个节点里，节点记录前后相邻节点的位置，这就是双向链表。
节点不要求连续存放。需要插入或删除而不搬走其他元素时，可以考虑它。

链表不提供下标访问。
查找姓名要从首节点逐个比较，直到匹配或到达末尾。

范围 `for` 和显式迭代器循环都能完成同样的遍历。
原书没找到时返回零；如果真实业务也允许零，就要换一种方式区分“没找到”和“找到了零”。

`begin()` 指向第一个元素，`end()` 代表最后一个元素之后。
用 `*p` 读当前位置，用 `++p` 走到下一项；`p->m` 就是读取当前元素的成员 m，相当于 `(*p).m`。
end 处没有元素，不能读取 `*end()`。

`insert(p,x)` 在 `p` 前插入；`p` 可以是 `end()`。
`erase(p)` 销毁并移除 `p` 所指元素；`p` 不能是 `end()`。
删除只让指向被删元素的迭代器和引用不能再用；指向其他节点的仍有效。

vector 也能插入和删除。
链表的优势是：已经找到位置后，只需调整节点链接，插删本身是常数时间。找到那个位置仍要逐项走。
遍历时还要跟着节点链接访问，通常比连续存储花更多时间。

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

    // find_if 要从头逐条找姓名；找到位置后插入很快，不代表查找本身也很快。
    auto found = std::find_if(book.begin(), book.end(), [](const Entry& entry) {
        return entry.name == "Karl Popper";
    });

    assert(found != book.end());

    // 插入 Frege 不会搬走 Popper，found 仍指向 Popper。
    const Entry* retained = &*found;
    book.insert(found, Entry{"Frege", 456789});
    book.erase(book.begin());

    assert(retained == &*found && found->number == 234567);

    for (auto position = book.begin(); position != book.end(); ++position)
        std::cout << position->name << ": " << position->number << '\n';

    book.erase(found);

    // Popper 已被删掉，found 和 retained 都不能再用来访问它。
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

原书第 164 页；PDF 第 177 页。

`std::forward_list<T>` 每个节点只记录下一个节点，所以只能向前走，不能用迭代器往回走。
少存一个前驱指针，可以节省空间。
原书用一个指针说明空链表的大小；具体占多少字节仍由实现决定。

`forward_list` 没有 `size()`。
想知道有多少个元素，要从头走到尾逐个计数。
如果经常要立刻取得长度，应考虑其他容器。

插入或删除要给出目标前一个位置，调用 `insert_after` 或 `erase_after`。
要操作首元素，就传 `before_begin()`，也就是首节点之前的位置。
这个位置没有元素，不能解引用。

补充示例：[12_04_forward_list_insert_after_and_count.cpp](../examples/12_containers/12_04_forward_list_insert_after_and_count.cpp)。完整模块补充：C++23；不含模块导入：C++11。

```cpp
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11。
// 对应《A Tour of C++》第三版 §12.4，原书第 164 页。
#include <cassert>

import std;

int main()
{
    std::forward_list<int> values{2, 3};

    // insert_after 要给出前一个位置；在 before_begin 后插入，就成了新的首元素。
    values.insert_after(values.before_begin(), 1);

    // 这里不能用两个迭代器相减来算长度；distance 要走完链表，元素越多花的时间越多。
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

**原书片段与必要补全**（书第 164—165 页）。

```cpp
map<string,int> phone_book{
    {"David Hume",123456}, {"Karl Popper",234567},
    {"Bertrand Arthur William Russell",345678}
};
int get_number(const string& s) { return phone_book[s]; }
```

这里保留原书三条记录和下标查找。完整例另查 Joe，观察缺少姓名时会插入新条目，再用 at 修改它；原来的完整姓名没有缩写。


`std::map<K,V>` 根据键查值，例如根据姓名查电话号码。它也叫关联数组或字典。
通常用平衡二叉搜索树组织条目，常见实现是红黑树。

标准保证按键顺序遍历，查找等操作是对数复杂度，但不规定一定用哪种树。
每条元素的类型是 `pair<const K,V>`：可以改值，不能直接改键。
默认用 `std::less<K>` 比较键的先后。

`phone_book[name]` 会返回对应号码。
如果姓名不存在，它会插入新条目，并对值做值初始化；这里的 int 会是零。
因此下标访问可能改变 map，不能对 const map 使用。

不希望查找时插入新元素，就使用 `find` 或 `at`。
`find` 用 `end()` 表示缺失；`at` 抛出 `out_of_range`。
需要增加条目时，再显式调用插入操作。

map 判断两个键是否重复，看的是比较器，不一定调用 `==`。
如果 a 不排在 b 前面，b 也不排在 a 前面，map 就把它们当成等价的键。
比较结果必须遵守一致的先后规则，叫严格弱序，详见 §14.5.1。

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

    // Joe 不在电话簿里，所以下标访问会插入 Joe，并把整数号码设为零。
    const int number = book["Joe"];

    assert(number == 0 && book.size() == before + 1);

    std::cout << "inserted default=" << number << '\n';

    book.at("Joe") = 345678;

    // 默认按字符串的字典序输出姓名；不会按插入的先后顺序输出。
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

**原书片段与必要补全**（书第 165—167 页）。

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

原书省略了 == 的函数体；这里补成姓名和编号都相同才算相等，和散列使用的字段对应。
完整例保留电话簿，再用 Record 的 bolt/7/8 检查重复与非重复记录。
原书 hash 特化还定义 `argument_type` 和 `result_type`，这些历史别名不是当前接口的必要条件。


`unordered_map` 采用散列查找，不要求键有自然顺序。
`map` 查找为对数复杂度；百万元素约对应二十级比较。
这只是对规模的说明，不保证每次都精确比较二十次。

散列表先用键算出一个散列值，再据此选桶，在桶里用相等比较找键。
键分散得好时，平均只需检查少量元素，查询是平均常数复杂度。
如果很多键落进同一个桶，最坏可能要检查全部元素，变成线性复杂度。

电话簿初始化和下标接口与 `map` 相似。
下标访问没有找到键时，也会插入新条目，并初始化对应的值。
字符串及许多内置、标准类型已有 `std::hash`。

自己的类型可以写一个散列函数对象，作为容器的模板参数传入。
也可以按标准允许的规则，为这个自定义类型特化 `std::hash`。
这不代表可以随意向 std 加普通函数或新类型。

原书把姓名和产品代码分别散列，再用异或把两个结果组合起来。
规则是：两个键相等，散列值就必须相同。
反过来不成立：不同键可以得到同一个散列值，这叫冲突；容器还会用相等比较区分。

异或组合的质量要按实际数据测试。
加一个相关字段不一定能减少冲突。把同类型字段直接异或时，交换字段顺序还可能得到同样结果。
示例保留原书的组合方式，但不保证适合所有负载。

| 容器 | 键要求 | 遍历 | 查找复杂度 |
|---|---|---|---|
| `map` | 比较器要遵守严格弱序 | 按键的比较顺序 | 对数 |
| `unordered_map` | 相等键必须算出相同散列值 | 不保证顺序 | 平均常数，最坏线性 |

重新分配桶并调整元素所属桶，叫重新散列（rehash）。做完后旧迭代器不能再用，但指向原元素的指针和引用仍有效。
删除元素后，指向被删元素的指针和引用也不能再用。
不同实现的散列值、桶数和遍历顺序可能不同，不能把本机结果当成固定输出。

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

// 相等记录的两个字段都相同，所以哈希结果也相同；是否容易碰撞还要用实际数据测试。
struct RecordHash {
    std::size_t operator()(const Record& record) const
    {
        return std::hash<std::string>{}(record.name) ^ std::hash<int>{}(record.product_code);
    }
};

int main()
{
    std::unordered_map<std::string, int> book{{"David Hume", 123456}, {"Karl Popper", 234567},
                                                    {"Bertrand Arthur William Russell", 345678}};

    // 插入可能让桶重新分组（rehash），旧迭代器就不能再用；指向原元素的指针和引用仍有效。
    const int missing = book["Joe"];

    assert(missing == 0 && book.size() == 4);

    std::unordered_set<Record, RecordHash> records;
    const auto first = records.insert(Record{"bolt", 7});
    const auto second = records.insert(Record{"bolt", 7});

    // 编号也参与 == 比较；bolt、8 和 bolt、7 是不同记录。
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

补充例为自己的 Record 写 std::hash 特化，让容器默认就会使用它。
必须先写好特化，再让相关容器首次使用该类型。
原书的 `argument_type` 和 `result_type` 别名并非必需。

补充示例：[12_06_cpp11_std_hash_specialization.cpp](../examples/12_containers/12_06_cpp11_std_hash_specialization.cpp)。完整模块补充：C++23；不含模块导入：C++11。

```cpp
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11。
// 对应《A Tour of C++》第三版 §12.6，原书第 165—167 页。
#include <cassert>

import std;

struct Record { std::string name; int product_code; };

// 姓名和编号都相同才算相等；这时 hash 也必须算出相同值。
bool operator==(const Record& left, const Record& right)
{
    return left.name == right.name && left.product_code == right.product_code;
}

namespace std {
// 标准允许在规定条件下为自己定义的 Record 特化 hash。
template<> struct hash<Record> {
    // 相等记录必须得到相同哈希值；不同记录仍可能产生相同的哈希值，容器会再用 == 判断是否重复。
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

**原书片段与必要补全**（书第 167—168 页）。

```cpp
struct Event { vector<int> data = vector<int>(512); };
list<shared_ptr<Event>> q;
// m 是互斥锁，cv 是条件变量，LOTS 是事件数。
void producer()
{
    for (int n=0; n!=LOTS; ++n) {
        lock_guard lk{m};
        q.push_back(make_shared<Event>());
        cv.notify_one();
    }
}
```

原书先用普通分配，再改用内存池。PDF 第 180—181 页的池版本有几处接口错误：普通 vector/list 不能直接接收 memory_resource*；调用 allocate_shared 时必须传入分配器。资源名和虚函数也在下文更正。
完整例用 pmr::vector/list 和 allocate_shared 补齐这些接口，并按顺序检查使用的是哪个资源；没有模拟原系统的 16生产者/4消费者，也没有复现其性能。


默认分配器要处理各种大小、各种存活时间的对象。
通用分配可能花时间、占额外空间，还可能留下不易利用的碎片。
有明确需求时，可以给容器换专用分配器。

应用包括内存池、安全清零、线程专属分配和非均匀内存。
非均匀内存还可能需要匹配特定地址空间的指针类型。
采用这些技术，通常应有明确的测量依据或需求。

原书案例用 `list<shared_ptr<Event>>` 保存事件。
每个事件有 512 个整数；最后一个 shared_ptr 释放时销毁事件。
生产者先加互斥锁，再向队列追加事件并通知条件变量。

案例报告指出，十万次事件传递后，内存占用超过 6 GB。
当时有 16 个生产者和 4 个消费者。
改用内存池后，占用低于 3 MB，约减少两千倍。

这些数据来自原书系统的实测，本例不重现其性能结果。
减少的是分配碎片，实际活跃对象所需空间并未减少。
原书称此后内存稳定，系统可持续运行数月。

内存池把相近大小的申请放在一起，批量取得内存块，再重复利用归还的块。
`polymorphic_allocator<T>` 不自己决定从哪里取空间，而是把申请和释放交给传入的资源对象。
这套接口位于 `std::pmr`，名字来自多态内存资源（polymorphic memory resource）。

| 标准资源名（C++17） | 用途与条件 |
|---|---|
| `synchronized_pool_resource` | 多个线程可以同时申请和归还空间，不自动保护容器 |
| `unsynchronized_pool_resource` | 池自己不加锁，同时访问要由调用者同步 |
| `monotonic_buffer_resource` | 只往后分配，单次归还不回收；release 或销毁时整体释放 |

内存池能安全地同时处理申请，不代表使用它的队列也能同时修改。
多个线程操作共享队列时仍要加锁；同时修改事件内容也要同步。
无内部同步的资源可以交给不同线程使用，但不能让它们在没有同步保护时同时访问。

所有相关存储归还之前，资源对象必须还在，否则释放操作会用到已销毁的对象。
事件对象在最后一个 shared_ptr 销毁时释放，但管理引用计数的控制块可能要等最后一个 weak_ptr 也销毁。
所以没有强引用了，也不一定能立刻销毁资源。

示例让事件数组、链表节点和共享控制块都使用同一个池。
这里只按顺序创建和处理事件，便于检查它们从哪里申请空间；没有实现并发生产和消费。
使用条件变量的完整队列写法见 §18.4。

**原书修正（已核对 PDF 第 180—181 页）：**
要把资源指针传给这些容器，应使用 `pmr::vector` 和 `pmr::list`。

调用 allocate_shared 时，要把分配器作为参数传进去，不是把资源写成模板参数。
资源名应为表中标准名称，而非 `*_polymorphic_resource`。

自定义资源应派生自 `memory_resource`，并重写 `do_allocate`、`do_deallocate`、`do_is_equal`。
分配器调用公开的 allocate 等函数，它们再调用相应的 do_ 虚函数。

补充示例：[12_07_pmr_event_pool_and_resource_lifetime.cpp](../examples/12_containers/12_07_pmr_event_pool_and_resource_lifetime.cpp)。完整模块补充：C++23；不含模块导入：C++17。

```cpp
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++17。
// 对应《A Tour of C++》第三版 §12.7，原书第 167—168 页。
#include <cassert>

import std;

// Event 负责销毁 data 的元素和归还存储，但不删除资源对象；归还存储时资源必须还在。
struct Event {
    std::pmr::vector<int> data;

    // resource 不能是空指针；内部 vector 用它申请空间，并创建 512 个初值为零的整数。
    explicit Event(std::pmr::memory_resource* resource) : data(512, resource) {}
};

int main()
{
    // 池先创建、最后销毁；队列和事件归还存储时，池仍然存在。
    std::pmr::synchronized_pool_resource pool;
    std::pmr::list<std::shared_ptr<Event>> queue{&pool};
    for (int sequence = 0; sequence < 3; ++sequence) {
        // 第一个参数让共享对象使用 pool；最后的 &pool 传给 Event，让内部 vector 也使用 pool。
        auto event = std::allocate_shared<Event>(
            std::pmr::polymorphic_allocator<Event>{&pool}, &pool);
        event->data[0] = sequence;
        queue.push_back(event);
    }

    assert(queue.get_allocator().resource() == &pool);

    int sum = 0;

    // 池只保护申请和归还空间的操作；这里由一个线程处理队列，不能据此认为队列可以安全地并发修改。
    while (!queue.empty()) {
        auto event = queue.front();
        queue.pop_front();
        assert(event->data.size() == 512 && event->data.get_allocator().resource() == &pool);
        sum += event->data[0];

        // 本轮结束时 event 是最后一个 shared_ptr，它会销毁事件并把存储归还池。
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

**原书片段与必要补全**（书第 168—170 页）。

```cpp
vector<pair<int,string>> v;
v.push_back(pair{1,"copy or move"});
v.emplace_back(1,"build in place");
```

原书两次都插入键 1：一次先创建临时 pair，一次直接在容器中构造。
pair{1,"copy or move"} 会转换成容器需要的 pair<int,string>，两种写法处理的是同一个任务。
下方的队列等适配器、三路比较和 array/bitset 是补充内容。


先看需要按下标读、按键找，还是经常在中间插删，再选容器。
标准容器对同类操作尽量用相似的名字和行为。
但不会给每种容器都提供所有操作：例如，链表没有随机下标，forward_list 没有 size。

| 容器 | 含义 |
|---|---|
| `vector<T>` | 元素连续存放，可增减个数并用下标访问 |
| `list<T>` | 节点记录前后位置，可向前或向后遍历 |
| `forward_list<T>` | 节点只记录后一个位置，只能向前遍历 |
| `deque<T>` | 两端都能增删，也能随机访问，但整体不连续 |
| `map<K,V>` | 按键排序，每个等价键只有一条键值记录 |
| `multimap<K,V>` | 按键排序，同一个键可以有多条记录 |
| `unordered_map<K,V>` | 按散列查键，每个相等键只有一条记录，不保证遍历顺序 |
| `unordered_multimap<K,V>` | 按散列查键，同一个键可以有多条记录 |
| `set<T>` | 按键排序，只保存键，不保留重复键 |
| `multiset<T>` | 按键排序，只保存键，可以保留重复键 |
| `unordered_set<T>` | 按散列查键，不保留相等的重复键，不保证遍历顺序 |
| `unordered_multiset<T>` | 按散列查键，可以保留重复键 |

这些类型位于 `std`，分别由 `<vector>`、`<map>` 等头文件提供。
适配器还包括 `queue`、`stack` 和 `priority_queue`。
类似容器的专用类型还包括 `array<T,N>` 和 `bitset<N>`。

| 操作（并非所有容器都有） | 含义 |
|---|---|
| `value_type` | 元素类型 |
| `begin()` / `cbegin()` | 第一个元素的位置／只能读取元素的版本 |
| `end()` / `cend()` | 最后一个元素之后的位置／只读版本；没有元素可读取 |
| `size()` | 元素数；`forward_list` 不提供 |
| `empty()` | 是否为空 |
| `capacity()` | 不换存储空间时最多能放多少个元素 |
| `reserve(k)` | 扩容；`vector` 中不超过当前容量时无操作 |
| `resize(k)` | 改变元素数；新增元素通常值初始化 |
| `c[k]` | 按下标或键访问，不能假定会检查越界或缺少的键 |
| `at(k)` | 检查下标或键；越界或缺失抛异常 |
| `push_back(x)` | 在末尾复制或移动构造元素 |
| `emplace_back(args...)` | 把参数交给元素构造函数，在末尾创建元素 |
| `insert(p,x)` | 在支持此操作的序列中，于指定位置之前插入 |
| `erase(p)` | 删除元素；返回值取决于容器接口 |
| `c=c2` | 复制赋值，复制元素内容 |
| `c==c2` | 比较元素内容是否相等 |
| `c<=>c2` | 支持时按位置依次比较，第一个不同项决定大小关系，C++20 |

关联容器的下标是键访问，不是第 `k` 个元素。
无序容器支持相等比较，但不提供按字典序的 `<=>`。
`==` 通常不会从 `<=>` 自动生成；默认化比较另有专门规则。

算法通过同一套 begin/end 等接口访问元素，不用知道具体容器怎么存数据。
自己的容器也可以提供这些接口，例如原书带检查的 `Vector`。
接口名字相同，不代表花的时间相同。

`vector` 易于遍历和下标访问，中间修改会移动后续元素。
list 插删其他节点时，未删节点的位置仍有效；遍历要沿着节点链接逐项走。
序列较短、对象较小时，通常先选 `vector`，再根据测量调整。

原书指出，典型实现中空 `forward_list` 占一个字，空 `vector` 占三个字。
这是典型实现说明，不是标准对象大小保证。
空序列和极短序列很常见，可影响选择。

`push_back(pair{...})` 先创建一个临时 pair，再用它构造容器元素。
`emplace_back(...)` 直接把参数交给元素构造函数。
简单代码经过优化后，两者可能一样快；不能只看到 emplace 就认定它更快。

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

    // 直接传入 1 和字符串构造 pair，不必先创建临时 pair。
    entries.emplace_back(1, "build in place");

    for (const auto& [key, value] : entries)
        std::cout << key << ": " << value << '\n';

    const std::vector<int> left{1, 2}, right{1, 3};

    // 先比第一个位置，都是 1；再比 2 和 3，就能决定 left 小于 right。这叫字典序比较。
    assert((left <=> right) < 0);

    std::deque<int> ends{2};
    ends.push_front(1);
    ends.push_back(3);
    std::queue<int> fifo;
    std::stack<int> lifo;
    std::priority_queue<int> priority;
    for (int value : ends) { fifo.push(value); lifo.push(value); priority.push(value); }

    // 默认优先队列先提供最大值 3；普通队列先提供 1，栈先提供最后放入的 3。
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
| 1 | STL 容器保存一组元素，可以从头到尾访问。 |
| 2 | STL 容器负责释放自己管理的空间；指针元素指向的对象是否释放，要看指针类型。 |
| 3 | 默认选择 vector；改选其他容器应有理由。 [CG: SL.con.2] |
| 4 | 只想逐项访问时，用范围 for，或从 begin 走到 end。 |
| 5 | 先 reserve 再保存元素地址，减少扩容让旧地址不能再用的情况。 |
| 6 | 未经测量，不要假定 reserve 能带来性能收益。 |
| 7 | 使用容器的 push_back 或 resize，避免对数组手工 realloc。 |
| 8 | vector 增减元素后，检查旧迭代器还能不能用。 [CG: ES.65] |
| 9 | 不要认为用了下标就会自动检查越界。 |
| 10 | 需要检查下标或键时，使用 at。 [CG: SL.con.3] |
| 11 | 对有效范围使用范围 for 和库算法，避免手写下标错误。 |
| 12 | 容器保存自己的元素对象，插入时可能复制传入的值。 |
| 13 | 需要执行不同派生类的虚函数时保存指针；需要负责删除对象时优先用智能指针。 |
| 14 | vector 的 insert 和 push_back 往往比直觉预期更高效。 |
| 15 | 序列通常为空时，可考虑 forward_list。 |
| 16 | 性能应测量，不能只相信直觉。 |
| 17 | map 通常使用红黑树实现；具体树结构不由标准规定。 |
| 18 | unordered_map 是散列表。 |
| 19 | 通常用引用把容器传给函数，避免复制；返回结果时可以按值返回。 |
| 20 | 圆括号写初始个数，花括号逐个写初始值。 |
| 21 | 优先考虑少占额外空间、元素连续存放的数据结构。 |
| 22 | list 要跟着节点链接逐项走，遍历通常比连续存储更慢。 |
| 23 | 大量数据需快速键查找时，考虑无序容器。 |
| 24 | 需要有序遍历时，选择 map、set 等有序容器。 |
| 25 | 键没有合适自然顺序时，可选无序容器。 |
| 26 | 希望插入其他元素时原地址仍可用，可以考虑 map 或 list；删除原元素后仍不能再用。 |
| 27 | 通过实验检查散列函数是否适合实际数据。 |
| 28 | 可以用异或组合两个散列结果，但是否容易冲突还要测试。 |
| 29 | 熟悉并优先使用标准容器，而非手写数据结构。 |
| 30 | 如果内存申请拖慢了程序，考虑减少申请次数或使用专用分配器。 |

第 8 条要看具体 resize：没有搬走或删除的元素，其位置不一定失效。
第 26 条原书把 list 并列在“关联容器”中；list 实际是序列容器。
即使插入不改变原地址，删除元素或销毁相关存储后，旧地址仍不能再用。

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

    // 本次尾部追加还有空位，所以 first 还能用；一旦追加超过容量，旧元素地址就不能再用。
    sequence.push_back(3);

    assert(first == &sequence.front());

    std::map<int, int> indexed{{1, 10}};
    const int* mapped = &indexed.at(1);

    // 插入键 2 不会搬走键 1 的值；删除键 1 后，mapped 就不能再用。
    indexed.emplace(2, 20);

    assert(mapped == &indexed.at(1));

    // 这里只读取仍有效的地址；vector 即使预留了空间，中间插删仍会影响其后的位置。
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
