# 15 指针与值容器（Pointers and Containers）

本章依据《A Tour of C++》第 3 版第 15 章。
书页 195—212，PDF 第 208—225 页。
原文以 C++20 为背景，C++23 补充及语义修正另行说明。

每个原编号节都有独立源文件；完整代码与文件逐字一致。

示例保留 `import std;`；宏所需头文件仍显式包含。
模块语言设施始于 C++20；标准库 `std` 模块属于 C++23。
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
它们把数据与访问、修改操作封装在一起。

原文强调这种封装应保留底层表示的效率。
这是一项设计目标，不能据此推断所有类型的大小都相同。
用户也能通过类及其构造函数、析构函数设计专用容器和智能指针。

下面由 `vector` 负责存储、长度与资源释放。
程序用算法访问其元素，不直接管理动态数组。

完整模块补充：C++23；不含模块导入：C++11。[独立示例](../examples/15_pointers_and_value_containers/15_01_encapsulated_sequence_access.cpp)

```cpp
// 对应《A Tour of C++》第 3 版 §15.1（Introduction）；书页 195。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11。。
#include <cassert>
import std;
int main()
{
    // vector 把元素与大小、资源释放操作封装为一个对象。
    std::vector<int> values{1, 2, 3};
    values.push_back(4);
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

指针提供了按类型访问对象的抽象。
多个指针可以指向同一个对象。
拥有型指针负责最终释放，借用型指针不承担所有权。

| 表示 | 含义与责任 |
|---|---|
| `T*` | 指向对象或连续序列；类型本身不表达所有权 |
| `T&` | 对象引用，访问时隐式解引用 |
| `unique_ptr<T>` | 唯一拥有一个对象；也有数组形式 |
| `shared_ptr<T>` | 与其他共享拥有者共同管理对象生命周期 |
| `weak_ptr<T>` | 观察共享对象；先 `lock()` 再访问 |
| `span<T>` | 借用连续元素序列，携带长度 |
| `string_view` | 借用字符序列，不能通过视图修改字符 |
| 迭代器 | 按迭代器类别访问范围中的元素 |

原表写作 `string_view<T>`；准确泛型名为 `basic_string_view<CharT>`。
`string_view` 是 `basic_string_view<char>` 的别名。
原表的 `X_iterator<C>` 表示迭代器类别，不是标准模板名。

对象销毁后，借用指针可能悬空（dangling）。
通过悬空指针读写是未定义行为。
崩溃、读到旧数据或破坏其他对象等运行结果，都不能证明语言规则。

1. 不返回局部对象地址，不保存来源与寿命不明的借用。
2. 动态对象交给拥有者；容器与算法能减少手工指针操作。
3. 静态存储对象通常存活到程序退出，但也有析构顺序边界。
4. 把指针算术限制在资源句柄的实现内部。
5. 把 `span` 和 `string_view` 当作借用，检查底层对象寿命。

下面同时展示借用、共享所有权与弱引用。
`weak_ptr::lock()` 返回的共享指针会在使用期间保持对象存活。

完整模块补充：C++23；不含模块导入：C++20。[独立示例](../examples/15_pointers_and_value_containers/15_02_owning_and_borrowed_references.cpp)

```cpp
// 对应《A Tour of C++》第 3 版 §15.2（Pointers）；书页 196。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20。。
#include <cassert>
import std;
int main()
{
    auto owner = std::make_unique<int>(7);
    int* pointer = owner.get();
    int& reference = *owner;
    reference = 9; // 借用者可以修改对象，但不负责删除。
    std::vector<int> values{1, 2, 3};
    std::span<int> view{values};
    std::string text = "hello";
    std::string_view suffix{text.data() + 1, text.size() - 1};
    auto shared = std::make_shared<int>(5);
    std::weak_ptr<int> observer = shared; // weak_ptr 不延长对象生命周期。
    if (auto locked = observer.lock()) {
        std::cout << "shared=" << *locked << '\n';
    }
    shared.reset();
    assert(observer.expired() && *pointer == 9 && view.size() == 3);
    std::cout << "borrowed=" << reference << " span=" << view.size()
              << " text=" << suffix << " expired=" << observer.expired() << '\n';
    // 所有借用都在其对象仍存活时使用；此处不演示悬空访问。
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
返回对象通过移动交接所有权，不复制被管理的 X；无需手工 delete 返回对象。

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

若不需要指针语义，原书直接改为局部 `X x`。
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

RAII 把资源寿命绑定到负责管理它的对象。
构造取得资源，析构释放资源。
正常退出、提前返回和异常展开时，局部对象都会执行析构。

`scoped_lock` 构造成功后，线程才能操作受保护的数据。
离开作用域后它释放锁；异常前的数据修改不会自动撤销。
容器、字符串和流同样用对象管理元素、缓冲区与文件。

| 类型 | 核心规则 |
|---|---|
| 局部对象 | 能直接表达所需寿命时优先使用 |
| `unique_ptr<T>` | 不可复制，可移动；析构删除对象 |
| `unique_ptr<T[]>` | 数组所有权，析构用数组删除 |
| `shared_ptr<T>` | 可复制也可移动；最后一个拥有者释放对象 |
| `weak_ptr<T>` | 不增加拥有者数量，适合观察与断开循环 |

裸 `new` 后手工 `delete` 容易漏掉异常和提前返回路径。
下面改用 RAII；不运行泄漏版本。
资源计数只用于检查本例是否释放了资源。

工厂返回 `unique_ptr` 可以转交动态对象所有权。
返回容器则直接返回值，无需为整个集合额外分配智能指针。
这种接口可以利用复制消除与移动。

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

`shared_ptr` 处理拥有者计数，不协调被指对象的读写。
不同共享指针的计数操作是安全的，但这不保证被指对象没有数据竞争。
同一 `shared_ptr` 对象的并发修改也需要相应同步。

完整模块补充：C++23；不含模块导入：C++17。[独立示例](../examples/15_pointers_and_value_containers/15_02_01_raii_unique_shared_and_polymorphism.cpp)

```cpp
// 对应《A Tour of C++》第 3 版 §15.2.1（unique_ptr and shared_ptr）；书页 197。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++17。。
#include <cassert>
import std;
struct Shape {
    virtual ~Shape() = default; // 通过基类删除派生对象需要虚析构。
    virtual int area() const = 0;
};
struct Square : Shape {
    explicit Square(int side) : side_{side} {}
    int area() const override { return side_ * side_; }
private:
    int side_;
};
std::unique_ptr<Shape> make_shape()
{
    return std::make_unique<Square>(3); // 返回值转交唯一所有权。
}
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
        auto resource = std::make_unique<Resource>(live);
        throw std::runtime_error{"stop"}; // 异常展开也析构资源和锁。
    } catch (const std::runtime_error&) {}
    std::scoped_lock lock{mutex}; // 前一个作用域的锁已经释放。
    assert(live == 0);
    auto shape = make_shape();
    auto transferred = std::move(shape);
    assert(!shape && transferred->area() == 9);
    auto shared = std::make_shared<Resource>(live);
    std::weak_ptr<Resource> observer{shared};
    {
        auto second_owner = shared;
        shared.reset();
        assert(live == 1 && !observer.expired());
    } // 最后一个 shared_ptr 释放资源；weak_ptr 不保活。
    assert(live == 0 && observer.expired());
    std::cout << "exception cleanup=" << live << " area=" << transferred->area()
              << " expired=" << observer.expired() << '\n';
}
```

实际输出：

```text
exception cleanup=0 area=9 expired=1
```

采用普通指针语义且删除器无状态时，`unique_ptr` 通常开销很小。
有状态的删除器、特殊指针类型和共享控制块都会影响成本。
原文的零开销描述不能推广为固定 `sizeof` 保证。

只有需要拥有或共享语义时才用智能指针参数。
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

`span`（C++20）借用连续元素，定义在 `<span>`。
动态长度形式在概念上保存起始指针与元素个数。
固定长度形式把长度写入类型，可省去运行时长度成员。

`span{begin, size}` 描述底层范围 `[begin, begin + size)`。
底层数据可以来自数组或 `vector`，但必须保持有效。
视图不拥有元素，也不延长寿命。

传统 `(pointer, count)` 接口依赖指针与数量保持一致的约定。
指针后未必存在调用者宣称的那么多元素。
原例将含 100 个元素的数组误传为 1000 个元素，导致越界。

由完整数组或连续容器构造 `span`，能自动取得大小。
随后逐层传递同一个视图，无需反复拆开并重新组合指针与长度。
`range-for` 可以访问全部元素，可写视图还能修改元素。

显式 `{pointer, count}` 仍要求范围真实存在。
原例 `{a + 10, 100}` 超过 100 元素数组的末尾。
`span` 无法修复调用者构造的虚假范围。

C++23 的 `operator[]` 不保证检查范围，越界为未定义行为。
使用 `subspan`、`first`、`last` 也必须满足范围前提。
原文对照的 `gsl::span` 提供检查，属于另一套库接口。

`span<const T>` 禁止通过视图修改元素。
`const span<T>` 只限制视图对象，元素仍可修改。
下面只清零中间子范围，并保留两端。

完整模块补充：C++23；不含模块导入：C++20。[独立示例](../examples/15_pointers_and_value_containers/15_02_02_span_size_subviews_and_mutation.cpp)

```cpp
// 对应《A Tour of C++》第 3 版 §15.2.2（span）；书页 200。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20。。
#include <cassert>
import std;
void clear_values(std::span<int> values)
{
    for (int& value : values) value = 0; // 长度与指针一起传递。
}
void clear_middle(std::span<int> values)
{
    // subspan 的前提：偏移和长度必须落在原范围内。
    clear_values(values.subspan(1, 2));
}
int main()
{
    int raw[]{1, 2, 3, 4};
    clear_middle(raw); // 由数组推导长度，不手写元素个数。
    std::vector<int> dynamic{5, 6};
    clear_values(dynamic);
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
它们仍然保存元素，但在固定大小、异构或代理访问等方面有所不同。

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

`pair`、`tuple` 是异构的，其余所列容器按一种元素类型组织。
字符串的字符类型需满足其接口要求。
`valarray` 面向数值及相应运算，不提供通用对象容器的所有性质。

`bitset` 与 `vector<bool>` 的可写位访问使用代理。
不能把这种访问一概视为返回普通 `T&`。
字符串提供拼接等操作，部分处理还涉及区域设置。

`array` 元素连续，`list` 与 `map` 通常使用节点结构。
原文把 `tuple` 也列为连续布局，不能当作标准保证。
`tuple` 的成员布局、顺序与地址关系均不应依赖。

容器的不同需求可能互相冲突，单一类型无法全部满足。
可增长、固定位置、插入后地址稳定与连续存储需要取舍。
下面组合固定序列、异构记录、位集合与数值运算。

完整模块补充：C++23；不含模块导入：C++14。[独立示例](../examples/15_pointers_and_value_containers/15_03_homogeneous_heterogeneous_and_bit_storage.cpp)

```cpp
// 对应《A Tour of C++》第 3 版 §15.3（Containers）；书页 201。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++14。。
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
    proxy = true;
    std::valarray<int> numbers{1, 2, 3};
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
N 是编译期常量；元素随 `array` 对象位于局部、成员或静态存储中。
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
内嵌存储有时能降低分配与间接访问成本，须实际测量。
较大的局部数组可能耗尽有限的栈空间，选择时不能只考虑是否免分配。

某些实时系统限制动态分配，也会选择固定容量。
分配与释放可能造成碎片化或内存耗尽。
原书相关说明见 §12.7 与 §4.3。

派生对象数组不能经基类指针按下标访问多个元素。
将 `Circle[]` 退化为 `Circle*` 后再转为 `Shape*`，并不能解决步长问题。
即使两者大小偶然相同，跨派生对象的基类指针算术也不合法。

`array<Circle,N>` 不隐式转为 `Shape*`，能阻止该误用。

完整模块补充：C++23；不含模块导入：C++20。[独立示例](../examples/15_pointers_and_value_containers/15_03_01_array_copy_zero_extent_and_c_interface.cpp)

```cpp
// 对应《A Tour of C++》第 3 版 §15.3.1（array）；书页 202。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20。。
#include <cassert>
import std;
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
    auto copy = values;
    copy[1] = 5;
    values = copy; // 整个 array 可复制、赋值。
    const auto found = std::ranges::find(values, 5);
    std::array<int, 0> empty{}; // 标准允许零长度 array。
    std::array deduced{7, 8, 9}; // C++17 起可推导元素类型及长度。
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

`bitset<N>` 管理编号为 `[0,N)` 的固定数量二进制标志。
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
确定可移植的位数时需要考虑 `CHAR_BIT`；这里固定展示 32 位格式。

完整模块补充：C++23；不含模块导入：C++14。[独立示例](../examples/15_pointers_and_value_containers/15_03_02_bitset_flags_shifts_and_conversion.cpp)

```cpp
// 对应《A Tour of C++》第 3 版 §15.3.2（bitset）；书页 204。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++14。。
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
    bits.flip(0);
    bits.set(4);
    bits.reset(8);
    assert(bits.any() && !bits.all());
    std::cout << "edited=" << bits.to_string() << " count=" << bits.count()
              << " integer=" << bits.to_ullong() << '\n';
    // 位数超过整数表示能力时，转换失败，不截断高位。
    constexpr auto kDigits = std::numeric_limits<unsigned long long>::digits;
    std::bitset<kDigits + 1> wide;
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
命名结构可以区分错误原因，并明确各成员的业务含义。

通用代码需要稳定接口，可用 `<utility>` 的 `pair<T,U>`。
成员名为 `first`、`second`。
结构化绑定（C++17）可以在使用处为它们取明确的名称。

下面先返回元素指针与错误码，再查找排序范围。
返回的指针借用容器元素，容器重新分配或删除元素后，指针可能失效。

`equal_range` 返回两个迭代器组成的半开范围。
输入必须按同一比较器满足所需分区；按其排序即可满足。
结果包含按比较器与目标等价的元素，不要求元素经 `operator==` 比较相等。

原文按 `Record::name` 比较，查出所有同名的 Reg 记录。
下面保留这种查询；记录的其他字段可以不同。

`pair` 的赋值和比较取决于对应元素能否完成该操作。
顺序比较按首成员、次成员的字典序进行。
`pair{...}` 的推导与 `make_pair(...)` 可避免重复写类型。

具体业务优先考虑命名结构。
相比反复约定 `first`、`second` 的含义，命名结构更便于维护。

完整模块补充：C++23；不含模块导入：C++17。[独立示例](../examples/15_pointers_and_value_containers/15_03_03_pair_search_results_and_equal_range.cpp)

```cpp
// 对应《A Tour of C++》第 3 版 §15.3.3（pair）；书页 205。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++17。。
#include <cassert>
import std;
enum class ErrorCode { good, missing };
struct Entry { std::string name; int value; };
std::pair<Entry*, ErrorCode> search(std::vector<Entry>& entries, const std::string& name)
{
    auto found = std::find_if(entries.begin(), entries.end(),
                             [&](const Entry& entry) { return entry.name == name; });
    if (found == entries.end()) return {nullptr, ErrorCode::missing};
    return {&*found, ErrorCode::good}; // 指针借用 vector 元素，不能跨越失效操作。
}
int main()
{
    std::vector<Entry> entries{{"Ada", 1}, {"Reg", 2}, {"Reg", 3}};
    auto [pointer, error] = search(entries, "Ada");
    assert(error == ErrorCode::good && pointer->value == 1);
    auto less = [](const Entry& left, const Entry& right) { return left.name < right.name; };
    // equal_range 要求范围按相同比较关系排序；相等指比较器等价。
    auto [first, last] = std::equal_range(entries.begin(), entries.end(), Entry{"Reg", 0}, less);
    std::pair deduced{first, 2};
    auto made = std::make_pair(first, 2);
    assert(deduced == made && std::distance(first, last) == 2);
    std::cout << "found=" << pointer->name << ':' << pointer->value << " equal=";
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

空元组没有输出。原书的按值递归可能逐层复制元组；下方 const 引用形式是成本对照。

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

`tuple<T...>` 是零个或多个异构元素组成的对象。
定义在 `<tuple>`，可视为 `pair` 的推广。
元组不会自动维护跨成员的不变量；需要这些约束时，应使用类封装。

| 创建或访问 | 规则 |
|---|---|
| `tuple<>{}` | 空元组 |
| `tuple<string,int,double>{...}` | 显式指定成员类型 |
| `make_tuple(...)` | 根据参数创建值元组 |
| `tuple{...}` | C++17 类模板参数推导 |
| `get<0>(tuple)` | 编译期索引，从零开始 |
| `get<string>(tuple)` | 该类型在元组中必须恰好出现一次 |
| `get<int>(tuple) = 7` | 可写元组中的对应成员 |
| `auto [a,b,c] = tuple` | 值绑定，通过隐藏对象持有副本 |
| `auto& [a,b,c] = tuple` | 引用绑定，可以修改原元组 |

固定业务结果常用命名结构。
数量和类型不固定的通用参数与结果，则适合使用元组。
函数返回元组后可直接结构化绑定，免去多次 `get`。

遍历元组不是普通运行时下标循环。
原文用参数包长度和 `if constexpr` 递归展开索引。
下面按常量索引逐项打印，空元组不打印元素。

赋值、相等和顺序比较取决于元素操作。
二元素元组与兼容的二元组之间支持相应转换。
这里不依赖成员的实际物理布局。

完整模块补充：C++23；不含模块导入：C++17。[独立示例](../examples/15_pointers_and_value_containers/15_03_04_tuple_binding_and_compile_time_traversal.cpp)

```cpp
// 对应《A Tour of C++》第 3 版 §15.3.4（tuple）；书页 207。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++17。。
#include <cassert>
import std;
template<std::size_t Index = 0, typename... Types>
void print_tuple(const std::tuple<Types...>& values)
{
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
    fish = "Sea Bass"; // 值绑定修改副本，不修改 tuple。
    auto& [original_fish, original_count, original_price] = catch_today;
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

候选值类型用于表达几种可能的状态。
它们用途相近，但没有完全统一的访问接口。

| 表示 | 候选范围与访问责任 |
|---|---|
| `union` | 内置联合，通常自行维护活动成员和生命周期 |
| `variant<T...>` | 预先列出候选类型，自动记录活动类型 |
| `optional<T>` | 一个 T 值或无值 |
| `any` | 任意可复制对象类型的值，或无值 |

`variant` 通常保持一个活动候选，但切换时发生异常可能导致无值。
`optional`、`any` 的空状态则是普通状态。
下面用三个标准类型展示这些接口差异。

完整模块补充：C++23；不含模块导入：C++17。[独立示例](../examples/15_pointers_and_value_containers/15_04_alternative_sets_and_empty_states.cpp)

```cpp
// 对应《A Tour of C++》第 3 版 §15.4（Alternatives）；书页 208。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++17。。
#include <cassert>
import std;
int main()
{
    std::variant<int, std::string> closed{std::string{"ready"}};
    std::optional<int> maybe; // 没有值是类型明确定义的状态。
    std::any open{3.5}; // 候选类型没有预先列出，但保存类型信息。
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
它在构造和赋值时记录活动类型，在销毁时处理活动对象。
可以返回消息字符串，也可以返回具名错误码。

`holds_alternative<T>` 检查类型，`get<T>` 取得对应值。
取错候选时，`get` 抛 `bad_variant_access`。
`get_if<T>` 的指针形式在候选不符时返回空指针。

编译器节点也可由表达式、语句、声明和类型组成。
逐一检查类型能实现分派，但代码会不断增加条件分支。
`visit` 可以把活动候选交给合适的访问者。

下面的 `Overloaded` 继承多个 callable。
`using Callables::operator()...` 把各调用运算符合成重载集。
推导指引根据 lambda 类型推导模板参数；`Overloaded` 是本例的自定义类型。

`visit` 根据候选类型选择合适的重载。
访问者必须能处理全部候选，并满足返回类型规则。
这种分派与虚函数调用的成本可能不同，不能仅凭写法判断快慢。

补充：切换候选时若构造抛异常，可出现 `valueless_by_exception()`。
处于这种无值状态时，调用 `get` 或 `visit` 也会抛异常。
下面使用不抛异常的候选切换，不制造该边界。

完整模块补充：C++23；不含模块导入：C++17。[独立示例](../examples/15_pointers_and_value_containers/15_04_01_variant_tag_checks_and_visitation.cpp)

```cpp
// 对应《A Tour of C++》第 3 版 §15.4.1（variant）；书页 209。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++17。。
#include <cassert>
import std;
enum class ErrorCode { empty };
std::variant<std::string, ErrorCode> compose_message(std::istream& input)
{
    std::string message;
    if (std::getline(input, message) && !message.empty()) return message;
    return ErrorCode::empty;
}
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
    // 自定义 Overloaded 合并 lambda 重载；它不是标准库类型。
    auto check = Overloaded{
        [](const Expression& value) { std::cout << "expression=" << value.value << '\n'; },
        [](const Statement& value) { std::cout << "statement=" << value.text << '\n'; },
        [](const Declaration& value) { std::cout << "declaration=" << value.name << '\n'; },
        [](const Type& value) { std::cout << "type=" << value.name << '\n'; }};
    std::visit(check, node);
    node = Declaration{"answer"};
    std::visit(check, node);
    try {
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
可把它理解为带空状态的值类型。
它不是借用指针，值在 `optional` 对象内部存储。

函数可以返回消息，也可以返回 `{}` 或 `nullopt`。
可以通过条件转换或 `has_value()` 检查是否有值。
只有成功检查后才能用 `*value` 或 `value->member`。

原文的求和示例将空参数当作零，这里保留三个结果：36、17、0。
下面还分别展示默认值和检查式访问。

| 访问 | 空对象时的行为 |
|---|---|
| `operator*`、`operator->` | 不满足前提；C++23 为未定义行为 |
| `value()` | 抛 `bad_optional_access` |
| `value_or(default_value)` | 返回提供的默认值 |

原文所说的“访问空对象不抛异常”，只适用于解引用形式。
不能推广到 `value()`。
`*a + *b` 若未检查空状态，不是安全的求和实现。

完整模块补充：C++23；不含模块导入：C++17。[独立示例](../examples/15_pointers_and_value_containers/15_04_02_optional_presence_sum_and_checked_access.cpp)

```cpp
// 对应《A Tour of C++》第 3 版 §15.4.2（optional）；书页 210。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++17。。
#include <cassert>
import std;
std::optional<std::string> compose_message(std::istream& input)
{
    std::string message;
    if (std::getline(input, message) && !message.empty()) return message;
    return std::nullopt;
}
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

`any` 不预先列出候选类型。
它保存对象和类型信息，可用于运行时类型擦除。
被保存类型必须可复制构造，不能直接保存 `unique_ptr`。

消息函数可以返回字符串，也可以返回整数错误编号。
取得值时仍需知道精确类型；`any_cast` 不做数值转换。
`has_value()` 检查空状态，`type()` 查询保存类型。

值或引用形式 `any_cast<T>` 类型不符时抛 `bad_any_cast`。
原文写作 `bad_any_access`，标准异常名称为 `bad_any_cast`。
指针形式则返回空指针，适合先检查再访问。

下面先修改保存的字符串，再检查类型不匹配时的转换行为。
最后换成整数并清空对象。
如果所有候选已知，`variant` 通常能更明确表达接口。

完整模块补充：C++23；不含模块导入：C++17。[独立示例](../examples/15_pointers_and_value_containers/15_04_03_any_type_checks_and_cast_failures.cpp)

```cpp
// 对应《A Tour of C++》第 3 版 §15.4.3（any）；书页 211。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++17。。
#include <cassert>
import std;
std::any compose_message(std::istream& input)
{
    std::string message;
    if (std::getline(input, message) && !message.empty()) return message;
    return 42; // any 返回另一种类型，无需预先列出候选。
}
int main()
{
    std::istringstream input{"hello\n"};
    std::any message = compose_message(input);
    // 指针形式失败时返回 nullptr；引用形式失败时抛异常。
    if (auto* text = std::any_cast<std::string>(&message)) {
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
| 2 | 资源是取得后需要显式或隐式释放的东西。 |
| 3 | 用资源句柄管理资源，即 RAII。 |
| 4 | 裸 `T*` 用途太广，单看类型难以判断其责任。 |
| 5 | 用 `unique_ptr` 指向拥有的多态对象。 |
| 6 | 只在确实共享所有权时使用 `shared_ptr`。 |
| 7 | 优先选择有资源专用语义的句柄，再考虑智能指针。 |
| 8 | 局部对象足够时，不使用智能指针。 |
| 9 | 优先使用 `unique_ptr`，需要共享才用 `shared_ptr`。 |
| 10 | 智能指针参数和返回值用于转交或共享所有权责任。 |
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
| 23 | 候选分派时考虑 `visit()` 与自定义 `Overloaded`。 |
| 24 | 访问 `variant`、`optional`、`any` 前检查活动类型或有值状态。 |

下面把值容器、只读视图、命名结果和唯一所有权组合使用。
修改对象的函数只借用引用，不复制拥有者。

完整模块补充：C++23；不含模块导入：C++20。[独立示例](../examples/15_pointers_and_value_containers/15_05_ownership_boundary_and_named_result.cpp)

```cpp
// 对应《A Tour of C++》第 3 版 §15.5（Advice）；书页 212。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20。。
#include <cassert>
import std;
struct Summary { int total; std::size_t count; };
Summary summarize(std::span<const int> values)
{
    int total = 0;
    for (int value : values) total += value;
    return {total, values.size()}; // 有业务含义的结果使用命名成员。
}
void increase(int& value) { ++value; } // 只借用对象，不传递所有权。
int main()
{
    std::vector<int> values{2, 3, 5};
    const auto result = summarize(values);
    auto owner = std::make_unique<int>(result.total);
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
