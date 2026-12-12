# 11 实用组件（Utilities）

本章依据 2014 年版第 11 章，书页 117—131（PDF 第 128—142 页）。
原文以 C++11 为背景。后续标准补充和原书语义修正均在对应小节标出。
章首题句：你乐于消磨的时间，不是浪费的时间。—— Bertrand Russell

本章每个编号节都有独立示例。代码块与链接文件逐字一致，输出取自实际运行。
所有示例按 C++23 编译运行，并按标注的最低标准再次编译运行。
通用验证命令（在 `a-tour-of-cpp-1st-edition/` 中运行，替换示例文件名）：

```bash
clang++ -std=c++23 -Wall -Wextra -Wpedantic -Wshadow -Werror -pthread examples/NN/NN_SS.cpp -o /tmp/cpp-tour-example
/tmp/cpp-tour-example
```

## 11.1 引言（Introduction）

原书：书页 117（PDF 第 128 页起）。

标准库不只包含容器、输入输出等大型设施。
小型类型和函数也可独立发挥作用，无需复杂设计或大量依赖。
它们还可组合成标准库和应用库的基础设施。

下面用 `pair` 保存两个值，再用 `swap` 交换成员值。

最低标准：C++11。[独立示例](../examples/11_utilities/11_01_pair_type_deduction_and_swap.cpp)

```cpp
// 对应《A Tour of C++》§11.1（Introduction）；原书第 117 页。
// 重点：组合小型标准库组件，展示类型推导、成员访问和值交换。

#include <cassert>
#include <iostream>
#include <utility>

int main()
{
    // make_pair 推导出 pair<int,int>。
    auto values = std::make_pair(7, 3);
    // swap 交换成员值，不改变 pair 类型。
    std::swap(values.first, values.second);
    // 检查值，不依赖地址或成员布局。
    assert(values.first == 3 && values.second == 7);
    std::cout << values.first << ' ' << values.second << '\n';
}
```

实际输出：

```text
3 7
```

## 11.2 资源管理（Resource Management）

原书：书页 117—118（PDF 第 128—129 页）。

资源（resource）需要先取得，使用后必须显式或隐式释放。
常见资源包括内存、锁、套接字、线程句柄和文件句柄。
未及时释放会造成泄漏：长期运行的程序可能变慢或崩溃，短期运行的程序也可能资源不足。

标准库用构造和析构配对管理资源。
构造时取得，析构时释放，资源有效期受负责对象的生命周期约束。
这称为资源获取即初始化（Resource Acquisition Is Initialization，RAII）。

`vector`、`map`、`string`、流和锁都采用这种思路。
它们分别管理元素、缓冲区、文件或同步资源。

本例的 `unique_lock` 构造时取得互斥量，随后才执行受保护的操作。
无论正常退出、提前返回，还是异常引发栈展开，锁对象都会析构并释放锁。
这描述本例的加锁构造方式；`unique_lock` 也有延迟加锁等形式。

下面从第一个锁的作用域异常退出，再取得同一把锁。
RAII 清理锁资源，不撤销异常前完成的数据修改。

最低标准：C++11。[独立示例](../examples/11_utilities/11_02_raii_lock_and_exception_cleanup.cpp)

```cpp
// 对应《A Tour of C++》§11.2（Resource Management）；原书第 117 页。
// 重点：用局部锁对象的生命周期表达资源获取与释放，检查异常清理。

#include <cassert>
#include <iostream>
#include <mutex>
#include <stdexcept>

int main()
{
    // mutex 先构造，在锁对象析构时仍然存活。
    std::mutex mutex;
    int value = 0;
    try {
        // 成功取得互斥量后，才执行受保护的操作。
        std::unique_lock<std::mutex> lock{mutex};
        ++value;
        // 异常引发栈展开时，lock 析构并释放互斥量。
        throw std::runtime_error{"stop"};
    } catch (const std::runtime_error&) {
        std::cout << "exception caught\n";
    }
    // 释放锁不撤销 ++value，此时 value 为 1。
    // 前一个锁已释放，可以再次加锁。
    std::unique_lock<std::mutex> lock{mutex};
    ++value;
    // 检查锁所有权及修改后的值。
    assert(lock.owns_lock() && value == 2);
    std::cout << "value=" << value << '\n';
}
```

实际输出：

```text
exception caught
value=2
```

### 11.2.1 独占与共享智能指针（unique_ptr and shared_ptr）

原书：书页 118—121（PDF 第 129—132 页）。

局部对象离开作用域就会析构。
自由存储区中的对象则需要由另一个对象管理生命周期。
`<memory>` 提供独占所有权的 `unique_ptr` 和共享所有权的 `shared_ptr`。

用裸指针保存 `new` 的结果，仅在末尾 `delete`，容易漏掉异常或提前返回的路径。
`unique_ptr` 能在这些退出路径销毁所拥有的对象。
只需要局部对象时，直接声明变量；需要指针语义时再考虑智能指针。

`unique_ptr` 有单对象和数组形式。它不能复制，但可以移动。
工厂可通过返回句柄转交对象所有权。
它与 `vector` 都是 RAII 句柄，而容器还直接提供整组元素的操作。

默认删除器下，`unique_ptr` 通常接近正确管理的裸指针成本。
自定义删除器可能增加句柄大小，标准不保证所有特化都与裸指针一样大。

`shared_ptr` 可以复制和移动。最后一个共享拥有者释放时才销毁对象。
原书共享 `fstream`：打开后检查流状态，函数或后台任务可保存句柄副本。
最后一个句柄副本销毁时才关闭文件，这可能晚于调用者退出。

维护共享计数有成本，对象的析构时刻也取决于全部拥有者。仅在需要共享所有权时使用它。
循环持有可能造成泄漏，可改用单一所有者，或用 `weak_ptr` 打断引用环。共享所有权不提供对象的读写权限规则，并发访问仍需同步。

| 需求 | 优先选择 |
|---|---|
| 返回一组对象 | 直接返回容器，通常不需要指针 |
| 操作某种资源 | 具有具体语义的句柄，如容器、流、线程 |
| 独占多态对象 | `unique_ptr<Base>`，基类需支持正确的多态析构 |
| 多方共同拥有对象 | `shared_ptr<T>`；若有明确单一所有者，可只借用引用或指针 |
| 多方共同拥有多态对象 | `shared_ptr<Base>` |
| 仅观察已有对象 | 引用或非拥有指针，并保证拥有者寿命足够 |

C++11 提供 `make_shared`，创建对象并交给共享句柄。
原书写出 `make_shared<S>(2,"Oz",7.62)`（书页 120，PDF 第 131 页，已核原页）。
当时的聚合 `S` 没有三参数构造函数；应补构造函数，或先构造 `S` 再传入。

**原书更正：**后文把新对象描述成 `p1` 的值，属于排版错误。
应以实参 `2`、`"Oz"`、`7.62` 为准。

**C++14 补充：**标准库新增 `make_unique`，创建对象并立即管理它。
原书在 C++11 自定义同名工厂，用可变参数模板及 `forward` 转发构造参数。
它采用花括号初始化，与标准 `make_unique` 的初始化细节不完全相同。

这类工厂让程序无需直接写出 `new`。
容器和专门资源句柄仍是更高层的选择。
完整示例先运行原书 `S` 的三组工厂实参，再用 C++14 `make_unique` 演示多态所有权补充；移动后源 `unique_ptr` 为空，不可推广到所有移动后的对象。

**原书片段与补全。** 原书以 `X` 同时对照裸指针和 `unique_ptr`，条件是 `i<99` 抛异常、`j<77` 提前返回。下面只保留危险片段，要求 `X::do_something()` 与异常类型 `Z` 已定义；不执行泄漏路径。

```cpp
// 资源泄漏：原书裸指针 p 在 throw、提前 return 或调用抛异常时未 delete。
void f(int i, int j)
{
    X* p = new X;
    std::unique_ptr<X> sp{new X};
    if (i < 99) throw Z{};
    if (j < 77) return;
    p->do_something();
    sp->do_something();
    delete p;
}
// 无需指针语义时，原书改为直接定义局部 X x。
```

**原书片段与补全。** 共享文件流的原接口如下，依赖 `<fstream>`、`<memory>`、`<string>`、`<stdexcept>`。`f`、`g` 的实现由使用者提供；它们可保存共享副本，因而文件可能在 `user` 返回后仍保持打开。

```cpp
void f(std::shared_ptr<std::fstream>);
void g(std::shared_ptr<std::fstream>);
void user(const std::string& name, std::ios_base::openmode mode)
{
    std::shared_ptr<std::fstream> fp{new std::fstream(name, mode)};
    if (!*fp) throw std::runtime_error{"No_file"};
    f(fp);
    g(fp);
}
```

**原书片段与补全。** 保留原书三组实参及 C++11 自定义花括号工厂。为使 `make_shared<S>(2,"Oz",7.62)` 在 C++11 可编译，给原聚合 `S` 补三参数构造。依赖 `<string>`、`<memory>`、`<utility>`；原聚合不补构造时该调用在 C++11 不能编译，C++20 的聚合圆括号初始化则允许这一构造。

```cpp
namespace book {
struct S {
    int i; std::string s; double d;
    S(int value, std::string text, double number)
        : i{value}, s{std::move(text)}, d{number} {}
};
template<typename T, typename... Args>
std::unique_ptr<T> make_unique(Args&&... args)
{
    return std::unique_ptr<T>{new T{std::forward<Args>(args)...}};
}
void factories()
{
    std::shared_ptr<S> p1{new S{1,"Ankh Morpork",4.65}};
    auto p2 = std::make_shared<S>(2,"Oz",7.62);
    auto p3 = book::make_unique<S>(3,"Atlantis",11.3);
    // 原页后文把 p2 描述成 p1 的内容；应以 p2 的构造实参为准。
}
}
```

**原书片段与补全。** 原书 `make_X(int)` 立即将动态对象交给独占句柄并按值返回。依赖 `<memory>`，`X` 需提供接收 `int` 的构造函数；这与返回容器一样，通过移动或消除拷贝转交资源。

```cpp
std::unique_ptr<X> make_X(int i)
{
    return std::unique_ptr<X>{new X{i}};
}
```

最低标准：C++14。[独立示例](../examples/11_utilities/11_02_01_unique_and_shared_ownership.cpp)

```cpp
// 对应《A Tour of C++》§11.2.1（unique_ptr and shared_ptr）；原书第 118 页。
// 重点：区分独占所有权转移、共享句柄复制和最后一个拥有者触发的析构。

#include <cassert>
#include <iostream>
#include <memory>
#include <string>
#include <utility>

class Shape {
public:
    // 经 unique_ptr<Shape> 删除派生对象，需要虚析构。
    virtual ~Shape() = default;
    virtual int area_units() const = 0;
};

class Square : public Shape {
public:
    explicit Square(int side) : side_{side} {}
    int area_units() const override { return side_ * side_; }
private:
    int side_;
};

// 返回拥有对象的句柄，转交所有权。
std::unique_ptr<Shape> make_shape()
{
    // C++14：标准 make_unique；原书 C++11 自定义工厂。
    return std::make_unique<Square>(3);
}

struct Payload {
    // 计数器不归 Payload 所有，必须比它活得久。统计的是对象数。
    explicit Payload(int& live) : live_{live} { ++live_; }
    // 最后一个拥有者释放对象时，析构函数减少对象数。
    ~Payload() { --live_; }
private:
    int& live_;
};

// 原书 S 的三组构造实参；补构造函数使 make_shared 在 C++11 也合法。
struct S {
    int i;
    std::string s;
    double d;
    S(int value, std::string text, double number)
        : i{value}, s{std::move(text)}, d{number} {}
};

namespace book {
// 原书 C++11 花括号工厂，区别于后来的标准 make_unique 圆括号初始化。
template<typename T, typename... Args>
std::unique_ptr<T> make_unique(Args&&... args)
{
    return std::unique_ptr<T>{new T{std::forward<Args>(args)...}};
}
}

int main()
{
    std::shared_ptr<S> p1{new S{1,"Ankh Morpork",4.65}};
    auto p2 = std::make_shared<S>(2,"Oz",7.62);
    auto p3 = book::make_unique<S>(3,"Atlantis",11.3);
    assert(p1->i == 1 && p2->i == 2 && p3->i == 3);
    for (const S* value : {p1.get(), p2.get(), p3.get()})
        std::cout << value->i << ' ' << value->s << ' ' << value->d << '\n';

    // 以下是补充：多态独占所有权与最后一个共享拥有者析构。
    auto owner = make_shape();
    // 移动转交独占所有权，不复制 Square。
    auto next_owner = std::move(owner);
    // 源句柄为空是 unique_ptr 的特定保证。
    assert(!owner && next_owner->area_units() == 9);
    std::cout << "area=" << next_owner->area_units() << '\n';

    int live = 0;
    // live 先构造，并存活到共享对象析构之后。
    auto first = std::make_shared<Payload>(live);
    // 复制句柄增加拥有者，不再构造 Payload。
    auto second = first;
    // second 仍保持对象存活；引用计数安全不等于对象访问安全。
    first.reset();
    assert(live == 1);
    std::cout << "after first reset: live=" << live << '\n';
    // 最后一个拥有者释放，Payload 析构并减少 live。
    second.reset();
    assert(live == 0);
    std::cout << "after last reset: live=" << live << '\n';
}
```

实际输出：

```text
1 Ankh Morpork 4.65
2 Oz 7.62
3 Atlantis 11.3
area=9
after first reset: live=1
after last reset: live=0
```

## 11.3 专用容器（Specialized Containers）

原书：书页 121（PDF 第 132 页起）。

这些组件保存元素，却不完全符合 STL 容器、迭代器和算法的统一模型。
它们有额外限制或专用操作。原书单独介绍，以免混淆通用容器的规则。

| 组件 | 元素与特点 |
|---|---|
| `T[N]` | 内置定长连续数组，多数表达式中隐式转换成 `T*` |
| `array<T,N>` | 定长连续元素，保存大小，避免数组到指针的隐式转换 |
| `bitset<N>` | 编译期确定长度的位序列 |
| `vector<bool>` | 位序列特化，常见实现按位压缩；非 const 单元素访问返回代理对象 |
| `pair<T,U>` | 两个可以不同类型的值 |
| `tuple<T...>` | 任意个数、任意类型的值，包括零个值 |
| `basic_string<C>` | 字符序列，提供连接、比较等字符串操作 |
| `valarray<T>` | 面向数值计算的数组，提供逐元素运算 |

| 差异 | 规则 |
|---|---|
| 元素类型 | `pair`、`tuple` 是异构集合，一般序列容器的元素类型相同 |
| 存储 | `array`、普通 `vector<T>` 连续；`forward_list`、`map` 使用节点结构 |
| 位访问 | `bitset`、`vector<bool>` 的可写单个位通过代理访问，不是普通 `bool&` |
| 字符 | `basic_string` 面向字符和文本；相关流、比较和处理设施还可涉及 locale |
| 数值 | `valarray` 面向数值元素及数值运算 |

**原书更正：**原文把 `tuple` 也列为连续存储，标准没有这种保证。
不能按数组方式访问元组。

不同容器满足不同需求，有些需求彼此冲突。
一种普通容器无法同时保证可增长与存储位置固定，或元素连续与插入时不移动元素。
过度通用的接口也可能增加专门任务不需要的成本。

最低标准：C++11。[独立示例](../examples/11_utilities/11_03_fixed_bit_and_heterogeneous_containers.cpp)

```cpp
// 对应《A Tour of C++》§11.3（Specialized Containers）；原书第 121 页。
// 重点：按元素形态和操作需求选择专用容器，避免假定统一存储模型。

#include <array>
#include <cassert>
#include <bitset>
#include <iostream>
#include <string>
#include <tuple>
#include <utility>
#include <valarray>
#include <vector>

int main()
{
    // array 直接包含连续元素，长度属于类型。
    std::array<int, 3> fixed{{1, 2, 3}};
    // bitset 用固定五位表示整数 5。
    std::bitset<5> flags{5};
    // vector<bool> 的非 const 元素访问返回代理，不是 bool&。
    std::vector<bool> bits(4, true);
    // pair 组合不同类型；string 自行管理字符。
    auto pair = std::make_pair(std::string{"id"}, 7);
    // tuple 不保证成员连续，不能用指针算术访问。
    auto tuple = std::make_tuple(std::string{"row"}, 2, 3.5);
    // valarray 提供数值运算，sum 归约整个数组。
    std::valarray<int> numbers{1, 2, 3};
    assert(fixed.size() == 3 && bits.size() == 4);
    assert(numbers.sum() == 6);
    std::cout << "fixed=" << fixed.size() << " bits=" << flags << '\n';
    std::cout << pair.first << '=' << pair.second << '\n';
    // get 用编译期下标选择成员；tuple_size 不描述布局。
    std::cout << std::get<0>(tuple) << " columns=" << std::tuple_size<decltype(tuple)>::value << '\n';
    std::cout << "numeric sum=" << numbers.sum() << '\n';
}
```

实际输出：

```text
fixed=3 bits=00101
id=7
row columns=3
numeric sum=6
```

### 11.3.1 固定数组（array）

原书：书页 122—123（PDF 第 133—134 页）。

`<array>` 的 `array<T,N>` 是定长同类型序列，`N` 必须是常量表达式。
对象直接包含元素，可定义为局部变量、其他对象的成员或静态存储期对象。
它保留内置数组的直接存储方式，增加大小信息和便利接口。

| 操作或条件 | 规则 |
|---|---|
| 初始化 | 元素个数不能超过 `N`；省略项从空列表初始化，本例 `int` 得到零 |
| 模板参数 | `array<int>` 缺少长度；运行期 `n` 不能用于 `array<string,n>` |
| 可变长度 | 需要运行期改变长度时，选择 `vector` |
| 值操作 | 元素支持时，数组可复制和赋值 |
| 算法 | 可用 `size()`，把 `begin()`、`end()` 传给算法 |
| C 风格接口 | 不自动转为指针；显式传 `data()` 和长度，非空数组也可用 `&a[0]` |

与普通 `vector` 相比，固定数组无需另行分配和释放动态元素存储。
某些任务可以获益，具体性能仍需测量。
局部大数组可能耗尽栈空间，嵌入式环境尤其应控制大小。

内置 `Circle[]` 可先衰变为 `Circle*`，再转成 `Shape*`。
经基类指针把它当基类数组做指针运算，会违反数组元素类型要求，产生未定义行为。
类大小不同时，错误偏移尤其明显。

`array<Circle,N>` 没有这种隐式转换，可在编译期阻止危险写法。
本例只运行安全的初始化、复制、查找和 C 接口调用。

**原书片段与补全。** 原书先定义三项 `a1`，再用十项数组向 C 风格接口传指针并查找 777。依赖 `<array>`、`<algorithm>`；`f` 是另行提供的 C 风格函数。这里给 `a` 值初始化，避免将原书省略的初始化带进读取。

```cpp
std::array<int,3> a1{{1,2,3}};
void f(int* p, int sz);
void g()
{
    std::array<int,10> a{};
    f(&a[0], static_cast<int>(a.size()));
    f(a.data(), static_cast<int>(a.size()));
    auto p = std::find(a.begin(), a.end(), 777);
    static_cast<void>(p);
}
```

**原书片段与补全。** 原书用以下四行比较内置派生类数组与 `array`。依赖定义好的 `Shape`、`Circle : Shape` 和 `<array>`；两个错误性质不同，保留为注释而不执行。

```cpp
// 未定义行为：经 Shape* 把 Circle[] 当 Shape[] 做非零下标访问。
// Circle a1[10];
// std::array<Circle,10> a2;
// Shape* p1 = a1;           // 转换本身允许，之后的数组访问危险。
// 编译错误：array<Circle,10> 不会隐式转为 Shape*。
// Shape* p2 = a2;
// p1[3].draw();
```

最低标准：C++11。[独立示例](../examples/11_utilities/11_03_01_array_initialization_copy_and_data.cpp)

```cpp
// 对应《A Tour of C++》§11.3.1（array）；原书第 122 页。
// 重点：固定数组的直接存储、值初始化、复制和显式指针接口。

#include <algorithm>
#include <array>
#include <cassert>
#include <cstddef>
#include <iostream>

// 指针只观察元素；调用者须提供至少 count 项。
int sum_values(const int* values, std::size_t count)
{
    int sum = 0;
    for (std::size_t index = 0; index < count; ++index) {
        sum += values[index];
    }
    return sum;
}

int main()
{
    // 长度属于类型，元素直接存储；双层花括号适用于 C++11。
    // 省略的 int 元素初始化为零。
    std::array<int, 4> values{{1, 2, 3}};
    // 按值复制后，修改 copy 不影响 values。
    auto copy = values;
    copy[0] = 9;
    // find 接收半开范围，失败返回不可解引用的 end。
    auto found = std::find(values.begin(), values.end(), 3);
    // 检查零初始化及两个数组的值。
    assert(values[3] == 0 && values[0] == 1);
    // 先确认结果不是尾后迭代器，再解引用。
    assert(found != values.end());
    // array 不隐式转换为 int*；data 与 size 显式提供指针和长度。
    std::cout << "size=" << values.size() << " sum=" << sum_values(values.data(), values.size()) << '\n';
    std::cout << "original=" << values[0] << " copy=" << copy[0] << '\n';
    std::cout << "found=" << *found << '\n';
}
```

实际输出：

```text
size=4 sum=6
original=1 copy=9
found=3
```

### 11.3.2 位集合（bitset）

原书：书页 123—124（PDF 第 134—135 页）。

系统状态常用好坏、开关、真假等二值标记表示。
整数位运算适合小规模标记，`<bitset>` 的 `bitset<N>` 扩展为编译期定长位序列。
`N` 可超过内置整数的位数；实现通常会优化小规模位集合，实际成本仍由实现决定。

需要名称时，可用枚举指定位置，或用集合保存命名状态。
位下标从零开始，零号位是最低有效位。
流输出和 `to_string()` 均将高位显示在左侧。

| 操作 | 行为 |
|---|---|
| 从整数或二进制字符串构造 | 本例两种构造都表示 399 |
| `~`、`&`、`\|`、`^` | 按位取反、与、或、异或 |
| `<<`、`>>` | 移入零，超出固定长度的位舍弃 |
| `to_string()` 或流插入 | 输出高位在左的位文本 |
| `to_ullong()` | 转成无符号整数；置位部分装不下时抛出 `overflow_error` |

**原书更正：**九位 `110001111` 左移两位，结果是 `000111100`。
原页注释误写成 `111000000`。

原书用 `bitset<8*sizeof(int)>` 显示整数位，假定每字节八位。
通用宽度应参考 `CHAR_BIT`；输出位文本与直接流插入都可展示二进制值。
九位运算采用固定宽度；后面调用 `binary(123)`、`binary2(123)`，保留原书显示整数全部位的任务。该两行宽度取决于 `CHAR_BIT*sizeof(int)`。

**原书片段与补全。** 九位运算之外，原书还用整数 123 展示完整二进制文本。依赖 `<bitset>`、`<climits>`、`<iostream>`；把原来的八位字节假设改成 `CHAR_BIT`，不改变显示全部整数位的任务。输出宽度随 `int` 实现而变。

```cpp
void binary(int i)
{
    std::bitset<CHAR_BIT*sizeof(int)> b = static_cast<unsigned long long>(i);
    std::cout << b.to_string() << '\n';
}
void binary2(int i)
{
    std::bitset<CHAR_BIT*sizeof(int)> b = static_cast<unsigned long long>(i);
    std::cout << b << '\n';
}
```

最低标准：C++11。[独立示例](../examples/11_utilities/11_03_02_bitset_operations_and_conversions.cpp)

```cpp
// 对应《A Tour of C++》§11.3.2（bitset）；原书第 123 页。
// 重点：固定宽度的位运算、转换和输出顺序，不依赖机器整数宽度。

#include <cassert>
#include <bitset>
#include <climits>
#include <iostream>

void binary(int i)
{
    // 保留原书显示 int 全部位的任务，以 CHAR_BIT 代替八位字节假设。
    std::bitset<CHAR_BIT*sizeof(int)> bits = static_cast<unsigned long long>(i);
    std::cout << bits.to_string() << '\n';
}
void binary2(int i)
{
    std::bitset<CHAR_BIT*sizeof(int)> bits = static_cast<unsigned long long>(i);
    std::cout << bits << '\n';
}

int main()
{
    // 字符串高位在左；下标 0 是最右侧的最低位。
    std::bitset<9> text_bits{"110001111"};
    // 整数构造保留九位，399 与字符串表示相同值。
    std::bitset<9> integer_bits{399};
    // 只取反这九位；原值与反码按位与得到全零。
    auto inverse = ~text_bits;
    auto intersection = text_bits & inverse;
    // 左移时右侧补零，高位舍弃；原书结果应更正为 000111100。
    auto shifted = text_bits << 2;
    assert(text_bits == integer_bits && intersection.none());
    // 本值可装入整数；更大 bitset 的 to_ullong 可能抛出 overflow_error。
    assert(text_bits.to_ullong() == 399);
    // 文本和流输出均高位在左，不依赖 int 宽度。
    std::cout << text_bits.to_string() << '\n';
    std::cout << inverse << '\n' << intersection << '\n' << shifted << '\n';
    // count 统计置位数，to_ullong 转回整数。
    std::cout << "integer=" << text_bits.to_ullong() << " count=" << text_bits.count() << '\n';
    // 原书两种输出接口均以 123 为输入；宽度取决于 int 的实现。
    binary(123);
    binary2(123);
}
```

实际输出：

```text
110001111
001110000
000000000
000111100
integer=399 count=6
00000000000000000000000001111011
00000000000000000000000001111011
```

### 11.3.3 二元组与元组（pair and tuple）

原书：书页 124—125（PDF 第 135—136 页）。

只需组合若干值、没有额外语义或不变式时，可用 `pair` 或 `tuple`。
需要清晰的领域名称时，也可定义 `struct`。

`<utility>` 的 `pair<T,U>` 有 `first` 和 `second` 两个成员。
统一名称便于泛型代码；`make_pair` 可推导成员类型。
元素支持相应操作时，组合对象支持赋值、相等及顺序比较。

`equal_range` 返回两个迭代器组成的 `pair`。
本例输入按同一比较器排序；结果是与查找值等价的半开区间。
等价指元素和值互相都不“小于”，而非必然满足对象的 `==`。

比较器应定义严格弱序。
原书变量 `rec_eq` 实际按名称使用 `<`，不是相等谓词。
下面查出两个名称为 `Reg` 的记录。

`tuple<T...>` 是任意长度的异构序列，`make_tuple` 推导成员类型。
元素从零编号，用 `get<0>(t)` 等形式在编译期选择。
不能用运行期 `t[index]` 访问类型各异的成员；成员支持时也可赋值及比较。

**原书更正：**`tuple` 的标准头文件是 `<tuple>`，原文误写为 `<utility>`。
接口常用 `pair` 同时返回结果及其有效性；泛型算法实现也常使用三项以上的组合。
**C++17 补充：**结构化绑定可为组合成员命名；本例保留 C++11 的访问方式。

**原书片段与补全。** 原书同时给出显式元组、推导元组和 `make_pair(v.begin(),2)`。依赖 `<tuple>`、`<utility>`、`<string>`、`<vector>`。`tuple` 头文件按标准更正为 `<tuple>`。

```cpp
std::tuple<std::string,int,double> t2{"Sild",123,3.14};
auto t = std::make_tuple(std::string{"Herring"},10,1.23);
std::string s = std::get<0>(t);
int x = std::get<1>(t);
double d = std::get<2>(t);
void f(std::vector<std::string>& v)
{
    auto pp = std::make_pair(v.begin(),2);
    static_cast<void>(pp);
}
```

最低标准：C++11。[独立示例](../examples/11_utilities/11_03_03_equal_range_pair_and_tuple.cpp)

```cpp
// 对应《A Tour of C++》§11.3.3（pair and tuple）；原书第 124 页。
// 重点：用 pair 表示查询区间，用 tuple 组合异构数据，并区分比较等价与对象相等。

#include <algorithm>
#include <cassert>
#include <iostream>
#include <iterator>
#include <string>
#include <tuple>
#include <utility>
#include <vector>

// 需要领域名称时定义 struct；通用组合可用 pair 或 tuple。
struct Record {
    std::string name;
    int value;
};

int main()
{
    // 输入已按比较器排序，名称顺序为 Ada、Reg、Reg。
    const std::vector<Record> records{{"Ada", 1}, {"Reg", 2}, {"Reg", 3}};
    // 仅比较 name；名称相同而 value 不同的记录仍等价。
    auto compare = [](const Record& left, const Record& right) {
        return left.name < right.name;
    };
    // first、second 界定半开匹配区间，second 不属于结果。
    auto range = std::equal_range(records.begin(), records.end(), Record{"Reg", 0}, compare);
    // 按比较等价查出两项，不是按 Record 的相等运算搜索。
    assert(std::distance(range.first, range.second) == 2);
    for (auto current = range.first; current != range.second; ++current) {
        std::cout << current->name << '=' << current->value << '\n';
    }
    // make_pair 推导 pair<int,bool>，表示结果及有效性。
    auto result = std::make_pair(7, true);
    // make_tuple 推导成员类型；其标准声明在 <tuple>。
    auto row = std::make_tuple(std::string{"Herring"}, 10, 1.23);
    assert(result.first == 7 && result.second);
    std::cout << "result=" << result.first << " valid=" << std::boolalpha << result.second << '\n';
    // get 的下标在编译期确定；tuple 不保证连续存储。
    std::cout << std::get<0>(row) << ' ' << std::get<1>(row) << ' ' << std::get<2>(row) << '\n';
}
```

实际输出：

```text
Reg=2
Reg=3
result=7 valid=true
Herring 10 1.23
```

## 11.4 时间（Time）

原书：书页 125（PDF 第 136 页起）。

`<chrono>` 的 `std::chrono` 提供时钟、时间点和时间间隔。
`now()` 返回时间点（`time_point`）。同一时钟的两个时间点相减得到间隔（`duration`）。
间隔类型包含单位信息，单看计数值不能确定它是毫秒还是纳秒。

原书在工作前后调用 `high_resolution_clock::now()`，用差值计算耗时。
随后用 `duration_cast<milliseconds>` 转成毫秒，再用 `count()` 取出数值。
原书实现以纳秒计数，不是所有实现的保证。

`high_resolution_clock` 不保证单调，测量耗时通常选 `steady_clock`。
下面显式选择毫秒刻度的时间点，不依赖时钟原生周期。
固定时间点相减只演示单位转换，不测量程序性能。

转换为较粗单位的整数计数时，余量会向零截断。
本例 1500 毫秒得到 1 秒。
评估效率必须测量实际工作负载，单次结果还需考虑环境变化。

**原书片段与补全。** 保留原书实际工作前后采样的任务，依赖 `<chrono>`、`<iostream>`；`do_work` 由调用者提供。输出是实际耗时，不能断言固定值。后面的 1500 毫秒示例是单位换算补充。

```cpp
void do_work();
void time_work()
{
    auto t0 = std::chrono::high_resolution_clock::now();
    do_work();
    auto t1 = std::chrono::high_resolution_clock::now();
    std::cout << std::chrono::duration_cast<std::chrono::milliseconds>(t1-t0).count()
              << "msec\n";
}
```

最低标准：C++11。[独立示例](../examples/11_utilities/11_04_chrono_time_points_and_duration_cast.cpp)

```cpp
// 对应《A Tour of C++》§11.4（Time）；原书第 125 页。
// 重点：区分时间点、时间间隔、单位转换和实际性能测量。

#include <cassert>
#include <chrono>
#include <iostream>

int main()
{
    // steady_clock 单调；此处构造时间点，不测量实际耗时。
    using Clock = std::chrono::steady_clock;
    using Milliseconds = std::chrono::milliseconds;
    // 显式选择毫秒刻度，不依赖时钟的原生周期；零点不代表日历日期。
    using TimePoint = std::chrono::time_point<Clock, Milliseconds>;
    const TimePoint start{};
    // 有单位的 duration 可加到时间点。
    const TimePoint finish = start + Milliseconds{1500};
    // 同一时钟的时间点相减，得到有单位的 duration。
    const auto elapsed = finish - start;
    // duration_cast 转换单位，count 取出该单位下的计数。
    const auto milliseconds = std::chrono::duration_cast<Milliseconds>(elapsed);
    // 整数秒截去余量，1500 毫秒得到 1 秒。
    const auto seconds = std::chrono::duration_cast<std::chrono::seconds>(elapsed);
    // 检查固定单位转换，不对实际耗时作断言。
    assert(milliseconds.count() == 1500 && seconds.count() == 1);
    std::cout << milliseconds.count() << " ms\n";
    std::cout << seconds.count() << " s\n";
}
```

实际输出：

```text
1500 ms
1 s
```

## 11.5 函数适配器（Function Adaptors）

原书：书页 125（PDF 第 136 页起）。

函数适配器（function adaptor）接收函数或成员指针，返回可调用原操作的对象。
`<functional>` 提供 `bind` 和 `mem_fn`。
前者固定或重排参数，后者把成员调用转换为普通函数调用形式。

原书结合 Currying 和部分求值介绍绑定。
固定若干实参的操作称为部分应用（partial application）。
柯里化（currying）把多参数函数改为一串单参数函数，两者应区分。

旧代码广泛使用适配器。
C++11 lambda 常能更直接地表达相同任务，写清参数、状态及调用关系。
下面并列展示两种适配器与 lambda。

最低标准：C++11。[独立示例](../examples/11_utilities/11_05_bind_mem_fn_and_lambda.cpp)

```cpp
// 对应《A Tour of C++》§11.5（Function Adaptors）；原书第 125 页。
// 重点：先使用绑定和成员适配，再与直接表达调用关系的 lambda 对照。

#include <cassert>
#include <functional>
#include <iostream>

int add_values(int left, int right)
{
    return left + right;
}

struct Counter {
    int value;
    int read() const { return value; }
};

int main()
{
    // bind 保存 2；_1 把调用实参传到原函数第二个位置。
    auto add_two = std::bind(add_values, 2, std::placeholders::_1);
    // mem_fn 将成员指针适配成 read(object) 调用。
    auto read = std::mem_fn(&Counter::read);
    // 适配器不拥有 counter，对象由局部变量保存。
    Counter counter{5};
    // lambda 直接写出相同的部分应用，不捕获外部状态。
    auto lambda = [](int value) { return add_values(2, value); };
    // 只比较返回值，不比较适配器与闭包的对象类型。
    assert(add_two(5) == 7 && lambda(5) == 7 && read(counter) == 5);
    std::cout << "bind=" << add_two(5) << '\n';
    std::cout << "mem_fn=" << read(counter) << '\n';
    std::cout << "lambda=" << lambda(5) << '\n';
}
```

实际输出：

```text
bind=7
mem_fn=5
lambda=7
```

### 11.5.1 参数绑定（bind()）

原书：书页 126（PDF 第 137 页起）。

`bind(f,args...)` 保存操作及绑定参数，返回函数对象。
全部参数固定后，结果可无参数调用，如 `bind(cube,2)` 调用 `cube(2)`。
未固定的位置使用 `std::placeholders` 的 `_1`、`_2` 等占位符。

| 写法 | 调用关系 |
|---|---|
| `bind(f,2,_1)` | 结果的第一个实参传到 `f` 的第二个位置 |
| `_2`、`_1` | 可以重排调用参数 |
| 普通绑定实参 | 经衰变后按值存入对象 |
| `ref`、`cref` | 显式保留引用语义，须保证被引用对象有效 |

重载函数必须先明确目标重载，否则模板无法推导函数类型。
原书用 C 风格转换；本例用 `static_cast` 选择 `int(int,int)`。
示例保留另一个同名重载，以说明为何需要显式选择。

结果类型取决于操作、绑定参数和占位符；保存更多状态可能增加对象大小。
通常用 `auto` 保存结果；需要统一调用签名时，可用 `function`。
lambda 可以直接固定指数，省去重载函数指针转换。

**原书片段与补全。** 原书的完整任务包含 `cube(2)`、绑定 `f` 的第一参数为 2，以及选择 `double(double,double)` 的 `pow` 重载。下面只把 C 风格转换换成等价 `static_cast`，依赖 `<functional>`、`<string>`；三个函数的定义由使用者提供。后面的整数幂和重排为补充。

```cpp
double cube(double);
void f(int, const std::string&);
int pow(int,int);
double pow(double,double);
void bind_examples()
{
    auto cube2 = std::bind(cube,2);
    auto g = std::bind(f,2,std::placeholders::_1);
    f(2,"hello");
    g("hello");
    auto pow2 = std::bind(static_cast<double(*)(double,double)>(&pow),
                          std::placeholders::_1,2);
    static_cast<void>(cube2);
    static_cast<void>(pow2);
}
```

最低标准：C++11。[独立示例](../examples/11_utilities/11_05_01_bind_overloads_and_placeholders.cpp)

```cpp
// 对应《A Tour of C++》§11.5.1（bind()）；原书第 126 页。
// 重点：绑定固定参数、占位符重排和重载选择，并与 lambda 调用比较。

#include <cassert>
#include <cmath>
#include <functional>
#include <iostream>

// 只处理非负指数，且每步乘积须能由 int 表示。
int power(int base, int exponent)
{
    int result = 1;
    for (int index = 0; index < exponent; ++index) {
        result *= base;
    }
    return result;
}

double power(double base, double exponent)
{
    return std::pow(base, exponent);
}

int main()
{
    // 显式选择整数重载；全部绑定后可无参数调用。
    auto fixed = std::bind(static_cast<int (*)(int, int)>(&power), 3, 2);
    // 保存指数 2，底数在调用时由 _1 提供。
    auto square = std::bind(static_cast<int (*)(int, int)>(&power), std::placeholders::_1, 2);
    // _2、_1 重排参数，reverse(3,8) 计算 8-3。
    auto reverse = std::bind(std::minus<int>{}, std::placeholders::_2, std::placeholders::_1);
    // lambda 的参数类型使 power(value,2) 选中整数重载。
    auto lambda = [](int value) { return power(value, 2); };
    // 检查全部绑定、部分绑定及重排后的结果。
    assert(fixed() == 9 && square(4) == 16 && reverse(3, 8) == 5);
    // 结果相同不表示两种对象具有相同类型或存储。
    assert(lambda(4) == square(4));
    std::cout << "fixed=" << fixed() << '\n';
    std::cout << "square=" << square(4) << '\n';
    std::cout << "reordered=" << reverse(3, 8) << '\n';
    std::cout << "lambda=" << lambda(4) << '\n';
}
```

实际输出：

```text
fixed=9
square=16
reordered=5
lambda=16
```

### 11.5.2 成员函数适配（mem_fn()）

原书：书页 126—127（PDF 第 137—138 页）。

`mem_fn(&T::member)` 把成员调用适配成普通函数调用。
例如把 `p->draw()` 写成 `draw(p)`。
可传对象引用、裸指针或合适的智能指针，调用时对象必须有效。

算法往往要求非成员调用形式。
`for_each` 把每个 `Shape*` 传给 `mem_fn(&Shape::draw)`，再调用成员。
这样，算法就能通过可调用对象使用成员接口。

原书用 `[](Shape* p){ p->draw(); }` 完成同样工作。
本例运行两种方式，输出相同。
裸指针只观察局部对象；两次遍历时这些对象都仍然存活。

**原书片段与补全。** 原书先在一个 `Shape*` 上比较成员调用和普通函数调用，再用于 `for_each`。依赖定义了 `draw()` 的 `Shape`、`<functional>`；调用时 `p` 必须指向仍存在的对象。

```cpp
void user(Shape* p)
{
    p->draw();
    auto draw = std::mem_fn(&Shape::draw);
    draw(p);
}
```

最低标准：C++11。[独立示例](../examples/11_utilities/11_05_02_mem_fn_and_observing_pointers.cpp)

```cpp
// 对应《A Tour of C++》§11.5.2（mem_fn()）；原书第 126 页。
// 重点：把成员调用适配给算法，说明观察指针与局部对象的生命周期。

#include <algorithm>
#include <cassert>
#include <functional>
#include <iostream>
#include <string>
#include <utility>
#include <vector>

class Shape {
public:
    // 字符串移入成员；不要求移动后的参数变空。
    explicit Shape(std::string name) : name_{std::move(name)} {}
    void draw() const { std::cout << name_ << '\n'; }
private:
    std::string name_;
};

int main()
{
    Shape circle{"circle"};
    Shape square{"square"};
    // 只保存观察指针，两次遍历期间局部对象均存活。
    const std::vector<Shape*> shapes{&circle, &square};
    assert(shapes.size() == 2);
    // mem_fn 保存成员指针，通过传入对象调用，不复制 Shape。
    auto draw = std::mem_fn(&Shape::draw);
    std::cout << "mem_fn:\n";
    // for_each 将每个观察指针传给适配器。
    std::for_each(shapes.begin(), shapes.end(), draw);
    std::cout << "lambda:\n";
    // lambda 表达相同调用；经 const 指针只能观察。
    std::for_each(shapes.begin(), shapes.end(), [](const Shape* shape) { shape->draw(); });
}
```

实际输出：

```text
mem_fn:
circle
square
lambda:
circle
square
```

### 11.5.3 统一可调用对象（function）

原书：书页 127—128（PDF 第 138—139 页）。

用 `auto` 声明的变量保留具体 lambda 或 `bind` 类型，不能任意改为保存其他类型的对象。
`<functional>` 的 `function<R(Args...)>` 提供固定调用接口。
它可存储兼容的函数、函数对象、lambda 和绑定结果，用于回调或算法参数。

`function<int(double)>` 接收 `double`，返回 `int`。
目标只需能按该接口调用，并将结果转换成 `int`，无需声明完全相同的参数和返回类型。
**原书更正：**`int f2(int)` 可赋入该类型，`double` 实参会先转成 `int`。

转换可能截断或越界，因此接口兼容并不保证数值语义相同。
浮点转整数要求结果在目标整数范围内；本例只使用范围内的小数。

原书依次存储舍入函数、策略对象、捕获策略的 lambda，再传给 `transform`。
结果为 8、7、8、8。原书原地修改 `vector<double>` 的片段已保留；完整补充示例写入独立的整数结果容器，并增加一次参数转换。
原书的 `floor(x+0.5)` 和 `x+0.5` 后转整数，不能统一处理负数。

此处用 `std::round`：取最近整数，半值远离零。
直接转整数则向零截断。

| 条件或成本 | 说明 |
|---|---|
| 类型擦除 | 统一接口可能增加存储或间接调用成本 |
| 复制要求 | `std::function` 的目标必须可复制；仅可移动闭包不适用 |
| 空对象 | 可先用布尔转换检查，调用空对象会抛出 `bad_function_call` |
| 无需统一存储 | 可直接调用具体函数对象 |

**原书片段与补全。** 原书的 `Round_style` 用 `truncate`、`round`，正数 7.6 输出 8、7、8、8，并原地变换 `vector<double>{7.6}`。依赖 `<cmath>`、`<functional>`、`<vector>`、`<algorithm>`。下面保留原算法；负数半值和越界条件另行说明，完整示例的 `std::round` 是更完整的舍入对照。

```cpp
namespace book {
enum class Round_style { truncate, round };
int round(double x) { return static_cast<int>(std::floor(x+0.5)); }
struct Round {
    Round_style s;
    explicit Round(Round_style ss) : s{ss} {}
    int operator()(double x) const
    {
        return static_cast<int>(s == Round_style::round ? x+0.5 : x);
    }
};
void transform_example()
{
    std::vector<double> v{7.6};
    std::function<int(double)> f = Round{Round_style::round};
    std::transform(v.begin(),v.end(),v.begin(),f);
}
}
```

最低标准：C++11。[独立示例](../examples/11_utilities/11_05_03_function_state_and_argument_conversion.cpp)

```cpp
// 对应《A Tour of C++》§11.5.3（function）；原书第 127 页。
// 重点：以固定调用签名存储不同可调用对象，区分策略状态、转换和输出空间。

#include <algorithm>
#include <cassert>
#include <cmath>
#include <functional>
#include <iostream>
#include <vector>

enum class RoundStyle { truncate, nearest };

struct Round {
    // 策略是函数对象自身的状态。
    RoundStyle style;
    int operator()(double value) const
    {
        // round 半值远离零；直接转换向零截断。结果须能由 int 表示。
        return static_cast<int>(style == RoundStyle::nearest ? std::round(value) : value);
    }
};

int round_value(double value)
{
    return static_cast<int>(std::round(value));
}

int twice(int value)
{
    return value * 2;
}

int main()
{
    // 固定 int(double) 接口可保存不同类型的兼容目标。
    std::function<int(double)> operation = round_value;
    // 输入及舍入结果均在 int 范围内，检查整数结果。
    assert(operation(7.6) == 8);
    std::cout << operation(7.6) << '\n';
    // 赋值替换目标，保存新的策略对象。
    operation = Round{RoundStyle::truncate};
    std::cout << operation(7.6) << '\n';
    RoundStyle style = RoundStyle::nearest;
    // 按值捕获策略，不依赖外部变量的后续值或寿命。
    operation = [style](double value) { return Round{style}(value); };
    std::cout << operation(7.6) << '\n';
    const std::vector<double> input{7.6};
    // transform 写入已有元素，先创建足够的输出空间。
    std::vector<int> output(input.size());
    // 逐项调用 operation，把 int 结果写入输出范围。
    std::transform(input.begin(), input.end(), output.begin(), operation);
    assert(output.front() == 8);
    std::cout << output.front() << '\n';
    // double 实参可转换，int(int) 能适配 int(double)。
    // 3.9 先截断为 3，再执行 twice 得到 6。
    operation = twice;
    assert(operation(3.9) == 6);
    std::cout << "converted=" << operation(3.9) << '\n';
}
```

实际输出：

```text
8
7
8
8
converted=6
```

## 11.6 类型函数（Type Functions）

原书：书页 128（PDF 第 139 页起）。

类型函数（type function）在编译期查询类型性质，或产生另一类型。
它帮助库作者和程序员按类型规则编写泛型代码。
这属于元编程（metaprogramming）；使用模板时称模板元编程。

`numeric_limits<T>` 提供范围及精度，`sizeof(T)` 给出对象字节数。
这些信息可进入常量表达式，用于更严格的检查，避免运行期反复判断。

**精确定义：**浮点 `min()` 是最小正正规值，不包括可能存在的非正规值。
最负有限值看 `lowest()`，最小正非正规值看 `denorm_min()`。
原书将浮点 `min()` 简称最小正值，应加上正规值条件。

类型变换还可从 `int` 得到对应的无符号类型。
本例用 `static_assert` 检查类型性质，并检查最小正规值为正，
不依赖具体字节数或浮点显示格式。

最低标准：C++11。[独立示例](../examples/11_utilities/11_06_compile_time_type_queries.cpp)

```cpp
// 对应《A Tour of C++》§11.6（Type Functions）；原书第 128 页。
// 重点：在编译期查询类型性质，并区分对象字节数、值位数和浮点范围。

#include <cassert>
#include <iostream>
#include <limits>
#include <type_traits>

int main()
{
    // sizeof 是编译期字节数；每字节位数由 CHAR_BIT 描述。
    constexpr auto int_bytes = sizeof(int);
    static_assert(int_bytes >= 1, "object size is positive");
    // 浮点 min 是最小正正规值，不是最负值或最小非正规值。
    constexpr auto minimum_normal = std::numeric_limits<float>::min();
    // make_unsigned 产生类型，不执行数值转换。
    using UnsignedInt = std::make_unsigned<int>::type;
    // digits 不含符号位；检查标准要求的 int 最小范围。
    static_assert(std::numeric_limits<int>::digits >= 15, "required int value bits");
    // 谓词 value 可用于 static_assert，检查类型变换。
    static_assert(std::is_unsigned<UnsignedInt>::value, "unsigned result required");
    // 检查 min 为正，不依赖具体浮点输出格式。
    assert(minimum_normal > 0.0F);
    std::cout << "int meets minimum width=true\n";
    std::cout << "unsigned transform=" << std::boolalpha << std::is_unsigned<UnsignedInt>::value << '\n';
    std::cout << "float minimum is positive=" << (minimum_normal > 0.0F) << '\n';
}
```

实际输出：

```text
int meets minimum width=true
unsigned transform=true
float minimum is positive=true
```

### 11.6.1 迭代器特征（iterator_traits）

原书：书页 128—130（PDF 第 139—141 页）。

`std::sort` 接收两个迭代器，并要求随机访问。
`vector` 满足要求；单向链表 `forward_list` 只支持前向遍历。
它不能高效下标访问，也不能退回前一个元素。

`<iterator>` 的 `iterator_traits<Iter>` 提供值类型、差值、指针、引用及类别。
类别标签可用于编译期重载选择，称为标签分派（tag dispatch）。

本例提取 `value_type`、`iterator_category`，构造无运行期状态的标签。

| 类别 | 本例采用的排序方法 |
|---|---|
| `random_access_iterator_tag` | 直接调用 `std::sort` |
| `forward_iterator_tag` | 复制到临时 `vector`，排序，再复制回原范围 |

类别标签的继承关系参与重载选择，双向迭代器也可匹配前向分支。
输入迭代器不保证重复遍历，也未必能写回，因此不足以满足接口。
前向分支要求元素可复制、可排序、可赋值，并付出临时存储和复制成本。

`forward_list` 另有成员 `sort()`，本例保留原书的通用分派方法。
原书最初用 `Iter::value_type`，裸指针没有这个成员。
这里统一用 `iterator_traits`，也能查询其支持的指针特化。

使用标准算法不必先掌握这些设施。
需要为自己的泛型接口按类型能力选择实现时，可以直接使用这些工具。

**原书片段与补全。** 原书测试两种元素类型：`vector<string>` 与 `forward_list<int>`。依赖 `<vector>`、`<string>`、`<forward_list>` 及完整示例中的 `sort_range`；原书包装名为 `sort`，这里仅改名以避免与 `std::sort` 混淆。

```cpp
void test(std::vector<std::string>& v, std::forward_list<int>& lst)
{
    sort_range(v);
    sort_range(lst);
}
```

最低标准：C++11。[独立示例](../examples/11_utilities/11_06_01_iterator_traits_and_tag_dispatch.cpp)

```cpp
// 对应《A Tour of C++》§11.6.1（iterator_traits）；原书第 128 页。
// 重点：以 iterator_traits 查询迭代器类别，通过标签分派选择排序实现。

#include <algorithm>
#include <cassert>
#include <forward_list>
#include <iostream>
#include <iterator>
#include <string>
#include <vector>

// iterator_traits 也支持裸指针，不要求 Iter 声明 value_type。
template<typename Iter>
using ValueType = typename std::iterator_traits<Iter>::value_type;

// 类别是编译期信息，无需遍历试探。
template<typename Iter>
using IteratorCategory = typename std::iterator_traits<Iter>::iterator_category;

template<typename Iter>
// 随机访问迭代器可以直接交给 std::sort。
void sort_helper(Iter begin, Iter end, std::random_access_iterator_tag)
{
    std::cout << "random-access\n";
    std::sort(begin, end);
}

template<typename Iter>
// 前向迭代器不能随机跳转，先复制到连续存储。
void sort_helper(Iter begin, Iter end, std::forward_iterator_tag)
{
    std::cout << "forward via vector\n";
    // 临时 vector 要求元素可复制、可排序。
    std::vector<ValueType<Iter>> values(begin, end);
    std::sort(values.begin(), values.end());
    // 复制回相同长度的原范围，要求元素可赋值。
    std::copy(values.begin(), values.end(), begin);
}

template<typename Container>
void sort_range(Container& container)
{
    using Iter = typename Container::iterator;
    // 类别标签选择重载；双向标签也能匹配前向分支。
    sort_helper(container.begin(), container.end(), IteratorCategory<Iter>{});
}

int main()
{
    std::vector<std::string> vector{"red", "blue", "green"};
    std::forward_list<int> list{3, 1, 2};
    sort_range(vector);
    // 本例展示通用分派；forward_list 另有成员 sort。
    sort_range(list);
    // 检查两种结果有序，不据此推断成本相同。
    assert(std::is_sorted(vector.begin(), vector.end()));
    assert(std::is_sorted(list.begin(), list.end()));
    for (int value : list) {
        std::cout << value << ' ';
    }
    std::cout << '\n';
}
```

实际输出：

```text
random-access
forward via vector
1 2 3 
```

### 11.6.2 类型谓词（Type Predicates）

原书：书页 130（PDF 第 141 页起）。

`<type_traits>` 的类型谓词（type predicate）回答类型性质问题。
例如，`is_arithmetic<int>::value` 为真，
`is_arithmetic<string>::value` 为假。

模板可用 `static_assert` 据此限定实参类型。

原书自定义 `complex<Scalar>`，只允许算术标量。
这是约束示范，不代表标准 `std::complex` 支持所有算术类型。

| 原书列出的谓词 | 回答的问题及版本边界 |
|---|---|
| `is_arithmetic<T>` | 是否为整数或浮点类型，包括 `bool` 和字符类型 |
| `is_class<T>` | 是否为非联合体的类类型 |
| `is_pod<T>` | 是否为 POD；C++20 起弃用，应按需要检查平凡性和标准布局 |
| `is_literal_type<T>` | 是否为字面类型；C++17 弃用，C++20 从标准库移除 |
| `has_virtual_destructor<T>` | 是否具有虚析构函数 |
| `is_base_of<Base,Derived>` | 是否有相应基类关系，不保证公开且无歧义的指针转换 |

C++11 标准接口使用 `::value`。
原书用返回它的 `constexpr` 函数包装，让形式接近普通函数；本例保留该形式。

**后续标准补充：**C++17 可用 `is_arithmetic_v<T>`。
C++20 可用 concepts 约束模板。

本章类型函数和谓词属于 C++11 模板设施，不能等同于 C++20 语言 concept。

**原书片段与补全。** 原书用 `Is_arithmetic` 约束自定义 `complex<Scalar>`。它不是标准 `std::complex`，无需具备标准复数的全部接口。依赖 `<type_traits>`；完整例 `NumberPair` 是命名不同的约束补充。

```cpp
namespace book {
template<typename T>
constexpr bool Is_arithmetic() { return std::is_arithmetic<T>::value; }
template<typename Scalar>
class complex {
    Scalar re{}, im{};
public:
    static_assert(Is_arithmetic<Scalar>(),
                  "Sorry, I only support complex of arithmetic types");
};
}
```

最低标准：C++11。[独立示例](../examples/11_utilities/11_06_02_type_predicates_and_template_constraints.cpp)

```cpp
// 对应《A Tour of C++》§11.6.2（Type Predicates）；原书第 130 页。
// 重点：用类型谓词限制模板参数，检查基类关系和虚析构属性。

#include <iostream>
#include <string>
#include <type_traits>

template<typename T>
constexpr bool is_arithmetic_type()
{
    // C++11 谓词提供 ::value，constexpr 包装提供函数调用形式。
    return std::is_arithmetic<T>::value;
}

template<typename Scalar>
class NumberPair {
    // 实例化时拒绝非算术标量；这不是 C++20 concept。
    static_assert(is_arithmetic_type<Scalar>(), "arithmetic scalar required");
public:
    // 只示范类型条件，不代表 std::complex 支持所有算术类型。
    NumberPair(Scalar real, Scalar imaginary) : real_{real}, imaginary_{imaginary} {}
    Scalar real() const { return real_; }
    Scalar imaginary() const { return imaginary_; }
private:
    Scalar real_;
    Scalar imaginary_;
};

struct Base {
    virtual ~Base() = default;
};
struct Derived : Base {};

int main()
{
    // int 是算术类型，string 不是；结论在编译期取得。
    static_assert(is_arithmetic_type<int>(), "int is arithmetic");
    static_assert(!is_arithmetic_type<std::string>(), "string is not arithmetic");
    NumberPair<int> value{3, 4};
    std::cout << std::boolalpha;
    std::cout << "int=" << is_arithmetic_type<int>() << " string=" << is_arithmetic_type<std::string>() << '\n';
    // 基类关系为真，不保证公开且无歧义的指针转换。
    std::cout << "base_of=" << std::is_base_of<Base, Derived>::value << '\n';
    // 虚析构是类型属性，无需分配对象就能查询。
    std::cout << "virtual_destructor=" << std::has_virtual_destructor<Base>::value << '\n';
    std::cout << "real=" << value.real() << " imaginary=" << value.imaginary() << '\n';
}
```

实际输出：

```text
int=true string=false
base_of=true
virtual_destructor=true
real=3 imaginary=4
```

## 11.7 建议（Advice）

原书：书页 131（PDF 第 142 页起）。

以下保留原书全部 21 条建议及对应主题。

1. 本章内容在 Stroustrup《The C++ Programming Language》第 4 版（2013）第 33—35 章中有更详细说明。
2. 库不必庞大或复杂才有用（§11.1）。
3. 资源需要先取得，随后显式或隐式释放（§11.2）。
4. 用资源句柄和 RAII 管理资源（§11.2）。
5. 用 `unique_ptr` 引用所拥有的多态对象（§11.2.1）。
6. 用 `shared_ptr` 表达共享对象的所有权（§11.2.1）。
7. 优先使用有具体语义的资源句柄，其次才考虑智能指针（§11.2.1）。
8. 能用独占所有权时，优先 `unique_ptr`，不采用 `shared_ptr`（§4.6.4、§11.2.1）。
9. 原书建议优先智能指针而非垃圾收集（§4.6.4、§11.2.1）；这是围绕析构清理和所有权控制的设计建议，不是对所有回收方案的性能结论。
10. 长度为常量表达式的序列可使用 `array`（§11.3.1）。
11. 优先 `array`，少用内置数组（§11.3.1）。
12. 需要 `N` 位、且 `N` 不必等于某内置整数位数时，用 `bitset`（§11.3.2）。
13. 创建 `pair` 时，考虑 `make_pair` 的类型推导（§11.3.3）。
14. 创建 `tuple` 时，考虑 `make_tuple` 的类型推导（§11.3.3）。
15. 评价程序效率前先测量（§11.4）。
16. 用 `duration_cast` 以合适单位报告时间（§11.4）。
17. lambda 经常能替代 `bind` 或 `mem_fn`（§11.5）。
18. 用 `bind` 绑定函数或函数对象的参数，生成新的可调用对象（§11.5.1）。
19. 用 `mem_fn` 生成可调用对象，以普通函数调用形式执行成员函数（§11.5.2）。
20. 需要统一存储可调用操作时，使用 `function`（§11.5.3）。
21. 可以让代码显式依赖类型的性质（§11.6）。

下面组合固定数组、独占句柄、回调和时间单位转换，展示各组件的行为。
**C++14 补充：**示例使用 `make_unique` 和初始化捕获；这些写法不属于原书 C++11 的标准库和 lambda 语法。

最低标准：C++14。[独立示例](../examples/11_utilities/11_07_cpp14_unique_ownership_and_value_capture.cpp)

```cpp
// 对应《A Tour of C++》§11.7（Advice）；原书第 131 页。
// 重点：组合固定容器、独占句柄、值捕获和单位转换，落实本章资源与接口建议。

#include <array>
#include <cassert>
#include <chrono>
#include <functional>
#include <iostream>
#include <memory>
#include <numeric>

int main()
{
    // 固定长度用 array，保留大小和值语义。
    std::array<int, 3> values{{1, 2, 3}};
    // C++14 make_unique 管理动态对象；无需指针语义时用局部变量。
    auto total = std::make_unique<int>(std::accumulate(values.begin(), values.end(), 0));
    // C++14 初始化捕获只复制整数值，不延长动态对象寿命。
    std::function<int(int)> add_total = [value = *total](int input) { return input + value; };
    // 转换固定时间间隔，没有测量性能。
    auto milliseconds = std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::seconds{2});
    // 闭包保存值副本，不依赖拥有者的后续状态。
    assert(*total == 6 && add_total(4) == 10 && milliseconds.count() == 2000);
    std::cout << "total=" << *total << " callback=" << add_total(4) << '\n';
    std::cout << milliseconds.count() << " ms\n";
}
```

实际输出：

```text
total=6 callback=10
2000 ms
```
