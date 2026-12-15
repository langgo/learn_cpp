# 第 19 章 历史与兼容性（History and Compatibility）

> 从容前进（festina lente）。——原书题辞，Octavius / Caesar Augustus。

依据《A Tour of C++》第 3 版，2022 年出版，2023 年版权。
正文按原书的 C++20 背景讲解，后续标准的变化会另行标明。
完整模块示例用 C++23 编译运行；去掉模块导入后的版本会另写最低标准。

示例保留原书的 `import std;` 入口，采用官方标准库模块。
需要用头文件兼容构建时，由 CMake 明确启用；正式源码仍保留模块入口。

在教程根目录运行命令；编译出的程序和日志保存在 Git 忽略的 `.agents/` 目录。

用户人数、编译器实现情况和委员会人数，都是原书所记时期的数据，不能当作现在的数据。
参考资料的标题按原书保留，网址现在能否打开没有逐一检查。
第 19 章主要讲历史并列出功能清单和书目；下面的完整程序都由教程补充，不是原书印出的程序。

## 19.1 历史（History）

原书第 255—256 页；PDF 第 268—269 页。

Bjarne Stroustrup 设计了 C++，写了早期语言定义和第一个实现，也制定设计原则、设计主要功能并参与早期库开发。
他在标准委员会处理语言扩展提案约 25 年。

最初希望用 Simula 的类来组织程序，同时保留 C 做系统编程时的效率。
类、派生类和虚函数借鉴了 Simula；模板和异常后来才加入，受到其他来源的启发。

C++ 根据实际编程需要不断修改。作者听取用户和同事的意见，也自己写程序检查设计是否好用。
AT&T Bell Labs 的同事对最初十年的发展尤其重要。

这里只讲历史概要，完整经过可以看三篇 HOPL 论文和 D&E。
标准功能由提出方案、写出实现和继续改进的成员共同完成。多数 WG21 文档可以在线阅读，书目见 §19.4。

示例：[历史示例](../examples/19_history_and_compatibility/19_01_user_defined_types_and_standard_algorithms.cpp)。完整模块补充：C++23；不含模块导入：C++11。

```cpp
// 对应《A Tour of C++》第 3 版 §19.1（History）；原书第 255 页。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11；默认按 C++23 验证。

#include <cassert>
import std;

class Reading {
public:
    explicit Reading(int value) : value_{value} {}
    int value() const { return value_; }
private:
    int value_;
};
int main()
{
    std::vector<Reading> readings{Reading{3}, Reading{1}, Reading{2}};
    // 把 Reading 的数值比较函数交给 sort，就能按数值排序自己定义的类型。
    std::sort(readings.begin(), readings.end(), [](const Reading& left, const Reading& right) {
        return left.value() < right.value();
    });
    assert(readings.front().value() == 1 && readings.back().value() == 3);
    for (const auto& reading : readings) std::cout << reading.value() << ' ';
    std::cout << '\n';
}
```

实际输出（C++23；最低标准结果一致）：

```text
1 2 3 
```

运行方式：

```bash
cmake -B build
cmake --build build --target 19_01_user_defined_types_and_standard_algorithms
ctest --test-dir build --output-on-failure -R "^(19_01_user_defined_types_and_standard_algorithms)$"
```

### 19.1.1 时间线（Timeline）

原书第 256—257 页；PDF 第 269—270 页。

下表保留原书时间线中的全部节点。
表中的实现完成情况、用户人数和按期发布评价，都来自原书写作时的记录，不能据此判断现在的工具链支持是否完整。

| 年份 | 事件 |
|---|---|
| 1979 | 秋季开始开发 C with Classes；支持类、派生、访问控制、构造与析构、参数检查；首个库提供非抢占任务和随机数。 |
| 1984 | 更名为 C++；已有虚函数、函数与运算符重载、引用、流及复数库。 |
| 1985 | 10 月 14 日首次商业发布；提供流、复数及非抢占任务库。 |
| 1985 | 10 月 14 日《The C++ Programming Language》首版；书目按 1986 记录。 |
| 1989 | ARM 参考手册；书目实际出版年为 1990。 |
| 1991 | TC++PL 第二版：基于模板的泛型编程、异常处理、RAII。 |
| 1997 | TC++PL 第三版：命名空间、dynamic_cast、模板改进；标准库引入 STL。 |
| 1998 | 首个 ISO C++ 标准。 |
| 2002 | 开始 C++0x 修订工作。 |
| 2003 | ISO 标准缺陷修订，即 C++03。 |
| 2011 | C++11：统一初始化、移动、auto、range-for、变参模板、lambda、别名与内存模型。 |
| 2011 | 标准库新增线程、锁、正则、哈希表和资源管理指针等。 |
| 2013 | 原书记载首批完整 C++11 实现；TC++PL 第四版介绍 C++11。 |
| 2014 | C++14：变量模板、数字分隔符、泛型 lambda 及标准库补充；首批实现完成。 |
| 2015 | C++ Core Guidelines 项目启动。 |
| 2017 | C++17：求值顺序、结构化绑定、折叠表达式、文件系统、并行算法、variant、optional；首批实现完成。 |
| 2020 | C++20：模块、concepts、协程、ranges、格式化、日历及其他小扩展；原书记载首批实现完成。 |

C++0x 原计划在 2000 年代完成，实际成为 C++11。
作者用十六进制中的 `x` 和 `0B` 调侃这次延期。
原书认为，C++14、17、20 发布时，委员会和主要厂商都按计划完成了工作。

示例：[时间线示例](../examples/19_history_and_compatibility/19_01_01_language_timeline_and_constexpr_lookup.cpp)。完整模块补充：C++23；不含模块导入：C++17。

```cpp
// 对应《A Tour of C++》第 3 版 §19.1.1（Timeline）；原书第 256 页。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++17；默认按 C++23 验证。

#include <cassert>
import std;

struct Milestone { int year; std::string_view name; };
constexpr std::array milestones{
    Milestone{1979, "C with Classes"}, Milestone{1984, "C++"},
    Milestone{1998, "C++98"}, Milestone{2011, "C++11"},
    Milestone{2014, "C++14"}, Milestone{2017, "C++17"}, Milestone{2020, "C++20"}
};
constexpr std::string_view standard_in(int year)
{
    for (const auto& milestone : milestones)
        if (milestone.year == year) return milestone.name;
    return "not listed";
}
int main()
{
    // 可以在编译时查询这份时间表；它记录历史，不说明当前编译器实现了哪些功能。
    static_assert(standard_in(2020) == "C++20");
    assert(standard_in(2011) == "C++11");
    for (const auto& milestone : milestones)
        std::cout << milestone.year << ' ' << milestone.name << '\n';
}
```

实际输出（C++23；最低标准结果一致）：

```text
1979 C with Classes
1984 C++
1998 C++98
2011 C++11
2014 C++14
2017 C++17
2020 C++20
```

运行方式：

```bash
cmake -B build
cmake --build build --target 19_01_01_language_timeline_and_constexpr_lookup
ctest --test-dir build --output-on-failure -R "^(19_01_01_language_timeline_and_constexpr_lookup)$"
```

### 19.1.2 早期发展（The Early Years）

原书第 257—260 页；PDF 第 270—273 页。

最初要把 UNIX 内核服务分到多个处理器和局域网中运行。Simula 容易描述程序结构和通信，但当时的性能不够；C 能直接操作硬件、实现高效并发，却缺少组织模块和检查类型的能力。

C with Classes 在 Classic C 中加入 Simula 风格的类。作者用大型项目检查它花多少时间、占多少内存。
最初还没有重载、引用、虚函数、模板和异常，许多细节功能也尚未加入。

从 1983 年 7 月起，研究组织之外也开始使用它。
Rick Mascitti 在 1983 年夏提出 C++ 这个名称，作者采用了它。
`++` 表示从 C 演进；C+ 已用于其他语言且在 C 中语法不完整。

作者提到，有人认为前置递增更符合想表达的意思，因此更喜欢 ++C。
他没有采用 D，因为这门语言延续 C 并保留已有功能，而且当时已有其他 D 候选。
原书还把名称的另一解释指向 Orwell 的《1984》附录。

早期边设计、边写文档、边实现，没有单独的设计委员会。目标是解决程序员遇到的具体问题，让程序更容易写好，而不是照搬当时流行的语言。

| 早期阶段 | 机制及意义 |
|---|---|
| 最初设计 | 参数类型检查与隐式转换；类的 public/private 访问控制；派生；构造与析构。 |
| 1980 年中 | 已用于非实验项目；宏提供初步参数化。 |
| 1980 年末 | 多种编程风格可以一起使用；创建时准备资源、销毁时清理资源，成为资源管理的基础。 |
| 术语变化 | 最初称 new function / delete function，后来改为 constructor / destructor。 |
| 1985 年商业版 | inline、const、重载、引用、虚函数等；虚函数最受争议。 |
| 1980 年代后半 | 模板、异常及多重继承逐步加入。 |

作者当时未见其他语言支持多个可执行一般代码的构造函数。
他认为析构是 C++ 创造的新机制；这里保留这一历史判断。
构造函数准备对象要用的资源，析构函数负责清理；把这两步配对起来，就是后来 RAII 的基础。

系统程序员担心虚函数的间接调用会变慢，部分面向对象程序员则希望所有调用都用虚函数。
作者的主张是：只有必须在运行时选择哪个实现时，才用虚函数。

早期目标有三项：改进 C，让类型隐藏内部细节，以及支持面向对象编程。
这里的数据抽象不只是继承层次，也包括隐藏信息、独立的类和泛型。最初用宏让同一段代码处理不同参数，后来模板和 concepts 才补齐这种做法的不足。

当时模板难以同时做到用法灵活、执行高效、很早就检查类型。作者先选择前两项，后来的类型检查研究最终促成 C++20 concepts。
异常则要能带着错误信息穿过多层函数，把错误交给外层处理，同时在退出各层时调用析构释放资源。

用构造和析构配对管理资源，后来简称 RAII，逐渐成为常用写法。
多重继承当时也有争议，但作者认为模板和异常更重要。后来很多静态类型的面向对象语言都采用了多个抽象接口的继承。

| 库与参与者 | 与语言演进的联系 |
|---|---|
| complex、vector、stack、流 | 与运算符重载一同设计。 |
| Jonathan Shopiro 与作者 | string、list；Shopiro 的实现最早得到广泛使用。 |
| 1980 年任务库 | 作者用协程和调度器编写 Simula 风格的模拟程序，帮助 C++ 在 1980 年代得到使用。 |
| 2011 与 2020 | 线程并发在 2011 标准化，协程在 2020 加入语言。 |
| Andrew Koenig、Alex Stepanov、作者等 | vector、map、list、sort 等模板的设计影响了语言的模板机制。 |
| STL | 源于 Stepanov 与 Musser、Meng Lee 等十余年的泛型研究；成为 C++98 库的关键创新。 |

早期设计参考了以下人员的反馈与意见。

| 提供反馈与意见的人员 |
|---|
| Stu Feldman |
| Alexander Fraser |
| Steve Johnson |
| Brian Kernighan |
| Doug McIlroy |
| Dennis Ritchie |
大量设计讨论发生在同事的黑板前。

作者当时熟悉约 25 种语言，包括 Ada、Algol 68 和 ML。
D&E 和 HOPL 记录了这些语言的影响，但实际应用需要仍是决定设计的主要因素。
下面抛出一个异常，观察局部对象如何在退出函数时自动析构。

示例：[早期发展示例](../examples/19_history_and_compatibility/19_01_02_constructors_destructors_and_exception_cleanup.cpp)。完整模块补充：C++23；不含模块导入：C++11。

```cpp
// 对应《A Tour of C++》第 3 版 §19.1.2（The Early Years）；原书第 257 页。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11；默认按 C++23 验证。

#include <cassert>
import std;

class Resource {
public:
    explicit Resource(int& active) : active_{active} { ++active_; }
    ~Resource() { --active_; } // 异常离开函数时，这个局部对象仍会析构并减计数。
    Resource(const Resource&) = delete;
    Resource& operator=(const Resource&) = delete;
private:
    int& active_;
};
void operation(int& active)
{
    Resource resource{active};
    throw std::runtime_error{"operation failed"};
}
int main()
{
    int active = 0;
    bool caught = false;
    try { operation(active); }
    catch (const std::runtime_error&) { caught = true; }
    assert(caught && active == 0);
    std::cout << "caught=" << std::boolalpha << caught << " active=" << active << '\n';
}
```

实际输出（C++23；最低标准结果一致）：

```text
caught=true active=0
```

运行方式：

```bash
cmake -B build
cmake --build build --target 19_01_02_constructors_destructors_and_exception_cleanup
ctest --test-dir build --output-on-failure -R "^(19_01_02_constructors_destructors_and_exception_cleanup)$"
```

### 19.1.3 ISO C++ 标准（The ISO C++ Standards）

原书第 260—261 页；PDF 第 273—274 页。

到 1987 年，C++ 的使用迅速增长，正式标准化成为必要。
编译器实现者与用户通过文档、邮件和会议保持联系。
Bell Labs 允许向外部人员共享参考手册草稿，其中也包括竞争公司的人员。

来自数十个组织的约百位成员审阅了 ARM。
大家使用同一份参考资料，就较不容易各自发展出互不兼容的语言版本；参与者名单见 ARM。
HP、DEC、IBM 在 AT&T 支持下发起 ANSI X3J16。

| 时间 | 标准化过程 |
|---|---|
| 1989 年 12 月 | ANSI X3J16 首次召集。 |
| 1991 年 6 月 | 纳入 ISO 国际标准化，委员会为 WG21。 |
| 1990—2014 | 作者主持扩展工作组，后来称演进组。 |
| 1995 年 4 月 | 首个公开评审草案。 |
| 1998 | ISO/IEC 14882:1998，以国家票 22–0 批准。 |
| 2003 | 缺陷修订；语言与库基本保持 C++98。 |
| 2009 | C++11 公开评审草案。 |
| 2011 年 8 月 | ISO/IEC 14882:2011，以国家票 21–0 批准。 |

制定 C++11 的严格流程让规则写得更清楚，但也限制了新方案的尝试。
修订间隔很长，部分成员曾误以为 ISO 要求先等一段时间才能开发新功能；正式开发到 2002 年才重新开始。

规范页数增加了，语言部分约多 30%，标准库部分约多 100%。其中一部分只是把已有规则写得更细，不全是新功能。
还有数十亿行旧代码要继续工作，兼容性不能随意打破。

C++11 想让系统程序和库更好写，也让教学和学习更容易。它沿用 C++98 中已经证明好用的写法，并增加大量标准库功能。
Hans Boehm、Brian McKnight 等推动了内存模型和无锁编程支持。

线程库按内存模型规定数据访问关系，接口也检查类型，使同一套并发写法能用于不同系统。
Herb Sutter 后来建议按固定间隔发布。
委员会采用三年周期，最初计划交替小版与大版。

C++14 主要补充 C++11，修补实际使用时发现的不足。作者认为 C++17 本来计划大幅升级，最后只完成中等规模的改进。
concepts、模块和协程因准备不足或设计争议，没有在那一版加入。

C++20 加入模块、concepts、协程和 ranges 等重要功能。原书说它在 2021 年末已广泛可用，但各实现完成的范围仍不同。
这是当时的历史描述，不能当作本地标准库已经支持所有 C++20 功能的保证。

原书记载委员会约有 350 人，疫情前的布拉格会议约有 250 人参会。
该会议以 79–0 通过 C++20，国家批准票为 22–0。
人数和票数均对应当时阶段，不是当前状态。

委员会要避免功能越来越多、某种风格被过度强调，或只为短期方便作决定。小扩展、流行写法和少见特例积累起来，也会让语言更难学、更难用。
相关讨论见 [Wong,2020]；简化使用仍需持续改进。

示例：[ISO C++ 标准示例](../examples/19_history_and_compatibility/19_01_03_portable_thread_results_and_standard_epochs.cpp)。完整模块补充：C++23；不含模块导入：C++20。

```cpp
// 对应《A Tour of C++》第 3 版 §19.1.3（The ISO C++ Standards）；原书第 260 页。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20；默认按 C++23 验证。

#include <cassert>
import std;

int main()
{
    // C++11 的 promise/future 传回结果，C++20 的 jthread 在析构时自动等线程结束。
    std::promise<int> promise;
    auto result = promise.get_future();
    std::jthread worker{[&promise] { promise.set_value(42); }};
    const int value = result.get();
    assert(value == 42);
    std::cout << "portable_result=" << value << '\n';
}
```

实际输出（C++23；最低标准结果一致）：

```text
portable_result=42
```

运行方式：

```bash
cmake -B build
cmake --build build --target 19_01_03_portable_thread_results_and_standard_epochs
ctest --test-dir build --output-on-failure -R "^(19_01_03_portable_thread_results_and_standard_epochs)$"
```

### 19.1.4 标准与风格（Standards and Style）

原书第 261—262 页；PDF 第 274—275 页。

标准说明程序会怎样执行，但不替程序员选择最好读、最容易维护的写法。
选择风格时要看修改是否方便、是否容易出错、运行成本有多高。旧代码也要分步骤调整，不能只换上新语法。

有些代码只把 C++ 当作多了几项功能的 C，或一直沿用 1980 年代的大型继承层次。
另一些代码又大量使用新功能，例如复杂的模板元编程，同样会增加阅读和维护的难度。

2015 年作者与多地成员启动 C++ Core Guidelines。
参与者包括 Microsoft、Red Hat 和 Facebook 等组织人员。
这个项目希望避免类型误用、保证资源被正确释放，也就是实现完整的类型安全和资源安全。

指南说明规则和原因，也提供静态分析工具和小型支持库。原书认为，这些配套能帮助程序员采用语言和工具的改进。
下面用容器保存元素，让对象析构时负责释放，写清谁管理资源。

示例：[标准与风格示例](../examples/19_history_and_compatibility/19_01_04_resource_safe_style_and_container_ownership.cpp)。完整模块补充：C++23；不含模块导入：C++11。

```cpp
// 对应《A Tour of C++》第 3 版 §19.1.4（Standards and Style）；原书第 261 页。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11；默认按 C++23 验证。

#include <cassert>
import std;

int main()
{
    // 标准允许手写 new；能用容器或智能指针时，就让这些对象负责释放。
    std::vector<int> values{1, 2, 3}; // vector 已经负责保存和释放元素，不必再套一个智能指针。
    values.push_back(4);
    const auto copy = values;
    assert(copy.size() == 4 && copy.back() == 4);
    std::cout << "owned_values=" << values.size() << " copied_values=" << copy.size() << '\n';
}
```

实际输出（C++23；最低标准结果一致）：

```text
owned_values=4 copied_values=4
```

运行方式：

```bash
cmake -B build
cmake --build build --target 19_01_04_resource_safe_style_and_container_ownership
ctest --test-dir build --output-on-failure -R "^(19_01_04_resource_safe_style_and_container_ownership)$"
```

### 19.1.5 C++ 的使用（C++ Use）

原书第 262—262 页；PDF 第 275—275 页。

原书估计用户从 1979 年一人增至 1991 年约 40 万人。
最初十余年，用户人数约每 7.5 个月翻倍，后来增长率放缓。
作者估计 2018 年约有 450 万用户，到 2022 年可能又增加约 100 万。

这些是历史估计，不是当前人数统计。
作者认为，2005 年后处理器速度不再按指数增长，因此程序运行效率变得更重要。
C++ 用户增长也没有依靠正式营销或统一组织的用户社区。

C++ 更多用于工业项目，而不只是教学和研究。通信、设备驱动、网络、嵌入式等实际需要推动它发展。
这些领域既要充分使用硬件，又要把大型程序组织清楚。

| 原书列出的行业与应用 |
|---|
| 微电子、Web 应用与基础设施、操作系统、金融、医疗、汽车。 |
| 航空航天、高能物理、生物学、能源生产、机器学习。 |
| 视频游戏、图形、动画、虚拟现实及其他行业。 |

下面只把整数连续放进 vector，再用算法求和。算出 20 不能说明行业里有多少人使用 C++，也不能证明这种写法一定更快。

示例：[C++ 的使用示例](../examples/19_history_and_compatibility/19_01_05_contiguous_data_and_deterministic_processing.cpp)。完整模块补充：C++23；不含模块导入：C++11。

```cpp
// 对应《A Tour of C++》第 3 版 §19.1.5（C++ Use）；原书第 262 页。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11；默认按 C++23 验证。

#include <cassert>
import std;

int main()
{
    // vector 连续保存整数，既能交给算法，也能用 data 读取元素。
    const std::vector<int> samples{2, 4, 6, 8};
    const int total = std::accumulate(samples.begin(), samples.end(), 0);
    assert(total == 20 && samples.data()[2] == 6);
    std::cout << "samples=" << samples.size() << " total=" << total << '\n';
}
```

实际输出（C++23；最低标准结果一致）：

```text
samples=4 total=20
```

运行方式：

```bash
cmake -B build
cmake --build build --target 19_01_05_contiguous_data_and_deterministic_processing
ctest --test-dir build --output-on-failure -R "^(19_01_05_contiguous_data_and_deterministic_processing)$"
```

### 19.1.6 C++ 模型（The C++ Model）

原书第 262—263 页；PDF 第 275—276 页。

C++ 的类型、对象、模板和资源管理要一起使用，不能只看其中一项。标准库提供容器、算法和并发接口，帮助这些功能配合起来。

| 原书八项机制 | 作用 |
|---|---|
| 静态类型系统 | 编译时检查类型，既检查内建类型，也检查自己定义的类型。 |
| 值与引用语义 | 值复制得到独立对象，引用继续使用原对象，不负责释放它。 |
| RAII | 对象构造时准备资源，析构时释放，正常和异常退出都配对清理。 |
| 面向对象编程 | 用虚函数等方式在运行时选择具体实现。 |
| 泛型编程 | 同一个模板可用于不同类型，减少重复编写算法和容器。 |
| 编译期编程 | 在编译时先算结果、检查条件，而不都留到运行时。 |
| 机器与操作系统资源 | 可以直接访问硬件和调用操作系统提供的功能。 |
| 库并发支持 | 通过库接口使用线程和同步，底层可由编译器内建操作实现。 |

下例让 vector 自动释放存储，复制出一份独立容器，再用引用修改原容器。sum 模板只接收整型元素。
concepts 检查类型是否合适，但不会自动检查数值，整数相加仍可能溢出。

示例：[C++ 模型示例](../examples/19_history_and_compatibility/19_01_06_value_reference_raii_and_generic_model.cpp)。完整模块补充：C++23；不含模块导入：C++20。

```cpp
// 对应《A Tour of C++》第 3 版 §19.1.6（The C++ Model）；原书第 262 页。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20；默认按 C++23 验证。

#include <cassert>
import std;

template<std::integral T>
constexpr T sum(const std::vector<T>& values)
{
    T total = 0;
    for (T value : values) total += value;
    return total;
}
int main()
{
    std::vector<int> original{1, 2, 3}; // vector 保存元素，离开作用域时自动释放存储。
    auto copy = original; // 复制得到独立容器，这叫值语义。
    auto& reference = original; // reference 仍指向 original，修改它就是修改原容器。
    reference.push_back(4);
    copy.push_back(10);
    const int first = sum(original);
    const int second = sum(copy);
    assert(first == 10 && second == 16);
    std::cout << "original=" << first << " copy=" << second << '\n';
}
```

实际输出（C++23；最低标准结果一致）：

```text
original=10 copy=16
```

运行方式：

```bash
cmake -B build
cmake --build build --target 19_01_06_value_reference_raii_and_generic_model
ctest --test-dir build --output-on-failure -R "^(19_01_06_value_reference_raii_and_generic_model)$"
```

## 19.2 C++ 特性演进（C++ Feature Evolution）

原书第 263—263 页；PDF 第 276—276 页。

下面按 C++11、14、17、20 列出新增的语言和标准库功能。不要只按清单逐项记语法，要结合已有类型、容器和算法来用。
原书有版本或名称错误的条目，会在表格中写明修正。

示例：[C++ 特性演进示例](../examples/19_history_and_compatibility/19_02_evolving_features_as_composable_styles.cpp)。完整模块补充：C++23；不含模块导入：C++20。

```cpp
// 对应《A Tour of C++》第 3 版 §19.2（C++ Feature Evolution）；原书第 263 页。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20；默认按 C++23 验证。

#include <cassert>
import std;

int main()
{
    // 用 C++11 的初始化和范围 for，配合 C++20 filter，只把偶数加起来。
    const std::vector<int> values{1, 2, 3, 4};
    auto even = values | std::views::filter([](int value) { return value % 2 == 0; });
    int total = 0;
    for (int value : even) total += value;
    assert(total == 6);
    std::cout << "even_sum=" << total << '\n';
}
```

实际输出（C++23；最低标准结果一致）：

```text
even_sum=6
```

运行方式：

```bash
cmake -B build
cmake --build build --target 19_02_evolving_features_as_composable_styles
ctest --test-dir build --output-on-failure -R "^(19_02_evolving_features_as_composable_styles)$"
```

### 19.2.1 C++11 语言特性（C++11 Language Features）

原书第 263—264 页；PDF 第 276—277 页。

C++11 的新功能要与原来的类、模板和库配合使用。C++98→11 的完整变化可看 TC++PL 第四版。
下表仍按原书顺序保留全部 37 项。

| 序号 | 原书内容与必要修正 |
|---|---|
| 1 | 用花括号初始化不同类型的对象；§1.4.2、§5.2.3。 |
| 2 | 让编译器从初始化表达式推导类型：auto；§1.4.2。 |
| 3 | 列表初始化拒绝会丢失数值范围或精度的窄化转换；§1.4.2。 |
| 4 | constexpr 支持更多常量表达式；只有要求常量表达式的上下文才保证在编译时求值；§1.6。 |
| 5 | 范围 for；§1.7。 |
| 6 | 空指针关键字 nullptr；§1.7.1。 |
| 7 | enum class 把枚举项放在类型作用域内，也不自动转成整数；§2.4。 |
| 8 | 编译期断言 static_assert；§4.5.2。 |
| 9 | std::initializer_list 让函数或构造函数接收花括号中的一组同类型值；普通花括号初始化不一定创建 initializer_list；§5.2.3。 |
| 10 | 右值引用支持移动，把资源交给新对象而不一定复制内容；§6.2.2。 |
| 11 | lambda 表达式；§7.3.3。 |
| 12 | 可变参数模板；原书标 §7.4.1，相关展开见 §8.4。 |
| 13 | 类型与模板别名；原书标 §7.4.2，别名见 §7.3.4。 |
| 14 | Unicode 字符支持。 |
| 15 | long long 整数类型。 |
| 16 | 对齐控制：alignas、alignof。 |
| 17 | 以表达式类型声明对象：decltype。 |
| 18 | 原始字符串字面量；§10.4。 |
| 19 | 后置返回类型语法；§3.4.4。 |
| 20 | 属性语法与 [[carries_dependency]]、[[noreturn]]。 |
| 21 | noexcept 说明符写出是否允许异常离开函数；§4.4。 |
| 22 | noexcept 运算符在编译时检查表达式是否可能抛异常。 |
| 23 | C99 相关特性：可选的扩展整数、窄字符串与宽字符串的组合规则、__STDC_HOSTED__、_Pragma、变参宏及空宏参数。 |
| 24 | __func__ 表示当前函数名称字符串。 |
| 25 | inline 命名空间。 |
| 26 | 委托构造函数。 |
| 27 | 类内成员初始化；§6.1.3。 |
| 28 | 用 default 要求默认实现，用 delete 禁止调用相应特殊成员；§6.1.1。 |
| 29 | 显式转换运算符。 |
| 30 | 用户定义字面量；§6.6。 |
| 31 | extern template 显式控制模板实例化。 |
| 32 | 函数模板的默认模板实参。 |
| 33 | 继承构造函数；§12.2.2。 |
| 34 | override 与 final；§5.5。 |
| 35 | 更通用的 SFINAE：模板替换失败时排除候选，不立即把整个程序判为错误。 |
| 36 | 内存模型规定并发读写和线程间可见性；§18.1。 |
| 37 | thread_local 让各线程保存自己的一份变量。 |

示例：[C++11 语言特性示例](../examples/19_history_and_compatibility/19_02_01_cpp11_initialization_lambdas_and_move.cpp)。完整模块补充：C++23；不含模块导入：C++11。

```cpp
// 对应《A Tour of C++》第 3 版 §19.2.1（C++11 Language Features）；原书第 263 页。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11；默认按 C++23 验证。

#include <cassert>
import std;

template<class... Values>
int sum(Values... values)
{
    int total = 0;
    // 先把参数包展开成 initializer_list，再逐个相加；C++11 还没有 C++17 的折叠表达式。
    for (int value : std::initializer_list<int>{values...}) total += value;
    return total;
}
int main()
{
    std::vector<int> values{1, 2, 3};
    auto owner = std::unique_ptr<int>{new int{sum(1, 2, 3)}};
    auto moved = std::move(owner); // move 后由 moved 负责释放这个 int，owner 保证为空。
    auto multiply = [](int value) { return value * 2; };
    static_assert(sizeof(long long) >= sizeof(int), "integer width ordering");
    assert(!owner && *moved == 6 && multiply(values.back()) == 6);
    std::cout << "sum=" << *moved << " doubled=" << multiply(values.back()) << '\n';
}
```

实际输出（C++23；最低标准结果一致）：

```text
sum=6 doubled=6
```

运行方式：

```bash
cmake -B build
cmake --build build --target 19_02_01_cpp11_initialization_lambdas_and_move
ctest --test-dir build --output-on-failure -R "^(19_02_01_cpp11_initialization_lambdas_and_move)$"
```

### 19.2.2 C++14 语言特性（C++14 Language Features）

原书第 264—264 页；PDF 第 277—277 页。

C++14 补充 C++11 的常用写法。初始化捕获可以把 unique_ptr 移进 lambda，让 lambda 负责释放；泛型 lambda 让同一小段操作接受不同类型。
下表保留原书九项，最后一项仍按原书作概括。

| 序号 | 原书内容与必要修正 |
|---|---|
| 1 | 从返回表达式推导函数返回类型；§3.4.3。 |
| 2 | constexpr 函数可包含循环等更多操作；§1.6。 |
| 3 | 变量模板；原书标 §7.4.1，变量模板见 §7.3.1。 |
| 4 | 二进制字面量；§1.4。 |
| 5 | 数字分隔符；§1.4。 |
| 6 | 泛型 lambda；原书标 §7.3.3.1，见 §7.3.3。 |
| 7 | lambda 可以在捕获时初始化成员，包括移入只能移动的对象。 |
| 8 | [[deprecated]] 属性。 |
| 9 | 其他少量扩展。 |

示例：[C++14 语言特性示例](../examples/19_history_and_compatibility/19_02_02_cpp14_generic_lambdas_and_constexpr_loops.cpp)。完整模块补充：C++23；不含模块导入：C++14。

```cpp
// 对应《A Tour of C++》第 3 版 §19.2.2（C++14 Language Features）；原书第 264 页。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++14；默认按 C++23 验证。

#include <cassert>
import std;

template<class T> constexpr T kTwo = T{2};
constexpr int factorial(int value)
{
    int result = 1;
    for (int i = 2; i <= value; ++i) result *= i; // 从 C++14 起，constexpr 函数可以用循环计算。
    return result;
}
int main()
{
    auto owner = std::make_unique<int>(0b1010);
    // 把 unique_ptr 移入 lambda 的 owned 成员，之后由这个 lambda 负责释放整数。
    auto read = [owned = std::move(owner)] { return *owned; };
    auto twice = [](auto value) { return value * kTwo<decltype(value)>; };
    static_assert(factorial(5) == 120, "constexpr loop");
    const int value = twice(read());
    assert(value == 20 && !owner);
    std::cout << "factorial=" << factorial(5) << " twice=" << value << '\n';
}
```

实际输出（C++23；最低标准结果一致）：

```text
factorial=120 twice=20
```

运行方式：

```bash
cmake -B build
cmake --build build --target 19_02_02_cpp14_generic_lambdas_and_constexpr_loops
ctest --test-dir build --output-on-failure -R "^(19_02_02_cpp14_generic_lambdas_and_constexpr_loops)$"
```

### 19.2.3 C++17 语言特性（C++17 Language Features）

原书第 264—265 页；PDF 第 277—278 页。

C++17 改进了返回结果的构造、模板和 if 等写法。
同类型纯右值可以直接创建最终结果，这叫保证的拷贝消除；不能把它理解成所有函数返回都省去移动。
下面保留原书 17 项，并区分 UTF-8 字面量最初加入和后来改进的版本。

| 序号 | 原书内容与必要修正 |
|---|---|
| 1 | 同类型纯右值直接创建最终结果，保证不经拷贝或移动；§6.2.2。 |
| 2 | 动态分配过度对齐类型的对象。 |
| 3 | 更严格的求值顺序；§1.4.1。 |
| 4 | UTF-8 字面量 u8；字符串前缀始于 C++11，C++17 增加 u8 字符字面量。 |
| 5 | 十六进制浮点字面量；§11.6.1。 |
| 6 | 折叠表达式；§8.4.1。 |
| 7 | auto 非类型模板形参；§8.2.5。 |
| 8 | 类模板实参推导；§7.2.3。 |
| 9 | if constexpr；§7.4.3。 |
| 10 | if 等选择语句可先声明并初始化局部变量；§1.8。 |
| 11 | constexpr lambda。 |
| 12 | inline 变量。 |
| 13 | 结构化绑定；§3.4.5。 |
| 14 | [[fallthrough]]、[[nodiscard]]、[[maybe_unused]]。 |
| 15 | std::byte；属于标准库类型，原书列在语言表；§16.7。 |
| 16 | 满足标准条件时，可用底层类型数值直接列表初始化枚举；§2.4。 |
| 17 | 其他少量扩展。 |

示例：[C++17 语言特性示例](../examples/19_history_and_compatibility/19_02_03_cpp17_structured_bindings_and_fold_expressions.cpp)。完整模块补充：C++23；不含模块导入：C++17。

```cpp
// 对应《A Tour of C++》第 3 版 §19.2.3（C++17 Language Features）；原书第 264 页。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++17；默认按 C++23 验证。

#include <cassert>
import std;

template<class... Values>
constexpr auto sum(Values... values) { return (values + ... + 0); }
struct Result {
    Result() = default;
    Result(const Result&) = delete;
    Result(Result&&) = delete;
    int value = 42;
};
Result make_result() { return Result{}; } // C++17 直接创建最终 Result，不要求调用拷贝或移动构造。
int main()
{
    auto [first, second] = std::pair{2, 3};
    Result result = make_result();
    if (const int total = sum(first, second, 4); total == 9) {
        assert(result.value == 42);
        std::cout << "fold_sum=" << total << " direct_result=" << result.value << '\n';
    } else return 1;
}
```

实际输出（C++23；最低标准结果一致）：

```text
fold_sum=9 direct_result=42
```

运行方式：

```bash
cmake -B build
cmake --build build --target 19_02_03_cpp17_structured_bindings_and_fold_expressions
ctest --test-dir build --output-on-failure -R "^(19_02_03_cpp17_structured_bindings_and_fold_expressions)$"
```

### 19.2.4 C++20 语言特性（C++20 Language Features）

原书第 265—265 页；PDF 第 278—278 页。

C++20 的模块帮助拆分程序，concepts 检查模板输入类型，协程保存暂停后的函数状态。
本例检查 concepts、按成员名初始化、比较和编译期初始化；协程的完整可运行例子见 §18.6。

`[*this]` 值捕获实际来自 C++17，原书把它列在此表。
`using enum` 可引入枚举项，既能用于作用域枚举，也能用于普通枚举。
C++20 能在编译时执行更多操作，但并不是任意代码都能提前执行，仍要满足常量表达式的限制。

| 序号 | 原书内容与必要修正 |
|---|---|
| 1 | 模块；§3.2.2。 |
| 2 | concepts；§8.2。 |
| 3 | 协程；§18.6。 |
| 4 | 按成员名指定初始化；限制比 C99 更多，指定顺序必须跟成员声明一致。 |
| 5 | 三路比较 <=>；§6.5.1。 |
| 6 | [*this] 把当前对象复制进 lambda；实际始于 C++17；§7.3.3。 |
| 7 | [[no_unique_address]]、[[likely]]、[[unlikely]]。 |
| 8 | constexpr 中允许更多 new、union、try/catch、dynamic_cast、typeid 操作。 |
| 9 | consteval 要求相应函数调用在编译时求值；§1.6。 |
| 10 | constinit 保证静态初始化，变量仍可以修改；§1.6。 |
| 11 | using enum 让枚举项名字可直接使用；原书称 scoped enums，也可用于普通枚举；§2.4。 |
| 12 | 其他少量扩展。 |

示例：[C++20 语言特性示例](../examples/19_history_and_compatibility/19_02_04_cpp20_concepts_designated_initializers_and_comparison.cpp)。完整模块补充：C++23；不含模块导入：C++20。

```cpp
// 对应《A Tour of C++》第 3 版 §19.2.4（C++20 Language Features）；原书第 265 页。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20；默认按 C++23 验证。

#include <cassert>
import std;

struct Point {
    int x;
    int y;
    auto operator<=>(const Point&) const = default; // 先比较声明在前的 x，再比较 y。
};
template<std::integral T>
constexpr T twice(T value) { return value * 2; }
consteval int extent() { return 4; }
constinit int count = extent(); // 保证静态初始化，但 count 在运行时仍可修改。
int main()
{
    Point first{.x = 1, .y = 2};
    Point second{.x = 1, .y = 3};
    const int result = twice(count);
    assert(first < second && result == 8);
    std::cout << "ordered=" << std::boolalpha << (first < second) << " twice=" << result << '\n';
}
```

实际输出（C++23；最低标准结果一致）：

```text
ordered=true twice=8
```

运行方式：

```bash
cmake -B build
cmake --build build --target 19_02_04_cpp20_concepts_designated_initializers_and_comparison
ctest --test-dir build --output-on-failure -R "^(19_02_04_cpp20_concepts_designated_initializers_and_comparison)$"
```

### 19.2.5 C++11 标准库组件（C++11 Standard-Library Components）

原书第 265—266 页；PDF 第 278—279 页。

C++11 既增加了新库，也给已有类型增加接口，例如加入正则库，并让容器支持移动构造和 emplace。
下表保留原书 28 项组件，并将 `packaged_thread` 修正为 `packaged_task`。

| 序号 | 原书内容与必要修正 |
|---|---|
| 1 | 容器的 initializer_list 构造函数；§5.2.3。 |
| 2 | 容器可以移动，把管理资源的责任交给目标对象；§6.2.2、§13.2。 |
| 3 | 单向链表 forward_list；§12.3。 |
| 4 | unordered_map、unordered_multimap、unordered_set、unordered_multiset；§12.6、§12.8。 |
| 5 | unique_ptr、shared_ptr、weak_ptr；§15.2.1。 |
| 6 | thread、互斥量、锁和条件变量；§18.2—18.4。 |
| 7 | 安排任务并等待结果：packaged_task、future、promise、async；原书误写 packaged_thread；§18.5。 |
| 8 | tuple；§15.3.4。 |
| 9 | 正则表达式 regex；§10.4。 |
| 10 | 随机数引擎与分布；§17.5。 |
| 11 | int16_t、uint32_t、int_fast64_t 等整数名称；是否提供精确宽度类型取决于实现；§17.8。 |
| 12 | 固定大小连续容器 array；§15.3。 |
| 13 | 保存异常对象，之后在另一个位置重新抛出；§18.5.1。 |
| 14 | 基于错误码的 system_error。 |
| 15 | 容器 emplace 操作；§12.8。 |
| 16 | 更多库函数可以参加编译时求值。 |
| 17 | 更多库函数用 noexcept 写清是否允许抛异常。 |
| 18 | function 保存可调用对象，bind 绑定调用所需的参数；§16.3。 |
| 19 | 字符串到数值的转换。 |
| 20 | 作用域分配器 scoped allocators。 |
| 21 | is_integral、is_base_of 等类型特征；§16.4.1。 |
| 22 | 时长 duration 与时点 time_point；§16.2.1。 |
| 23 | 编译期有理数运算 ratio。 |
| 24 | quick_exit 退出进程；§16.8。 |
| 25 | move、copy_if、is_sorted 等新增算法；第 13 章。 |
| 26 | 垃圾收集接口；原书称 later deprecated；实际 C++23 直接移除，未先弃用；§19.2.9。 |
| 27 | 低层并发原子操作；§18.3.2。 |
| 28 | 其他少量扩展。 |

WG21 [P2186R2](https://www.open-std.org/jtc1/sc22/wg21/docs/papers/2021/p2186r2.html) 明确采用直接移除，而非先弃用。
“later deprecated”仍作为原书原话保留，但标准实际采用直接移除，不能把作者这句话当作标准状态。

示例：[C++11 标准库组件示例](../examples/19_history_and_compatibility/19_02_05_cpp11_library_ownership_tuples_and_hashing.cpp)。完整模块补充：C++23；不含模块导入：C++11。

```cpp
// 对应《A Tour of C++》第 3 版 §19.2.5（C++11 Standard-Library Components）；原书第 265 页。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11；默认按 C++23 验证。

#include <cassert>
import std;

int main()
{
    auto owner = std::make_shared<std::array<int, 3>>(std::array<int, 3>{{1, 2, 3}});
    std::weak_ptr<std::array<int, 3>> observer = owner;
    std::unordered_map<int, int> values;
    values.emplace(1, owner->back());
    auto result = std::make_tuple(values.at(1), owner->size());
    assert(std::get<0>(result) == 3 && std::get<1>(result) == 3);
    owner.reset(); // weak_ptr 不阻止对象销毁。
    assert(observer.expired());
    std::cout << "value=" << std::get<0>(result) << " size=" << std::get<1>(result)
              << " expired=" << std::boolalpha << observer.expired() << '\n';
}
```

实际输出（C++23；最低标准结果一致）：

```text
value=3 size=3 expired=true
```

运行方式：

```bash
cmake -B build
cmake --build build --target 19_02_05_cpp11_library_ownership_tuples_and_hashing
ctest --test-dir build --output-on-failure -R "^(19_02_05_cpp11_library_ownership_tuples_and_hashing)$"
```

### 19.2.6 C++14 标准库组件（C++14 Standard-Library Components）

原书第 266—266 页；PDF 第 279—279 页。

C++14 主要补充已有标准库。tuple 中某类型只出现一次时，可以按类型取出元素；map 等容器也能用另一种可比较的键类型查找，这叫异构查找。
下表保留原书五项，并区分两种共享互斥量各从哪个版本加入。

| 序号 | 原书内容与必要修正 |
|---|---|
| 1 | shared_lock 与 shared_timed_mutex 始于 C++14；原书列 shared_mutex，实际始于 C++17；§18.3。 |
| 2 | 标准库用户定义字面量；§6.6。 |
| 3 | 某类型只出现一次时，按这个类型取出 tuple 元素；§15.3.4。 |
| 4 | 关联容器可以用另一种可比较的键类型查找，不必先创建同类型键。 |
| 5 | 其他少量扩展。 |

示例：[C++14 标准库组件示例](../examples/19_history_and_compatibility/19_02_06_cpp14_typed_tuple_and_heterogeneous_lookup.cpp)。完整模块补充：C++23；不含模块导入：C++14。

```cpp
// 对应《A Tour of C++》第 3 版 §19.2.6（C++14 Standard-Library Components）；原书第 266 页。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++14；默认按 C++23 验证。

#include <cassert>
import std;

int main()
{
    const std::tuple<int, std::string> value{42, "answer"};
    std::map<std::string, int, std::less<>> table{{"answer", 42}};
    // less<> 让 string 键能与字符串字面量比较，find 不必先创建 string；这叫异构查找。
    const auto found = table.find("answer");
    std::shared_timed_mutex mutex; // shared_timed_mutex 从 C++14 提供，shared_mutex 则从 C++17 才提供。
    std::shared_lock<std::shared_timed_mutex> lock{mutex};
    assert(found != table.end() && found->second == std::get<int>(value));
    std::cout << std::get<std::string>(value) << '=' << found->second << '\n';
}
```

实际输出（C++23；最低标准结果一致）：

```text
answer=42
```

运行方式：

```bash
cmake -B build
cmake --build build --target 19_02_06_cpp14_typed_tuple_and_heterogeneous_lookup
ctest --test-dir build --output-on-failure -R "^(19_02_06_cpp14_typed_tuple_and_heterogeneous_lookup)$"
```

### 19.2.7 C++17 标准库组件（C++17 Standard-Library Components）

原书第 266—266 页；PDF 第 279—279 页。

C++17 增加文件系统、并行算法，以及保存不同形式结果的类型。
本例用 `string_view` 读取原文本，用 `from_chars` 解析，再用 `optional` 说明是否成功、用 `variant` 保存 int 结果。
原书十二项都保留在下表。

| 序号 | 原书内容与必要修正 |
|---|---|
| 1 | 文件系统；§11.9。 |
| 2 | 并行算法；§13.6、§17.3.1。 |
| 3 | 数学特殊函数；§17.2。 |
| 4 | string_view；§10.3。 |
| 5 | any；§15.4.3。 |
| 6 | variant；§15.4.1。 |
| 7 | optional；§15.4.2。 |
| 8 | std::invoke 用统一写法调用函数、函数对象或成员指针。 |
| 9 | 用 to_chars 把数值写成字符，用 from_chars 从字符解析数值。 |
| 10 | 多态分配器；§12.7。 |
| 11 | scoped_lock；§18.3。 |
| 12 | 其他少量扩展。 |

示例：[C++17 标准库组件示例](../examples/19_history_and_compatibility/19_02_07_cpp17_optional_variant_and_character_conversion.cpp)。完整模块补充：C++23；不含模块导入：C++17。

```cpp
// 对应《A Tour of C++》第 3 版 §19.2.7（C++17 Standard-Library Components）；原书第 266 页。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++17；默认按 C++23 验证。

#include <cassert>
import std;

std::optional<int> parse(std::string_view text)
{
    int value = 0;
    const auto [end, error] = std::from_chars(text.data(), text.data() + text.size(), value);
    if (error != std::errc{} || end != text.data() + text.size()) return std::nullopt;
    return value;
}
int main()
{
    auto value = parse("42");
    const auto invalid = parse("42x");
    if (!value) return 1; // 先确认 optional 有值，才能读取 *value。
    std::variant<int, std::string_view> result{*value};
    assert(value && *value == 42 && !invalid && std::get<int>(result) == 42);
    std::cout << "parsed=" << std::get<int>(result) << " invalid=" << std::boolalpha
              << invalid.has_value() << '\n';
}
```

实际输出（C++23；最低标准结果一致）：

```text
parsed=42 invalid=false
```

运行方式：

```bash
cmake -B build
cmake --build build --target 19_02_07_cpp17_optional_variant_and_character_conversion
ctest --test-dir build --output-on-failure -R "^(19_02_07_cpp17_optional_variant_and_character_conversion)$"
```

### 19.2.8 C++20 标准库组件（C++20 Standard-Library Components）

原书第 266—267 页；PDF 第 279—280 页。

C++20 增加 ranges、格式化、日期和线程等待等库功能。
本例用 span 访问原元素，jthread 修改元素，latch 等修改完成，再用 views 筛选、用 format 输出。
下表仍保留原书 14 项；能否使用，要检查实际标准库是否实现。

`latch` 让线程等计数减到零，一次完成后不再重置；`barrier` 可以让多个线程在一轮轮阶段结束时集合，再进入下一轮。
特性测试宏从 C++20 成为标准，部分实现此前也有类似宏。选择 C++20 模式，不保证库已经提供数学常量或新增原子操作。

| 序号 | 原书内容与必要修正 |
|---|---|
| 1 | ranges、views 与管线；§14.1。 |
| 2 | 类 printf 的格式化：format、vformat；类型检查规则不同于 printf；§11.6.2。 |
| 3 | 日历与时区；§16.2.2、§16.2.3。 |
| 4 | span 保存连续元素的地址和长度，不负责释放数组；§15.2.2。 |
| 5 | source_location；§16.5。 |
| 6 | 数学常量，如 pi、ln10；原书误写 ln10e，标准名称为 ln10；§17.9。 |
| 7 | 多项原子操作扩展；§18.3.2。 |
| 8 | latch 等一次计数归零，barrier 让多个线程在重复阶段中集合。 |
| 9 | 标准化特性测试宏。 |
| 10 | bit_cast；§16.7。 |
| 11 | 位操作；§16.7。 |
| 12 | 更多库函数可以在编译时调用。 |
| 13 | 标准库广泛使用 <=>。 |
| 14 | 其他多项小扩展。 |

示例：[C++20 标准库组件示例](../examples/19_history_and_compatibility/19_02_08_cpp20_ranges_span_latch_and_format.cpp)。完整模块补充：C++23；不含模块导入：C++20。

```cpp
// 对应《A Tour of C++》第 3 版 §19.2.8（C++20 Standard-Library Components）；原书第 266 页。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20；默认按 C++23 验证。

#include <cassert>
import std;

int main()
{
    std::vector<int> values{1, 2, 3, 4};
    std::span<int> view{values}; // span 只使用 values 的已有元素，不负责释放容器。
    std::latch finished{1};
    std::jthread worker{[&] {
        for (int& value : view) value *= 2;
        finished.count_down(); // 计数减到零后，wait 返回的线程能看到前面的元素修改。
    }};
    finished.wait();
    int total = 0;
    for (int value : view | std::views::filter([](int value) { return value > 4; })) total += value;
    assert(total == 14);
    std::cout << std::format("filtered_sum={} size={}\n", total, view.size());
}
```

实际输出（C++23；最低标准结果一致）：

```text
filtered_sum=14 size=4
```

运行方式：

```bash
cmake -B build
cmake --build build --target 19_02_08_cpp20_ranges_span_latch_and_format
ctest --test-dir build --output-on-failure -R "^(19_02_08_cpp20_ranges_span_latch_and_format)$"
```

### 19.2.9 移除与弃用的特性（Removed and Deprecated Features）

原书第 267—268 页；PDF 第 280—281 页。

标准通常先把旧功能标为弃用（deprecated）：建议不要再用，但它仍属于该版本标准。经过多年兼容期后，才可能移除。
移除后，有些厂商仍会为了旧代码把它作为扩展保留。

原书列表既有 C++20 已发生的变化，也有当时计划放进 C++23 的变化。
下表保留全部 16 项，说明实际版本和可以改用什么。C++20 标准附录 D 列出弃用项，附录 C 说明兼容差异。

只有在自己声明析构函数等特定条件下，编译器隐式生成复制操作的做法才被弃用；不是说有析构函数的类都不能复制。
本例直接删除 Resource 的复制操作，明确不允许它被复制。

| 序号 | 原书内容与必要修正 |
|---|---|
| 1 | void f() throw(X,Y) 这样的动态异常列表从 C++17 移除；用 noexcept 写出是否允许异常离开函数。 |
| 2 | unexpected_handler、set_unexpected、get_unexpected、unexpected：C++17 移除。 |
| 3 | 三字符组 trigraphs：C++17 移除。 |
| 4 | auto_ptr：C++17 移除；改用 unique_ptr。 |
| 5 | register 存储说明符：C++17 移除；关键字仍保留。 |
| 6 | 对 bool 执行 ++：C++17 移除。 |
| 7 | C++98 的 export 模板机制：C++11 移除；C++20 export 用于模块。 |
| 8 | 自己声明析构函数后，依赖隐式复制操作的特定做法从 C++11 起弃用；写清是否允许复制和移动。 |
| 9 | 字符串字面量转 char*：C++11 移除；用 const char* 或 auto。 |
| 10 | 部分旧函数对象与绑定适配器：分批移除；改用 lambda 与 function。 |
| 11 | 不同枚举或枚举与浮点数比较：C++20 起弃用；对应通常算术转换在 C++26 进一步收紧。 |
| 12 | 两个数组直接比较：C++20 起弃用；使用显式范围算法。 |
| 13 | 下标中的未加括号逗号表达式：C++20 弃用，C++23 改为多参数 operator[] 语法。 |
| 14 | [=] 自动捕获 this 指针从 C++20 起弃用；原书写 *this，但指针捕获不等于复制对象；可明确写 [=,this]。 |
| 15 | 垃圾收集支持接口：C++11 加入，C++23 移除；原书按计划提前写为 Removed。 |
| 16 | strstream：原书及 C++20 为弃用；C++23 spanstream 可作固定缓冲替代，实际支持需检查。 |

从 C++23 起，内建数组下标中不能直接写未加括号的逗号表达式。想把逗号表达式的结果当作一个下标，要写 `a[(i,j)]`。
多个参数的下标要由自己的类型定义 `operator[]`，不能因此把普通内建数组当成多维访问接口。

`strstream` 的替代 `spanstream` 始于 C++23。
本地标准库还没有提供 spanstream，支持条件见第 11 章。
本节只运行当前可用的替代写法，没有运行 spanstream。

示例：[移除与弃用的特性示例](../examples/19_history_and_compatibility/19_02_09_modern_replacements_for_removed_facilities.cpp)。完整模块补充：C++23；不含模块导入：C++17。

```cpp
// 对应《A Tour of C++》第 3 版 §19.2.9（Removed and Deprecated Features）；原书第 267 页。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++17；默认按 C++23 验证。

#include <cassert>
import std;

class Resource {
public:
    explicit Resource(int value) : value_{value} {}
    ~Resource() = default;
    Resource(const Resource&) = delete;
    Resource& operator=(const Resource&) = delete;
    int value() const noexcept { return value_; }
private:
    int value_;
};
int main()
{
    auto owner = std::make_unique<Resource>(42); // 用 unique_ptr 代替 auto_ptr，由 owner 负责释放 Resource。
    const std::string text = "answer"; // 用 string 保存文本，不把只读字面量当成可写 char*。
    auto add = [offset = 1](int value) { return value + offset; }; // lambda 保存 offset，代替旧式绑定适配器。
    const int result = std::invoke(add, owner->value());
    assert(result == 43 && text == "answer");
    std::cout << text << '=' << result << '\n';
}
```

实际输出（C++23；最低标准结果一致）：

```text
answer=43
```

运行方式：

```bash
cmake -B build
cmake --build build --target 19_02_09_modern_replacements_for_removed_facilities
ctest --test-dir build --output-on-failure -R "^(19_02_09_modern_replacements_for_removed_facilities)$"
```

编译错误示例（已用 C++23 验证拒绝编译）：

```cpp
// 编译错误：C++17 起不再允许用 throw(int) 这样的列表声明函数可能抛出的异常。
void operation() throw(int);
int main() {}
```

## 19.3 C/C++ 兼容性（C/C++ Compatibility）

原书第 268—268 页；PDF 第 281—281 页。

原书说，除少数例外，C++ 大致覆盖 C11。更准确的说法是：许多写法两者都支持，但不是所有 C11 程序都能按 C++ 编译。
C++ 的类型检查更严格，两种语言后来的规则变化也会造成差异。

作者认为，写得好的 C 代码通常也能按 C++ 编译，并指出 K&R 第二版的例子使用两者共同支持的写法。
这不能保证任意 C 程序直接换成 C++ 编译器就能通过。

编译器会发现一部分语法和类型不匹配，但不能找出所有运行时错误，也不能自动证明两种语言生成的代码能按同一 ABI 调用。
C11/C++20 的差异列表见 C++20 标准附录 C。

示例：[C/C++ 兼容性示例](../examples/19_history_and_compatibility/19_03_common_subset_and_cpp_type_checking.cpp)。完整模块补充：C++23；不含模块导入：C++11。

```cpp
// 对应《A Tour of C++》第 3 版 §19.3（C/C++ Compatibility）；原书第 268 页。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11；默认按 C++23 验证。

#include <cassert>
import std;

// 指针、元素数量和 int 返回值这套参数写法，C 与 C++ 都支持。
int sum_values(const int* values, int count)
{
    int total = 0;
    for (int i = 0; i < count; ++i) total += values[i];
    return total;
}
int main()
{
    const int values[]{1, 2, 3};
    const int total = sum_values(values, 3);
    assert(total == 6);
    // 按 <cstdio> 的规则使用 std::printf，不假定同时还有全局 ::printf。
    std::printf("common_sum=%d\n", total);
}
```

实际输出（C++23；最低标准结果一致）：

```text
common_sum=6
```

运行方式：

```bash
cmake -B build
cmake --build build --target 19_03_common_subset_and_cpp_type_checking
ctest --test-dir build --output-on-failure -R "^(19_03_common_subset_and_cpp_type_checking)$"
```

### 19.3.1 C 与 C++ 是兄弟语言（C and C++ Are Siblings）

原书第 268—269 页；PDF 第 281—282 页。

Classic C 在 K&R C 的基础上增加了枚举和结构体赋值。
作者借用 Dennis Ritchie 终端上的标签作为这个名称。
ISO C 与 ISO C++ 是它的两条主要后继路线。

C 和 C++ 后来各自发展，都没有完全保持 Classic C 的所有规则。这会影响共用代码、互相调用库和编写工具。
不兼容不全是 C++ 改了旧规则，也可能是 C 后来选择了与 C++ 不同的新规则。

原书举了指针与 `void*` 转换、全局 const 的链接和 inline 等差异，其中不全是 C++ 修改旧 C 规则造成的。
图中没有列 C++03 和 C17，因为它们主要修正缺陷。

| 原书族谱节点 | 主要继承或借用关系 |
|---|---|
| 1967 Simula | C with Classes 借用了它的类和程序组织机制。 |
| BCPL → B | 早期底层语言路线，影响 C。 |
| 1978 K&R C → Classic C | 增加枚举及结构体赋值。 |
| Classic C → 1980 C with Classes → 1985 Early C++ | 保留 C 核心，并加入类等机制。 |
| Early C++ → 1989 ARM → 1998 C++98 | 形成早期语言及首次 ISO 标准。 |
| C++98 → C++11 → C++14 → C++17 → C++20 | C++ 标准连续演进。 |
| Classic C → C89 → C99 → C11 | C 独立沿 ISO 标准路线演进。 |

原图实线表示大量继承，虚线表示主要借用，点线表示小项借用。
图中 C 与 C++ 两条路线间也保留相互借用的关系。
下面仍使用结构体，但其中保存 C++ string；复制结构体时会复制字符串文本。

下表逐项保留原图中跨路线借用的关系。

| 来源 → 去向 | 原图线型 |
|---|---|
| Simula → C with Classes | 虚线：主要机制。 |
| BCPL → C with Classes | 点线：小项机制。 |
| C with Classes → C89 | 虚线：主要机制。 |
| C89 → ARM C++ | 点线：小项机制。 |
| C89 → C++98 | 点线：小项机制。 |
| ARM C++ → C99 | 点线：小项机制。 |
| C++98 → C11 | 点线：小项机制。 |
| C99 → C++11 | 点线：小项机制。 |
| C++11 → C11 | 虚线：主要机制。 |
| C11 → C++20 | 点线：小项机制。 |

示例：[C 与 C++ 是兄弟语言示例](../examples/19_history_and_compatibility/19_03_01_classic_c_heritage_and_cpp_value_objects.cpp)。完整模块补充：C++23；不含模块导入：C++11。

```cpp
// 对应《A Tour of C++》第 3 版 §19.3.1（C and C++ Are Siblings）；原书第 268 页。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11；默认按 C++23 验证。

#include <cassert>
import std;

struct Record {
    int id;
    std::string name; // 复制这个结构体时，也调用 string 的复制操作，得到独立文本。
};
int main()
{
    Record original{1, "first"};
    Record copy = original;
    copy.name = "second";
    assert(original.name == "first" && copy.name == "second");
    std::cout << original.id << ':' << original.name << ' ' << copy.id << ':' << copy.name << '\n';
}
```

实际输出（C++23；最低标准结果一致）：

```text
1:first 1:second
```

运行方式：

```bash
cmake -B build
cmake --build build --target 19_03_01_classic_c_heritage_and_cpp_value_objects
ctest --test-dir build --output-on-failure -R "^(19_03_01_classic_c_heritage_and_cpp_value_objects)$"
```

### 19.3.2 兼容问题（Compatibility Problems）

原书第 269—269 页；PDF 第 282—282 页。

一些很小的规则差异，也可能让 C 程序无法按 C++ 编译。必要时可以继续用 C 编译旧代码，再通过 C 链接的函数调用它。
逐行改到能编译，只解决了语法和类型问题，不会自动改善整个程序的设计。

| 原书列出的主要问题 | 处理方向 |
|---|---|
| 设计与风格不合适 | 重新写清谁释放资源、怎样保存数据和怎样处理错误。 |
| `void*` 隐式转为 `T*` | 保留 C 接口时明确写出转换，或改成直接创建已知类型的对象。 |
| C++ 关键字作为标识符 | 重命名 class、private 等变量。 |
| C/C++ 链接约定不同 | 声明和定义都用一致的 `extern "C"`，让两边按同一语言链接调用。 |

示例：[兼容问题示例](../examples/19_history_and_compatibility/19_03_02_keyword_renaming_and_typed_c_boundary.cpp)。完整模块补充：C++23；不含模块导入：C++11。

```cpp
// 对应《A Tour of C++》第 3 版 §19.3.2（Compatibility Problems）；原书第 269 页。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11；默认按 C++23 验证。

#include <cassert>
import std;

// class 和 private 在 C++ 中是关键字；C 代码若用它们当名字，迁移时要改名。
struct LegacyRecord { int class_id; int private_value; };
extern "C" int legacy_sum(const int* values, int count)
{
    int total = 0;
    for (int i = 0; i < count; ++i) total += values[i];
    return total;
}
int main()
{
    const LegacyRecord record{1, 42};
    const int values[]{record.class_id, record.private_value};
    const int result = legacy_sum(values, 2);
    assert(result == 43);
    std::cout << "legacy_sum=" << result << '\n';
}
```

实际输出（C++23；最低标准结果一致）：

```text
legacy_sum=43
```

运行方式：

```bash
cmake -B build
cmake --build build --target 19_03_02_keyword_renaming_and_typed_c_boundary
ctest --test-dir build --output-on-failure -R "^(19_03_02_keyword_renaming_and_typed_c_boundary)$"
```

编译错误示例（已用 C++23 验证拒绝编译）：

```cpp
// 编译错误：class 已被 C++ 用作关键字，不能再拿它当变量名。
int main()
{
    int class = 1;
    return class;
}
```

#### 19.3.2.1 风格问题（Style Problems）

原书第 269—270 页；PDF 第 282—283 页。

C 风格常用指针、数组和宏，谁释放资源、谁处理错误也常靠人工约定。换成 C++ 编译器可以多检查一些类型错误，但原来的泄漏和越界问题仍可能存在。
要减少这些问题，还要调整资源管理和数据存储的写法。

下表保留原书 13 条迁移建议。
`span` 同时传地址和长度，但 C++20/23 的 `operator[]` 不会自动检查下标。
它让调用者容易传对范围，使用者仍要保证下标在范围内。

| 序号 | 原书内容与必要修正 |
|---|---|
| 1 | 不要只给 C 代码加几项 C++ 语法；要减少错误并方便维护，还需调整资源管理和数据存储。 |
| 2 | 先看标准库是否已有合适写法；复制 string 用赋值，不用手写 strcpy。 |
| 3 | 宏常量用 const、constexpr、enum/enum class；内联计算用 constexpr、consteval、inline；泛型用模板；隔离名称用命名空间。 |
| 4 | 需要时才声明变量，并立即初始化；for 初始化式和条件也可声明变量。 |
| 5 | 优先让容器或智能指针负责释放；需要扩容时用 vector，不把 malloc/free 机械换成手写 new/delete。 |
| 6 | 除底层实现等需要外，少用 void*、union 和 cast；编译器较难检查真实类型，也可能影响性能。 |
| 7 | 确实需要转换时，选 static_cast 等具名转换，让代码写清做哪一种转换。 |
| 8 | 优先 string、array、vector，少自己管理内建数组和 C 字符串，不重复编写标准库已有功能。 |
| 9 | 除内存管理等底层实现外，少手动加减指针来管理元素位置。 |
| 10 | 用 span 一起传连续元素的地址和数量；读取时仍要检查下标没有越界。 |
| 11 | 简单遍历用范围 for，让循环自动推进，少手写下标和终止条件。 |
| 12 | 用 nullptr，而非 0 或 NULL。 |
| 13 | 不要未经测量就认为避开类、模板、异常的 C 风格更快；标准库方案也可能更快。 |

示例：[风格问题示例](../examples/19_history_and_compatibility/19_03_02_01_containers_spans_and_named_conversions.cpp)。完整模块补充：C++23；不含模块导入：C++20。

```cpp
// 对应《A Tour of C++》第 3 版 §19.3.2.1（Style Problems）；原书第 269 页。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20；默认按 C++23 验证。

#include <cassert>
import std;

constexpr int kScale = 2; // kScale 是有类型、有作用域的常量，不是靠宏替换文本。
int sum(std::span<const int> values)
{
    int total = 0;
    for (int value : values) total += value;
    return total;
}
int main()
{
    std::vector<int> values;
    values.reserve(3); // reserve 只预留空间；push_back 才真正增加元素。
    for (int value : {1, 2, 3}) values.push_back(value * kScale);
    std::string name = "original";
    std::string copy = name; // 复制初始化创建一份独立文本，不用 strcpy，也不用自己计算缓冲区容量。
    copy += " copy";
    const int total = sum(values);
    const auto size = static_cast<int>(values.size()); // 本例只有三个元素，大小没有超出 int 范围，所以可以转换。
    assert(total == 12 && size == 3 && name == "original" && copy == "original copy");
    std::cout << copy << " size=" << size << " sum=" << total << '\n';
}
```

实际输出（C++23；最低标准结果一致）：

```text
original copy size=3 sum=12
```

运行方式：

```bash
cmake -B build
cmake --build build --target 19_03_02_01_containers_spans_and_named_conversions
ctest --test-dir build --output-on-failure -R "^(19_03_02_01_containers_spans_and_named_conversions)$"
```

#### 19.3.2.2 void* 转换（void∗）

原书第 270—271 页；PDF 第 283—284 页。

**原书 C 分配入口（第 270—271 页）：**n 是数组元素数量，先保留原语法。

```cpp
// 编译错误：malloc 返回 void*，C++ 不会自动把它转成 int*。
void f(int n)
{
    int* p = malloc(n * sizeof(int));
}
```

C 允许这样把 malloc 结果赋给 int*，但计算分配大小时不能溢出，还要处理分配失败，最后用 free 释放。
加上 static_cast 只让转换写出来，不会自动解决这些问题，也不会帮你创建任意对象或决定谁释放。
下方把一个真实 int 的指针转过去再转回来，并让 unique_ptr 用 free 释放 C 分配的存储。

C 会自动把 `void*` 转成对象指针，C++ 则要明确写出转换，所以一些把 `malloc` 结果直接赋给 `int*` 的旧代码会编译失败。
写 C++ 时，优先直接创建已知类型的对象，让智能指针或容器负责释放。

`void*` 不记录对象是什么类型，static_cast 也不会检查实际指向的对象。
一个 char 的地址转成 `int*`，并不让那里出现 int；写入可能违反类型、对齐和空间大小要求。
不能执行这种危险代码，再用某次输出证明它合法。

原书建议两种语言都明确转换 `malloc` 结果，方便同一份代码在 C 和 C++ 中使用；C 本身并不要求这次 cast。
无论哪种写法，都要处理分配失败，malloc 的存储用 free 释放，new 的对象用相应 delete 释放。

下例把真实 `int` 的地址转成 void* 再转回 int*；另外让 unique_ptr 在析构时自动释放 malloc 的存储，这仍采用 RAII。
没有把其他类型冒充 int，也没有执行原书的危险写入。

示例：[void* 转换示例](../examples/19_history_and_compatibility/19_03_02_02_void_pointer_round_trip_and_typed_ownership.cpp)。完整模块补充：C++23；不含模块导入：C++20。

```cpp
// 对应《A Tour of C++》第 3 版 §19.3.2.2（void∗）；原书第 270 页。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20；默认按 C++23 验证。

#include <cassert>
import std;

int main()
{
    int value = 42;
    void* erased = &value;
    // erased 原来指向仍存在的 int，所以转回 int* 后才能读取它。
    int* restored = static_cast<int*>(erased);
    auto owned = std::unique_ptr<int>{new int{*restored}};
    // 这里保留 C 接口的 malloc 分配方式；后面给 unique_ptr 设置 free，按原分配方式释放。
    auto raw = static_cast<int*>(std::malloc(sizeof(int)));
    if (!raw) return 1;
    std::unique_ptr<int, decltype(&std::free)> legacy{raw, &std::free};
    *legacy = 7;
    assert(restored == &value && *owned == 42 && *legacy == 7);
    std::cout << "restored=" << *restored << " owned=" << *owned << " legacy=" << *legacy << '\n';
}
```

实际输出（C++23；最低标准结果一致）：

```text
restored=42 owned=42 legacy=7
```

运行方式：

```bash
cmake -B build
cmake --build build --target 19_03_02_02_void_pointer_round_trip_and_typed_ownership
ctest --test-dir build --output-on-failure -R "^(19_03_02_02_void_pointer_round_trip_and_typed_ownership)$"
```

编译错误示例（已用 C++23 验证拒绝编译）：

```cpp
// 编译错误：C++ 不会自动把 erased 的 void* 转成 int*。
int main()
{
    int value = 42;
    void* erased = &value;
    int* pointer = erased;
    return *pointer;
}
```

原书危险转换的性质如下；未运行此片段。

```cpp
// 未定义行为：这里只有 char 对象，不能当成 int 写入；地址还可能不满足 int 的对齐和所需空间。
char character = 0;
void* erased = &character;
int* pointer = static_cast<int*>(erased);
*pointer = 666;
```

#### 19.3.2.3 语言链接（Linkage）

原书第 271—271 页；PDF 第 284—284 页。

C 和 C++ 生成的函数可能按不同链接约定调用。C++ 又允许同名重载，因此需要区分参数类型。
`extern "C"` 让声明和定义明确使用 C 语言链接。

它可以让 C++ 调用 C 函数，也可以让自己定义的函数供 C 调用。C 链接的同名函数不能靠重载区分参数列表。
不过指定 C 链接不关闭 C++ 类型检查，调用时仍要满足声明中的参数类型。

原书以 `extern "C" double sqrt(double);` 示意。
使用标准函数时，应包含对应的标准头文件，不要手工重新声明函数。
此处使用自行定义的 `add_values`，避免依赖标准库的额外声明。

本例只在一个源文件中演示 C 链接。实际混合项目要分别编译 C 和 C++，还要匹配平台 ABI。
共用头文件通常用 `#ifdef __cplusplus` 包住链接声明，让 C++ 编译器看到 extern C，而 C 编译器不看到这段语法。

示例：[语言链接示例](../examples/19_history_and_compatibility/19_03_02_03_c_linkage_and_cpp_argument_checking.cpp)。完整模块补充：C++23；不含模块导入：C++11。

```cpp
// 对应《A Tour of C++》第 3 版 §19.3.2.3（Linkage）；原书第 271 页。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11；默认按 C++23 验证。

#include <cassert>
import std;

extern "C" int add_values(int first, int second);
extern "C" int add_values(int first, int second) { return first + second; }
int twice(int value) { return value * 2; }
double twice(double value) { return value * 2; } // C++ 链接允许定义参数类型不同的同名函数。
int main()
{
    const int sum = add_values(2, 3);
    const int doubled = twice(sum);
    assert(sum == 5 && doubled == 10);
    std::cout << "c_linkage_sum=" << sum << " cpp_overload=" << doubled << '\n';
}
```

实际输出（C++23；最低标准结果一致）：

```text
c_linkage_sum=5 cpp_overload=10
```

运行方式：

```bash
cmake -B build
cmake --build build --target 19_03_02_03_c_linkage_and_cpp_argument_checking
ctest --test-dir build --output-on-failure -R "^(19_03_02_03_c_linkage_and_cpp_argument_checking)$"
```

## 19.4 参考书目（Bibliography）

原书第 271—274 页；PDF 第 284—287 页。

下表完整保留原书的条目、作者、标题和出版信息。书名和文章名沿用原文，提取时断开的网址连字符和波浪号已恢复。
这些是原书引用记录，没有逐一检查网址现在能否打开。

| 原书引用键 | 作者、题名与出版信息 |
|---|---|
| [Boost] | The Boost Libraries: free peer-reviewed portable C++ source libraries. www.boost.org. |
| [C,1990] | X3 Secretariat: Standard – The C Language. X3J11/90-013. ISO Standard ISO/IEC 9899-1990. Computer and Business Equipment Manufacturers Association. Washington, DC. |
| [C,1999] | ISO/IEC 9899. Standard – The C Language. X3J11/90-013-1999. |
| [C,2011] | ISO/IEC 9899. Standard – The C Language. X3J11/90-013-2011. |
| [C++,1998] | ISO/IEC JTC1/SC22/WG21 (editor: Andrew Koenig): International Standard – The C++ Language. ISO/IEC 14882:1998. |
| [C++,2004] | ISO/IEC JTC1/SC22/WG21 (editor: Lois Goldthwaite): Technical Report on C++ Performance. ISO/IEC TR 18015:2004(E) ISO/IEC 29124:2010. |
| [C++,2011] | ISO/IEC JTC1/SC22/WG21 (editor: Pete Becker): International Standard – The C++ Language. ISO/IEC 14882:2011. |
| [C++,2014] | ISO/IEC JTC1/SC22/WG21 (editor: Stefanus Du Toit): International Standard – The C++ Language. ISO/IEC 14882:2014. |
| [C++,2017] | ISO/IEC JTC1/SC22/WG21 (editor: Richard Smith): International Standard – The C++ Language. ISO/IEC 14882:2017. |
| [C++,2020] | ISO/IEC JTC1/SC22/WG21 (editor: Richard Smith): International Standard – The C++ Language. ISO/IEC 14882:2020. |
| [Cppcoro] | CppCoro – A coroutine library for C++. github.com/lewissbaker/cppcoro. |
| [Cppreference] | Online source for C++ language and standard library facilities. www.cppreference.com. |
| [Cox,2007] | Russ Cox: Regular Expression Matching Can Be Simple And Fast. January 2007. https://swtch.com/~rsc/regexp/regexp1.html. |
| [Dahl,1970] | O-J. Dahl, B. Myrhaug, and K. Nygaard: SIMULA Common Base Language. Norwegian Computing Center S-22. Oslo, Norway. 1970. |
| [Dechev,2010] | D. Dechev, P. Pirkelbauer, and B. Stroustrup: Understanding and Effectively Preventing the ABA Problem in Descriptor-based Lock-free Designs. 13th IEEE Computer Society ISORC 2010 Symposium. May 2010. |
| [DosReis,2006] | Gabriel Dos Reis and Bjarne Stroustrup: Specifying C++ Concepts. POPL06. January 2006. |
| [Ellis,1989] | Margaret A. Ellis and Bjarne Stroustrup: The Annotated C++ Reference Manual. Addison-Wesley. Reading, Massachusetts. 1990. ISBN 0-201-51459-1. |
| [Garcia,2015] | J. Daniel Garcia and B. Stroustrup: Improving performance and maintainability through refactoring in C++11. Isocpp.org. August 2015. http://www.stroustrup.com/improving_garcia_stroustrup_2015.pdf. |
| [Friedl,1997] | Jeffrey E. F. Friedl: Mastering Regular Expressions. O’Reilly Media. Sebastopol, California. 1997. ISBN 978-1565922570. |
| [Gregor,2006] | Douglas Gregor et al.: Concepts: Linguistic Support for Generic Programming in C++. OOPSLA’06. |
| [Ichbiah,1979] | Jean D. Ichbiah et al.: Rationale for the Design of the ADA Programming Language. SIGPLAN Notices. Vol. 14, No. 6. June 1979. |
| [Kazakova,2015] | Anastasia Kazakova: Infographic: C/C++ facts. https://blog.jetbrains.com/clion/2015/07/infographics-cpp-facts-before-clion/ July 2015. |
| [Kernighan,1978] | Brian W. Kernighan and Dennis M. Ritchie: The C Programming Language. Prentice Hall. Englewood Cliffs, New Jersey. 1978. |
| [Kernighan,1988] | Brian W. Kernighan and Dennis M. Ritchie: The C Programming Language, Second Edition. Prentice-Hall. Englewood Cliffs, New Jersey. 1988. ISBN 0-13-110362-8. |
| [Knuth,1968] | Donald E. Knuth: The Art of Computer Programming. Addison-Wesley. Reading, Massachusetts. 1968. |
| [Koenig,1990] | A. R. Koenig and B. Stroustrup: Exception Handling for C++ (revised). Proc USENIX C++ Conference. April 1990. |
| [Maddock,2009] | John Maddock: Boost.Regex. www.boost.org. 2009. 2017. |
| [Orwell,1949] | George Orwell: 1984. Secker and Warburg. London. 1949. |
| [Paulson,1996] | Larry C. Paulson: ML for the Working Programmer. Cambridge University Press. Cambridge. 1996. ISBN 978-0521565431. |
| [Richards,1980] | Martin Richards and Colin Whitby-Strevens: BCPL – The Language and Its Compiler. Cambridge University Press. Cambridge. 1980. ISBN 0-521-21965-5. |
| [Stepanov,1994] | Alexander Stepanov and Meng Lee: The Standard Template Library. HP Labs Technical Report HPL-94-34 (R. 1). 1994. |
| [Stepanov,2009] | Alexander Stepanov and Paul McJones: Elements of Programming. Addison-Wesley. Boston, Massachusetts. 2009. ISBN 978-0-321-63537-2. |
| [Stroustrup,1979] | Personal lab notes. |
| [Stroustrup,1982] | B. Stroustrup: Classes: An Abstract Data Type Facility for the C Language. Sigplan Notices. January 1982. The first public description of ‘‘C with Classes.’’ |
| [Stroustrup,1984] | B. Stroustrup: Operator Overloading in C++. Proc. IFIP WG2.4 Conference on System Implementation Languages: Experience & Assessment. September 1984. |
| [Stroustrup,1985] | B. Stroustrup: An Extensible I/O Facility for C++. Proc. Summer 1985 USENIX Conference. |
| [Stroustrup,1986] | B. Stroustrup: The C++ Programming Language. Addison-Wesley. Reading, Massachusetts. 1986. ISBN 0-201-12078-X. |
| [Stroustrup,1987] | B. Stroustrup: Multiple Inheritance for C++. Proc. EUUG Spring Conference. May 1987. |
| [Stroustrup,1987b] | B. Stroustrup and J. Shopiro: A Set of C Classes for Co-Routine Style Programming. Proc. USENIX C++ Conference. Santa Fe, New Mexico. November 1987. |
| [Stroustrup,1988] | B. Stroustrup: Parameterized Types for C++. Proc. USENIX C++ Conference, Denver, Colorado. 1988. |
| [Stroustrup,1991] | B. Stroustrup: The C++ Programming Language (Second Edition). Addison-Wesley. Reading, Massachusetts. 1991. ISBN 0-201-53992-6. |
| [Stroustrup,1993] | B. Stroustrup: A History of C++: 1979–1991. Proc. ACM History of Programming Languages Conference (HOPL-2). ACM Sigplan Notices. Vol 28, No 3. 1993. |
| [Stroustrup,1994] | B. Stroustrup: The Design and Evolution of C++. Addison-Wesley. Reading, Massachusetts. 1994. ISBN 0-201-54330-3. |
| [Stroustrup,1997] | B. Stroustrup: The C++ Programming Language, Third Edition. Addison-Wesley. Reading, Massachusetts. 1997. ISBN 0-201-88954-4. Hardcover (‘‘Special’’) Edition. 2000. ISBN 0-201-70073-5. |
| [Stroustrup,2002] | B. Stroustrup: C and C++: Siblings, C and C++: A Case for Compatibility, and C and C++: Case Studies in Compatibility. The C/C++ Users Journal. July-September 2002. www.stroustrup.com/papers.html. |
| [Stroustrup,2007] | B. Stroustrup: Evolving a language in and for the real world: C++ 1991-2006. ACM HOPL-III. June 2007. |
| [Stroustrup,2009] | B. Stroustrup: Programming – Principles and Practice Using C++. Addison-Wesley. Boston, Massachusetts. 2009. ISBN 0-321-54372-6. |
| [Stroustrup,2010] | B. Stroustrup: "New" Value Terminology. https://www.stroustrup.com/terminology.pdf. April 2010. |
| [Stroustrup,2012a] | B. Stroustrup and A. Sutton: A Concept Design for the STL. WG21 Technical Report N3351==12-0041. January 2012. |
| [Stroustrup,2012b] | B. Stroustrup: Software Development for Infrastructure. Computer. January 2012. doi:10.1109/MC.2011.353. |
| [Stroustrup,2013] | B. Stroustrup: The C++ Programming Language (Fourth Edition). Addison-Wesley. Boston, Massachusetts. 2013. ISBN 0-321-56384-0. |
| [Stroustrup,2014] | B. Stroustrup: C++ Applications. http://www.stroustrup.com/applications.html. |
| [Stroustrup,2015] | B. Stroustrup and H. Sutter: C++ Core Guidelines. https://github.com/isocpp/CppCoreGuidelines/blob/master/CppCoreGuidelines.md. |
| [Stroustrup,2015b] | B. Stroustrup, H. Sutter, and G. Dos Reis: A brief introduction to C++’s model for type- and resource-safety. Isocpp.org. October 2015. Revised December 2015. http://www.stroustrup.com/resource-model.pdf. |
| [Stroustrup,2017] | B. Stroustrup: Concepts: The Future of Generic Programming (or How to design good concepts and use them well). WG21 P0557R1. https://www.stroustrup.com/good_concepts.pdf. January 2017. |
| [Stroustrup,2020] | B. Stroustrup: Thriving in a crowded and changing world: C++ 2006-2020. ACM/SIGPLAN History of Programming Languages conference, HOPL-IV. June 2020. |
| [Stroustrup,2021] | B. Stroustrup: Type-and-resource safety in modern C++. WG21 P2410R0. July 2021. |
| [Stroustrup,2021b] | B. Stroustrup: Minimal module support for the standard library. P2412r0. July 2021. |
| [Sutton,2011] | A. Sutton and B. Stroustrup: Design of Concept Libraries for C++. Proc. SLE 2011 (International Conference on Software Language Engineering). July 2011. |
| [WG21] | ISO SC22/WG21 The C++ Programming Language Standards Committee: Document Archive. www.open-std.org/jtc1/sc22/wg21. |
| [Williams,2012] | Anthony Williams: C++ Concurrency in Action – Practical Multithreading. Manning Publications Co. ISBN 978-1933988771. |
| [Wong,2020] | Michael Wong, Howard Hinnant, Roger Orr, Bjarne Stroustrup, Daveed Vandevoorde: Direction for ISO C++. WG21 P2000R1. July 2020. |
| [Woodward,1974] | P. M. Woodward and S. G. Bond: Algol 68-R Users Guide. Her Majesty’s Stationery Office. London. 1974. |

示例：[参考书目示例](../examples/19_history_and_compatibility/19_04_bibliography_keys_and_source_lookup.cpp)。完整模块补充：C++23；不含模块导入：C++17。

```cpp
// 对应《A Tour of C++》第 3 版 §19.4（Bibliography）；原书第 271 页。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++17；默认按 C++23 验证。

#include <cassert>
import std;

struct Reference { std::string_view key; std::string_view title; };
constexpr std::array references{
    Reference{"Stroustrup,1994", "The Design and Evolution of C++"},
    Reference{"Stroustrup,2020", "Thriving in a crowded and changing world: C++ 2006-2020"},
    Reference{"WG21", "The C++ Programming Language Standards Committee: Document Archive"}
};
std::string_view title_for(std::string_view key)
{
    for (const auto& reference : references)
        if (reference.key == key) return reference.title;
    return "unknown reference";
}
int main()
{
    // 这个表只帮我们找到原书引用的标题，不检查网址现在能否打开，也不确认历史条目是否仍适用。
    assert(title_for("Stroustrup,1994") == "The Design and Evolution of C++");
    assert(title_for("missing") == "unknown reference");
    std::cout << "D&E: " << title_for("Stroustrup,1994") << '\n';
    std::cout << "WG21: " << title_for("WG21") << '\n';
}
```

实际输出（C++23；最低标准结果一致）：

```text
D&E: The Design and Evolution of C++
WG21: The C++ Programming Language Standards Committee: Document Archive
```

运行方式：

```bash
cmake -B build
cmake --build build --target 19_04_bibliography_keys_and_source_lookup
ctest --test-dir build --output-on-failure -R "^(19_04_bibliography_keys_and_source_lookup)$"
```

## 19.5 建议（Advice）

原书第 274—275 页；PDF 第 287—288 页。

下面仍按原书顺序保留 19 条建议，版本差异、C 头文件名称和分配方式迁移都保留相应条件。
本例用容器和字符串保存数据，通过 span 只读求和，再明确转换枚举数值。

| 序号 | 原书内容与必要修正 |
|---|---|
| 1 | 以 ISO C++ 标准为准；原书引用 C++20，实际使用时要看目标版本。 |
| 2 | 新项目和旧代码改写都可参考 C++ Core Guidelines；§19.1.4。 |
| 3 | 学习时把类型、对象和库一起使用，不只孤立记住一个语言功能；§19.2.1。 |
| 4 | 不要一直停留在几十年前的功能和设计写法；§19.1.4。 |
| 5 | 在生产代码中用新功能前，先写小程序检查目标实现是否符合标准，并测量性能。 |
| 6 | 学习时选较新、功能实现较完整且实际可用的标准 C++ 工具链。 |
| 7 | 学习 C++ 不必从两种语言共同支持的写法起步；§19.3.2.1。 |
| 8 | 能用类型正确的接口时，少通过 cast 强行转换；§19.3.2.1；CG ES.48。 |
| 9 | 确实要转换时，用 static_cast 等具名写法说明转换种类；§5.2.3；CG ES.49。 |
| 10 | 把 C 代码转成 C++ 时，改掉 class 等与 C++ 关键字冲突的变量名；§19.3.2。 |
| 11 | 必须让同一份代码用于 C 和 C++ 时，选择两者共同支持的写法，并保留类型检查；CG CPL.2。 |
| 12 | C++ 中要明确转换 malloc 的 void* 结果，或直接创建已知类型的对象；仍要写清谁正确释放；§19.3.2.2。 |
| 13 | 从 malloc/free 改写时，考虑用 vector、push_back 和 reserve 完成原来 realloc 的扩容工作；§19.3.2.1。 |
| 14 | 整数不会自动转成枚举；必须转换时明确写出，并确认数值是业务允许的枚举项。 |
| 15 | <X.h> 的 C 名称在全局命名空间；<cX> 提供 std 中的名称，但也可能提供全局名称。 |
| 16 | 在 C++ 中声明需要 C 语言链接的函数时，写 extern "C"；§19.3.2.3。 |
| 17 | 用 string 保存文本，少手工管理以零结尾的字符数组；CG SL.str.1。 |
| 18 | 优先 iostream，少用 stdio 的接口；CG SL.io.3。 |
| 19 | 优先用 vector 等容器保存元素，少手工管理内建数组。 |

示例：[建议示例](../examples/19_history_and_compatibility/19_05_modern_cpp_ownership_and_explicit_enum_values.cpp)。完整模块补充：C++23；不含模块导入：C++20。

```cpp
// 对应《A Tour of C++》第 3 版 §19.5（Advice）；原书第 274 页。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20；默认按 C++23 验证。

#include <cassert>
import std;

enum class Mode { read = 1, write = 2 };
int total(std::span<const int> values)
{
    int result = 0;
    for (int value : values) result += value;
    return result;
}
int main()
{
    const std::vector<int> values{1, 2, 3};
    const std::string label = "modern";
    const Mode mode = static_cast<Mode>(1); // 本例知道 1 是 read；static_cast 不会替你检查任意数值是不是业务允许的枚举项。
    const int sum = total(values);
    assert(mode == Mode::read && sum == 6);
    std::cout << label << " sum=" << sum << " mode=" << static_cast<int>(mode) << '\n';
}
```

实际输出（C++23；最低标准结果一致）：

```text
modern sum=6 mode=1
```

运行方式：

```bash
cmake -B build
cmake --build build --target 19_05_modern_cpp_ownership_and_explicit_enum_values
ctest --test-dir build --output-on-failure -R "^(19_05_modern_cpp_ownership_and_explicit_enum_values)$"
```

编译错误示例（已用 C++23 验证拒绝编译）：

```cpp
// 编译错误：不能直接用整数 1 初始化 Mode，C++ 不会自动做这次枚举转换。
enum class Mode { read = 1 };
int main()
{
    Mode mode = 1;
    return static_cast<int>(mode);
}
```

