# 第 19 章 历史与兼容性（History and Compatibility）

> 从容前进（festina lente）。——原书题辞，Octavius / Caesar Augustus。

依据《A Tour of C++》第 3 版，2022 年出版，2023 年版权。
正文沿用原书的 C++20 语境，并明确标注后续变化。
完整模块示例按 C++23 编译运行；不含模块导入的版本另标最低标准。

示例保留原书的 `import std;` 入口，采用官方标准库模块。
头文件兼容构建由 CMake 显式启用，不替换正式代码。

在教程根目录运行命令，二进制及日志保存在被忽略的 `.agents/`。

用户人数、实现完成情况及委员会规模均对应原书记载的时期。
参考资料保留原书题名；网址的当前可达性未逐一验证。
第 19 章主要是历史、清单和书目；下方完整程序均是教程补充，不是原书印出的程序。

## 19.1 历史（History）

原书第 255—256 页；PDF 第 268—269 页。

Bjarne Stroustrup 设计了 C++，编写了早期语言定义和首个实现。
他制定设计准则，设计主要语言机制，并参与早期库的开发。
他还在标准委员会负责处理扩展提案约 25 年。

最初目标是结合 Simula 的程序组织机制与 C 的系统编程效率。
类、派生类和虚函数来自 Simula 的抽象机制。
模板与异常后来才出现，并有不同的启发来源。

C++ 始终随实际使用需求演进。
作者听取用户与同事意见，也通过亲自编程检验设计。
AT&T Bell Labs 的同事对 C++ 最初十年的发展尤为关键。

本节只是概览，完整历史参见三篇 HOPL 论文和 D&E。
标准中的机制由提出、实现和改进它们的成员共同完成。
多数 WG21 文档可以在线查阅，参考书目见 §19.4。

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
    // 用户类型与通用算法组合：抽象机制和库共同演进。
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
实现完成情况、用户数量和交付评价均为原书写作时的历史陈述，
不能据此判断当前工具链是否完整。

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
原书认为，发布 C++14、17、20 时，委员会与主要厂商都按期交付。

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
    // 时间线数据可在编译期查询；它描述历史，不能表示当前实现支持度。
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

最初需求是把 UNIX 内核服务分布到多处理器与局域网。
Simula 适合描述结构和通信，却难满足当时的性能目标。
C 适合硬件访问和高效并发，却缺少模块化与类型检查。

C with Classes 把 Simula 风格的类加入 Classic C。
作者在大型项目中检验了它的时间和空间开销。
最初还没有重载、引用、虚函数、模板、异常等机制和许多细节功能。

从 1983 年 7 月起，研究组织之外也开始使用它。
Rick Mascitti 在 1983 年夏提出 C++ 这个名称，作者采用了它。
`++` 表示从 C 演进；C+ 已用于其他语言且在 C 中语法不完整。

作者提到，有人根据运算语义更偏好 ++C。
他没有采用 D，因为这门语言延续 C 并保留已有功能，而且当时已有其他 D 候选。
原书还把名称的另一解释指向 Orwell 的《1984》附录。

早期设计、文档和实现同步进行，没有独立设计委员会。
目标是帮助具体程序员更容易写出好程序。
设计由应用问题推动，而非照搬当时流行语言。

| 早期阶段 | 机制及意义 |
|---|---|
| 最初设计 | 参数类型检查与隐式转换；类的 public/private 访问控制；派生；构造与析构。 |
| 1980 年中 | 已用于非实验项目；宏提供初步参数化。 |
| 1980 年末 | 多种编程风格形成一致体系；构造与析构成为资源管理的基础。 |
| 术语变化 | 最初称 new function / delete function，后来改为 constructor / destructor。 |
| 1985 年商业版 | inline、const、重载、引用、虚函数等；虚函数最受争议。 |
| 1980 年代后半 | 模板、异常及多重继承逐步加入。 |

作者当时未见其他语言支持多个可执行一般代码的构造函数。
他认为析构是 C++ 创造的新机制；这里保留这一历史判断。
构造时建立环境，析构时撤销环境，由此形成 RAII 的基础。

系统程序员曾怀疑间接调用的效率。
部分面向对象程序员则倾向所有调用都用虚函数。
作者主张，只有需要在运行时选择实现，才使用虚函数。

早期定位有三项：改进 C、支持数据抽象、支持面向对象编程。
数据抽象还包括信息隐藏、独立的类和泛型，并非只指类层次。
模板与 concepts 后来才补齐基于宏的参数化方式的不足。

当时的模板设计难以兼顾灵活性、效率和早期类型检查。
作者选择前两者；后续的类型检查研究最终促成 C++20 concepts。
异常设计强调跨多层传播、携带任意错误信息，以及通过析构释放资源。

这一模式后来简称 RAII，并成为通用的资源管理模式。
多重继承当时有争议，但作者认为不如模板和异常关键。
抽象接口的多重继承后来广泛用于静态类型的面向对象语言。

| 库与参与者 | 与语言演进的联系 |
|---|---|
| complex、vector、stack、流 | 与运算符重载一同设计。 |
| Jonathan Shopiro 与作者 | string、list；Shopiro 的实现最早得到广泛使用。 |
| 1980 年任务库 | 作者为 Simula 风格模拟写协程与调度器；推动 C++ 在 1980 年代得到采用。 |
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
D&E 与 HOPL 记录了这些影响；应用需求仍是决定设计的主要因素。
下面展示构造与析构如何配合异常展开释放资源。

示例：[早期发展示例](../examples/19_history_and_compatibility/19_01_02_constructors_destructors_and_exception_cleanup.cpp)。完整模块补充：C++23；不含模块导入：C++11。

```cpp
// 对应《A Tour of C++》第 3 版 §19.1.2（The Early Years）；原书第 257 页。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11；默认按 C++23 验证。

#include <cassert>
import std;

class Resource {
public:
    explicit Resource(int& active) : active_{active} { ++active_; }
    ~Resource() { --active_; } // 异常展开时也会销毁局部对象。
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
共同的参考资料可降低语言分裂的风险；参与者名单见 ARM。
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

制定 C++11 的严格流程改善了规范，也限制了创新。
修订间隔较长，部分原因是成员误以为 ISO 要求等待后才能开发新特性。
新机制的正式开发工作直到 2002 年才重启。

规范页数有所增长：语言部分约 30%，标准库部分约 100%。
部分增长来自更详细的定义，并非全部来自新功能。
维护数十亿行旧代码的兼容性，也是长期稳定的要求。

C++11 有两项目标：改进系统编程与库构建；便于教学和学习。
它结合 C++98 已证明有效的编程模式，并大量扩展标准库。
Hans Boehm、Brian McKnight 等推动内存模型及无锁支持。

线程库建立在内存模型之上，使并发接口具有类型安全性和可移植性。
Herb Sutter 后来建议按固定间隔发布。
委员会采用三年周期，最初计划交替小版与大版。

C++14 有意补充 C++11，并修补实际使用中暴露的缺口。
作者认为 C++17 原计划重大升级，最终只达到中等规模。
concepts、模块和协程因准备不足或设计争议而推迟。

C++20 提供模块、concepts、协程、ranges 等重大机制。
原书称其于 2021 年末广泛可用；完整程度仍因实现而异。
这属于原书的历史描述，不保证本地标准库支持所有 C++20 功能。

原书记载委员会约有 350 人，疫情前的布拉格会议约有 250 人参会。
该会议以 79–0 通过 C++20，国家批准票为 22–0。
人数和票数均对应当时阶段，不是当前状态。

委员会需防止功能膨胀、风格失衡，以及只考虑短期效果的决策。
细小扩展、流行风格和少见特例也会逐渐增加复杂性。
方向性讨论见 [Wong,2020]；简化使用仍需持续努力。

示例：[ISO C++ 标准示例](../examples/19_history_and_compatibility/19_01_03_portable_thread_results_and_standard_epochs.cpp)。完整模块补充：C++23；不含模块导入：C++20。

```cpp
// 对应《A Tour of C++》第 3 版 §19.1.3（The ISO C++ Standards）；原书第 260 页。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20；默认按 C++23 验证。

#include <cassert>
import std;

int main()
{
    // C++11 提供可移植的共享状态和线程同步；C++20 增加线程的 RAII 管理。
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

标准规定程序如何工作，不规定怎样组合机制才合适。
良好风格应兼顾可维护性、错误风险和执行成本。
旧代码也需要有步骤地迁移到一致的现代风格。

常见的停滞表现是只把 C++ 看作 C 加上少量扩展。
也有人仍沿用 1980 年代的大型继承层次。
另一极端是过度使用新机制，如大量模板元编程。

2015 年作者与多地成员启动 C++ Core Guidelines。
参与者包括 Microsoft、Red Hat 和 Facebook 等组织人员。
项目以完整的类型安全和资源安全为基础，目标是改善程序质量。

指南既有规则和理由，也有静态分析工具及小型支持库。
原书认为，这些配套有助于社区采用语言和工具的改进成果。
示例用所有权句柄与容器表达资源责任。

示例：[标准与风格示例](../examples/19_history_and_compatibility/19_01_04_resource_safe_style_and_container_ownership.cpp)。完整模块补充：C++23；不含模块导入：C++14。

```cpp
// 对应《A Tour of C++》第 3 版 §19.1.4（Standards and Style）；原书第 261 页。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++14；默认按 C++23 验证。

#include <cassert>
import std;

int main()
{
    // 标准允许裸 new；推荐风格让容器和所有权句柄承担释放责任。
    std::vector<int> values{1, 2, 3}; // 直接由容器管理元素，无需额外智能指针。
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
作者认为 2005 年后处理器速度不再指数增长，效率更受重视。
增长并未依赖正式营销或统一组织的用户社区。

C++ 主要是一种工业语言，工业采用比教育研究更突出。
通信、设备驱动、网络和嵌入式等需求推动了它的发展。
常用于同时需要高效利用硬件和控制复杂性的领域。

| 原书列出的行业与应用 |
|---|
| 微电子、Web 应用与基础设施、操作系统、金融、医疗、汽车。 |
| 航空航天、高能物理、生物学、能源生产、机器学习。 |
| 视频游戏、图形、动画、虚拟现实及其他行业。 |

下面只展示连续容器及通用算法的组合。
这个计算结果不能用于判断行业使用量，也不能证明性能优势。

示例：[C++ 的使用示例](../examples/19_history_and_compatibility/19_01_05_contiguous_data_and_deterministic_processing.cpp)。完整模块补充：C++23；不含模块导入：C++11。

```cpp
// 对应《A Tour of C++》第 3 版 §19.1.5（C++ Use）；原书第 262 页。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11；默认按 C++23 验证。

#include <cassert>
import std;

int main()
{
    // 连续容器同时提供直接数据表示和高层算法接口。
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

C++ 模型由相互配合的机制组成，不能孤立地理解其中某一项。
标准库进一步支持这一模型的目标。

| 原书八项机制 | 作用 |
|---|---|
| 静态类型系统 | 同等支持内建类型和用户类型。 |
| 值与引用语义 | 表达独立对象与对现有对象的借用。 |
| RAII | 系统化地管理各类资源。 |
| 面向对象编程 | 支持有效的运行时多态。 |
| 泛型编程 | 灵活且高效地复用算法与类型。 |
| 编译期编程 | 提前计算和检查程序性质。 |
| 机器与操作系统资源 | 允许直接使用底层能力。 |
| 库并发支持 | 可由编译器内建操作实现底层机制。 |

下例结合容器 RAII、值复制、引用借用与受约束的泛型编程。
概念约束类型，但不会自动保证任意输入都不发生整数溢出。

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
    std::vector<int> original{1, 2, 3}; // 容器管理存储，离开作用域自动释放。
    auto copy = original; // 值语义：复制为独立对象。
    auto& reference = original; // 引用语义：借用同一个对象。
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

以下保留 C++11、14、17、20 的语言与库新增清单。
不宜将清单作为孤立的学习路线；这些机制应结合已有语言框架使用。
原书条目中的版本或名称问题在对应表格中明确修正。

示例：[C++ 特性演进示例](../examples/19_history_and_compatibility/19_02_evolving_features_as_composable_styles.cpp)。完整模块补充：C++23；不含模块导入：C++20。

```cpp
// 对应《A Tour of C++》第 3 版 §19.2（C++ Feature Evolution）；原书第 263 页。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20；默认按 C++23 验证。

#include <cassert>
import std;

int main()
{
    // 将 C++11 初始化和 range-for 与 C++20 views 结合，完成一个数据处理步骤。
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

C++11 的新机制需要配合既有语言框架，才能发挥完整作用。
更完整的 C++98→11 变化见 TC++PL 第四版。
下表保留原书全部 37 项及顺序。

| 序号 | 原书内容与必要修正 |
|---|---|
| 1 | 统一、通用的花括号初始化；§1.4.2、§5.2.3。 |
| 2 | 由初始化式推导类型：auto；§1.4.2。 |
| 3 | 列表初始化防止窄化；§1.4.2。 |
| 4 | 更通用的常量表达式支持：constexpr；要求常量表达式的上下文保证编译期求值；§1.6。 |
| 5 | 范围 for；§1.7。 |
| 6 | 空指针关键字 nullptr；§1.7.1。 |
| 7 | 具有作用域和强类型特征的 enum class；§2.4。 |
| 8 | 编译期断言 static_assert；§4.5.2。 |
| 9 | 花括号列表映射为 std::initializer_list；§5.2.3。 |
| 10 | 右值引用，支持移动语义；§6.2.2。 |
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
| 21 | 限制异常传播的 noexcept 说明符；§4.4。 |
| 22 | 检查表达式是否可能抛出异常的 noexcept 运算符。 |
| 23 | C99 相关特性：可选的扩展整数、窄字符串与宽字符串的组合规则、__STDC_HOSTED__、_Pragma、变参宏及空宏参数。 |
| 24 | __func__ 表示当前函数名称字符串。 |
| 25 | inline 命名空间。 |
| 26 | 委托构造函数。 |
| 27 | 类内成员初始化；§6.1.3。 |
| 28 | default、delete 控制特殊成员；§6.1.1。 |
| 29 | 显式转换运算符。 |
| 30 | 用户定义字面量；§6.6。 |
| 31 | extern template 显式控制模板实例化。 |
| 32 | 函数模板的默认模板实参。 |
| 33 | 继承构造函数；§12.2.2。 |
| 34 | override 与 final；§5.5。 |
| 35 | 更通用的 SFINAE：替换失败不是错误。 |
| 36 | 支持并发的内存模型；§18.1。 |
| 37 | 线程局部存储：thread_local。 |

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
    // C++11 用 initializer_list 展开参数包，尚无 C++17 折叠表达式。
    for (int value : std::initializer_list<int>{values...}) total += value;
    return total;
}
int main()
{
    std::vector<int> values{1, 2, 3};
    auto owner = std::unique_ptr<int>{new int{sum(1, 2, 3)}};
    auto moved = std::move(owner); // 移动所有权；unique_ptr 明确保证源变为空。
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

C++14 补充了 C++11 的常用写法。
初始化捕获可表达所有权转移，泛型 lambda 可复用小操作。
下表保留原书九项特性；最后一项仍按原书概括表述。

| 序号 | 原书内容与必要修正 |
|---|---|
| 1 | 函数返回类型推导；§3.4.3。 |
| 2 | constexpr 函数可包含循环等更多操作；§1.6。 |
| 3 | 变量模板；原书标 §7.4.1，变量模板见 §7.3.1。 |
| 4 | 二进制字面量；§1.4。 |
| 5 | 数字分隔符；§1.4。 |
| 6 | 泛型 lambda；原书标 §7.3.3.1，见 §7.3.3。 |
| 7 | 更通用的 lambda 捕获，包括初始化捕获。 |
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
    for (int i = 2; i <= value; ++i) result *= i; // C++14 constexpr 允许循环。
    return result;
}
int main()
{
    auto owner = std::make_unique<int>(0b1010);
    // 初始化捕获可把不可复制的所有权对象移入闭包。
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

C++17 加入结果构造、模板和控制流方面的改进。
保证的拷贝消除适用于特定纯右值情形，不保证所有返回都省略移动。
原书 17 项如下；UTF-8 字面量需区分引入与后续改进。

| 序号 | 原书内容与必要修正 |
|---|---|
| 1 | 特定纯右值情形保证拷贝消除；§6.2.2。 |
| 2 | 动态分配过度对齐类型的对象。 |
| 3 | 更严格的求值顺序；§1.4.1。 |
| 4 | UTF-8 字面量 u8；字符串前缀始于 C++11，C++17 增加 u8 字符字面量。 |
| 5 | 十六进制浮点字面量；§11.6.1。 |
| 6 | 折叠表达式；§8.4.1。 |
| 7 | auto 非类型模板形参；§8.2.5。 |
| 8 | 类模板实参推导；§7.2.3。 |
| 9 | if constexpr；§7.4.3。 |
| 10 | 带初始化式的选择语句；§1.8。 |
| 11 | constexpr lambda。 |
| 12 | inline 变量。 |
| 13 | 结构化绑定；§3.4.5。 |
| 14 | [[fallthrough]]、[[nodiscard]]、[[maybe_unused]]。 |
| 15 | std::byte；属于标准库类型，原书列在语言表；§16.7。 |
| 16 | 满足条件的枚举可用底层类型的值直接列表初始化；§2.4。 |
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
Result make_result() { return Result{}; } // C++17 保证同类型纯右值直接构造结果。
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

C++20 的模块、concepts 与协程改变程序组织方式。
本例验证 concepts、指定初始化、比较与编译期初始化。
协程的完整可运行示例见 §18.6。

`[*this]` 值捕获实际来自 C++17，原书把它列在此表。
`using enum` 可引入枚举项，既能用于作用域枚举，也能用于普通枚举。
C++20 允许在编译期执行更多操作，但仍需满足常量表达式的具体限制。

| 序号 | 原书内容与必要修正 |
|---|---|
| 1 | 模块；§3.2.2。 |
| 2 | concepts；§8.2。 |
| 3 | 协程；§18.6。 |
| 4 | 指定初始化器；比 C99 形式限制更多，顺序需符合成员声明。 |
| 5 | 三路比较 <=>；§6.5.1。 |
| 6 | [*this] 值捕获当前对象；实际始于 C++17；§7.3.3。 |
| 7 | [[no_unique_address]]、[[likely]]、[[unlikely]]。 |
| 8 | constexpr 中允许更多 new、union、try/catch、dynamic_cast、typeid 操作。 |
| 9 | consteval 保证函数调用在编译期求值；§1.6。 |
| 10 | constinit 保证静态初始化；§1.6。 |
| 11 | using enum 引入枚举项；原书称 scoped enums；§2.4。 |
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
    auto operator<=>(const Point&) const = default; // 成员顺序决定默认比较顺序。
};
template<std::integral T>
constexpr T twice(T value) { return value * 2; }
consteval int extent() { return 4; }
constinit int count = extent(); // 保证静态初始化，不表示运行时不可修改。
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

C++11 库扩展包括新组件，也包括旧组件的新接口。
例如新增正则库，容器则获得移动构造与 emplace。
下表保留原书 28 项组件，并将 `packaged_thread` 修正为 `packaged_task`。

| 序号 | 原书内容与必要修正 |
|---|---|
| 1 | 容器的 initializer_list 构造函数；§5.2.3。 |
| 2 | 容器移动语义；§6.2.2、§13.2。 |
| 3 | 单向链表 forward_list；§12.3。 |
| 4 | unordered_map、unordered_multimap、unordered_set、unordered_multiset；§12.6、§12.8。 |
| 5 | unique_ptr、shared_ptr、weak_ptr；§15.2.1。 |
| 6 | thread、互斥量、锁和条件变量；§18.2—18.4。 |
| 7 | 高层并发：packaged_task、future、promise、async；原书误写 packaged_thread；§18.5。 |
| 8 | tuple；§15.3.4。 |
| 9 | 正则表达式 regex；§10.4。 |
| 10 | 随机数引擎与分布；§17.5。 |
| 11 | int16_t、uint32_t、int_fast64_t 等整数名称；是否提供精确宽度类型取决于实现；§17.8。 |
| 12 | 固定大小连续容器 array；§15.3。 |
| 13 | 复制与重新抛出异常；§18.5.1。 |
| 14 | 基于错误码的 system_error。 |
| 15 | 容器 emplace 操作；§12.8。 |
| 16 | 广泛使用 constexpr 函数。 |
| 17 | 系统化使用 noexcept 函数。 |
| 18 | function 与 bind 改进函数适配；§16.3。 |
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
这里保留原书的“later deprecated”作为作者表述，不将其作为标准规定的状态。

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
    owner.reset(); // 弱引用不延长对象寿命。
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

C++14 标准库以补充既有组件为主。
元组可按唯一的元素类型访问成员，关联容器可进行异构查找。
下表保留原书五项组件，并区分两种共享互斥量的引入版本。

| 序号 | 原书内容与必要修正 |
|---|---|
| 1 | shared_lock 与 shared_timed_mutex 始于 C++14；原书列 shared_mutex，实际始于 C++17；§18.3。 |
| 2 | 标准库用户定义字面量；§6.6。 |
| 3 | 按唯一类型访问 tuple 成员；§15.3.4。 |
| 4 | 关联容器异构查找。 |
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
    // 透明比较器允许异构查找，不要求调用者先构造 string。
    const auto found = table.find("answer");
    std::shared_timed_mutex mutex; // C++14 类型；shared_mutex 到 C++17 才加入。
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

C++17 增加文件系统、并行算法和多种值包装类型。
本例结合 `string_view`、`from_chars`、`optional` 与 `variant`。
原书全部十二项列在下表。

| 序号 | 原书内容与必要修正 |
|---|---|
| 1 | 文件系统；§11.9。 |
| 2 | 并行算法；§13.6、§17.3.1。 |
| 3 | 数学特殊函数；§17.2。 |
| 4 | string_view；§10.3。 |
| 5 | any；§15.4.3。 |
| 6 | variant；§15.4.1。 |
| 7 | optional；§15.4.2。 |
| 8 | std::invoke 统一调用可调用对象。 |
| 9 | 用 to_chars 与 from_chars 进行基础字符转换。 |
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
    if (!value) return 1; // 检查可选值后才能解引用。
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

C++20 库扩展覆盖 ranges、格式化、日期和线程协调。
本例实际调用 span、views、latch、jthread 与 format。
下表保留原书 14 项组件；是否支持这些功能，需检查具体标准库。

`latch` 用于一次性的计数等待；`barrier` 支持多个重复阶段的协调。
特性测试宏在 C++20 标准化，但部分实现此前已有类似宏。
数学常量和新增原子操作不能单凭语言版本选项推断可用。

| 序号 | 原书内容与必要修正 |
|---|---|
| 1 | ranges、views 与管线；§14.1。 |
| 2 | 类 printf 的格式化：format、vformat；类型检查规则不同于 printf；§11.6.2。 |
| 3 | 日历与时区；§16.2.2、§16.2.3。 |
| 4 | span 读写连续数组；§15.2.2。 |
| 5 | source_location；§16.5。 |
| 6 | 数学常量，如 pi、ln10；原书误写 ln10e，标准名称为 ln10；§17.9。 |
| 7 | 多项原子操作扩展；§18.3.2。 |
| 8 | barrier 与 latch 协调多个线程。 |
| 9 | 标准化特性测试宏。 |
| 10 | bit_cast；§16.7。 |
| 11 | 位操作；§16.7。 |
| 12 | 更多库函数可用于 constexpr。 |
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
    std::span<int> view{values}; // 借用连续存储，不拥有容器。
    std::latch finished{1};
    std::jthread worker{[&] {
        for (int& value : view) value *= 2;
        finished.count_down(); // 发布写入；wait 返回后可读结果。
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

标准委员会通常先弃用，再经过多年兼容期考虑移除。
弃用（deprecated）表示应避免使用，仍属于相应版本的标准。
移除后，厂商也可能因兼容需求继续作为扩展支持。

原书列表既包含 C++20 已发生的变化，也包含当时计划的 C++23 变化。
下表保留全部 16 项，并给出实际版本和替代方式。
标准 C++20 附录 D 列弃用项，兼容差异见附录 C。

隐式生成的复制操作只在用户声明析构函数等特定情形下被弃用。
并非所有带析构函数的类都不能复制。
本例明确声明所有权类的复制策略。

| 序号 | 原书内容与必要修正 |
|---|---|
| 1 | 动态异常规范 void f() throw(X,Y)：C++17 移除；改用 noexcept 表达是否抛出。 |
| 2 | unexpected_handler、set_unexpected、get_unexpected、unexpected：C++17 移除。 |
| 3 | 三字符组 trigraphs：C++17 移除。 |
| 4 | auto_ptr：C++17 移除；改用 unique_ptr。 |
| 5 | register 存储说明符：C++17 移除；关键字仍保留。 |
| 6 | 对 bool 执行 ++：C++17 移除。 |
| 7 | C++98 的 export 模板机制：C++11 移除；C++20 export 用于模块。 |
| 8 | 用户声明析构函数后隐式生成复制操作：C++11 起弃用；明确复制与移动策略。 |
| 9 | 字符串字面量转 char*：C++11 移除；用 const char* 或 auto。 |
| 10 | 部分旧函数对象与绑定适配器：分批移除；改用 lambda 与 function。 |
| 11 | 不同枚举或枚举与浮点数比较：C++20 起弃用；对应通常算术转换在 C++26 进一步收紧。 |
| 12 | 两个数组直接比较：C++20 起弃用；使用显式范围算法。 |
| 13 | 下标中的未加括号逗号表达式：C++20 弃用，C++23 改为多参数 operator[] 语法。 |
| 14 | [=] 隐式捕获 this 指针：C++20 起弃用；原书写 *this，应区分对象值捕获；用 [=,this]。 |
| 15 | 垃圾收集支持接口：C++11 加入，C++23 移除；原书按计划提前写为 Removed。 |
| 16 | strstream：原书及 C++20 为弃用；C++23 spanstream 可作固定缓冲替代，实际支持需检查。 |

C++23 的内建下标不能继续写未加括号的逗号表达式。
若确实要用逗号表达式作单下标，需显式写成 `a[(i,j)]`。
多参数下标则由用户类型的 `operator[]` 定义，不是内建数组的多维访问。

`strstream` 的替代 `spanstream` 始于 C++23。
本地标准库尚未提供该接口，相关支持条件见第 11 章。
本节只验证可用的替代方案，spanstream 尚未运行。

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
    auto owner = std::make_unique<Resource>(42); // 用显式独占所有权取代 auto_ptr。
    const std::string text = "answer"; // 不把字符串字面量赋给可写 char*。
    auto add = [offset = 1](int value) { return value + offset; }; // 取代旧绑定适配器。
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
// 编译错误：动态异常类型列表在 C++17 后已移除。
void operation() throw(int);
int main() {}
```

## 19.3 C/C++ 兼容性（C/C++ Compatibility）

原书第 268—268 页；PDF 第 281—281 页。

原书称 C++ 除少数例外外近似覆盖 C11。
更准确地说，两者有很大共同子集，但 C++ 不是严格的 C11 超集。
部分差异来自更严格的类型检查，也来自各自后续演进。

作者认为良好 C 代码常能作为 C++ 编译。
他还指出 K&R 第二版示例属于共同子集。
这些描述不等于任意 C 程序可直接用 C++ 编译。

编译器能检查不兼容的语法和类型用法。
它不能诊断所有运行时错误，也不能自动证明 ABI 兼容。
C11/C++20 差异列表见 C++20 标准附录 C。

示例：[C/C++ 兼容性示例](../examples/19_history_and_compatibility/19_03_common_subset_and_cpp_type_checking.cpp)。完整模块补充：C++23；不含模块导入：C++11。

```cpp
// 对应《A Tour of C++》第 3 版 §19.3（C/C++ Compatibility）；原书第 268 页。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11；默认按 C++23 验证。

#include <cassert>
import std;

// 此函数使用 C 与 C++ 都能表达的参数和返回值。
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
    // <cstdio> 提供 std 命名空间中的名称；这里不依赖它同时提供全局名称。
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

两者按不同速度与方向演进，都不与 Classic C 百分之百兼容。
这影响双语言开发、跨语言库使用及工具实现。
不兼容也可能由 C 后来采用与 C++ 不同的规则造成。

原书举例：指针与 `void*` 转换、全局 const 的链接属性和 inline。
其中并非所有差异都来自 C++ 修改旧 C 规则。
C++03 与 C17 在图中省略，因为它们主要是缺陷修订。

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
下面展示共同结构体基础与 C++ 字符串值语义的结合。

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
    std::string name; // 使用 C++ 用户类型时，结构体成员遵循各自类型的值语义。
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

小型语言差异也可能阻碍 C 程序转为 C++。
需要时，可继续用 C 编译旧代码，再通过 C 链接接口调用。
即使逐行通过编译，也不会自动改善整体设计。

| 原书列出的主要问题 | 处理方向 |
|---|---|
| 设计与风格不合适 | 重构所有权、容器及错误处理。 |
| `void*` 隐式转为 `T*` | 保留边界时显式转换，或使用带类型的分配。 |
| C++ 关键字作为标识符 | 重命名 class、private 等变量。 |
| C/C++ 链接约定不同 | 通过一致的 `extern "C"` 声明建立边界。 |

示例：[兼容问题示例](../examples/19_history_and_compatibility/19_03_02_keyword_renaming_and_typed_c_boundary.cpp)。完整模块补充：C++23；不含模块导入：C++11。

```cpp
// 对应《A Tour of C++》第 3 版 §19.3.2（Compatibility Problems）；原书第 269 页。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11；默认按 C++23 验证。

#include <cassert>
import std;

// C 源码中的 class/private 标识符，迁移时要改为合法 C++ 名称。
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
// 编译错误：class 是 C++ 关键字，不能作为变量名。
int main()
{
    int class = 1;
    return class;
}
```

#### 19.3.2.1 风格问题（Style Problems）

原书第 269—270 页；PDF 第 282—283 页。

C 风格常依赖指针、数组与宏，资源管理和错误处理也可能依靠手工约定。
仅换编译器可以加强检查，但原结构中的泄漏和越界风险仍然存在。
要获得主要收益，还需调整设计与实现方式。

下表保留原书 13 条迁移建议。
`span` 携带长度，但 C++20/23 的 `operator[]` 不自动检查越界。
它帮助正确传递范围，不能单独保证所有访问安全。

| 序号 | 原书内容与必要修正 |
|---|---|
| 1 | 不要把 C++ 仅视为 C 加少量机制；要获得主要收益，应调整设计与实现风格。 |
| 2 | 向标准库学习新技巧；字符串复制用赋值，而非 strcpy。 |
| 3 | 宏常量用 const、constexpr、enum/enum class；内联计算用 constexpr、consteval、inline；泛型用模板；隔离名称用命名空间。 |
| 4 | 需要时才声明变量，并立即初始化；for 初始化式和条件也可声明变量。 |
| 5 | 避免 malloc；优先所有权对象；用 vector 替代 realloc，不机械改为裸 new/delete。 |
| 6 | 避免 void*、union 和 cast，除非位于底层实现；它们限制类型检查并可能影响性能。 |
| 7 | 必须显式转换时，使用 static_cast 等与意图匹配的具名转换。 |
| 8 | 减少使用内建数组与 C 字符串；优先 string、array、vector，不重复实现现成标准库。 |
| 9 | 除内存管理等特殊实现外，避免指针算术。 |
| 10 | 连续范围用 span 传递长度；仍要保证实际访问下标在范围内。 |
| 11 | 简单遍历用 range-for；减少手写索引与边界管理。 |
| 12 | 用 nullptr，而非 0 或 NULL。 |
| 13 | 不要未经测量就认为避开类、模板、异常的 C 风格更快；标准库方案也可能更快。 |

示例：[风格问题示例](../examples/19_history_and_compatibility/19_03_02_01_containers_spans_and_named_conversions.cpp)。完整模块补充：C++23；不含模块导入：C++20。

```cpp
// 对应《A Tour of C++》第 3 版 §19.3.2.1（Style Problems）；原书第 269 页。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20；默认按 C++23 验证。

#include <cassert>
import std;

constexpr int kScale = 2; // 具备类型和作用域的常量，取代文本替换宏。
int sum(std::span<const int> values)
{
    int total = 0;
    for (int value : values) total += value;
    return total;
}
int main()
{
    std::vector<int> values;
    values.reserve(3); // 仅准备容量；push_back 才增加元素数量。
    for (int value : {1, 2, 3}) values.push_back(value * kScale);
    std::string name = "original";
    std::string copy = name; // 字符串复制不需要 strcpy 及手工容量计算。
    copy += " copy";
    const int total = sum(values);
    const auto size = static_cast<int>(values.size()); // 已知本例的元素数量在 int 的表示范围内。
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
// 编译错误：C++ 不把 malloc 返回的 void* 隐式转为 int*。
void f(int n)
{
    int* p = malloc(n * sizeof(int));
}
```

C 中此转换合法，但调用前仍需保证尺寸计算和分配结果有效，之后用 free 释放。
只改为 static_cast 不会自动解决溢出、分配失败、生命周期或释放责任。
下方展示实际 int 对象的转换和匹配 free 的拥有句柄。

C 允许把 `void*` 隐式转为对象指针，C++ 要求显式转换。
这常影响将 `malloc` 结果赋给 `int*` 的旧代码。
编写 C++ 时，优先使用带类型的所有权对象与容器。

`void*` 不记录实际类型。显式 cast 也不会检查指针实际指向的对象。
把字符地址转为 `int*` 后写入，可能违反对齐、类型和存储边界。
不能运行该危险写入，再用输出证明转换合理。

原书建议两种语言都转换 `malloc` 结果，以便共用代码。
这是面向共同子集的迁移建议，C 本身并不要求 cast。
分配失败要处理，释放方式也必须与分配器匹配。

下例只将真实 `int` 对象的指针类型擦除后再恢复，并用 RAII 句柄管理旧式分配。
有效示例不转换错误类型，也不执行原书的危险写入。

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
    // 只有原对象类型匹配且仍然存活时，才能解引用转换后的指针。
    int* restored = static_cast<int*>(erased);
    auto owned = std::unique_ptr<int>{new int{*restored}};
    // 仅在 C 分配边界保留 malloc；所有权句柄用匹配的 free 释放。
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
// 编译错误：C++ 不把 void* 隐式转换为 int*。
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
// 未定义行为：指针不指向有效 int 对象，且可能不满足对齐和存储边界。
char character = 0;
void* erased = &character;
int* pointer = static_cast<int*>(erased);
*pointer = 666;
```

#### 19.3.2.3 语言链接（Linkage）

原书第 271—271 页；PDF 第 284—284 页。

C 与 C++ 实现可采用不同链接约定。
C++ 重载需要区分同名函数的参数类型。
`extern "C"` 为声明及定义指定 C 语言链接。

它既可用于从 C++ 调用 C 函数，也可暴露供 C 调用的函数。
同名 C 链接函数不能用重载区分参数列表。
链接规范不取消 C++ 的调用参数类型检查。

原书以 `extern "C" double sqrt(double);` 示意。
使用标准函数时，应包含对应的标准头文件，不要手工重新声明函数。
此处使用自行定义的 `add_values`，避免依赖标准库的额外声明。

本例是单翻译单元的 C 链接演示。
在实际混合项目中，还需分别编译 C/C++，并匹配平台 ABI。
共享头文件通常用 `#ifdef __cplusplus` 包围链接规范。

示例：[语言链接示例](../examples/19_history_and_compatibility/19_03_02_03_c_linkage_and_cpp_argument_checking.cpp)。完整模块补充：C++23；不含模块导入：C++11。

```cpp
// 对应《A Tour of C++》第 3 版 §19.3.2.3（Linkage）；原书第 271 页。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11；默认按 C++23 验证。

#include <cassert>
import std;

extern "C" int add_values(int first, int second);
extern "C" int add_values(int first, int second) { return first + second; }
int twice(int value) { return value * 2; }
double twice(double value) { return value * 2; } // C++ 链接允许函数重载。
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

下表保留原书全部参考条目、作者、题名和出版信息。
资料名称沿用原文，网址中因提取而断开的连字符与波浪号已恢复。
这些条目记录原书的引用信息；网址的当前可达性未逐一验证。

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
    // 索引只用于定位原书资料，不能据此确认网络链接可达或历史条目仍然有效。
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

以下保留原书 19 条建议及次序。
涉及版本、C 头文件名称和分配方式迁移的条目，均附上必要条件。
本例结合字符串、容器、span 及显式枚举转换。

| 序号 | 原书内容与必要修正 |
|---|---|
| 1 | ISO C++ 标准定义 C++；原书引用 C++20，使用时应查阅目标标准版本。 |
| 2 | 新项目风格及旧代码现代化可依据 C++ Core Guidelines；§19.1.4。 |
| 3 | 学习时不要孤立关注单个语言机制；§19.2.1。 |
| 4 | 不要停留于几十年前的机制集和设计方式；§19.1.4。 |
| 5 | 在生产代码中使用新机制前，写小程序验证目标实现的标准符合性和性能。 |
| 6 | 学习时采用可获得的较新且较完整的标准 C++ 实现。 |
| 7 | C/C++ 共同子集不是学习 C++ 的最佳起点；§19.3.2.1。 |
| 8 | 避免 cast；§19.3.2.1；CG ES.48。 |
| 9 | 需要 cast 时优先具名转换，如 static_cast；§5.2.3；CG ES.49。 |
| 10 | C 转 C++ 时重命名与 C++ 关键字冲突的变量；§19.3.2。 |
| 11 | 必须编写 C 与 C++ 共用的代码时，选 C/C++ 共同子集以改善可移植性与类型安全；CG CPL.2。 |
| 12 | C 转 C++ 时转换 malloc 结果，或迁移为有类型分配；仍须保证资源正确释放；§19.3.2.2。 |
| 13 | 从 malloc/free 迁移时，考虑 vector、push_back、reserve 替代 realloc；§19.3.2.1。 |
| 14 | C++ 不把整数隐式转成枚举；必要时显式转换，并检查业务允许值。 |
| 15 | <X.h> 的 C 名称在全局命名空间；对应 <cX> 提供 std 名称，不保证只有 std 名称。 |
| 16 | 声明 C 函数时用 extern "C"；§19.3.2.3。 |
| 17 | 优先 string，而非手工管理零结尾字符数组；CG SL.str.1。 |
| 18 | 优先 iostream，而非 stdio；CG SL.io.3。 |
| 19 | 优先容器，如 vector，而非内建数组。 |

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
    const Mode mode = static_cast<Mode>(1); // 本例已知 1 对应枚举项；cast 不检查任意数值是否符合业务要求。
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
// 编译错误：整数不能隐式初始化枚举对象。
enum class Mode { read = 1 };
int main()
{
    Mode mode = 1;
    return static_cast<int>(mode);
}
```

