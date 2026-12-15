# 15 指针与值容器（Pointers and Containers）

本章依据《A Tour of C++》第 3 版第 15 章。
书页 195—212，PDF 第 208—225 页。
原文以 C++20 为背景。涉及 C++23 的补充或需要纠正的规则时，另行说明。

每个原编号节都有独立源文件，完整程序的执行代码与源码一致。文档保留简短出处，源码另有用途说明。

示例保留 `import std;`；宏所需头文件仍显式包含。
语言从 C++20 开始支持模块；标准库 `std` 模块从 C++23 开始提供。
头文件策略见[附录 A.3](20-module-std.md#a3-使用头文件use-headers)。

本章运行补充使用 `import std;`，可通过 CMake 逐个构建。
输出来自实际 C++23 运行；变化值和未运行分支在对应节标明。

在本教程目录中运行以下完整命令。
其他示例可替换源文件路径和输出文件名。

```bash
cmake -B build
cmake --build build --target 15_01_encapsulated_sequence_access
ctest --test-dir build --output-on-failure -R "^(15_01_encapsulated_sequence_access)$"
```

章首题句（原书引语）：教育涉及做什么、为何做、何时做；训练涉及如何做。—— Richard Hamming

## 15.1 引言（Introduction）

原书：书页 195—196，PDF 第 208—209 页。

内置对象和数组保存数据，指针与引用指向数据。
更专门的用途还需要容器、迭代器和资源管理指针。
容器保存元素，迭代器访问已有元素，资源管理指针负责在适当时机释放对象。它们的职责不同。

原文希望把操作放进类以后，仍能像直接使用底层数据那样高效。
这是一项设计目标，不能据此推断所有类型的大小都相同。
用户也能通过类及其构造函数、析构函数设计专用容器和智能指针。

下面由 `vector` 负责存储、长度与资源释放。
程序用算法访问其元素，不直接管理动态数组。

完整模块补充：C++23；不含模块导入：C++11。[独立示例](../examples/15_pointers_and_value_containers/15_01_encapsulated_sequence_access.cpp)

```cpp
// 对应《A Tour of C++》第 3 版 §15.1（Introduction）；书页 195。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11。
#include <cassert>

import std;

int main()
{
    // vector 自己保存元素和长度，并在销毁时释放内存。
    std::vector<int> values{1, 2, 3};

    // 追加元素可能让 vector 换一块内存；这里在追加后才取得迭代器，避开旧地址失效的问题。
    values.push_back(4);

    // 从整数 0 开始，所有中间结果都保存在 int 中；本例的和不会超出 int 范围。
    const int total = std::accumulate(values.begin(), values.end(), 0);

    assert(values.size() == 4 && total == 10);

    std::cout << "size=" << values.size() << " sum=" << total << '\n';
}
```

实际输出：

```text
size=4 sum=10
```

## 15.2 指针（Pointers）

原书：书页 196—197，PDF 第 209—210 页。

指针保存对象的地址，程序按指针的类型读取或修改对象。
多个指针可以指向同一个对象。
谁最终负责删除对象，谁就拥有对象的所有权。只使用已有对象、不负责删除的指针称为借用指针。

| 表示 | 含义与责任 |
|---|---|
| `T*` | 保存对象或序列的地址；单看类型不知道谁负责删除 |
| `T&` | 直接使用原对象，写变量名就能访问，不必写 `*` |
| `unique_ptr<T>` | 唯一拥有一个对象；也有数组形式 |
| `shared_ptr<T>` | 多个指针共同负责对象；最后一份指针放弃它时才删除 |
| `weak_ptr<T>` | 观察共享对象；先 `lock()` 再访问 |
| `span<T>` | 一起保存连续元素的地址和个数，不负责释放原数据 |
| `string_view` | 读取已有字符，不复制、不释放，也不能通过它修改字符 |
| 迭代器 | 按迭代器类别访问范围中的元素 |

原表写作 `string_view<T>`；准确泛型名为 `basic_string_view<CharT>`。
`string_view` 是 `basic_string_view<char>` 的别名。
原表的 `X_iterator<C>` 表示迭代器类别，不是标准模板名。

对象销毁后，借用指针可能悬空（dangling）。
通过悬空指针读写是未定义行为。
崩溃、读到旧数据或破坏其他对象等运行结果，都不能证明语言规则。

1. 不返回局部对象的地址；保存地址前先弄清原对象何时会被销毁。
2. 动态创建的对象交给负责删除它的对象管理；能用容器和算法时，少手工操作指针。
3. 静态存储对象通常存活到程序退出，但也有析构顺序边界。
4. 把指针算术限制在资源句柄的实现内部。
5. 使用 `span` 和 `string_view` 时，原数据必须还在，地址也不能已经失效。

下面同时展示借用、共享所有权与弱引用。
`weak_ptr::lock()` 返回的共享指针会在使用期间保持对象存活。

完整模块补充：C++23；不含模块导入：C++20。[独立示例](../examples/15_pointers_and_value_containers/15_02_owning_and_borrowed_references.cpp)

```cpp
// 对应《A Tour of C++》第 3 版 §15.2（Pointers）；书页 196。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20。
#include <cassert>

import std;

int main()
{
    auto owner = std::make_unique<int>(7);

    // get() 不把删除责任交出来；owner 的对象一旦被删除，pointer 和 reference 就不能再访问它。
    int* pointer = owner.get();
    int& reference = *owner;
    reference = 9; // 通过 reference 改的是原整数；删除它仍由 owner 负责。
    std::vector<int> values{1, 2, 3};

    // span 直接使用 vector 的元素；vector 换一块内存后，旧 span 不能继续访问。
    std::span<int> view{values};
    std::string text = "hello";

    // suffix 直接使用 text 中的字符；text 被销毁或更换字符存储后，这段访问可能失效。
    std::string_view suffix{text.data() + 1, text.size() - 1};
    auto shared = std::make_shared<int>(5);
    std::weak_ptr<int> observer = shared; // 即使 weak_ptr 还在，对象也可能已经被删除。
    if (auto locked = observer.lock()) {
        std::cout << "shared=" << *locked << '\n';
    }

    // locked 已在 if 结束时销毁，所以这里 reset() 会放弃最后一份 shared_ptr，并删除对象。
    shared.reset();

    assert(observer.expired() && *pointer == 9 && view.size() == 3);

    std::cout << "borrowed=" << reference << " span=" << view.size()
              << " text=" << suffix << " expired=" << observer.expired() << '\n';

    // 所有普通指针、引用和视图都在原数据还在时使用；不读取已经被删除的对象。
}
```

实际输出：

```text
shared=5
borrowed=9 span=3 text=ello expired=1
```

### 15.2.1 唯一与共享所有权（unique_ptr and shared_ptr）

原书：书页 197—200，PDF 第 210—213 页。

**原书动态对象工厂（第 198 页）：**省略的校验由应用决定。

```cpp
import std;
using namespace std;
struct X { int value; };
unique_ptr<X> make_X(int i)
{
    return unique_ptr<X>{new X{i}};
}
```

这里的 X 定义只补齐原例所需的单值初始化。
返回的指针把删除 X 的责任交给调用者，不复制 X；调用者不需要自己写 delete。

**原书资源示例（第 197—199 页）：**X、Z 和 No_file 是应用类型；此处省略其无关实现。
裸指针版本的两个提前出口会漏掉 `delete p`。

```cpp
// 资源泄漏：i<99 抛异常或 j<77 返回时，p 没有被删除。
void f(int i, int j)
{
    X* p = new X;
    unique_ptr<X> sp{new X};
    if (i < 99) throw Z{};
    if (j < 77) return;
    delete p;
}
```

如果不需要通过指针访问，原书直接创建局部对象 `X x`。
需要动态对象时，原书工厂返回 `unique_ptr<X>{new X{i}}`，把拥有权交给调用者。

共享文件原例保留如下；f、g 可保存共享指针，也可交给后台任务。

```cpp
import std;
using namespace std;
struct No_file {};
void f(shared_ptr<fstream>);
void g(shared_ptr<fstream>);

void user(const string& name, ios_base::openmode mode)
{
    shared_ptr<fstream> fp{new fstream(name, mode)};
    if (!*fp) throw No_file{};
    f(fp);
    g(fp);
}
```

它检查文件是否成功打开，最后一个拥有者析构时关闭文件。
下方计数资源是生命周期对照，不代替文件打开失败这一条件。

第 199 页还用以下聚合类型展示两种工厂；聚合的圆括号初始化需 C++20 支持。

```cpp
struct S { int i; string s; double d; };
auto p1 = make_shared<S>(1, "Ankh Morpork", 4.65);
auto p2 = make_unique<S>(2, "Oz", 7.62);
```

资源是取得后需要释放的东西。
内存、锁、套接字、线程句柄和文件句柄都属于资源。
泄漏会导致长期运行的程序逐渐退化，也可能使短程序资源不足。

让一个对象负责资源：对象创建时取得资源，销毁时释放资源。这种做法叫 RAII。
构造取得资源，析构释放资源。
正常离开、提前返回或抛异常离开作用域时，已经创建好的局部对象都会析构。

`scoped_lock` 构造成功后，线程才能操作受保护的数据。
离开作用域时锁会释放；但抛异常前已经改过的数据，不会因此自动恢复。
容器、字符串和流同样用对象管理元素、缓冲区与文件。

| 类型 | 核心规则 |
|---|---|
| 局部对象 | 能直接表达所需寿命时优先使用 |
| `unique_ptr<T>` | 不可复制，可移动；析构删除对象 |
| `unique_ptr<T[]>` | 负责删除整个数组，销毁时使用数组删除方式 |
| `shared_ptr<T>` | 可复制也可移动；最后一个拥有者释放对象 |
| `weak_ptr<T>` | 只观察，不阻止对象删除，可用于避免 shared_ptr 相互持有 |

裸 `new` 后手工 `delete` 容易漏掉异常和提前返回路径。
下面改用 RAII；不运行泄漏版本。
资源计数只用于检查本例是否释放了资源。

创建对象的函数返回 `unique_ptr` 后，调用者负责管理这份指针，最终自动删除对象。
返回容器则直接返回值，无需为整个集合额外分配智能指针。
返回值可以直接构造在接收位置，省掉复制；不能省掉时也可以使用移动。

`make_unique` 自 C++14 提供，`make_shared` 自 C++11 提供。
它们同时创建对象并建立拥有者，减少交接裸指针的机会。
`make_shared` 通常把对象和控制块合并分配。

这种分配策略不能当作所有实现的固定布局保证。

原文用共享 `fstream` 展示跨函数、跨任务延长文件寿命。
最后一个拥有者销毁时关闭文件，关闭时点因共享而难以预测。
下面用计数资源展示同样的生命周期规则，不创建真实文件。

多态对象的大小和具体类型由运行时决定，适合使用指针接口。
独占对象时使用 `unique_ptr<Shape>`，确实共享多态对象时才使用 `shared_ptr`。
经基类删除时，需要正确的虚析构或专门删除器。

`shared_ptr` 只协调有多少份指针还负责这个对象，不会替你保护对象里面的数据。
不同共享指针的计数操作是安全的，但这不保证被指对象没有数据竞争。
同一 `shared_ptr` 对象的并发修改也需要相应同步。

完整模块补充：C++23；不含模块导入：C++17。[独立示例](../examples/15_pointers_and_value_containers/15_02_01_raii_unique_shared_and_polymorphism.cpp)

```cpp
// 对应《A Tour of C++》第 3 版 §15.2.1（unique_ptr and shared_ptr）；书页 197。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++17。
#include <cassert>

import std;

struct Shape {
    // 允许通过基类指针销毁派生对象。
    virtual ~Shape() = default;

    virtual int area() const = 0;
};

// 保存整数边长，并实现 Shape 接口中的面积计算。
struct Square : Shape {
    explicit Square(int side) : side_{side} {}

    // 边长的平方不能超出 int 范围；函数不会检查是否溢出。
    int area() const override { return side_ * side_; }

private:
    int side_;
};

// 创建边长为 3 的正方形；调用者通过返回的 unique_ptr 负责删除它。
std::unique_ptr<Shape> make_shape()
{
    return std::make_unique<Square>(3);
}

// 创建对象时计数加一，销毁时减一；更新后的计数不能超出 int 范围。
// 使用调用者的计数器，不复制它；Resource 销毁前，计数器必须还在。
struct Resource {
    explicit Resource(int& count) : count_{count} { ++count_; }

    ~Resource() { --count_; }

    Resource(const Resource&) = delete;
    Resource& operator=(const Resource&) = delete;

private:
    int& count_;
};

int main()
{
    int live = 0;
    std::mutex mutex;
    try {
        std::scoped_lock lock{mutex};

        // resource 在 lock 后创建，抛异常离开时会先删除资源，再释放锁。
        auto resource = std::make_unique<Resource>(live);
        throw std::runtime_error{"stop"}; // 抛异常退出这个作用域时，也会清理资源和锁。
    } catch (const std::runtime_error&) {}
    std::scoped_lock lock{mutex}; // 前一个作用域的锁已经释放。

    assert(live == 0);

    auto shape = make_shape();

    // std::move 让后续构造选择移动操作；unique_ptr 的移动构造才真正把删除责任交给新指针。
    auto transferred = std::move(shape);

    assert(!shape && transferred->area() == 9);

    auto shared = std::make_shared<Resource>(live);
    std::weak_ptr<Resource> observer{shared};
    {
        // second_owner 也负责这个对象，因此 shared.reset() 后 Resource 还不会被删除。
        auto second_owner = shared;
        shared.reset();
        assert(live == 1 && !observer.expired());
    } // 最后一个 shared_ptr 离开作用域后删除资源；weak_ptr 不阻止删除。

    assert(live == 0 && observer.expired());

    std::cout << "exception cleanup=" << live << " area=" << transferred->area()
              << " expired=" << observer.expired() << '\n';
}
```

实际输出：

```text
exception cleanup=0 area=9 expired=1
```

unique_ptr 使用普通指针、删除器不保存额外数据时，通常开销很小。
有状态的删除器、特殊指针类型和共享控制块都会影响成本。
原文的零开销描述不能推广为固定 `sizeof` 保证。

只有函数需要接过删除责任或增加一份共同管理的指针时，才传智能指针。
只读写对象的函数通常接收 `T&`、`const T&` 或非拥有指针。

### 15.2.2 连续视图（span）

原书：书页 200—201，PDF 第 213—214 页。

**原书接口对照（第 200—201 页）：**两个函数都把范围清零，区别在于长度怎样传递。

```cpp
import std;
using namespace std;
void fpn(int* p, int n)
{
    for (int i = 0; i < n; ++i) p[i] = 0;
}
void fs(span<int> p)
{
    for (int& x : p) x = 0;
}
void use()
{
    int a[100];
    fpn(a, 100);
    fs(a);
}
```

原书列出的错误调用分别具有以下性质，不执行越界调用。

```cpp
// 未定义行为：fpn 将写出 a 的 100 元素范围。
fpn(a, 1000);
fpn(a + 10, 100);
```

```cpp
// 编译错误：fs 只接收一个 span 参数，不接收两个参数。
fs(a, 1000);
```

```cpp
// 未定义行为：构造 span 要求声明的范围有效，这里已越过 a 的末尾。
fs({a + 10, 100});
```

`fpn(a,x)` 与 `fs({a,x})` 都要求 x 不为负且不超过真实容量。
`span` 逐层传递的原片段是 `void f2(span<int> p) { f1(p); }`，f1 接受同一视图。
下方子范围修改是补充示例。

`span`（C++20）用来访问已有的连续元素，不负责释放它们，定义在 `<span>`。
动态长度的 span 保存首地址和元素个数。
固定长度形式把长度写入类型，可省去运行时长度成员。

`span{begin, size}` 描述底层范围 `[begin, begin + size)`。
底层数据可以来自数组或 `vector`，但必须保持有效。
视图不负责删除元素，也不会让原数据活得更久。

传统 `(pointer, count)` 要求调用者保证：指针后面确实有 count 个元素。
指针后未必存在调用者宣称的那么多元素。
原例将含 100 个元素的数组误传为 1000 个元素，导致越界。

由完整数组或连续容器构造 `span`，能自动取得大小。
随后逐层传递同一个视图，无需反复拆开并重新组合指针与长度。
`range-for` 可以访问全部元素，可写视图还能修改元素。

显式 `{pointer, count}` 仍要求范围真实存在。
原例 `{a + 10, 100}` 超过 100 元素数组的末尾。
如果传入的地址和长度本来就越界，`span` 也不能把它修好。

C++23 的 `operator[]` 不保证检查范围，越界为未定义行为。
调用 `subspan`、`first`、`last` 时，指定的元素个数和起点也不能越界。
原文对照的 `gsl::span` 提供检查，属于另一套库接口。

`span<const T>` 禁止通过视图修改元素。
`const span<T>` 只限制视图对象，元素仍可修改。
下面只清零中间子范围，并保留两端。

完整模块补充：C++23；不含模块导入：C++20。[独立示例](../examples/15_pointers_and_value_containers/15_02_02_span_size_subviews_and_mutation.cpp)

```cpp
// 对应《A Tour of C++》第 3 版 §15.2.2（span）；书页 200。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20。
#include <cassert>

import std;

// 把传入的现有元素改为零，不改变原容器的大小或容量。
// 调用期间原数据必须还在，地址也不能失效；没有元素时不写入。
void clear_values(std::span<int> values)
{
    for (int& value : values) value = 0; // 长度与指针一起传递。
}

// 把第 2、3 个元素改为零；values 至少要有三个能修改的元素。
// 函数只使用原数据，不负责释放，也不会检查元素个数。
void clear_middle(std::span<int> values)
{
    clear_values(values.subspan(1, 2));
}

int main()
{
    int raw[]{1, 2, 3, 4};
    clear_middle(raw); // 由数组推导长度，不手写元素个数。
    std::vector<int> dynamic{5, 6};

    clear_values(dynamic);

    // read_only 直接读取 raw，因此能看到刚才清零后的值；它自己不能修改元素。
    std::span<const int> read_only{raw};

    assert(read_only.size() == 4 && raw[0] == 1 && raw[3] == 4);

    for (int value : read_only) std::cout << value << ' ';
    std::cout << "dynamic=" << dynamic[0] << ',' << dynamic[1] << '\n';
}
```

实际输出：

```text
1 0 0 4 dynamic=0,0
```

## 15.3 容器（Containers）

原书：书页 201—202，PDF 第 214—215 页。

有些容器另有专用功能，不完全采用 STL 的动态容器模式。
它们也保存元素，但有的大小固定，有的能把不同类型放在一起，有的通过代理对象读写一位。

| 类型 | 内容与特点 |
|---|---|
| `T[N]` | 固定长度连续数组；多数表达式中退化为指针 |
| `array<T,N>` | 固定长度连续数组，保存长度信息和容器接口 |
| `bitset<N>` | 编译期指定长度的位集合 |
| `vector<bool>` | `vector` 特化；动态长度，元素可能紧凑存储 |
| `pair<T,U>` | 两个可不同类型的成员 |
| `tuple<T...>` | 零个或多个可不同类型的成员 |
| `basic_string<C>` | 字符序列与字符串操作 |
| `valarray<T>` | 数值序列与数值运算 |

`pair`、`tuple` 的成员可以有不同类型，这称为异构；表中其余类型的元素类型相同。
字符串的字符类型需满足其接口要求。
`valarray` 面向数值及相应运算，不提供通用对象容器的所有性质。

`bitset` 与 `vector<bool>` 的可写位访问使用代理。
得到的对象可能负责读写某一位，不能都当成普通 `T&` 使用。
字符串提供拼接等操作，部分处理还涉及区域设置。

`array` 元素连续，`list` 与 `map` 通常使用节点结构。
原文把 `tuple` 也列为连续布局，不能当作标准保证。
`tuple` 的成员布局、顺序与地址关系均不应依赖。

容器的不同需求可能互相冲突，单一类型无法全部满足。
能增长、插入后地址不变、元素连续排列等要求未必能同时满足，选容器时要决定哪些最重要。
下面把固定长度数组、不同类型的记录、位集合和数值运算放在一起使用。

完整模块补充：C++23；不含模块导入：C++14。[独立示例](../examples/15_pointers_and_value_containers/15_03_homogeneous_heterogeneous_and_bit_storage.cpp)

```cpp
// 对应《A Tour of C++》第 3 版 §15.3（Containers）；书页 201。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++14。
#include <cassert>

import std;

int main()
{
    std::array<int, 3> values{1, 2, 3};
    std::pair<std::string, int> named{"items", 3};
    auto record = std::make_tuple(std::string{"fish"}, 2, 7);
    std::bitset<5> flags{0b10101};
    std::vector<bool> dynamic_flags(5);
    auto proxy = dynamic_flags[1]; // 这是代理对象，不是 bool&。

    // proxy 仍指向 dynamic_flags 的第二位；给它赋值会改动容器，不是只改一份 bool 副本。
    proxy = true;
    std::valarray<int> numbers{1, 2, 3};

    // 把结果保存到新的 valarray doubled 中，后续读取不再依赖临时计算对象。
    std::valarray<int> doubled = numbers * 2; // valarray 提供数值运算。

    assert(dynamic_flags[1] && doubled.sum() == 12);

    std::cout << named.first << '=' << values.size()
              << " tuple=" << std::get<0>(record) << " flags=" << flags
              << " numeric=" << doubled.sum() << '\n';
}
```

实际输出：

```text
items=3 tuple=fish flags=10101 numeric=12
```

### 15.3.1 固定数组（array）

原书：书页 202—204，PDF 第 215—217 页。

**原书数组操作（第 202—204 页）：**原数据为 `{1,2,3}`，副本第二项改为 5，再整体赋回。

```cpp
import std;
using namespace std;
void user()
{
    array<int, 3> a1 = {1, 2, 3};
    auto a2 = a1;
    a2[1] = 5;
    a1 = a2;
}
```

原书用 `array<int,10> a` 调用 C 风格 `f(int*,int)`。
正确入口是 `f(a.data(),a.size())`；调用前应先初始化元素。
`f(a,a.size())` 因无数组到指针隐式转换而编译错误。
原书随后 `find(a,777)` 指范围查找，应明确使用 `ranges::find`。

```cpp
// 未定义行为：经 Shape* 对 Circle[] 做跨对象下标运算，不形成 Shape 数组。
Circle a1[10];
Shape* p1 = a1;
p1[3].draw();
```

```cpp
// 编译错误：array<Circle,10> 不隐式转为 Shape*。
array<Circle, 10> a2;
Shape* p2 = a2;
```

原书错误清单中的 `array<string,0> a2` 实际合法。
`array<int>`、`array<2>`、运行时 n 的 `array<string,n>` 则确实不能这样实例化。

`array<T,N>` 在对象内直接存储 N 个元素。
N 要在编译时确定；元素直接放在 array 对象里面，可以随它成为局部变量、成员或静态对象。
固定长度无需像 `vector` 那样单独管理可增长缓冲区。

一般使用花括号初始化。
初始化项不得多于 N；缺少的项由空初始化规则处理。
未显式初始化的算术元素可能是不确定值，应先写后读。

| 写法 | 规则 |
|---|---|
| `array<int,3>{1,2,3}` | 指定类型和长度 |
| `array<int,3>{1}` | 余下两个元素为零 |
| `array<int,0>{}` | 合法空容器，不能访问元素 |
| `array{1,2,3}` | C++17 推导为 `array<int,3>` |
| `array<string,n>` | 只有 n 为常量表达式时可用 |
| `array<int>` | 缺少模板长度，不能这样写 |
| `array<2>` | 第一个模板参数必须是类型 |

原文说长度必须为正、元素类型必须显式给出。
前者从 C++11 起就不成立；后者忽略 C++17 的类型推导。
需要运行时长度时改用 `vector`。

`array` 不隐式转换为指针。
调用 C 接口时显式使用 `data()` 与 `size()`。
算法则直接使用范围或 `begin()`、`end()`。

`array` 可以整体复制和赋值，比裸数组更容易按值传递。
元素直接放在 array 里面，有时能减少内存分配和通过指针访问的成本，但快不快要实际测量。
较大的局部数组可能耗尽有限的栈空间，选择时不能只考虑是否免分配。

某些实时系统限制动态分配，也会选择固定容量。
分配与释放可能造成碎片化或内存耗尽。
原书相关说明见 §12.7 与 §4.3。

派生对象数组不能经基类指针按下标访问多个元素。
将 `Circle[]` 退化为 `Circle*` 后再转为 `Shape*`，并不能解决步长问题。
即使 Shape 和 Circle 恰好一样大，也不能用 Shape* 的下标跨过一个 Circle 去访问下一个。

`array<Circle,N>` 不隐式转为 `Shape*`，能阻止该误用。

完整模块补充：C++23；不含模块导入：C++20。[独立示例](../examples/15_pointers_and_value_containers/15_03_01_array_copy_zero_extent_and_c_interface.cpp)

```cpp
// 对应《A Tour of C++》第 3 版 §15.3.1（array）；书页 202。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20。
#include <cassert>

import std;

// 把已有元素依次写成 1 到 size；size 不能超过 int 的最大值。
// data 后面要有 size 个能修改的 int，调用期间它们必须还在；size 为零时不读取或写入 data。
void fill_raw(int* data, std::size_t size)
{
    for (std::size_t i = 0; i < size; ++i) data[i] = static_cast<int>(i + 1);
}

struct Shape { virtual ~Shape() = default; };

struct Circle : Shape { int radius = 1; };

int main()
{
    std::array<int, 3> values{};
    fill_raw(values.data(), values.size()); // C 接口需要显式 data()。

    // copy 保存了另外三个元素，修改 copy 不会同时修改 values。
    auto copy = values;
    copy[1] = 5;
    values = copy; // 整个 array 可复制、赋值。
    const auto found = std::ranges::find(values, 5);

    // 没有元素的 array 可以查询 empty() 和 size()，但不能读取 begin() 指向的位置或第零项。
    std::array<int, 0> empty{}; // 标准允许零长度 array。
    std::array deduced{7, 8, 9}; // C++17 起可推导元素类型及长度。

    // array<Circle,3> 不会自动转成 Shape*；也不能用 Shape* 的下标去逐个访问 Circle 数组。
    static_assert(!std::is_convertible_v<std::array<Circle, 3>, Shape*>);
    assert(found != values.end() && empty.empty() && deduced.size() == 3);

    std::cout << "copied=" << values[1] << " empty=" << empty.size()
              << " deduced=" << deduced[0] << '\n';
}
```

实际输出：

```text
copied=5 empty=0 deduced=7
```

### 15.3.2 位集合（bitset）

原书：书页 204—205，PDF 第 217—218 页。

**原书位串与整数表示（第 204—205 页）：**在函数内进行以下构造与运算。

```cpp
import std;
using namespace std;
void user()
{
    bitset<9> bs1{"110001111"};
    bitset<9> bs2{0b1'1000'1111};
    bitset<9> bs3 = ~bs1;  // 001110000
    bitset<9> bs4 = bs1 & bs3; // 全零
    bitset<9> bs5 = bs1 << 2; // 000111100
}
void binary(int i)
{
    bitset<8 * sizeof(int)> b = i; // 原书假定每字节 8 位
    cout << b.to_string() << '\n';
}
void binary2(int i)
{
    bitset<8 * sizeof(int)> b = i;
    cout << b << '\n';
}
```

原书参数为 123，在 32 位 int、8 位字节的条件下显示 `00000000000000000000000001111011`。
下方固定 32 位的输出保留这个显示，但不是对所有 int 实现位宽的断言。

`bitset<N>` 保存 N 位标志，每位为 0 或 1，下标从 0 到 N-1。
N 可大于内置整数的位宽，适合编译期已知大小的位集合。
较小的位集合可能得到优化，但成本仍取决于实现和具体操作。

需要按名称处理标志时，也可以使用枚举或集合。
`bitset` 可以从整数或 0、1 字符串初始化。
字符串左侧表示高位，位下标 0 表示最低位。

| 操作 | 含义 |
|---|---|
| `~bits` | 逐位取反 |
| `bits & other`、`\|`、`^` | 与、或、异或 |
| `bits << n`、`bits >> n` | 移入零，丢弃移出的位 |
| `test(n)` | 检查第 n 位，越界抛异常 |
| `set(n)`、`reset(n)` | 设置或清除第 n 位 |
| `flip()`、`flip(n)` | 全部或指定位置取反 |
| `all()`、`any()`、`none()` | 是否全部为真、至少一位为真、全部为假 |
| `count()` | 值为真的位数 |
| `to_string()` | 返回二进制文本 |
| `to_ullong()` | 转为整数；超出范围时抛 `overflow_error` |

流输出也按高位在左的顺序写 0 与 1。
原文用 `8*sizeof(int)` 假定每字节 8 位。
要在不同机器上计算真实位数，应查看每字节位数 `CHAR_BIT`；这里固定打印 32 位。

完整模块补充：C++23；不含模块导入：C++14。[独立示例](../examples/15_pointers_and_value_containers/15_03_02_bitset_flags_shifts_and_conversion.cpp)

```cpp
// 对应《A Tour of C++》第 3 版 §15.3.2（bitset）；书页 204。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++14。
#include <cassert>

import std;

int main()
{
    std::bitset<9> bits{"110001111"};
    std::bitset<9> integer_bits{0b1'1000'1111};
    const auto inverted = ~bits;
    const auto shifted = bits << 2; // 移入零，移出的位被丢弃。

    assert(bits == integer_bits && (bits & inverted).none());

    std::cout << "bits=" << bits << " not=" << inverted << " shift=" << shifted << '\n';

    // 索引零表示最低位；flip、set、reset 在这里直接修改 bits 本身。
    bits.flip(0);
    bits.set(4);
    bits.reset(8);

    assert(bits.any() && !bits.all());

    std::cout << "edited=" << bits.to_string() << " count=" << bits.count()
              << " integer=" << bits.to_ullong() << '\n';

    // 高位让这个值超出整数范围时，转换会失败，不会只保留低位。
    constexpr auto kDigits = std::numeric_limits<unsigned long long>::digits;
    std::bitset<kDigits + 1> wide;

    // 把 unsigned long long 装不下的高位设为 1，确保接下来的整数转换失败。
    wide.set(kDigits);
    try {
        static_cast<void>(wide.to_ullong());
        return 1;
    } catch (const std::overflow_error&) {
        std::cout << "wide integer overflow caught\n";
    }

    std::cout << "123=" << std::bitset<32>{123} << '\n'; // 固定显示 32 位。
}
```

实际输出：

```text
bits=110001111 not=001110000 shift=000111100
edited=010011110 count=5 integer=158
wide integer overflow caught
123=00000000000000000000000001111011
```

### 15.3.3 二元组（pair）

原书：书页 205—207，PDF 第 218—220 页。

**原书两种结果（第 205—207 页）：**Entry、Error_code 和实际搜索过程由应用补全。

```cpp
struct My_res { Entry* ptr; Error_code err; };
My_res complex_search(vector<Entry>& v, const string& s);
// 通用接口可改为以下返回类型；不能仅靠返回类型重载，两个版本单独使用。
pair<Entry*, Error_code> complex_search_pair(vector<Entry>& v, const string& s);
```

原书初始化 `err` 时写 `Error_code::found`，使用处检查 `Error_code::good`。
应由应用统一错误码定义，不能假定它们必然相同。
结构化绑定片段取出 `[ptr,success]` 后，应使用 ptr；原文后面的 `r.ptr` 是旧名称残留。

原书查询的对象是 `Record`，查所有名字为 Reg 的记录：

```cpp
auto less = [](const Record& r1, const Record& r2) { return r1.name < r2.name; };
void f(const vector<Record>& v) // 前提：已按 name 排序
{
    auto [first, last] = equal_range(v.begin(), v.end(), Record{"Reg"}, ::less);
    for (auto p = first; p != last; ++p) cout << *p; // Record 需提供 <<
}
```

原页使用未限定的 less；这里用 `::less` 指定全局变量，避免与标准 std::less 同名。
下方 Entry 同名记录是这个搜索的补全，数值字段和输出由教程提供。

函数同时返回值和错误码时，需要保存两个结果。
单个 `nullptr` 或末尾迭代器只能直接表示一种失败状态。
用结构体给两个结果起名字，可以看清哪个是结果、哪个是错误原因。

通用代码要一起返回两个值时，可以用 `<utility>` 的 `pair<T,U>`。
成员名为 `first`、`second`。
结构化绑定（C++17）可以在使用处为它们取明确的名称。

下面先返回元素指针与错误码，再查找排序范围。
返回的指针借用容器元素，容器重新分配或删除元素后，指针可能失效。

`equal_range` 返回 first 和 last 两个迭代器；结果从 first 开始，到 last 之前结束，称为半开范围。
输入要按同一个比较器分成算法要求的几段；先按这个比较器排序，就能满足要求。
结果包含按比较器与目标等价的元素，不要求元素经 `operator==` 比较相等。

原文按 `Record::name` 比较，查出所有同名的 Reg 记录。
下面保留这种查询；记录的其他字段可以不同。

`pair` 的赋值和比较取决于对应元素能否完成该操作。
比较先看 first；first 相等时再看 second，这就是字典序。
`pair{...}` 的推导与 `make_pair(...)` 可避免重复写类型。

具体业务优先考虑命名结构。
相比反复约定 `first`、`second` 的含义，命名结构更便于维护。

完整模块补充：C++23；不含模块导入：C++17。[独立示例](../examples/15_pointers_and_value_containers/15_03_03_pair_search_results_and_equal_range.cpp)

```cpp
// 对应《A Tour of C++》第 3 版 §15.3.3（pair）；书页 205。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++17。
#include <cassert>

import std;

enum class ErrorCode { good, missing };

struct Entry { std::string name; int value; };

// 按 name 查找第一项：成功返回元素指针与 good，失败返回 nullptr 与 missing。
// 返回地址指向 entries 的原元素；元素被销毁、删除或地址失效后，就不能再用这个指针。
std::pair<Entry*, ErrorCode> search(std::vector<Entry>& entries, const std::string& name)
{
    auto found = std::find_if(entries.begin(), entries.end(),
                             [&](const Entry& entry) { return entry.name == name; });
    if (found == entries.end()) return {nullptr, ErrorCode::missing};
    return {&*found, ErrorCode::good};
}

int main()
{
    std::vector<Entry> entries{{"Ada", 1}, {"Reg", 2}, {"Reg", 3}};

    // 成功状态确认后才访问 pointer；查找失败的 pair 会包含 nullptr。
    auto [pointer, error] = search(entries, "Ada");

    assert(error == ErrorCode::good && pointer->value == 1);

    auto less = [](const Entry& left, const Entry& right) { return left.name < right.name; };

    // entries 初始化时已按 name 排好序；这里用相同的 less 查找，name 相同的记录在比较器下等价。
    auto [first, last] = std::equal_range(entries.begin(), entries.end(), Entry{"Reg", 0}, less);
    std::pair deduced{first, 2};
    auto made = std::make_pair(first, 2);

    assert(deduced == made && std::distance(first, last) == 2);

    std::cout << "found=" << pointer->name << ':' << pointer->value << " equal=";

    // 从 first 读到 last 之前，不读取 last；这里只比较 name，不比较 value。
    for (auto it = first; it != last; ++it) std::cout << it->value << ' ';
    std::cout << '\n';
}
```

实际输出：

```text
found=Ada:1 equal=2 3 
```

### 15.3.4 元组（tuple）

原书：书页 207—208，PDF 第 220—221 页。

**原书递归打印（第 208 页）：**按值接收元组，递归索引在编译期确定。

```cpp
import std;
using namespace std;
template<size_t N = 0, typename... Ts>
constexpr void print(tuple<Ts...> tup)
{
    if constexpr (N < sizeof...(Ts)) {
        cout << get<N>(tup) << ' ';
        print<N + 1>(tup);
    }
}
void print_original_values()
{
    tuple t0{};
    auto t2 = make_tuple(string{"Herring"}, 10, 1.23);
    print(t0);
    print(t2);
    print(tuple{"Norah", 17, "Gavin", 14, "Anya", 9, "Courtney", 9, "Ada", 0});
}
```

空元组不打印元素。原书每次递归按值接收，可能再复制一份元组；下面用 const 引用避免这些复制。

**原书元组数据与操作（第 207—208 页）：**这些语句放在同一函数内，使用 std 名称与字符串字面量后缀。

```cpp
import std;
using namespace std;
using namespace std::string_literals;
void user()
{
    tuple t0{};
    tuple<string, int, double> t1{"Shark", 123, 3.14};
    auto t2 = make_tuple(string{"Herring"}, 10, 1.23);
    tuple t3{"Cod"s, 20, 9.99};
    auto fish = get<string>(t1); // Shark
    auto count = get<int>(t1); // 123
    auto price = get<double>(t1); // 3.14
    get<string>(t1) = "Tuna";
    get<int>(t1) = 7;
    get<double>(t1) = 312;
    auto [bound_fish, bound_count, bound_price] = t1;
    cout << bound_fish << ' ' << bound_count << ' ' << bound_price << '\n';
    bound_fish = "Sea Bass"; // 修改绑定的副本
}
```

原文两套 fish/count/price 声明各自是独立访问示意，这里改绑定名以便合并验证。
其递归打印按值接收 `tuple<Ts...> tup`，每步写 `get<N>(tup) << ' '`，再 `print<N+1>(tup)`。
原调用包括空元组、`Herring 10 1.23`，以及如下十个异构元素：

```cpp
print(tuple{"Norah", 17, "Gavin", 14, "Anya", 9, "Courtney", 9, "Ada", 0});
```

下方 const 引用递归和引用绑定为补充；其中 `Tuna 7 1.23` 不是原书修改 t1 后的结果。

`tuple<T...>` 可以一起保存零个或多个值，每个值的类型可以不同。
定义在 `<tuple>`，可视为 `pair` 的推广。
元组不会自动检查成员之间的关系，例如数量是否与价格匹配；需要保证这些条件时，用类控制修改。

| 创建或访问 | 规则 |
|---|---|
| `tuple<>{}` | 空元组 |
| `tuple<string,int,double>{...}` | 显式指定成员类型 |
| `make_tuple(...)` | 根据参数创建值元组 |
| `tuple{...}` | C++17 类模板参数推导 |
| `get<0>(tuple)` | 编译期索引，从零开始 |
| `get<string>(tuple)` | 该类型在元组中必须恰好出现一次 |
| `get<int>(tuple) = 7` | 可写元组中的对应成员 |
| `auto [a,b,c] = tuple` | 先复制元组，再通过 a、b、c 使用副本中的成员 |
| `auto& [a,b,c] = tuple` | 直接使用原元组的成员，修改会写回原值 |

固定业务结果常用命名结构。
数量和类型不固定的通用参数与结果，则适合使用元组。
函数返回元组后可直接结构化绑定，免去多次 `get`。

遍历元组不是普通运行时下标循环。
原文让索引每次加一，再用参数包长度和 `if constexpr` 判断还有没有下一项。
下面按常量索引逐项打印，空元组不打印元素。

赋值、相等和顺序比较取决于元素操作。
二元素元组与兼容的二元组之间支持相应转换。
这里不依赖成员的实际物理布局。

完整模块补充：C++23；不含模块导入：C++17。[独立示例](../examples/15_pointers_and_value_containers/15_03_04_tuple_binding_and_compile_time_traversal.cpp)

```cpp
// 对应《A Tour of C++》第 3 版 §15.3.4（tuple）；书页 207。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++17。
#include <cassert>

import std;

// 从编译时确定的 Index 开始打印；要打印的元素必须能用 cout << 输出。
// 只读取传入的元组，不保存引用；Index 大于或等于元素个数时，不打印任何元素。
template<std::size_t Index = 0, typename... Types>
void print_tuple(const std::tuple<Types...>& values)
{
    // 没有这一项时，if constexpr 不编译分支里的代码，因此不会生成越界的 get<Index>。
    if constexpr (Index < sizeof...(Types)) {
        if constexpr (Index != 0) std::cout << ' ';
        std::cout << std::get<Index>(values); // 索引在编译期确定。
        print_tuple<Index + 1>(values);
    }
}

int main()
{
    std::tuple<> empty{};
    auto catch_today = std::make_tuple(std::string{"Herring"}, 10, 1.23);
    std::get<std::string>(catch_today) = "Tuna"; // 类型访问要求该类型只出现一次。
    auto [fish, count, price] = catch_today;
    fish = "Sea Bass"; // fish 来自元组副本，修改它不会改动原 tuple。
    auto& [original_fish, original_count, original_price] = catch_today;

    // original_count 直接修改原元组；先前复制出来的 count 仍是 10。
    original_count = 7;

    assert(std::get<0>(catch_today) == "Tuna" && count == 10);

    print_tuple(empty);
    print_tuple(catch_today);

    std::cout << '\n';

    std::tuple<int, int> converted{std::pair{1, 2}};

    assert(std::get<1>(converted) == 2);

    std::cout << "copy=" << fish << " price=" << price << " original=" << original_fish
              << " price=" << original_price << '\n';
}
```

实际输出：

```text
Tuna 7 1.23
copy=Sea Bass price=1.23 original=Tuna price=1.23
```

## 15.4 候选值（Alternatives）

原书：书页 208—209，PDF 第 221—222 页。

一个结果可能是字符串，也可能是错误码，或者没有值；这些类型用来保存这类结果。
它们用途相近，但没有完全统一的访问接口。

| 类型 | 能保存什么，怎样读取 |
|---|---|
| `union` | 内置联合，通常要自己记住当前用了哪个成员，并管理它的创建和销毁 |
| `variant<T...>` | 提前列出可保存的类型，自动记住当前保存哪一种 |
| `optional<T>` | 一个 T 值或无值 |
| `any` | 任意可复制对象类型的值，或无值 |

`variant` 通常保存其中一种类型的值；换成另一种值时如果抛异常，也可能暂时没有值。
`optional`、`any` 的空状态则是普通状态。
下面用三个标准类型展示这些接口差异。

完整模块补充：C++23；不含模块导入：C++17。[独立示例](../examples/15_pointers_and_value_containers/15_04_alternative_sets_and_empty_states.cpp)

```cpp
// 对应《A Tour of C++》第 3 版 §15.4（Alternatives）；书页 208。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++17。
#include <cassert>

import std;

int main()
{
    // 这里保存的是字符串，虽然 int 排在类型列表第一位，也不能按 int 读取。
    std::variant<int, std::string> closed{std::string{"ready"}};
    std::optional<int> maybe; // 没有值是类型明确定义的状态。
    std::any open{3.5}; // 没有提前列出所有类型，但 any 记住了现在保存的类型。

    // has_value() 只检查有没有值；any_cast<double> 还要求里面实际保存的是 double。
    assert(std::holds_alternative<std::string>(closed) && !maybe && open.has_value());

    std::cout << "variant=" << std::get<std::string>(closed)
              << " optional=" << maybe.has_value()
              << " any=" << std::any_cast<double>(open) << '\n';
}
```

实际输出：

```text
variant=ready optional=0 any=3.5
```

### 15.4.1 类型安全联合（variant）

原书：书页 209—210，PDF 第 222—223 页。

`variant<A,B,C>` 通常比手工联合更易管理。
创建或赋值时，它记住现在保存的类型；销毁时，它会清理当前保存的对象。
可以返回消息字符串，也可以返回具名错误码。

`holds_alternative<T>` 检查类型，`get<T>` 取得对应值。
如果当前保存的不是这个类型，`get` 会抛 `bad_variant_access`。
当前类型不是 T 时，`get_if<T>` 返回空指针。

编译器节点也可由表达式、语句、声明和类型组成。
可以逐一检查类型再调用对应函数，但每增加一种类型，判断分支也会变多。
`visit` 把当前保存的值交给对应函数；这组处理函数就是访问者。

下面的 `Overloaded` 继承多个 callable。
`using Callables::operator()...` 把各个调用运算符放在一起，让参数类型决定调用哪一个重载。
推导指引根据 lambda 类型推导模板参数；`Overloaded` 是本例的自定义类型。

`visit` 根据当前保存的类型，调用相应的重载函数。
这组函数要能处理列表里的每一种类型；调用结果还要满足 visit 的返回类型要求。
这种分派与虚函数调用的成本可能不同，不能仅凭写法判断快慢。

补充：换成另一种类型时，如果创建新值抛异常，variant 可能失去当前值；用 `valueless_by_exception()` 检查。
处于这种无值状态时，调用 `get` 或 `visit` 也会抛异常。
下面只执行成功的类型切换，不刻意触发这种异常无值状态。

完整模块补充：C++23；不含模块导入：C++17。[独立示例](../examples/15_pointers_and_value_containers/15_04_01_variant_tag_checks_and_visitation.cpp)

```cpp
// 对应《A Tour of C++》第 3 版 §15.4.1（variant）；书页 209。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++17。
#include <cassert>

import std;

enum class ErrorCode { empty };

// 从传入的流读取一行；读到非空字符串就返回它，否则返回 ErrorCode::empty。
// 返回值保存自己的数据；如果流设置为读取失败时抛异常，这个函数也可能抛异常。
std::variant<std::string, ErrorCode> compose_message(std::istream& input)
{
    std::string message;
    if (std::getline(input, message) && !message.empty()) return message;

    // ErrorCode::empty 是正常保存的错误码，不是 variant 因异常丢失当前值的状态。
    return ErrorCode::empty;
}

// 继承多个可调用对象，把它们的 operator() 放在一起，组成不同参数类型的重载。
// 这些可调用对象的类型必须能被继承；用于 visit 时，它们要能处理所有候选类型。
template<typename... Callables>
struct Overloaded : Callables... { using Callables::operator()...; };

template<typename... Callables>
Overloaded(Callables...) -> Overloaded<Callables...>;
struct Expression { int value; };

struct Statement { std::string text; };

struct Declaration { std::string name; };

struct Type { std::string name; };

using Node = std::variant<Expression, Statement, Declaration, Type>;
int main()
{
    std::istringstream input{"hello\n"};
    auto message = compose_message(input);

    assert(std::holds_alternative<std::string>(message));

    std::cout << "message=" << std::get<std::string>(message) << '\n';

    std::istringstream empty_input;
    const auto error = compose_message(empty_input);

    assert(std::holds_alternative<ErrorCode>(error));

    std::cout << "empty input rejected\n";

    Node node{Expression{7}};

    // 四个 lambda 分别接收四种节点，使 visit 能调用对应重载。
    auto check = Overloaded{
        [](const Expression& value) { std::cout << "expression=" << value.value << '\n'; },
        [](const Statement& value) { std::cout << "statement=" << value.text << '\n'; },
        [](const Declaration& value) { std::cout << "declaration=" << value.name << '\n'; },
        [](const Type& value) { std::cout << "type=" << value.name << '\n'; }};

    // 先处理 Expression，再赋值为 Declaration；variant 自动销毁旧值并创建新值。
    std::visit(check, node);
    node = Declaration{"answer"};
    std::visit(check, node);
    try {
        // node 此时持有 Declaration，错误类型的 get 进行检查并抛异常。
        static_cast<void>(std::get<Statement>(node));
        return 1;
    } catch (const std::bad_variant_access&) {
        std::cout << "wrong alternative caught\n";
    }
}
```

实际输出：

```text
message=hello
empty input rejected
expression=7
declaration=answer
wrong alternative caught
```

### 15.4.2 可选值（optional）

原书：书页 210—211，PDF 第 223—224 页。

`optional<T>` 表示 T 值或无值，不依赖额外动态分配。
它自己保存值，也允许没有值。
值放在 optional 对象里面，不是另一个对象的地址。

函数可以返回消息，也可以返回 `{}` 或 `nullopt`。
可以通过条件转换或 `has_value()` 检查是否有值。
确认有值之后，才能用 `*value` 或 `value->member` 读取。

原文的求和示例将空参数当作零，这里保留三个结果：36、17、0。
下面还分别展示默认值和检查式访问。

| 访问 | 空对象时的行为 |
|---|---|
| `operator*`、`operator->` | 空对象不能这样读取；C++23 下是未定义行为 |
| `value()` | 抛 `bad_optional_access` |
| `value_or(default_value)` | 返回提供的默认值 |

原文所说的“访问空对象不抛异常”，只适用于解引用形式。
不能推广到 `value()`。
`*a + *b` 若未检查空状态，不是安全的求和实现。

完整模块补充：C++23；不含模块导入：C++17。[独立示例](../examples/15_pointers_and_value_containers/15_04_02_optional_presence_sum_and_checked_access.cpp)

```cpp
// 对应《A Tour of C++》第 3 版 §15.4.2（optional）；书页 210。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++17。
#include <cassert>

import std;

// 从传入的流读取一行并返回非空字符串；读取失败或字符串为空时返回 nullopt。
// 不保存流的引用；如果流按设置抛异常，本函数不处理，继续交给调用者。
std::optional<std::string> compose_message(std::istream& input)
{
    std::string message;
    if (std::getline(input, message) && !message.empty()) return message;

    return std::nullopt;
}

// 没有值的参数当作零；从零开始相加时，每一步结果都不能超出 int 范围。
int sum(std::optional<int> first, std::optional<int> second)
{
    int result = 0;
    if (first) result += *first; // 解引用前检查是否有值。
    if (second) result += *second;
    return result;
}

int main()
{
    std::istringstream input{"hello\n"};
    if (auto message = compose_message(input)) std::cout << *message << '\n';

    assert(sum(17, 19) == 36 && sum(17, {}) == 17 && sum({}, {}) == 0);

    std::cout << sum(17, 19) << ' ' << sum(17, {}) << ' ' << sum({}, {}) << '\n';

    std::optional<int> empty;

    // value_or(8) 返回备用整数，empty 本身仍为空，随后 value() 因此继续失败。
    std::cout << "fallback=" << empty.value_or(8) << '\n';

    try {
        static_cast<void>(empty.value()); // value() 与 operator* 的错误行为不同。
        return 1;
    } catch (const std::bad_optional_access&) {
        std::cout << "checked access caught\n";
    }
}
```

实际输出：

```text
hello
36 17 0
fallback=8
checked access caught
```

### 15.4.3 任意可复制值（any）

原书：书页 211—212，PDF 第 224—225 页。

**原书提取方式（第 212 页）：**compose_message 返回 any，可能保存字符串或整数错误码。

```cpp
import std;
using namespace std;
void user(any& m)
{
    string& s = any_cast<string&>(m);
    cout << s;
}
```

any 保存字符串时得到对内部字符串的引用；保存整数时此调用抛 bad_any_cast。
原页把异常名写成 bad_any_access，正确名称见下文。
下方指针形式的类型检查、追加感叹号和 reset 都是补充操作。

使用 any 时，不必提前列出所有可能保存的类型。
它既保存对象，又记住类型；外部统一使用 any，这种隐藏具体类型的做法叫类型擦除。
被保存类型必须可复制构造，不能直接保存 `unique_ptr`。

消息函数可以返回字符串，也可以返回整数错误编号。
取值时仍要写出实际保存的类型；`any_cast` 不会把整数自动换成浮点数。
`has_value()` 检查空状态，`type()` 查询保存类型。

值或引用形式 `any_cast<T>` 类型不符时抛 `bad_any_cast`。
原文写作 `bad_any_access`，标准异常名称为 `bad_any_cast`。
指针形式则返回空指针，适合先检查再访问。

下面先修改保存的字符串，再检查类型不匹配时的转换行为。
最后换成整数并清空对象。
如果一开始就知道所有可能的类型，用 `variant` 可以让调用者直接看到这份类型列表。

完整模块补充：C++23；不含模块导入：C++17。[独立示例](../examples/15_pointers_and_value_containers/15_04_03_any_type_checks_and_cast_failures.cpp)

```cpp
// 对应《A Tour of C++》第 3 版 §15.4.3（any）；书页 211。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++17。
#include <cassert>

import std;

// 从传入的流读取一行：有非空消息就让 any 保存 string，否则让它保存整数 42。
// 返回值保存自己的对象；读取或创建对象时抛出的异常，本函数不处理，继续交给调用者。
std::any compose_message(std::istream& input)
{
    std::string message;
    if (std::getline(input, message) && !message.empty()) return message;
    return 42;
}

int main()
{
    std::istringstream input{"hello\n"};
    std::any message = compose_message(input);

    // 指针形式失败时返回 nullptr；引用形式失败时抛异常。
    if (auto* text = std::any_cast<std::string>(&message)) {
        // text 指向 any 里面的字符串；any 换成别的值、清空或被销毁后，就不能再用 text。
        *text += "!";
        std::cout << *text << '\n';
    }

    assert(std::any_cast<int>(&message) == nullptr);

    try {
        static_cast<void>(std::any_cast<int>(message));
        return 1;
    } catch (const std::bad_any_cast&) {
        std::cout << "wrong type caught\n";
    }

    std::istringstream empty_input;
    message = compose_message(empty_input);

    assert(std::any_cast<int>(message) == 42);

    // reset 销毁所保存的整数并进入普通空状态；不是把整数值改成零。
    message.reset();

    std::cout << "empty=" << !message.has_value() << '\n';
}
```

实际输出：

```text
hello!
wrong type caught
empty=1
```

## 15.5 建议（Advice）

原书：书页 212—212，PDF 第 225—225 页。

以下按原文顺序保留全部 24 条建议。
第 1 条原文跨引到下一章；智能指针建议强调所有权责任。

| 序号 | 原书建议 |
|---|---|
| 1 | 有用的库不必规模大或结构复杂；参见 §16.1。 |
| 2 | 资源拿到后需要释放，可以手工释放，也可以由对象自动释放。 |
| 3 | 让管理对象在析构时释放资源，这就是 RAII。 |
| 4 | 单看 `T*` 不知道它只负责访问，还是还负责删除对象。 |
| 5 | 用 `unique_ptr` 指向拥有的多态对象。 |
| 6 | 只在确实共享所有权时使用 `shared_ptr`。 |
| 7 | 优先用专门管理该资源的对象，例如文件或锁对象，再考虑智能指针。 |
| 8 | 局部对象足够时，不使用智能指针。 |
| 9 | 优先使用 `unique_ptr`，需要共享才用 `shared_ptr`。 |
| 10 | 用智能指针参数和返回值，接过删除责任或增加一份共同管理的指针。 |
| 11 | 用 `make_unique()` 构造唯一指针。 |
| 12 | 用 `make_shared()` 构造共享指针。 |
| 13 | 原书建议优先用智能指针管理资源，而非依赖垃圾回收。 |
| 14 | 范围接口优先用 `span`，少用指针加数量。 |
| 15 | 用 `span` 支持 `range-for`。 |
| 16 | 编译期已知序列长度时使用 `array`。 |
| 17 | 优先使用 `array` 而非内置数组。 |
| 18 | 固定位数 N 不必等于内置整数的位宽，可使用 `bitset<N>`。 |
| 19 | 不滥用 `pair` 和 `tuple`；命名结构通常更清楚。 |
| 20 | 创建 `pair` 时使用类型推导或 `make_pair()`。 |
| 21 | 创建 `tuple` 时使用类型推导或 `make_tuple()`。 |
| 22 | 优先使用 `variant`，少直接使用联合。 |
| 23 | 要按当前保存的类型调用不同函数时，考虑 `visit()` 和自定义 `Overloaded`。 |
| 24 | 读取前先检查：variant 或 any 保存什么类型，optional 有没有值。 |

下面把值容器、只读视图、命名结果和唯一所有权组合使用。
修改函数只通过引用访问原整数，不复制智能指针，也不接过删除责任。

完整模块补充：C++23；不含模块导入：C++20。[独立示例](../examples/15_pointers_and_value_containers/15_05_ownership_boundary_and_named_result.cpp)

```cpp
// 对应《A Tour of C++》第 3 版 §15.5（Advice）；书页 212。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20。
#include <cassert>

import std;

// 保存总和与项数两个独立数值，不再依赖输入数组。
struct Summary { int total; std::size_t count; };

// 读取传入的整数，返回总和与项数；相加的每一步结果都不能超出 int 范围。
Summary summarize(std::span<const int> values)
{
    int total = 0;
    for (int value : values) total += value;
    return {total, values.size()};
}

// 把传入的整数加一，不负责释放它；原值必须小于 int 的最大值。
void increase(int& value) { ++value; }

int main()
{
    std::vector<int> values{2, 3, 5};

    // Summary 保存的是两个数；函数返回后，这两个结果不再依赖 span 或 vector 的内存。
    const auto result = summarize(values);
    auto owner = std::make_unique<int>(result.total);

    // increase 只修改 owner 指向的整数，不复制 owner，也不接过删除责任。
    increase(*owner);

    assert(result.count == 3 && *owner == 11);

    std::cout << "total=" << result.total << " count=" << result.count
              << " borrowed update=" << *owner << '\n';
}
```

实际输出：

```text
total=10 count=3 borrowed update=11
```
