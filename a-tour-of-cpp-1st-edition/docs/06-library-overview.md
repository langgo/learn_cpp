# 第 6 章 标准库概览（Library Overview）

原书题记：“为什么花时间学习，无知却能立即得到？”——Hobbes。

来源：*A Tour of C++*（2014），书第 71—74 页，PDF 第 82—85 页。
正文按原书 C++11 语境翻译；后续标准差异单独注明。完整示例以 C++23 和标注的最低标准验证。

## 6.1 引言（Introduction）

书第 71 页起；PDF 第 82 页起。

实际程序通常由语言和库共同构成。先建立可复用的库，再用库中的设施完成任务。这样可以减少仅用基础语法重复实现数据结构与操作的工作。
前 5 章介绍语言，第 6—13 章转向标准库的常用功能。

本书重点展示 `string`、`ostream`、`vector`、`map`、`unique_ptr`、`thread`、`regex`、`complex` 等类型及其典型用法。
初读时可以先掌握用途和常见接口，细节留到需要时继续查阅。

**补充示例：** 原书 §6.1 没有排序程序。本节示例直接组合字符串、容器、算法和输出，不手写排序与存储管理。

原文在 C++11 背景下指出，标准库规范约占 ISO C++ 标准的三分之二。
这一比例描述当时标准的内容，不是对以后版本页数的保证。
标准库经过持续的设计、实现、维护和扩展；其中有合适的设施时，应优先使用。

本书介绍的功能来自完整 C++ 实现所提供的标准库，使例子能够移植到其他实现。
实现和应用环境还可能提供 GUI、Web、数据库接口，以及企业或行业的基础库，这些不在本书的标准库介绍范围内。
实际应用仍应了解所在系统提供的其他库。

完整示例：[源文件](../examples/06_standard_library/06_01_string_vector_sorting_and_output.cpp)。最低标准：C++11。

```cpp
// 对应《A Tour of C++》§6.1，原书第 71—72 页。
// 来源说明：补充示例：原书引言没有排序程序，本代码组合标准库功能。
// 学习重点：以标准库组合存储、排序和输出。
// 最低标准：C++11。标准库提供存储、排序与输出。
// 直接包含各设施所属头文件；容器与算法是 STL 框架的一部分，I/O 则是标准库的另一部分。
#include <algorithm>
#include <cassert>
#include <iostream>
#include <string>
#include <vector>

int main()
{
    // vector 拥有字符串元素并管理其生命周期，程序只需表达要保存哪些值。
    std::vector<std::string> words{"vector", "string", "map"};
    // sort 操作半开迭代器范围，要求随机访问迭代器；vector 满足该要求，排序不增加容器元素数量。
    std::sort(words.begin(), words.end());
    // string 默认按字典序比较，不等同于自然语言区域化排序；用同一比较规则检查排序结果。
    assert(std::is_sorted(words.begin(), words.end()));
    // 通过 const 引用输出排序后的原元素，避免每次遍历都复制字符串。
    for (const auto& word : words) std::cout << word << '\n';
}
```

实际输出：

```text
map
string
vector
```

## 6.2 标准库组成（Standard-Library Components）

书第 72 页起；PDF 第 83 页起。

标准库覆盖常用数据结构及其基础算法。
原文将标准库分为以下 11 类。其中，I/O、STL 与并发部分都允许用户基于基础接口进行扩展。

| 类别 | 原文范围与用途 | 对应章节 |
|---|---|---|
| 运行期语言支持 | 内存分配、运行期类型信息等 | 第 4 章相关内容 |
| C 标准库 | 经少量调整，减少对 C++ 类型系统的破坏 | 本章 §6.3 |
| 字符串 | 字符串及国际字符集、区域化相关支持 | §7.2 |
| 正则表达式 | 正则模式匹配 | §7.3 |
| I/O 流 | 可扩展的输入输出框架；用户可加入类型、流、缓冲策略、locale 与字符集支持 | 第 8 章 |
| 容器与算法框架（STL） | `vector`、`map`，以及 `find()`、`sort()`、`merge()`；可加入自定义容器与算法 | 第 9、10 章 |
| 数值计算 | 标准数学函数、复数、支持算术操作的向量、随机数发生器 | §4.2.1、第 12 章 |
| 并发编程 | 线程、锁等基础设施；其他并发模型可基于这些设施构建为库 | 第 13 章 |
| 通用工具 | 模板元编程的 type traits、泛型编程的 `pair`、一般编程中的 clock 等 | §11.6、§11.3.3、§11.4 |
| 资源管理 | `unique_ptr`、`shared_ptr` 等智能指针，以及原 C++11 的垃圾收集器接口 | §11.2.1、§4.6.4 |
| 专门用途的容器 | `array`、`bitset`、`tuple` | §11.3.1—§11.3.3 |

这里 STL 指容器、迭代器与算法框架，不等同于整个标准库。
原文引用 [Stepanov,1994] 说明该框架的历史来源。
字符串的字符集与 locale 支持也不等于自动完成所有 Unicode 编解码或文本处理。

C++23 补充：原表所说的垃圾收集器接口已移除。
智能指针继续管理资源所有权，但它们并不是追踪式垃圾收集器。

| 标准库选入设施的主要标准 | 含义 |
|---|---|
| 普遍有用 | 对多数 C++ 程序员，包括初学者和熟练使用者，都有价值 |
| 通用且成本可控 | 相比完成同一任务的专用简化版本，不应因泛化增加显著开销 |
| 基础使用易学 | 学习难度应与任务本身的固有复杂度相称 |

**补充示例：** 原书 §6.2 只有分类和选择标准，没有完整程序。
示例把固定大小容器、排序、求和、映射、智能指针和字符串流组合起来。
这个示例展示各类设施如何协作；输出仅涉及所用功能，分类中的其余功能仍需分别说明。

完整示例：[源文件](../examples/06_standard_library/06_02_containers_algorithms_resources_and_streams.cpp)。最低标准：C++11。

```cpp
// 对应《A Tour of C++》§6.2，原书第 72 页。
// 来源说明：补充示例：原书本节只有分类与选择标准，本代码组合其中的设施。
// 学习重点：容器、算法、数值、资源管理和 I/O 的分工。
// 最低标准：C++11。容器、算法、字符串与数值功能可以组合。
#include <algorithm>
#include <array>
#include <cassert>
#include <iostream>
#include <map>
#include <memory>
#include <numeric>
#include <sstream>
#include <string>

int main()
{
    // array 属于专门用途的容器，大小是类型的一部分，四个整数直接包含在对象中。
    std::array<int, 4> values{{4, 1, 3, 2}};
    // 算法通过迭代器操作已有存储，不依赖它来自 vector 还是 array；这里原地重排元素。
    std::sort(values.begin(), values.end());
    // accumulate 来自 numeric，负责数值归约；初值 0 选择 int 累加，排序不改变本例整数和。
    const int total = std::accumulate(values.begin(), values.end(), 0);
    // map 按字符串键组织报告数据；数组大小固定为 4，因此这里转为 int 可表示。
    std::map<std::string, int> report{{"count", static_cast<int>(values.size())}, {"sum", total}};
    // unique_ptr 是资源管理工具，拥有该字符串并在离开作用域时释放；它不是容器算法框架本身。
    std::unique_ptr<std::string> label{new std::string{"summary"}};
    // 字符串流属于 I/O 框架，可先在内存中组合类型安全的文本，再交给标准输出。
    std::ostringstream output;
    output << *label << ": count=" << report.at("count") << ", sum=" << report.at("sum");
    // 这条断言只核对总和与最小项；是否完整有序，由后面的 is_sorted 另行检查。
    assert(total == 10 && values.front() == 1);
    std::cout << output.str() << '\n';
    // boolalpha 改变流的布尔值表示方式，不改变 is_sorted 的真假结果。
    std::cout << "sorted=" << std::boolalpha
              << std::is_sorted(values.begin(), values.end()) << '\n';
}
```

实际输出：

```text
summary: count=4, sum=10
sorted=true
```

## 6.3 标准库头文件与命名空间（Standard-Library Headers and Namespace）

书第 72 页起；PDF 第 83 页起。

使用标准库设施前，先包含声明它的标准头文件。
例如 `<string>` 提供字符串，`<list>` 提供链表；示例还直接包含所需的流和 C 库头文件。
不要依赖某个头文件碰巧间接包含另一个头文件。

标准库名称位于 `std` 命名空间。使用 `std::string`、`std::list` 等限定名称，可以明确来源并减少命名冲突。
原文为缩短片段，经常省略 `std::` 和头文件；运行这些片段时必须补齐。本笔记的完整示例均显式写出这些内容。

`using namespace std;` 使相应名称可通过未限定查找找到。
在全局作用域引入整个命名空间会增加冲突，尤其不适合在公共头文件中使用。
它也不是把 `std` 的声明真正复制到全局命名空间。

原书显式限定的字符串和链表数据如下；它们用于演示名字查找，不是本笔记后面的功能名称列表。

```cpp
#include <string>
#include <list>
std::string s{"Four legs Good; two legs Baaad!"};
std::list<std::string> slogans{
    "War is Peace", "Freedom is Slavery", "Ignorance is Strength"
};
```

原书另用 `using namespace std` 演示省略限定名：

```cpp
#include <string>
using namespace std;
string s{"C++ is a general-purpose programming language"};
```

两个片段独立使用，不能在同一作用域重复定义 `s`。下方完整程序的功能名称与整数绝对值是补充。

下面保留原文头文件选择表的全部 22 行及 ISO 定位。
`§iso` 编号按本书使用的 C++11 标准组织，不能直接当作 C++23 的条款编号。

原文 `<map>` 行把书内引用写成 §9.5，实际有序 `map` 介绍在 §9.4；表中保留并说明差异。

| 头文件 | 主要名称 | 原书位置 | 原书 ISO 位置 |
|---|---|---|---|
| `<algorithm>` | `copy()`、`find()`、`sort()` | 第 10 章 | §iso.25 |
| `<array>` | `array` | §11.3.1 | §iso.23.3.2 |
| `<chrono>` | `duration`、`time_point` | §11.4 | §iso.20.11.2 |
| `<cmath>` | `sqrt()`、`pow()` | §12.2 | §iso.26.8 |
| `<complex>` | `complex`、`sqrt()`、`pow()` | §12.4 | §iso.26.8 |
| `<forward_list>` | `forward_list` | §9.6 | §iso.23.3.4 |
| `<fstream>` | `fstream`、`ifstream`、`ofstream` | §8.7 | §iso.27.9.1 |
| `<future>` | `future`、`promise` | §13.7 | §iso.30.6 |
| `<ios>` | `hex`、`dec`、`scientific`、`fixed`、`defaultfloat` | §8.6 | §iso.27.5 |
| `<iostream>` | `istream`、`ostream`、`cin`、`cout` | 第 8 章 | §iso.27.4 |
| `<map>` | `map`、`multimap` | §9.5（有序 map 实见 §9.4） | §iso.23.4.4 |
| `<memory>` | `unique_ptr`、`shared_ptr`、`allocator` | §11.2.1 | §iso.20.6 |
| `<random>` | `default_random_engine`、`normal_distribution` | §12.5 | §iso.26.5 |
| `<regex>` | `regex`、`smatch` | §7.3 | §iso.28.8 |
| `<string>` | `string`、`basic_string` | §7.2 | §iso.21.3 |
| `<set>` | `set`、`multiset` | §9.6 | §iso.23.4.6 |
| `<sstream>` | `istringstream`、`ostringstream`（修订原表名称） | §8.8 | §iso.27.8 |
| `<stdexcept>` | `length_error`、`out_of_range`、`runtime_error` | §3.4.1 | §iso.19.2 |
| `<thread>` | `thread` | §13.2 | §iso.30.3 |
| `<unordered_map>` | `unordered_map`、`unordered_multimap` | §9.5 | §iso.23.5.4 |
| `<utility>` | `move()`、`swap()`、`pair` | 第 11 章 | §iso.20.1 |
| `<vector>` | `vector` | §9.2 | §iso.23.3.6 |

**原书勘误：** 已核对 PDF 第 84 页（书第 73 页），`<sstream>` 行写成 `istrstream`、`ostrstream`。

对应的字符串流名称应是 `istringstream`、`ostringstream`；旧式 `istrstream`、`ostrstream` 来自 `<strstream>`。

本例使用正确的 `<sstream>` 与 `std::ostringstream`。

此表只是部分头文件。
C 标准库的 `<stdlib.h>` 等兼容头也可以使用。
对应的 C++ 风格头在名称前加 `c` 并去掉 `.h`，如 `<cstdlib>`，在 `std` 中提供相应声明。

有些实现也在全局命名空间提供这些名称，不应依赖这种额外可见性；示例使用 `std::abs`。

完整示例：[源文件](../examples/06_standard_library/06_03_standard_headers_and_namespace_qualification.cpp)。最低标准：C++11。

```cpp
// 对应《A Tour of C++》§6.3，原书第 72—73 页。
// 来源说明：名称对照：原书的口号字符串见文档；本代码用功能名称和绝对值展示头文件来源。
// 学习重点：标准头文件、std 名称与 C 库适配。
// 最低标准：C++11。显式包含所用设施的头文件，并限定 std 名称。
#include <cassert>
// C 标准库的 C++ 风格头在 std 中提供相应名称；本例的整数 abs 由 cstdlib 声明。
#include <cstdlib>
#include <iostream>
#include <list>
// sstream 提供 istringstream、ostringstream；原书表中旧式 istrstream、ostrstream 名称不属于该头。
#include <sstream>
#include <string>

int main()
{
    // std:: 限定名称明确了标准库来源，无需依赖 using namespace std 或兼容头额外提供的全局名称。
    std::string language{"C++"};
    // list 保存三个独立字符串，范围遍历按其现有顺序访问，不会自动对名称排序。
    std::list<std::string> facilities{"string", "list", "stream"};
    std::ostringstream output;
    // 流通过各类型的插入操作拼接文本；std 名称可见性与流的格式行为是两个不同问题。
    output << language << ':';
    for (const auto& facility : facilities) output << ' ' << facility;
    assert(facilities.size() == 3);
    std::cout << output.str() << '\n';
    // 本例 -7 的绝对值能用 int 表示；不要把这个结果推广为所有整数边界都可安全取绝对值。
    std::cout << "abs(-7)=" << std::abs(-7) << '\n';
}
```

实际输出：

```text
C++: string list stream
abs(-7)=7
```

## 6.4 建议（Advice）

书第 74 页起；PDF 第 85 页起。

以下保留原文 6 条建议。
**补充示例：** 原书 Advice 没有姓名统计程序。示例用标准容器与算法统计满足具名条件的元素。通用机制由库提供，业务规则由程序定义。

1. 本章内容在 [Stroustrup,2013] 第 30 章有更详细的说明。
2. 使用库，避免重复实现已有的通用功能（§6.1）。
3. 有合适选择时，优先使用标准库（§6.1）。
4. 标准库并不适合所有任务；仍须按应用需求选择其他库（§6.1）。
5. 为用到的功能包含正确的头文件（§6.3）。
6. 记住，标准库设施定义在 `std` 命名空间中（§6.3）。

完整示例：[源文件](../examples/06_standard_library/06_04_standard_algorithms_and_named_predicates.cpp)。最低标准：C++11。

```cpp
// 对应《A Tour of C++》§6.4，原书第 74 页。
// 来源说明：补充示例：原书 Advice 没有姓名程序，本代码应用标准算法与具名谓词建议。
// 学习重点：优先复用标准库，并用具名规则补充应用语义。
// 最低标准：C++11。用标准算法配合具名业务操作。
#include <algorithm>
#include <cassert>
#include <iostream>
#include <string>
#include <vector>

// 为业务规则命名，由标准算法负责遍历；谓词通过 const 引用读取字符串，不修改元素，也不复制文本。
bool has_long_name(const std::string& name)
{
    // size 统计 char 元素数，这个阈值适用于本例 ASCII 名称，不是通用 Unicode 字符计数。
    return name.size() > 3;
}

int main()
{
    // 优先用标准容器保存数据，同时保留应用自身的判定条件；标准库并不替应用决定什么叫长名称。
    const std::vector<std::string> names{"Ada", "Bjarne", "Grace"};
    // count_if 只需读取完整范围，不要求预先排序；复用标准算法而不再实现一次计数循环。
    const auto count = std::count_if(names.begin(), names.end(), has_long_name);
    // Ada 不满足长度阈值，Bjarne 与 Grace 满足；断言核对库算法与业务谓词组合后的具体结果。
    assert(count == 2);
    std::cout << "long names=" << count << '\n';
}
```

实际输出：

```text
long names=2
```

**编译与验证**

在本目录的上一级 `a-tour-of-cpp-1st-edition/` 中执行，例如：

```bash
clang++ -std=c++23 -Wall -Wextra -Wpedantic -Wshadow -Werror -pthread examples/06_standard_library/06_01_string_vector_sorting_and_output.cpp -o /tmp/06_01_string_vector_sorting_and_output
/tmp/06_01_string_vector_sorting_and_output
```

本章全部 4 个程序已使用上述警告选项编译、运行，均无警告且正常退出。
本章全部程序另外按 C++11 编译运行；文中输出来自实际执行。
