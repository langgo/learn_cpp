# 第 14 章 历史与兼容性（History and Compatibility）

> 欲速则不达（festina lente）。——Octavius，Caesar Augustus

依据《A Tour of C++》2014 年版。正文保留 C++11 语境；后续版本变化明确标注。
全部示例最低要求 C++11，按 C++11 与 C++23 编译运行。
输出来自实际运行；不验证性能或调度顺序。

## 14.1 历史（History）

原书第 153—154 页；PDF 第 164—165 页。

Stroustrup 发明 C++，编写早期定义和首个实现。他制定设计准则、设计主要设施，设计或参与开发许多早期库，并处理标准扩展提案。

最初的目标是结合 Simula 的程序组织能力，以及 C 在系统编程中的效率和灵活性。类、派生类和虚函数来自 Simula；模板与异常后来加入，来源不同。

C++ 随着实际使用不断演进。用户、经验丰富的程序员和贝尔实验室同事提供反馈；语言由众多贡献者共同设计与修订。

本节只概述历史。关于其他语言的影响及参与者的详细资料，见两篇 HOPL 论文（1993、2007）及 D&E（1994）。

WG21 档案收录标准化文档。作者的 C++11 FAQ 还记录了各项设施的提出者和改进者（§14.4）。下例用虚函数表达运行期选择。

示例：[14_01_virtual_dispatch_through_base_reference.cpp](../examples/14_history_and_compatibility/14_01_virtual_dispatch_through_base_reference.cpp)。最低标准：C++11。

```cpp
// 对应《A Tour of C++》§14.1（History）；原书第 153 页。
// 以继承和虚函数说明 Simula 对 C++ 抽象机制的影响；当前写法使用 C++11。

#include <cassert>
#include <iostream>

// 早期 C++ 已有类与虚函数；这里把运行期可替换的行为定义为一个接口。
class Operation {
public:
    // 虚析构保证将来通过基类指针销毁派生对象时正确析构；=default 的语法来自 C++11。
    virtual ~Operation() = default;
    // 纯虚函数使 Operation 不能直接实例化；const 表示调用不修改此对象的普通成员。
    virtual int apply(int value) const = 0;
};

class Double : public Operation {
public:
    // override 是 C++11 的检查标记，要求签名确实重写基类虚函数，而非意外新建重载。
    int apply(int value) const override { return value * 2; }
};

int main()
{
    Double operation;
    // 基类引用借用仍存在的 Double 对象，不产生对象切片，也不转移所有权。
    const Operation& interface = operation;
    // 通过基类接口调用，行为由对象的动态类型选择；只在需要运行期选择时使用虚调用。
    const int result = interface.apply(6);
    // 验证派生实现被调用；这一结果不能说明虚函数在具体机器上的成本。
    assert(result == 12);
    std::cout << "result=" << result << '\n';
}
```

实际输出（C++23；C++11 结果一致）：

```text
result=12
```

运行方式：

```bash
clang++ -std=c++23 -Wall -Wextra -Wpedantic -Wshadow -Werror -pthread examples/14_history_and_compatibility/14_01_virtual_dispatch_through_base_reference.cpp -o /tmp/14_01_virtual_dispatch_through_base_reference
/tmp/14_01_virtual_dispatch_through_base_reference
```

### 14.1.1 时间线（Timeline）

原书第 154—155 页；PDF 第 165—166 页。

工作从 1979 年秋开始，最初叫 C with Classes。下表保留原书简化时间线；年份属于原书叙述，不补入后续标准。

| 年份 | 原书记载 |
|---|---|
| 1979 | 开始 C with Classes。已有类、派生类、public/private、构造与析构、检查参数的函数声明。首个库支持非抢占式并发任务和随机数生成。 |
| 1984 | 改名 C++。此时已加入虚函数、函数与运算符重载、引用、I/O 流与复数库。 |
| 1985 | 10 月 14 日首次商业发布。库包括 I/O 流、复数和非抢占式调度的任务。 |
| 1985 | 10 月 14 日发布《The C++ Programming Language》（TC++PL）；参考文献键为 [Stroustrup,1986]。 |
| 1989 | 《The Annotated C++ Reference Manual》（ARM）；参考文献 [Ellis,1989] 的出版年写为 1990。 |
| 1991 | TC++PL 第二版介绍模板泛型编程、异常处理与 RAII 通用资源管理习惯用法。 |
| 1997 | TC++PL 第三版介绍 ISO C++，包括命名空间、dynamic_cast、模板细节；标准库加入泛型容器与算法组成的 STL。 |
| 1998 | ISO C++ 标准发布 [C++,1998]。 |
| 2002 | 开始修订标准，非正式名称 C++0x。 |
| 2003 | 发布修正缺陷的 ISO C++ 修订版。原书同时提及库技术报告，介绍正则、无序容器和资源管理指针，这些后来进入 C++0x。 |
| 2006 | 原书记载发布性能技术报告，讨论成本、可预测性与技术，主要面向嵌入式编程；所引 [C++,2004] 记录标准号年份为 2004。 |
| 2009 | C++0x 特性集合完成，包括统一初始化、移动、变参模板、lambda、类型别名、并发内存模型等。库加入线程、锁和上述库技术报告中的大部分组件。 |
| 2011 | ISO C++11 正式获批 [C++,2011]。 |
| 2012 | 开始未来标准 C++14、C++17 的工作。 |
| 2013 | 第一批完整 C++11 实现出现。 |
| 2013 | TC++PL 第四版介绍 C++11。 |

C++11 开发时叫 C++0x，原先预期在 2000 年代完成，实际日期超出预期。

时间线和书目分别记录了 1985/1986、1989/1990、2006/2004。这里保留各处记载，不根据推测修改年份。

示例组合类、模板容器、算法，以及 C++11 的列表初始化和所有权移动。

示例：[14_01_01_sort_after_unique_ptr_transfer.cpp](../examples/14_history_and_compatibility/14_01_01_sort_after_unique_ptr_transfer.cpp)。最低标准：C++11。

```cpp
// 对应《A Tour of C++》§14.1.1（Timeline）；原书第 154 页。
// 组合 C++98 的容器/算法与 C++11 的初始化、类型推导和所有权移动。

#include <algorithm>
#include <cassert>
#include <iostream>
#include <memory>
#include <utility>
#include <vector>

int main()
{
    // vector 与 sort 属于 STL；列表初始化和 unique_ptr 来自 C++11。
    // 动态容器立即交给 unique_ptr，作用域结束自动销毁容器及其元素。
    std::unique_ptr<std::vector<int>> owner{new std::vector<int>{3, 1, 2}};
    // std::move 允许 unique_ptr 的移动构造，转移唯一所有权；源 unique_ptr 保证变空。
    auto next_owner = std::move(owner);
    // 通过新所有者访问容器，sort 需要随机访问迭代器；vector 满足这个要求。
    std::sort(next_owner->begin(), next_owner->end());
    // 分别检查所有权转移和排序契约；不能把 unique_ptr 的空状态推广到任意移动后的容器。
    assert(!owner && std::is_sorted(next_owner->begin(), next_owner->end()));
    std::cout << "sorted:";
    for (int value : *next_owner) std::cout << ' ' << value;
    // boolalpha 只控制布尔值显示为 true/false，不影响所有权或排序行为。
    std::cout << " transferred=" << std::boolalpha << !owner << '\n';
}
```

实际输出（C++23；C++11 结果一致）：

```text
sorted: 1 2 3 transferred=true
```

运行方式：

```bash
clang++ -std=c++23 -Wall -Wextra -Wpedantic -Wshadow -Werror -pthread examples/14_history_and_compatibility/14_01_01_sort_after_unique_ptr_transfer.cpp -o /tmp/14_01_01_sort_after_unique_ptr_transfer
/tmp/14_01_01_sort_after_unique_ptr_transfer
```

### 14.1.2 早期发展（The Early Years）

原书第 155—157 页；PDF 第 166—168 页。

最初的应用需要将 UNIX 内核服务分布到多处理器和局域网上，也就是后来所称的多核与集群。
这些实际问题推动了语言设计。

| 初始需求 | 设计选择 |
|---|---|
| 事件驱动模拟 | Simula 适合组织程序，但性能不足。 |
| 硬件访问与高性能并发 | C 提供效率，但模块化和类型检查不足。 |
| 结合两者 | 在 Classic C 中加入 Simula 风格的类。 |
| 检验 | 用于时间、空间要求严格的大项目；1983 年 7 月开始研究机构之外的使用。 |

早期 C with Classes 还没有运算符重载、引用、虚函数、模板和异常。

Rick Mascitti 在 1983 年夏提出 C++ 这个名称，作者随后采用；时间线将改名记在 1984 年。`++` 表示从 C 逐步演进。

C+ 不是完整的表达式，而且已有一种无关语言使用这个名称。原书提到前后缀递增的玩笑，以及《1984》附录的文字游戏。

没有采用 D 这个名称，是因为 C++ 扩展 C，而不通过删除旧设施来改进语言；
此外，其他候选 C 后继语言已经使用了 D 这个名称。

目标是让个人程序员更易写好程序，减少使用汇编、C 或当时其他高层语言的需要。设计、文档和实现同时推进。

早期既没有完整的纸面设计，也没有正式项目或设计委员会。用户问题和同事讨论推动了演进。

| 阶段或设施 | 原书记载 |
|---|---|
| 最初设计 | 参数类型检查与隐式转换、public/private、派生类、构造与析构；宏提供初步参数化。 |
| 1980 年 | 年中进入非实验性使用，年底形成相互配合的编程风格。 |
| 构造与析构 | 建立和撤销成员函数所需的执行环境，成为资源管理与异常设计的基础。 |
| 作者的判断 | 析构是 C++ 的新设计；作者不知道此前是否有语言提供多个能执行一般代码的构造函数。 |
| 1985 年商业发布 | 加入 inline、const、函数与运算符重载、引用、虚函数。 |
| 虚函数争议 | 系统程序员担心间接调用成本；部分面向对象程序员不习惯只在需要运行期选择时使用虚调用。 |
| 结构与工具 | 作者主张语言和工具帮助组织系统，不能只依靠手工处理每个细节。 |
| 早期讨论 | 许多设计在同事黑板上形成；Stu Feldman、Alexander Fraser、Steve Johnson、Brian Kernighan、Doug McIlroy、Dennis Ritchie 的反馈尤其有用。 |
| 模板与异常 | 1980 年代后半加入，标准化开始时仍属实验性。 |
| 模板权衡 | 当时无法兼顾灵活性、效率和早期类型检查；为满足系统应用需求，选择前两者，并继续研究更好的检查。 |
| 异常 | 可跨多层传播并携带任意错误信息；局部对象通过析构释放资源，形成 RAII。 |
| 多重继承 | 有争议；作者认为重要性低于模板和异常。抽象接口的多继承已被许多静态类型面向对象语言采用。 |

**版本说明：**2006、2011、2012 年 concepts 文献是历史研究。C++20 才标准化语言约束与 concepts。

语言与库共同演进：complex、vector、stack 和 I/O stream 都与运算符重载一同设计。

作者与 Jonathan Shopiro 开发早期 string、list。Shopiro 的版本率先得到广泛使用，标准 string 由这些工作发展而来。

1980 年首个 C with Classes 程序已含模拟用任务库。1987 年论文描述协程风格类；标准并发直到 2011 年才加入。

Andrew Koenig、Alex Stepanov 等人的容器与排序模板影响了模板设施。它们包括 vector、map、list 和 sort。

STL 是 C++98 库的主要创新。Stepanov 与 Dave Musser、Meng Lee 等人经过十多年研究，建立容器和算法框架。其影响超出 C++ 社区。

Ada、Algol 68、ML 等语言也有影响。作者当时熟悉约 25 种语言；D&E 和 2007 年论文记录其影响。应用问题始终决定设计方向。

下例用异常栈展开验证构造、析构与 RAII。

示例：[14_01_02_raii_cleanup_during_stack_unwinding.cpp](../examples/14_history_and_compatibility/14_01_02_raii_cleanup_during_stack_unwinding.cpp)。最低标准：C++11。

```cpp
// 对应《A Tour of C++》§14.1.2（The Early Years）；原书第 155 页。
// 说明构造/析构与异常逐步形成的 RAII；计数模拟资源占用，删除拷贝使用 C++11。

#include <cassert>
#include <iostream>
#include <stdexcept>

class Resource {
public:
    // 构造时登记一次资源占用；live_ 借用外部计数，计数必须比 Resource 活得更久。
    explicit Resource(int& live) : live_{live} { ++live_; }
    // 析构对应撤销占用；离开作用域和异常栈展开都会销毁已经完成构造的局部对象。
    ~Resource() { --live_; }
    // 删除拷贝，防止复制一个引用后出现两次析构却只登记一次的资源计数错误。
    Resource(const Resource&) = delete;
    Resource& operator=(const Resource&) = delete;
private:
    int& live_;
};

int main()
{
    // 计数先于 try 内的资源构造，资源析构后计数仍存在，可安全检查释放状态。
    int live = 0;
    try {
        Resource resource{live};
        assert(live == 1);
        // 异常从 try 传播到处理器前，resource 已析构；RAII 不要求手写每条错误路径的释放动作。
        throw std::runtime_error{"work failed"};
    } catch (const std::runtime_error& error) {
        std::cout << error.what() << '\n';
    }
    // 检查异常路径上的配对清理，而不是仅证明正常离开时会析构。
    assert(live == 0);
    std::cout << "live resources=" << live << '\n';
}
```

实际输出（C++23；C++11 结果一致）：

```text
work failed
live resources=0
```

运行方式：

```bash
clang++ -std=c++23 -Wall -Wextra -Wpedantic -Wshadow -Werror -pthread examples/14_history_and_compatibility/14_01_02_raii_cleanup_during_stack_unwinding.cpp -o /tmp/14_01_02_raii_cleanup_during_stack_unwinding
/tmp/14_01_02_raii_cleanup_during_stack_unwinding
```

### 14.1.3 ISO C++ 标准（The ISO C++ Standards）

原书第 157—158 页；PDF 第 168—169 页。

到 1987 年，C++ 的使用规模已使正式标准化成为必需。编译器实现者和主要用户通过纸面、邮件、会议交换意见。

贝尔实验室允许向外部实现者和用户分享手册修订稿，包括竞争公司的人员。这减少了语言分裂的可能。

来自数十个组织的约百人，为后来成为 ARM 的手册提出意见。它是 ANSI 标准化的基础文档，参与者名单见 ARM。

| 组织过程 | 记载 |
|---|---|
| 1989 年 12 月 | 惠普推动 ANSI X3J16 成立。 |
| 1991 年 6 月 | 美国标准化工作并入 ISO 国际工作，命名 WG21。 |
| 联合委员会 | 从 1990 年起成为语言演进与定义修订的主要论坛。 |
| 作者参与 | 一直参加；任扩展组、后来演进组主席，处理重大变化和新增设施提案。 |

| 标准 | 审议与发布 |
|---|---|
| C++98 | 1995 年 4 月公开审查草案；1998 年以国家票 22∶0 通过 ISO/IEC 14882:1998。 |
| C++03 | 2003 年缺陷修订，基本仍是 C++98 的语言。 |
| C++11 | 曾称 C++0x；2009 年公开审查草案，2011 年 8 月以 21∶0 通过 ISO/IEC 14882:2011。 |

原书将 C++11 称为当前标准，这是当时的写作背景。委员会自行制定的流程提高了规范的严谨性，也限制了创新。

| 两次主要标准间隔较长的原因 | 说明 |
|---|---|
| 对 ISO 规则的误解 | 误以为发布后必须等待，因此新设施实质工作直到 2002 年才开始。 |
| 语言与基础库规模 | 按规范页数，语言约增长 30%，库约增长 100%；许多增长来自细化规定。 |
| 兼容性 | 必须谨慎保护已经使用的数十亿行 C++ 代码。 |

C++11 完善了 C++98 已形成的范式和习惯用法，
目标是更适合系统编程与库构建，并使教学和学习更容易。

类型安全、可移植的并发是重点。Hans Boehm、Brian McKnight 等人主要贡献内存模型和无锁基础，其上再加入线程库。

下例用标准容器和算法去重，不依赖实现扩展。

示例：[14_01_03_sort_unique_and_erase.cpp](../examples/14_history_and_compatibility/14_01_03_sort_unique_and_erase.cpp)。最低标准：C++11。

```cpp
// 对应《A Tour of C++》§14.1.3（The ISO C++ Standards）；原书第 157 页。
// 用标准容器与算法展示 ISO C++98 的 STL 主线；数据初始化采用 C++11。

#include <algorithm>
#include <cassert>
#include <iostream>
#include <vector>

int main()
{
    // 容器自动管理元素和内存；{} 初值列表属于 C++11，不能据此认为 C++98 已有这种语法。
    std::vector<int> values{3, 1, 3, 2, 1};
    // 先排序，让相同整数相邻；默认整数比较满足严格弱序要求。
    std::sort(values.begin(), values.end());
    // unique 只整理相邻重复值并返回新逻辑末尾，不改变 vector 的 size。
    // erase 删除尾部多余元素，才完成容器层面的去重；不要继续使用已失效的尾部迭代器。
    values.erase(std::unique(values.begin(), values.end()), values.end());
    // 检查最终内容，不依赖 sort 采用哪种实现或临时存储方式。
    assert((values == std::vector<int>{1, 2, 3}));
    std::cout << "unique:";
    for (int value : values) std::cout << ' ' << value;
    std::cout << '\n';
}
```

实际输出（C++23；C++11 结果一致）：

```text
unique: 1 2 3
```

运行方式：

```bash
clang++ -std=c++23 -Wall -Wextra -Wpedantic -Wshadow -Werror -pthread examples/14_history_and_compatibility/14_01_03_sort_unique_and_erase.cpp -o /tmp/14_01_03_sort_unique_and_erase
/tmp/14_01_03_sort_unique_and_erase
```

## 14.2 C++11 扩展（C++11 Extensions）

原书第 158—158 页；PDF 第 169—169 页。

本节列出 C++11 相对 C++98 增加的语言和库设施，并讨论弃用与转换。新设施要结合已有类、模板、容器和算法使用。

下例组合列表初始化、auto、范围 for 和 constexpr。平方函数遵守 C++11 函数体限制，可在编译期验证，也可在运行期调用。

示例：[14_02_constexpr_square_and_range_for_updates.cpp](../examples/14_history_and_compatibility/14_02_constexpr_square_and_range_for_updates.cpp)。最低标准：C++11。

```cpp
// 对应《A Tour of C++》§14.2（C++11 Extensions）；原书第 158 页。
// 配合使用 C++11 的 constexpr、列表初始化、auto 与范围 for，而非孤立记忆关键字。

#include <cassert>
#include <iostream>
#include <vector>

// C++11 constexpr 函数采用单条 return 的形式；函数仍可用运行期参数调用。
constexpr int square(int value) { return value * value; }

int main()
{
    // 这里参数为常量表达式，square(3) 必须在编译期满足断言，而非运行后才检查。
    static_assert(square(3) == 9, "constant expression");
    // auto 从初始化器推导成 vector<int>，列表给出元素初值；类型推导不是动态类型。
    auto values = std::vector<int>{1, 2, 3};
    // 引用绑定到容器元素，运行期调用 square 并写回；按值循环变量则不会写回元素。
    for (int& value : values) value = square(value);
    // 运行期断言检查三次写回的结果，与前面的编译期断言分别检查不同的性质。
    assert((values == std::vector<int>{1, 4, 9}));
    std::cout << "squares:";
    for (int value : values) std::cout << ' ' << value;
    std::cout << '\n';
}
```

实际输出（C++23；C++11 结果一致）：

```text
squares: 1 4 9
```

运行方式：

```bash
clang++ -std=c++23 -Wall -Wextra -Wpedantic -Wshadow -Werror -pthread examples/14_history_and_compatibility/14_02_constexpr_square_and_range_for_updates.cpp -o /tmp/14_02_constexpr_square_and_range_for_updates
/tmp/14_02_constexpr_square_and_range_for_updates
```

### 14.2.1 语言设施（Language Features）

原书第 158—159 页；PDF 第 169—170 页。

理解多数新设施时，需要结合已有设施。下表保留原书全部 41 项；完整说明见 TC++PL 第四版。

| 序号 | C++11 增加的语言设施 |
|---|---|
| 1 | 用 `{}` 列表统一并扩展初始化方式（§1.5、§4.2.3）。 |
| 2 | 从初始化器推导类型：`auto`（§1.5）。 |
| 3 | 列表初始化防止窄化（§1.5）。 |
| 4 | `constexpr`：扩展常量表达式的用途；要求常量表达式的上下文保证编译期求值（§1.7）。 |
| 5 | 范围 `for`（§1.8）。 |
| 6 | 空指针关键字 `nullptr`（§1.8）。 |
| 7 | 有作用域、强类型的 `enum class`（§2.5）。 |
| 8 | 编译期断言 `static_assert`（§3.4.3）。 |
| 9 | 语言把 `{}` 列表映射到 `std::initializer_list`（§4.2.3）。 |
| 10 | 右值引用，使移动语义成为可能（§4.6.2）。 |
| 11 | 嵌套模板参数尾部可直接写 `>>`，不必分开两个 `>`。 |
| 12 | lambda 表达式（§5.5）。 |
| 13 | 变参模板（§5.6）。 |
| 14 | 类型别名与别名模板（§5.7）。 |
| 15 | Unicode 字符支持。 |
| 16 | `long long` 整数类型。 |
| 17 | 对齐控制 `alignas`、`alignof`。 |
| 18 | 在声明中使用表达式类型：`decltype`。 |
| 19 | 原始字符串字面量（§7.3）。 |
| 20 | 扩展 POD（Plain Old Data，普通旧式数据）的规则。 |
| 21 | 扩展 union，使其可包含更一般的成员，但需管理活动成员生命周期。 |
| 22 | 局部类可作模板实参。 |
| 23 | 后置返回类型语法。 |
| 24 | 属性语法，以及 `[[carries_dependency]]`、`[[noreturn]]`。 |
| 25 | `noexcept` 说明符，声明不传播异常（§3.4.1）。 |
| 26 | `noexcept` 运算符，检查表达式是否可能抛出异常。 |
| 27 | C99 设施：可选的扩展整数类型规则、窄/宽字符串连接、`__STDC_HOSTED__`、`_Pragma(X)`、可变参数宏与空宏实参。 |
| 28 | `__func__`：保存当前函数名的字符串。 |
| 29 | inline 命名空间。 |
| 30 | 委托构造函数。 |
| 31 | 类内成员初始化器。 |
| 32 | 用 `default`、`delete` 控制特殊成员等函数（§4.6.5）。 |
| 33 | 显式转换运算符。 |
| 34 | 用户定义字面量。 |
| 35 | 用 extern template 更明确地控制模板实例化。 |
| 36 | 函数模板的默认模板实参。 |
| 37 | 继承构造函数。 |
| 38 | 重写控制 `override`、`final`（§4.5.1）。 |
| 39 | 更一般、更明确的 SFINAE（替换失败不是错误）规则。 |
| 40 | 内存模型（§13.1）。 |
| 41 | 线程局部存储 `thread_local`。 |

清单按设施引入时的版本记录。C++14 放宽了 constexpr 函数体的限制；
C++20 的语言 concepts 也应与此处的 SFINAE 区分。

下例组合枚举、列表初始化、类型推导、lambda 和范围 for，筛选明确类型的数据。

示例：[14_02_01_scoped_enums_and_lambda_filtering.cpp](../examples/14_history_and_compatibility/14_02_01_scoped_enums_and_lambda_filtering.cpp)。最低标准：C++11。

```cpp
// 对应《A Tour of C++》§14.2.1（Language Features）；原书第 158 页。
// 把 C++11 强类型枚举、列表初始化、lambda、类型推导与范围循环组成筛选任务。

#include <algorithm>
#include <cassert>
#include <iostream>
#include <vector>

// 枚举成员位于 State 的作用域，不会隐式变成整数或与其他枚举混用。
enum class State { ready, waiting };

struct Job {
    int identifier;
    State state;
};

int main()
{
    // 外层初始化容器，内层分别初始化 Job 的标识与枚举状态；输入在筛选中保持只读。
    const std::vector<Job> jobs{{1, State::ready}, {2, State::waiting}, {3, State::ready}};
    std::vector<int> ready;
    // [] 表示无捕获；lambda 用 const 引用检查一个 Job，不复制或修改输入。
    const auto is_ready = [](const Job& job) { return job.state == State::ready; };
    // 范围 for 借用各个 Job；只复制满足条件的整数标识到另一个容器。
    for (const auto& job : jobs)
        if (is_ready(job)) ready.push_back(job.identifier);
    // 检查筛选结果及保留的原遍历顺序，同时展示这些语言设施如何配合完成任务。
    assert((ready == std::vector<int>{1, 3}));
    std::cout << "ready:";
    for (int identifier : ready) std::cout << ' ' << identifier;
    std::cout << '\n';
}
```

实际输出（C++23；C++11 结果一致）：

```text
ready: 1 3
```

运行方式：

```bash
clang++ -std=c++23 -Wall -Wextra -Wpedantic -Wshadow -Werror -pthread examples/14_history_and_compatibility/14_02_01_scoped_enums_and_lambda_filtering.cpp -o /tmp/14_02_01_scoped_enums_and_lambda_filtering
/tmp/14_02_01_scoped_enums_and_lambda_filtering
```

### 14.2.2 标准库组件（Standard-Library Components）

原书第 159—160 页；PDF 第 170—171 页。

C++11 不仅加入新组件，也改进了 C++98 组件，例如为容器增加移动构造。下表保留全部 27 项。

| 序号 | C++11 标准库增加或改进的设施 |
|---|---|
| 1 | 容器的 `initializer_list` 构造（§4.2.3）。 |
| 2 | 容器移动语义（§4.6.2、§9.2）。 |
| 3 | 单链表 `forward_list`（§9.6）。 |
| 4 | 哈希容器 `unordered_map`、`unordered_multimap`、`unordered_set`、`unordered_multiset`（§9.5、§9.6）。 |
| 5 | 资源管理指针 `unique_ptr`、`shared_ptr`、`weak_ptr`（§11.2.1）。 |
| 6 | 线程、互斥量、锁、条件变量（§13.2、§13.5、§13.6）。 |
| 7 | 高层并发：`packaged_task`、`future`、`promise`、`async()`（§13.7）。原书印为 `packaged_thread`，已核对 PDF 第 171 页；标准名为 `packaged_task`。 |
| 8 | `tuple`（§11.3.3）。 |
| 9 | 正则表达式 `regex`（§7.3）。 |
| 10 | 随机数引擎与分布，如 `uniform_int_distribution`、`normal_distribution`（§12.5）；原书 `random_engine` 是泛称，非该名称的具体标准类型。 |
| 11 | 整数类型名称，如 `int16_t`、`uint32_t`、`int_fast64_t`；精确位宽类型仅在实现具备对应类型时提供。 |
| 12 | 固定大小的连续序列容器 `array`（§11.3.1）。 |
| 13 | 捕获、复制与重新抛出异常（§13.7.1）。 |
| 14 | 错误码报告设施与 `system_error`。 |
| 15 | 容器 `emplace()` 类原位构造操作。 |
| 16 | 广泛使用 constexpr 函数。 |
| 17 | 系统性地使用 noexcept 函数。 |
| 18 | 函数适配器 `function`、`bind()` 的改进（§11.5）。 |
| 19 | 字符串与数值之间的转换。 |
| 20 | 作用域分配器（scoped allocators）。 |
| 21 | 类型特征，如 `is_integral`、`is_base_of`（§11.6.2）。 |
| 22 | 时间工具 `duration`、`time_point`（§11.4）。 |
| 23 | 编译期有理数运算 `ratio`。 |
| 24 | 快速结束进程 `quick_exit`。 |
| 25 | 新算法，如 `move()`、`copy_if()`、`is_sorted()`（第 10 章）。 |
| 26 | 垃圾收集相关 ABI 支持（§4.6.4），并非标准强制提供垃圾收集器。 |
| 27 | 低层并发原子操作（atomics）。 |

**C++23 补充：**垃圾收集的指针安全接口已移除。历史清单保留引入事实，使用时应核对具体版本。

下例用无序容器计数、tuple 保存结果。按明确的键输出，不依赖哈希表的迭代顺序。

示例：[14_02_02_unordered_map_counts_and_tuple_results.cpp](../examples/14_history_and_compatibility/14_02_02_unordered_map_counts_and_tuple_results.cpp)。最低标准：C++11。

```cpp
// 对应《A Tour of C++》§14.2.2（Standard-Library Components）；原书第 159 页。
// 用 C++11 新增的 unordered_map 和 tuple 配合已有 string/vector 完成计数。

#include <cassert>
#include <iostream>
#include <string>
#include <tuple>
#include <unordered_map>
#include <vector>

int main()
{
    const std::vector<std::string> words{"red", "blue", "red"};
    // 哈希容器不规定元素遍历顺序；输出不能依赖桶分布或迭代顺序。
    std::unordered_map<std::string, int> counts;
    // 下标在键不存在时插入值初始化的 int，也就是 0；随后递增，已有键则累加。
    for (const auto& word : words) ++counts[word];
    // at 查询确定的键，缺键会抛异常而非自动插入；make_tuple 把这两个计数按值保存。
    const auto summary = std::make_tuple(counts.at("red"), counts.at("blue"));
    // get 的位置是在编译期确定的模板实参；检查确定键的计数，不检查哈希表的内部布局。
    assert(std::get<0>(summary) == 2 && std::get<1>(summary) == 1);
    // 按明确的 red/blue 次序输出，即使哈希实现或扩容策略变化，教学结果也可核对。
    std::cout << "red=" << std::get<0>(summary)
              << " blue=" << std::get<1>(summary) << '\n';
}
```

实际输出（C++23；C++11 结果一致）：

```text
red=2 blue=1
```

运行方式：

```bash
clang++ -std=c++23 -Wall -Wextra -Wpedantic -Wshadow -Werror -pthread examples/14_history_and_compatibility/14_02_02_unordered_map_counts_and_tuple_results.cpp -o /tmp/14_02_02_unordered_map_counts_and_tuple_results
/tmp/14_02_02_unordered_map_counts_and_tuple_results
```

### 14.2.3 弃用设施（Deprecated Features）

原书第 160—161 页；PDF 第 171—172 页。

弃用（deprecation）表示建议停止使用某项设施，未来可能将其移除。
这不等于当时立即禁止使用；为兼容旧代码，实现可能仍需支持它。

编译器通常警告弃用设施。原书说它们常长期保留，但后来多项已移除，不能认为永远可用。

| 原书项目 | C++11 背景与替代方向 | 后续版本补充 |
|---|---|---|
| 类有析构函数时隐式生成拷贝构造、拷贝赋值 | 相关隐式拷贝生成被弃用；明确选择特殊成员，或用零规则。 | 不表示所有带析构函数的类都禁止拷贝。 |
| 字符串字面量转 `char*` | C++11 已不允许；使用 `const char*` 或由 auto 推导只读字符指针。 | 修改字符串字面量仍是未定义行为。 |
| `void f() throw(X,Y)` 动态异常说明 | C++98 写法在 C++11 弃用；不抛出时用 noexcept。 | C++17 移除非空动态异常说明；noexcept 不是“列出可抛异常类型”的替代语法。 |
| `unexpected_handler`、`set_unexpected()`、`get_unexpected()`、`unexpected()` | 与动态异常说明有关的设施同样弃用。PDF 第 172 页把首项印为 `unexcepted_handler`，此处用标准拼写。 | C++17 移除这些设施。 |
| 部分函数对象和绑定辅助设施 | 多与旧式实参绑定有关；改用 lambda、bind、function（§11.5）。 | 多项旧适配器在 C++17 移除；具体名称需分别检查。 |
| `auto_ptr` | C++11 弃用；用 `unique_ptr`，显式移动所有权（§11.2.1）。 | C++17 移除 auto_ptr。 |
| `register` 存储类说明符 | C++11 弃用，不应依赖它指挥优化。 | C++17 移除其说明符用法，该词仍保留。 |
| 对 `bool` 使用 `++` | C++11 弃用；用明确布尔赋值。 | C++17 移除该操作。 |

C++11 还移除很少使用的模板 export 机制，原因是复杂且主要厂商未实现。

**C++20 补充：**`export` 用于模块导出，含义不同。下例运行安全替代写法；unique_ptr 移动后源为空，任意容器未必如此。

示例：[14_02_03_unique_ptr_move_and_boolean_assignment.cpp](../examples/14_history_and_compatibility/14_02_03_unique_ptr_move_and_boolean_assignment.cpp)。最低标准：C++11。

```cpp
// 对应《A Tour of C++》§14.2.3（Deprecated Features）；原书第 160 页。
// 运行 C++11 对历史弃用设施的替代写法；不用旧 auto_ptr、register 存储类说明符或 bool++。

#include <cassert>
#include <iostream>
#include <memory>
#include <utility>

int main()
{
    // 字符串字面量不能写入，const char* 只提供只读访问；它不负责释放字面量。
    const char* text = "read only";
    // 用 unique_ptr 管理唯一所有权，new 创建的 int 立即被资源句柄接管。
    // auto_ptr 在 C++11 弃用、C++17 移除；unique_ptr 用显式移动代替复制时转移所有权。
    // C++14 才加入 make_unique；当前示例保持 C++11 可用写法。
    std::unique_ptr<int> first{new int{7}};
    // 必须显式移动 unique_ptr，不能复制；移动后 first 保证为空，second 负责最终 delete。
    std::unique_ptr<int> second = std::move(first);
    bool ready = false;
    // 布尔状态用赋值明确表达，不使用 C++11 弃用、C++17 移除的 bool 自增。
    ready = true;
    // 检查源句柄为空、目标仍持有值及布尔赋值结果；不推测任意类型的移动后状态。
    assert(!first && *second == 7 && ready);
    std::cout << text << " value=" << *second
              << " ready=" << std::boolalpha << ready << '\n';
}
```

实际输出（C++23；C++11 结果一致）：

```text
read only value=7 ready=true
```

运行方式：

```bash
clang++ -std=c++23 -Wall -Wextra -Wpedantic -Wshadow -Werror -pthread examples/14_history_and_compatibility/14_02_03_unique_ptr_move_and_boolean_assignment.cpp -o /tmp/14_02_03_unique_ptr_move_and_boolean_assignment
/tmp/14_02_03_unique_ptr_move_and_boolean_assignment
```

### 14.2.4 类型转换（Casts）

原书第 161—161 页；PDF 第 172—172 页。

具名转换（named casts）明确显示转换意图。作者主张限制 C 风格转换；它并未被 C++11 或 C++23 标准弃用。

| 转换 | 原书意图与边界 |
|---|---|
| `static_cast` | 明确的常规转换，如从确实指向 Widget 的 void 指针还原类型，或满足前提的基类到派生类转换。向下转型不自动检查真实动态类型。 |
| `reinterpret_cast` | 低层重新解释，如把整数地址 `0xFF00` 转为设备指针；依赖平台与环境，普通程序不可任意解引用。`0x` 表示十六进制。 |
| `const_cast` | 调整 const 限定。原书把字符串字面量转换为 char 指针来说明危险；若写入字面量则是未定义行为。仅当底层对象本来可写时才可通过去 const 后的访问修改它。 |
| `dynamic_cast` | 类层次中需要运行期检查的转换应优先用它（§4.5.3），失败可由空指针或异常表示。 |

必要时可组合具名转换，完成原先用 C 风格转换执行的操作。多数高层代码不需要显式转换；出现转换时，应检查能否更好地保留类型。

作者建议 `narrow_cast<T>(v)` 检查能否无损表示，失败时抛异常。它不是 C++11 的标准库函数。

下例检查 long long 到 int 的范围，并从 void 指针恢复真实对象类型。转换本身不提供动态类型检查。

`numeric_limits<T>::digits` 不含符号位。仅在 long long 更宽时构造越界输入；等宽环境跳过，避免有符号溢出。

实际输出来自当前平台。等宽环境的第二行会是 `no wider source type; failure demo skipped`。

**原书片段与补全。** 原书的三个转换分别使用 `pv`、设备地址 `0xFF00` 与字符串字面量。下面以注释保留原例，避免把设备地址或只读字符当成可写存储；原页 `reintrepret_cast` 拼写应更正为 `reinterpret_cast`。`Widget`、`Device_driver` 均为原书未补定义的用户类型。

```cpp
// 原书：Widget* pw = static_cast<Widget*>(pv);
// 原书（拼写更正）：auto dd = reinterpret_cast<Device_driver*>(0xFF00);
// 原书：char* pc = const_cast<char*>("Casts are inherently dangerous");
// 未定义行为：若通过 pc 写入上述字符串字面量。
// 设备指针仅在平台规定该地址可访问且满足类型条件时使用；此处不解引用。
```

示例：[14_02_04_checked_narrowing_and_pointer_casts.cpp](../examples/14_history_and_compatibility/14_02_04_checked_narrowing_and_pointer_casts.cpp)。最低标准：C++11。

```cpp
// 对应《A Tour of C++》§14.2.4（Casts）；原书第 161 页。
// 具名转换必须满足对象与范围前提；越界演示先检查源类型的值位数。

#include <cassert>
#include <iostream>
#include <limits>
#include <stdexcept>

int narrow_integer(long long value)
{
    // 转换前与 int 的上下界比较；已超范围就抛异常，而不是先窄化再观察丢失的信息。
    if (value < std::numeric_limits<int>::min()
        || value > std::numeric_limits<int>::max())
        throw std::range_error{"integer out of range"};
    // 只有范围检查通过才执行静态转换；普通 static_cast 本身不提供这种抛异常的检查。
    return static_cast<int>(value);
}

struct Widget { int value; };

int main()
{
    Widget widget{7};
    // void* 暂时丢失静态类型，不改变 widget 对象的类型、地址或生命周期，也不获得所有权。
    void* erased = &widget;
    // 恢复正确类型的前提是 erased 确实来自仍存活的 Widget；转换不会动态检查这个前提。
    Widget* recovered = static_cast<Widget*>(erased);
    const int narrowed = narrow_integer(42);
    assert(recovered == &widget && narrowed == 42);
    std::cout << "value=" << recovered->value << " narrow=" << narrowed << '\n';
    // digits 是不含符号位的值位数，标准允许 int 与 long long 同宽，不能假定 int 是 32 位。
    if (std::numeric_limits<long long>::digits > std::numeric_limits<int>::digits) {
        // 先确认源类型更宽，再构造 int 范围外、long long 范围内的值。
        long long outside = std::numeric_limits<int>::min();
        // 先确认 long long 更宽，递减才仍处于源类型范围内，同时落到 int 最小值以下。
        --outside;
        try {
            narrow_integer(outside);
            // 如果本应超范围的转换没有抛异常，用非零退出标记验证失败。
            return 1;
        } catch (const std::range_error& error) {
            std::cout << error.what() << '\n';
        }
    } else {
        // 等宽平台没有这里需要的更宽整数输入，跳过失败演示而不是构造有符号溢出。
        std::cout << "no wider source type; failure demo skipped\n";
    }
}
```

实际输出（C++23；C++11 结果一致）：

```text
value=7 narrow=42
integer out of range
```

运行方式：

```bash
clang++ -std=c++23 -Wall -Wextra -Wpedantic -Wshadow -Werror -pthread examples/14_history_and_compatibility/14_02_04_checked_narrowing_and_pointer_casts.cpp -o /tmp/14_02_04_checked_narrowing_and_pointer_casts
/tmp/14_02_04_checked_narrowing_and_pointer_casts
```

## 14.3 C/C++ 兼容性（C/C++ Compatibility）

原书第 161—162 页；PDF 第 172—173 页。

原书认为多数差异源于 C++ 的类型检查，编写良好的 C 代码常可作为 C++ 编译。写作时 C11 很新，实际代码多为 Classic C 或 C99。

C99/C++11 不兼容项见标准附录 C。原书“除少量例外外是 C11 超集”的说法只概括两者很大的公共部分。

**语义限定：**C++ 不是 C11 的严格超集。两者有各自语法与语义；代码在一种语言中编译成功，不证明它在另一种语言中合法或行为一致。

迁移需选定标准，检查类型、声明、初始化、链接和运行行为。编译器能发现许多差异，不能发现全部语义差别。

C 实现可继续用 C 编译，再通过 `extern "C"` 声明与 C++ 代码连接。下例只验证一个 C++ 翻译单元；跨语言调用还需匹配 ABI。

示例：[14_03_c_linkage_integer_interface.cpp](../examples/14_history_and_compatibility/14_03_c_linkage_integer_interface.cpp)。最低标准：C++11。

```cpp
// 对应《A Tour of C++》§14.3（C/C++ Compatibility）；原书第 161 页。
// 以 C 链接接口说明公共部分与边界；C++ 并非 C11 的严格超集。

#include <cassert>
#include <iostream>

// extern "C" 指定函数的语言链接，不取消 C++ 对参数和返回值的类型检查。
// 跨 C/C++ 调用仍要求声明一致、目标 ABI 兼容；此文件只展示一个 C++ 翻译单元的接口。
extern "C" int add_values(int first, int second)
{
    // 接口只传整数值，不跨边界暴露 C++ 容器、类布局或所有权；示例输入的加法不会溢出。
    return first + second;
}

int main()
{
    // C++ 调用 C 链接函数仍需匹配两个 int 参数，不因 C 链接而允许错误签名。
    const int result = add_values(2, 3);
    // 检查函数行为，不能从这一单文件结果推出所有 C 源码都可直接作为 C++ 编译。
    assert(result == 5);
    std::cout << "C-linkage result=" << result << '\n';
}
```

实际输出（C++23；C++11 结果一致）：

```text
C-linkage result=5
```

运行方式：

```bash
clang++ -std=c++23 -Wall -Wextra -Wpedantic -Wshadow -Werror -pthread examples/14_history_and_compatibility/14_03_c_linkage_integer_interface.cpp -o /tmp/14_03_c_linkage_integer_interface
/tmp/14_03_c_linkage_integer_interface
```

### 14.3.1 C 与 C++ 是兄弟语言（C and C++ Are Siblings）

原书第 162—163 页；PDF 第 173—174 页。

ISO C 与 ISO C++ 是 Classic C 的两个主要后继。它们以不同速度、方向演进，传统 C 风格的支持也有差别。

不兼容问题会影响同时使用两种语言、跨语言调用库，以及开发语言实现和工具的人员。

| 原书家族图 | 分支 |
|---|---|
| 1967 年 | BCPL 经 B 影响 K&R C；Simula 的类机制影响 C with Classes。 |
| 1978 年 | K&R C 延伸为 Classic C。 |
| C++ 分支 | C with Classes（1980）、早期 C++（1985）、ARM（1989）、C++98、C++11。 |
| C 分支 | C89、C99、C11。 |
| 图线 | 实线表示大量继承，虚线表示主要借用，点线表示次要借用。 |

两者保留 Classic C 的主要部分，但都不与它完全兼容。“Classic C”来自 Ritchie 终端贴纸，指 K&R C 加枚举和结构体赋值。

BCPL、C89 资料见 [Richards,1980]、[C,1990]。原书用不按比例的集合图说明组合差异，并给出下列例子。

| 原图区域标签 | 原书举例 |
|---|---|
| 仅 C89 | 调用尚未声明的函数。 |
| 仅 C99 | 变长数组 VLA。 |
| 仅 C++ | 模板。 |
| C89 与 C99 | Algol 风格函数定义。 |
| C89 与 C++ | 把 C99 关键字 restrict 当作标识符。 |
| C++ 与 C99 | `//` 注释。 |
| C89、C++、C99 | struct。 |
| 仅 C++11 | 通过右值引用 `&&` 实现移动语义。 |
| 仅 C11 | `_Generic` 类型泛化表达式。 |
| C++11 与 C11 | 原子操作，但接口与规则需按各自标准检查。 |

**图表限定：**“仅”是原书示意标签，不是全部版本的排他分类。C11 的 VLA 支持可选，且保留 `//`；C++ 也接受带参数类型的普通函数定义。

表中保留 “Algol-style”，不据此推断 C++ 禁止这种定义。

不兼容并非都由 C++ 改动 C 引起。C 的某些设施是在 C++ 已广泛使用、甚至已完成标准化之后，才按不同规则加入的。

原书举出对象指针与 void 指针赋值、全局 const 链接性，以及 inline 细节。

**方向澄清：**两者都支持对象指针到 void 指针；主要差异是反向隐式转换。全局 const 在 C 通常是外部链接，C++ 通常是内部链接。

下例使用两种语言共有的结构体语法、按值参数和显式类型声明。

示例：[14_03_01_struct_copy_and_value_parameters.cpp](../examples/14_history_and_compatibility/14_03_01_struct_copy_and_value_parameters.cpp)。最低标准：C++11。

```cpp
// 对应《A Tour of C++》§14.3.1（C and C++ Are Siblings）；原书第 162 页。
// 在兄弟语言的公共部分展示结构体、按值参数与复制；完整程序仍使用 C++ 标准库。

#include <cassert>
#include <iostream>

// 这种只含整数成员的结构体语法可见于 C 与 C++；公共语法不等于两语言所有规则相同。
struct Point {
    int x;
    int y;
};

// 保留 struct Point 写法并显式写出参数类型，不依赖旧式 C 的隐式声明规则。
// 参数按值传入，函数使用自己的 Point 副本，不修改调用者。
int coordinate_sum(struct Point point)
{
    return point.x + point.y;
}

int main()
{
    // 按成员顺序聚合初始化 x、y，两个成员都有明确初值。
    struct Point point = {2, 3};
    // 结构体复制逐成员复制两个整数，不需手写内存复制或指针算术。
    struct Point copy = point;
    const int result = coordinate_sum(copy);
    // 只验证公共风格的结构体行为；完整文件使用 iostream 和 <cassert>，仍按 C++ 构建。
    assert(result == 5);
    std::cout << "struct copy sum=" << result << '\n';
}
```

实际输出（C++23；C++11 结果一致）：

```text
struct copy sum=5
```

运行方式：

```bash
clang++ -std=c++23 -Wall -Wextra -Wpedantic -Wshadow -Werror -pthread examples/14_history_and_compatibility/14_03_01_struct_copy_and_value_parameters.cpp -o /tmp/14_03_01_struct_copy_and_value_parameters
/tmp/14_03_01_struct_copy_and_value_parameters
```

### 14.3.2 兼容性问题（Compatibility Problems）

原书第 163—164 页；PDF 第 174—175 页。

细微的不兼容问题可以逐项处理。无须改写的 C 片段可继续由 C 编译，再通过 `extern "C"` 连接。

| 主要问题 | 后续小节 |
|---|---|
| 设计与编程风格 | §14.3.2.1。 |
| void 指针隐式转具体类型指针 | §14.3.2.2。 |
| C 标识符与 C++ 关键字冲突 | §14.3.2.3。 |
| C/C++ 编译片段链接不一致 | §14.3.2.4。 |

先统一函数原型和标准头文件，再检查名称、类型、资源及边界。改用 C++ 编译器不会自动消除泄漏、溢出或错误处理中的遗漏。

下例由 vector 管理存储，再向 C 风格接口传入借用指针和元素数量。数量为零时不访问指针，非零时必须指向足够多的有效元素。

示例：[14_03_02_vector_data_at_c_boundary.cpp](../examples/14_history_and_compatibility/14_03_02_vector_data_at_c_boundary.cpp)。最低标准：C++11。

```cpp
// 对应《A Tour of C++》§14.3.2（Compatibility Problems）；原书第 163 页。
// 由 C++ 容器管理内存，在 C 风格接口边界传只读指针与元素数量。

#include <cassert>
#include <cstddef>
#include <iostream>
#include <vector>

// C 链接不替调用者验证长度；count 必须不超过 values 所指连续范围的元素数量。
// C 端需有参数类型与目标 ABI 一致的声明，不能直接把 C++ 的 std::vector 放进这个接口。
extern "C" int sum_buffer(const int* values, std::size_t count)
{
    int total = 0;
    // 按给定数量访问；count 为 0 时循环体不执行，因此下面的空指针只用于空区间。
    for (std::size_t index = 0; index < count; ++index) total += values[index];
    return total;
}

int main()
{
    // vector 拥有并释放存储；接口中的 const int* 只是借用，不能释放或修改这些元素。
    const std::vector<int> values{2, 4, 6};
    // data 与 size 成对取自同一容器；调用期间容器存活且不扩容，指针保持有效。
    const int result = sum_buffer(values.data(), values.size());
    // 同时检查正常输入和空区间边界，不能把 nullptr 合法推广为非零 count 也可访问。
    const int empty_result = sum_buffer(nullptr, 0);
    assert(result == 12 && empty_result == 0);
    static_cast<void>(empty_result); // NDEBUG 下仍执行空区间调用。
    std::cout << "buffer sum=" << result << '\n';
}
```

实际输出（C++23；C++11 结果一致）：

```text
buffer sum=12
```

运行方式：

```bash
clang++ -std=c++23 -Wall -Wextra -Wpedantic -Wshadow -Werror -pthread examples/14_history_and_compatibility/14_03_02_vector_data_at_c_boundary.cpp -o /tmp/14_03_02_vector_data_at_c_boundary
/tmp/14_03_02_vector_data_at_c_boundary
```

#### 14.3.2.1 风格问题（Style Problems）

原书第 164—165 页；PDF 第 175—176 页。

C 风格常使用大量指针、数组和宏。资源与错误处理依赖手工约定，在大程序中难以一致维护。

逐行转为 C++ 可增加检查。作者说每次迁移都发现了错误；但若结构不变，泄漏、越界和错误处理中的遗漏仍然存在。

主要收益来自结构调整。以下保留原书 10 条迁移建议。

| 序号 | 建议 |
|---|---|
| 1 | 不要只把 C++ 当作增加了设施的 C；应采用适合 C++ 的设计和实现方式。 |
| 2 | 从标准库学习：字符串复制用 `=`，比较用 `==`，代替 strcpy、strcmp。 |
| 3 | 常量用 const、constexpr、enum；函数用 inline；函数和类型族用模板；用命名空间隔离名字。inline 不保证消除调用成本。 |
| 4 | 用到变量时再声明，并立即初始化；声明可在语句位置、for 初始化器和条件中。 |
| 5 | 用对象分配或资源封装代替 malloc；不要只改成裸 new/delete。用 vector 替代 realloc。 |
| 6 | 仅在必要的低层实现中使用 void 指针、union 和转换；它们会削弱类型检查，有时还会影响性能。 |
| 7 | 必须转换时，用适当的具名转换说明意图。 |
| 8 | 减少裸数组和 C 字符串，优先 string、array、vector；不重复实现标准库已有设施。 |
| 9 | 除专门内存管理和简单数组遍历外，避免指针算术。 |
| 10 | 不假定绕开类、模板、异常的 C 风格代码更快；标准库方案常更短，性能仍须测量。 |

示例用 string 复制、比较，用 vector 的 reserve/push_back 管理增长，再用标准算法求和。

示例：[14_03_02_01_string_copy_and_vector_growth.cpp](../examples/14_history_and_compatibility/14_03_02_01_string_copy_and_vector_growth.cpp)。最低标准：C++11。

```cpp
// 对应《A Tour of C++》§14.3.2.1（Style Problems）；原书第 164 页。
// 迁移 C 风格时改进字符串、动态存储和算法结构，不只逐行替换分配函数。

#include <cassert>
#include <iostream>
#include <numeric>
#include <string>
#include <vector>

int main()
{
    const std::string source = "C++";
    // string 的值复制代替 strcpy；容器负责字符存储，复制目标不会共享可写字符数组。
    std::string copy = source;
    std::vector<int> values;
    // reserve 只预留容量，不建立三个元素，也不改变 size；这里先规划后续插入量。
    values.reserve(3);
    // push_back 才创建元素并增加 size，容器自动处理后续内存释放，不手写 realloc/free。
    for (int value : {1, 2, 3}) values.push_back(value);
    // 标准 accumulate 表达求和意图，初值 0 决定整数累加类型；这里只处理有界的示例值。
    const int sum = std::accumulate(values.begin(), values.end(), 0);
    // string 的 == 比较字符内容，不比较缓冲区地址；断言同时检查值复制与累加。
    assert(copy == source && sum == 6);
    std::cout << "copy=" << copy << " sum=" << sum << '\n';
}
```

实际输出（C++23；C++11 结果一致）：

```text
copy=C++ sum=6
```

运行方式：

```bash
clang++ -std=c++23 -Wall -Wextra -Wpedantic -Wshadow -Werror -pthread examples/14_history_and_compatibility/14_03_02_01_string_copy_and_vector_growth.cpp -o /tmp/14_03_02_01_string_copy_and_vector_growth
/tmp/14_03_02_01_string_copy_and_vector_growth
```

#### 14.3.2.2 void 指针（void∗）

原书第 165—165 页；PDF 第 176—176 页。

C 允许 void 指针隐式转为对象指针，C++ 不允许。原书 `int* p = malloc(n*sizeof(int))` 在 C++ 中缺少显式转换。

纯 C++ 应优先容器或资源对象。原书把 char 地址转成 int 指针并写入；错误类型访问是未定义行为，还可能不满足对齐要求或造成越界。

补上转换并不能改变底层对象的真实类型。标准不保证该地址一定未对齐，也不保证 int 一定比 char 占更多字节；仅类型不匹配这一点，就足以说明该访问不合法。

维护公共分配接口时，原书建议转换 malloc 结果。还需检查大小、失败、寿命和释放方式；malloc/free 不可与 new/delete 混用。

下例恢复真实且存活的 int 对象，合法写回其值；不执行原书的错误类型访问。

**原书片段与补全。** 原书从 `malloc` 的结果与 `char` 对象说明 void 指针规则。依赖 `<cstdlib>`；保留错误性质，不执行错误类型写入。完整程序另演示恢复真实 int 对象。

```cpp
// 编译错误：C++ 不允许 malloc 返回的 void* 隐式转换为 int*。
// int* p = std::malloc(n*sizeof(int));
// 编译错误：C++ 不允许下列隐式 void* 到 int* 转换。
// char ch; void* pv = &ch; int* pi = pv;
// 未定义行为：即使显式转为 int*，*pi = 666 也不是合法的 char 对象访问。
```

示例：[14_03_02_02_void_pointer_type_restoration.cpp](../examples/14_history_and_compatibility/14_03_02_02_void_pointer_type_restoration.cpp)。最低标准：C++11。

```cpp
// 对应《A Tour of C++》§14.3.2.2（void∗）；原书第 165 页。
// 解释 C++ 不允许 void* 隐式恢复对象指针；显式转换也必须匹配真实对象。

#include <cassert>
#include <iostream>

int main()
{
    // 底层对象是仍存活且可写的 int，后续恢复与写入都依赖这个前提。
    int value = 7;
    // int* 到 void* 可隐式转换，但不代表 void* 可以在 C++ 中隐式变回 int*。
    // 这个观察指针不管理 value 的生命周期，也不拥有需要 delete 的资源。
    void* erased = &value;
    // 用 static_cast 明确恢复已知的原类型；若原来指向 char，仅补上转换仍不能合法写入 int。
    int* restored = static_cast<int*>(erased);
    // 指针指向原 int，本次写入影响 value；这里没有错误类型、越界或对齐不满足的访问。
    *restored = 9;
    // 同时检查地址身份与写回结果，不用未定义行为的运行表现来证明转换规则。
    assert(restored == &value && value == 9);
    std::cout << "restored value=" << value << '\n';
}
```

实际输出（C++23；C++11 结果一致）：

```text
restored value=9
```

运行方式：

```bash
clang++ -std=c++23 -Wall -Wextra -Wpedantic -Wshadow -Werror -pthread examples/14_history_and_compatibility/14_03_02_02_void_pointer_type_restoration.cpp -o /tmp/14_03_02_02_void_pointer_type_restoration
/tmp/14_03_02_02_void_pointer_type_restoration
```

#### 14.3.2.3 C++ 关键字（C++ Keywords）

原书第 165—166 页；PDF 第 176—177 页。

C 标识符若与 C++ 关键字冲突，如 class、new，迁移时必须改名。下表保留 C++11 与当时 C 标准的原书清单。

| 原书列出的 C++ 关键字（分行仅为排版） |
|---|
| alignas、alignof、and、and_eq、asm、bitand |
| bitor、bool、catch、char16_t、char32_t、class |
| compl、const_cast、constexpr、decltype、delete、dynamic_cast |
| explicit、false、friend、inline、mutable、namespace |
| new、noexcept、not、not_eq、nullptr、operator |
| or_eq、private、protected、public、reinterpret_cast、static_assert |
| static_cast、template、this、thread_local、throw、true |
| try、typeid、typename、using、virtual、wchar_t |
| xor、xor_eq |

**表格限定：**C99 已采用 inline，所以它不属于 C99/C11 的“非 C 关键字”。第一张表未列出 or，第二张表则列出了它；原表不是当前完整的关键字表。

原书说 export 保留供未来使用；C++20 已将其用于模块。后续 C 标准也改变关键字集合。

| 原书列出的“在 C 标准头文件中可作为宏”的词 |
|---|
| and、and_eq、bitand、bitor、bool、compl、false、not、not_eq |
| or、or_eq、true、wchar_t、xor、xor_eq |

在相应 C 头文件中，宏可按规则用 `#ifdef` 查询或重新定义。C++ 固有关键字不具有这种宏性质。

wchar_t 在 C 中由头文件提供 typedef，原书将它列入宏表并不准确。具体词的性质需结合 C 版本和头文件检查。

下例用 class_name、new_value 避开冲突，并由 unique_ptr 管理对象。

示例：[14_03_02_03_keyword_safe_member_names.cpp](../examples/14_history_and_compatibility/14_03_02_03_keyword_safe_member_names.cpp)。最低标准：C++11。

```cpp
// 对应《A Tour of C++》§14.3.2.3（C++ Keywords）；原书第 165 页。
// 迁移 C 标识符时避开 C++ 关键字，并用类封装值与读取接口。

#include <cassert>
#include <iostream>
#include <memory>
#include <string>

// class 在 C++ 中是关键字，不能作为变量名；class_name 只是普通标识符，不发生冲突。
class Record {
public:
    // 参数用 new_value 避开 new 关键字；初始化按成员声明顺序进行。
    Record(std::string class_name, int new_value)
        : class_name_{class_name}, value_{new_value} {}
    // 返回成员的只读引用，避免复制；引用只在 Record 存活且该成员未失效时可使用。
    const std::string& class_name() const { return class_name_; }
    int value() const { return value_; }
private:
    // 对象拥有 string 的字符存储，private 让调用者通过接口读取，而非随意更改成员。
    std::string class_name_;
    int value_;
};

int main()
{
    // new 是正常的分配表达式，资源立即交给 unique_ptr；这里保持 C++11 的构造方式。
    std::unique_ptr<Record> record{new Record{"sample", 7}};
    // 通过仍存活的 record 句柄读取成员，检查改名后的接口行为及所保存的值。
    assert(record->class_name() == "sample" && record->value() == 7);
    std::cout << record->class_name() << '=' << record->value() << '\n';
}
```

实际输出（C++23；C++11 结果一致）：

```text
sample=7
```

运行方式：

```bash
clang++ -std=c++23 -Wall -Wextra -Wpedantic -Wshadow -Werror -pthread examples/14_history_and_compatibility/14_03_02_03_keyword_safe_member_names.cpp -o /tmp/14_03_02_03_keyword_safe_member_names
/tmp/14_03_02_03_keyword_safe_member_names
```

#### 14.3.2.4 链接（Linkage）

原书第 166—166 页；PDF 第 177—177 页。

C/C++ 实现常采用不同链接规则。C++ 支持同名重载，如两个 open；链接器通常用不同外部符号区分。

名字修饰形式由实现和 ABI 决定。C++ 声明中的 `extern "C"` 指定 C 链接，可连接 C 或 C++ 编译的定义。

原书用 `extern "C" double sqrt(double)` 举例。实际使用标准库函数时，应包含正确头文件，避免自行重新声明。

同一名字不能提供多组不同的 C 链接重载。参数与返回值仍按 C++ 规则检查，链接说明不取消类型检查。

跨语言接口须采用两种语言都支持且 ABI 匹配的类型。异常不能穿越未约定的 C 边界。

下例用自定义整数接口验证声明和定义一致。它只含一个 C++ 翻译单元；跨语言构建需另行验证。

**原书片段与补全。** 原书的 C 链接声明如下。它是链接规则片段，生产代码调用标准 `sqrt` 时包含 `<cmath>`，不要自行补声明；完整示例用自定义整数接口验证相同的声明与定义关系。

```cpp
// 原书声明片段：extern "C" double sqrt(double);
// 实际标准数学接口应由 <cmath> 提供，不在示例中重新声明。
```

示例：[14_03_02_04_c_linkage_declaration_and_definition.cpp](../examples/14_history_and_compatibility/14_03_02_04_c_linkage_declaration_and_definition.cpp)。最低标准：C++11。

```cpp
// 对应《A Tour of C++》§14.3.2.4（Linkage）；原书第 166 页。
// 区分函数声明、定义与语言链接；C 链接保持参数检查且不支持同名重载。

#include <cassert>
#include <iostream>

// 链接说明块给其中的函数声明 C 语言链接，不创建新的名字空间或放宽 C++ 类型检查。
extern "C" {
    // 声明提供参数与返回类型；不同翻译单元中的 C 调用方也必须使用匹配的声明。
    int scale_value(int value, int factor);
}

// 定义与前面的声明保持签名、链接一致；同一作用域不能再给同名 C 链接函数定义重载。
extern "C" int scale_value(int value, int factor)
{
    // 边界只传整数，不传 C++ 专有对象或异常；跨语言链接仍需双方兼容的目标 ABI。
    return value * factor;
}

int main()
{
    // 本文件同时含声明、定义与调用，检查一个 C++ 翻译单元的行为；跨工具链 ABI 需另行验证。
    const int result = scale_value(7, 3);
    assert(result == 21);
    std::cout << "scaled=" << result << '\n';
}
```

实际输出（C++23；C++11 结果一致）：

```text
scaled=21
```

运行方式：

```bash
clang++ -std=c++23 -Wall -Wextra -Wpedantic -Wshadow -Werror -pthread examples/14_history_and_compatibility/14_03_02_04_c_linkage_declaration_and_definition.cpp -o /tmp/14_03_02_04_c_linkage_declaration_and_definition
/tmp/14_03_02_04_c_linkage_declaration_and_definition
```

## 14.4 参考文献（Bibliography）

原书第 166—168 页；PDF 第 177—179 页。

下表保留原书 46 条书目。中文列翻译题名；原文保留作者、出版机构、会议、年份、标准号、ISBN、DOI 和网址。

整理时只调整 PDF 的换行、断词，以及网址中的排印波浪号。历史网址当前可用性未经检查。

| 正文与书目差别 | 处理 |
|---|---|
| [Dechev,2012] / [Dechev,2010] | 第 13 章正文与书目年份不同，保留两处记载。 |
| [Stroustrup,1987a] / [Stroustrup,1987] | 正文与书目采用不同键。 |
| [C90]、[C99]、[C11] | 对应书目 [C,1990]、[C,1999]、[C,2011]。 |
| ARM | 键为 1989，出版资料为 1990。 |
| 首版 TC++PL | 时间线为 1985，出版资料为 1986。 |
| Concepts 文献 | 属于历史研究，不能直接等同 C++20 语言约束。 |

| 引用键 | 中文题名与说明 | 原书完整书目信息 |
|---|---|---|
| [C,1990] | 《C 语言标准》：ANSI/ISO C 的定义。 | X3 Secretariat: Standard – The C Language. X3J11/90-013. ISO Standard ISO/IEC 9899-1990. Computer and Business Equipment Manufacturers Association. Washington, DC. |
| [C,1999] | 《C 语言标准》：C99。 | ISO/IEC 9899. Standard – The C Language. X3J11/90-013-1999. |
| [C,2011] | 《C 语言标准》：C11。 | ISO/IEC 9899. Standard – The C Language. X3J11/90-013-2011. |
| [C++,1998] | 《C++ 语言国际标准》：C++98。 | ISO/IEC JTC1/SC22/WG21 (editor: Andrew Koenig): International Standard – The C++ Language. ISO/IEC 14882:1998. |
| [C++,2004] | 《C++ 性能技术报告》。 | ISO/IEC JTC1/SC22/WG21 (editor: Lois Goldtwaite): Technical Report on C++ Performance. ISO/IEC TR 18015:2004(E) |
| [C++Math,2010] | 《支持数学特殊函数的 C++ 库扩展国际标准》。 | International Standard – Extensions to the C++ Library to Support Mathematical Special Functions. ISO/IEC 29124:2010. |
| [C++,2011] | 《C++ 语言国际标准》：C++11。 | ISO/IEC JTC1/SC22/WG21 (editor: Pete Pecker): International Standard – The C++ Language. ISO/IEC 14882:2011. |
| [Cox,2007] | 《正则表达式匹配可以既简洁又快速》。 | Russ Cox: Regular Expression Matching Can Be Simple And Fast. January 2007. swtch.com/~rsc/regexp/regexp1.html. |
| [Dahl,1970] | 《SIMULA 公共基础语言》。 | O-J. Dahl, B. Myrhaug, and K. Nygaard: SIMULA Common Base Language. Norwegian Computing Center S-22. Oslo, Norway. 1970. |
| [Dechev,2010] | 《理解并有效避免基于描述符的无锁设计中的 ABA 问题》。 | D. Dechev, P. Pirkelbauer, and B. Stroustrup: Understanding and Effectively Preventing the ABA Problem in Descriptor-based Lock-free Designs. 13th IEEE Computer Society ISORC 2010 Symposium. May 2010. |
| [DosReis,2006] | 《规定 C++ Concepts》：历史约束设计提案。 | Gabriel Dos Reis and Bjarne Stroustrup: Specifying C++ Concepts. POPL06. January 2006. |
| [Ellis,1989] | 《C++ 注释参考手册》（ARM）。 | Margaret A. Ellis and Bjarne Stroustrup: The Annotated C++ Reference Manual. Addison-Wesley. Reading, Mass. 1990. ISBN 0-201-51459-1. |
| [Friedl,1997] | 《精通正则表达式》。 | Jeffrey E. F. Friedl: Mastering Regular Expressions. O’Reilly Media. Sebastopol, California. 1997. ISBN 978-1565922570. |
| [Gregor,2006] | 《Concepts：C++ 泛型编程的语言支持》。 | Douglas Gregor et al.: Concepts: Linguistic Support for Generic Programming in C++. OOPSLA’06. |
| [Ichbiah,1979] | 《Ada 编程语言设计原理》。 | Jean D. Ichbiah et al.: Rationale for the Design of the ADA Programming Language. SIGPLAN Notices. Vol. 14, No. 6. June 1979. |
| [Kernighan,1978] | 《C 程序设计语言》，第一版。 | Brian W. Kernighan and Dennis M. Ritchie: The C Programming Language. Prentice Hall. Englewood Cliffs, New Jersey. 1978. |
| [Kernighan,1988] | 《C 程序设计语言》，第二版。 | Brian W. Kernighan and Dennis M. Ritchie: The C Programming Language, Second Edition. Prentice-Hall. Englewood Cliffs, New Jersey. 1988. ISBN 0-13-110362-8. |
| [Knuth,1968] | 《计算机程序设计艺术》。 | Donald E. Knuth: The Art of Computer Programming. Addison-Wesley. Reading, Massachusetts. 1968. |
| [Koenig,1990] | 《C++ 异常处理》，修订稿。 | A. R. Koenig and B. Stroustrup: Exception Handling for C++ (revised). Proc USENIX C++ Conference. April 1990. |
| [Maddock,2009] | 《Boost.Regex》：Boost 正则表达式库。 | John Maddock: Boost.Regex. www.boost.org. 2009. |
| [Orwell,1949] | 《一九八四》：原书引用其附录的文字游戏。 | George Orwell: 1984. Secker and Warburg. London. 1949. |
| [Paulson,1996] | 《面向实用程序员的 ML》。 | Larry C. Paulson: ML for the Working Programmer. Cambridge University Press. Cambridge. 1996. ISBN 0-521-56543-X. |
| [Richards,1980] | 《BCPL：语言与编译器》。 | Martin Richards and Colin Whitby-Strevens: BCPL – The Language and Its Compiler. Cambridge University Press. Cambridge. 1980. ISBN 0-521-21965-5. |
| [Stepanov,1994] | 《标准模板库》。 | Alexander Stepanov and Meng Lee: The Standard Template Library. HP Labs Technical Report HPL-94-34 (R. 1). 1994. |
| [Stroustrup,1982] | 《类：C 语言的抽象数据类型设施》；C with Classes 的首次公开说明。 | B. Stroustrup: Classes: An Abstract Data Type Facility for the C Language. Sigplan Notices. January 1982. The ﬁrst public description of ‘‘C with Classes.’’ |
| [Stroustrup,1984] | 《C++ 运算符重载》。 | B. Stroustrup: Operator Overloading in C++. Proc. IFIP WG2.4 Conference on System Implementation Languages: Experience & Assessment. September 1984. |
| [Stroustrup,1985] | 《C++ 可扩展 I/O 设施》。 | B. Stroustrup: An Extensible I/O Facility for C++. Proc. Summer 1985 USENIX Conference. |
| [Stroustrup,1986] | 《C++ 程序设计语言》，第一版。 | B. Stroustrup: The C++ Programming Language. Addison-Wesley. Reading, Massachusetts. 1986. ISBN 0-201-12078-X. |
| [Stroustrup,1987] | 《C++ 多重继承》。 | B. Stroustrup: Multiple Inheritance for C++. Proc. EUUG Spring Conference. May 1987. |
| [Stroustrup,1987b] | 《支持协程风格编程的一组 C 类》。 | B. Stroustrup and J. Shopiro: A Set of C Classes for Co-Routine Style Programming. Proc. USENIX C++ Conference. Santa Fe, New Mexico. November 1987. |
| [Stroustrup,1988] | 《C++ 参数化类型》。 | B. Stroustrup: Parameterized Types for C++. Proc. USENIX C++ Conference, Denver. 1988. |
| [Stroustrup,1991] | 《C++ 程序设计语言》，第二版。 | B. Stroustrup: The C++ Programming Language (Second Edition). Addison-Wesley. Reading, Massachusetts. 1991. ISBN 0-201-53992-6. |
| [Stroustrup,1993] | 《C++ 历史：1979—1991》。 | B. Stroustrup: A History of C++: 1979-1991. Proc. ACM History of Programming Languages conference (HOPL-2). ACM Sigplan Notices. Vol 28, No 3. 1993. |
| [Stroustrup,1994] | 《C++ 的设计与演化》（D&E）。 | B. Stroustrup: The Design and Evolution of C++. Addison-Wesley. Reading, Mass. 1994. ISBN 0-201-54330-3. |
| [Stroustrup,1997] | 《C++ 程序设计语言》，第三版及 2000 年特别精装版。 | B. Stroustrup: The C++ Programming Language, Third Edition. Addison-Wesley. Reading, Massachusetts. 1997. ISBN 0-201-88954-4. Hardcover (‘‘Special’’) Edition. 2000. ISBN 0-201-70073-5. |
| [Stroustrup,2002] | 《C 与 C++：兄弟语言》《C 与 C++：支持兼容性的论证》《C 与 C++：兼容性案例研究》。 | B. Stroustrup: C and C++: Siblings, C and C++: A Case for Compatibility, and C and C++: Case Studies in Compatibility. The C/C++ Users Journal. July-September 2002. www.stroustrup.com/papers.html. |
| [Stroustrup,2007] | 《在现实世界中、为现实世界演进语言：C++ 1991—2006》。 | B. Stroustrup: Evolving a language in and for the real world: C++ 1991-2006. ACM HOPL-III. June 2007. |
| [Stroustrup,2009] | 《程序设计：使用 C++ 的原理与实践》。 | B. Stroustrup: Programming – Principles and Practice Using C++. Addison-Wesley. 2009. ISBN 0-321-54372-6. |
| [Stroustrup,2010] | 《C++11 常见问题》。 | B. Stroustrup: The C++11 FAQ. www.stroustrup.com/C++11FAQ.html. |
| [Stroustrup,2012a] | 《STL 的 Concept 设计》。 | B. Stroustrup and A. Sutton: A Concept Design for the STL. WG21 Technical Report N3351==12-0041. January 2012. |
| [Stroustrup,2012b] | 《基础设施的软件开发》。 | B. Stroustrup: Software Development for Infrastructure. Computer. January 2012. doi:10.1109/MC.2011.353. |
| [Stroustrup,2013] | 《C++ 程序设计语言》，第四版。 | B. Stroustrup: The C++ Programming Language (Fourth Edition). Addison-Wesley. 2013. ISBN 0-321-56384-0. |
| [Sutton,2011] | 《C++ Concept 库的设计》。 | A. Sutton and B. Stroustrup: Design of Concept Libraries for C++. Proc. SLE 2011 (International Conference on Software Language Engineering). July 2011. |
| [WG21] | ISO SC22/WG21 C++ 语言标准委员会文档档案。 | ISO SC22/WG21 The C++ Programming Language Standards Committee: Document Archive. www.open-std.org/jtc1/sc22/wg21. |
| [Williams,2012] | 《C++ 并发实战：实用多线程》。 | Anthony Williams: C++ Concurrency in Action – Practical Multithreading. Manning Publications Co. ISBN 978-1933988771. |
| [Woodward,1974] | 《Algol 68-R 用户指南》。 | P. M. Woodward and S. G. Bond: Algol 68-R Users Guide. Her Majesty’s Stationery Ofﬁce. London. 1974. |

查阅资料时，需区分标准契约、实现文档和运行结果。普通 sort 不保证比较等价元素保持原顺序；有此要求时用 stable_sort。

下例验证相等键的稳定排序，不用一次 sort 的输出推断其保证。

示例：[14_04_stable_sort_preserves_equal_key_order.cpp](../examples/14_history_and_compatibility/14_04_stable_sort_preserves_equal_key_order.cpp)。最低标准：C++11。

```cpp
// 对应《A Tour of C++》§14.4（Bibliography）；原书第 166 页。
// 从书目中的标准与算法资料回到具体契约：稳定排序保留比较等价元素的原顺序。

#include <algorithm>
#include <cassert>
#include <iostream>
#include <vector>

// key 决定排序关系，label 记录原位置；不同 label 的记录仍可以在比较器下等价。
struct Entry {
    int key;
    char label;
};

int main()
{
    std::vector<Entry> entries{{2, 'a'}, {1, 'b'}, {2, 'c'}};
    // stable_sort 保证等价元素的相对顺序不变；普通 sort 不提供这个保证。
    // vector 提供算法所需的随机访问迭代器，算法会重排元素，但不改变容器的元素数量。
    std::stable_sort(entries.begin(), entries.end(), [](const Entry& first, const Entry& second) {
        // 整数 < 构成严格弱序；比较等价是两个方向的“小于”比较都为假，而不是必须所有成员相等。
        return first.key < second.key;
    });
    // 先检查键 1 排到前面，再检查两个键 2 的 a、c 保留原顺序，验证稳定性契约。
    assert(entries[0].label == 'b' && entries[1].label == 'a' && entries[2].label == 'c');
    std::cout << "stable order:";
    for (const auto& entry : entries) std::cout << ' ' << entry.key << entry.label;
    std::cout << '\n';
}
```

实际输出（C++23；C++11 结果一致）：

```text
stable order: 1b 2a 2c
```

运行方式：

```bash
clang++ -std=c++23 -Wall -Wextra -Wpedantic -Wshadow -Werror -pthread examples/14_history_and_compatibility/14_04_stable_sort_preserves_equal_key_order.cpp -o /tmp/14_04_stable_sort_preserves_equal_key_order
/tmp/14_04_stable_sort_preserves_equal_key_order
```

## 14.5 建议（Advice）

原书第 168—170 页；PDF 第 179—181 页。

下面保留原书 20 条建议，包括第 4 条内的 10 项实践。原书以 C++11 为当时标准；应用到新工程时，也应核对所选标准和实现。

1. 本章内容在 TC++PL 第四版第 1、44 章中有更详细的说明。
2. ISO C++ 标准定义语言；原书所引为 ISO/IEC 14882:2011。
3. 学 C++ 时，不孤立地研究语言设施（§14.2.1）。
4. 很多人已使用 C++ 十年或二十年。长期使用同一环境，容易继续受早期编译器与库的限制影响。
   设施之间的关系发生变化后，过去不实用的设计也可能成为可行方案。
   因此，应重新审视基础知识，用 C++11 改进设计；具体实践见下表。

| 第 4 条的子项 | 实践 |
|---|---|
| 4.1 | 构造函数建立不变式（§3.4.2）。 |
| 4.2 | 用构造和析构成对管理资源，采用 RAII（§4.2.2）。 |
| 4.3 | 避免裸 new/delete（§4.2.2）。 |
| 4.4 | 用容器、算法，替代内置数组和临时手写算法（第 9、10 章）。 |
| 4.5 | 优先标准库，减少自行实现同类设施（第 6 章）。 |
| 4.6 | 对无法在本地处理的错误，用异常报告，而不是逐层传递错误码（§3.4）。 |
| 4.7 | 用移动语义避免复制大对象（§4.6）。 |
| 4.8 | 用 unique_ptr 管理多态对象（§11.2.1）。 |
| 4.9 | 没有唯一负责析构的所有者时，用 shared_ptr 表达共享所有权（§11.2.1）。 |
| 4.10 | 用模板保持静态类型安全、消除转换，并避免不必要的类层次（第 5 章）。 |

5. 在生产代码中使用新设施前，写小程序验证目标实现的标准符合性与性能；本章示例只验证行为，不测性能。
6. 学习时，选择能够获得的最新且完整的标准 C++ 实现。
7. C/C++ 公共子集不适合作为学习 C++ 的最佳起点（§14.3.2.1）。
8. 具名转换如 static_cast 优先于 C 风格转换（§14.2.4）。
9. 从 C 迁移到 C++ 时，先统一使用函数原型和标准头文件（§14.3.2）。
10. 把与 C++ 关键字冲突的变量改名（§14.3.2.3）。
11. 必须写 C 时，为可移植性和类型安全，尽量使用 C/C++ 公共子集（§14.3.2.1）。
12. 迁移时，malloc 结果须转为正确类型，或改成对象分配方式；纯 C++ 优先资源封装（§14.3.2.2）。
13. 从 malloc/free 转向 new/delete 时，考虑容器管理增长。用 vector、push_back、reserve 代替 realloc（§14.3.2.1）。
14. C++ 不允许整数隐式转枚举；必要时显式转换，并确保值符合程序要求。
15. 用 `<string>` 获得 std::string；`<string.h>` 是 C 风格字符串函数头文件。
16. C 标准头 `<X.h>` 通常在全局名字空间提供名称；C++ 的 `<cX>` 在 std 中提供对应名称。两者还可能在另一名字空间提供名称，不能依赖名称只存在于某一处。
17. 在 C++ 中声明 C 函数时用 extern "C"（§14.3.2.4）。
18. 优先 string，减少直接操作零结尾字符数组。
19. 优先 iostreams 而非 stdio。
20. 优先容器（例如 vector）而非内置数组。

第 8 条的原书交叉引用是 §14.2.3；实际转换小节为 §14.2.4。

示例组合不变式、容器、算法、异常和所有权。构造拒绝空输入，容器自动管理存储。

unique_ptr 移动后由新所有者获取结果；其他容器移动后不保证为空。

示例：[14_05_constructor_invariants_and_ownership_transfer.cpp](../examples/14_history_and_compatibility/14_05_constructor_invariants_and_ownership_transfer.cpp)。最低标准：C++11。

```cpp
// 对应《A Tour of C++》§14.5（Advice）；原书第 168 页。
// 综合原书现代化建议：构造不变式、RAII、容器与算法、移动所有权以及异常。

#include <cassert>
#include <iostream>
#include <memory>
#include <numeric>
#include <stdexcept>
#include <utility>
#include <vector>

class Batch {
public:
    // 按值接收容器，使调用者可复制或移动输入；成员从参数移动取得元素，避免再复制一遍。
    explicit Batch(std::vector<int> values) : values_{std::move(values)}
    {
        // 构造完成的 Batch 必须非空；违反不变式时抛异常，已构造的 vector 成员自动析构。
        if (values_.empty()) throw std::invalid_argument{"empty batch"};
    }
    // 只读查询用标准算法表达，初值 0 规定整数累加；不暴露内部容器的可写引用。
    int sum() const { return std::accumulate(values_.begin(), values_.end(), 0); }
private:
    std::vector<int> values_;
};

int main()
{
    // new 结果立即交给唯一所有者，Batch 构造若抛异常，new 表达式自动释放已分配存储。
    // 这是 C++11 可用写法；C++14 可用 make_unique 在创建对象时直接取得资源句柄。
    std::unique_ptr<Batch> first{new Batch{{1, 2, 3}}};
    // 转移的是 unique_ptr 的所有权，Batch 对象本身不因该操作被复制或移动。
    auto owner = std::move(first);
    // unique_ptr 的源句柄保证变空；不要据此断言前面被移动的任意 vector 参数也必须为空。
    assert(!first && owner->sum() == 6);
    std::cout << "sum=" << owner->sum() << '\n';
    try {
        // 空输入触发构造不变式检查；调用者用异常处理器接收本地无法建立对象的错误。
        Batch invalid{std::vector<int>{}};
        // 如果空对象意外构造成功，用非零退出标记验证失败；正确行为应到达异常处理器。
        return 1;
    } catch (const std::invalid_argument& error) {
        std::cout << error.what() << '\n';
    }
}
```

实际输出（C++23；C++11 结果一致）：

```text
sum=6
empty batch
```

运行方式：

```bash
clang++ -std=c++23 -Wall -Wextra -Wpedantic -Wshadow -Werror -pthread examples/14_history_and_compatibility/14_05_constructor_invariants_and_ownership_transfer.cpp -o /tmp/14_05_constructor_invariants_and_ownership_transfer
/tmp/14_05_constructor_invariants_and_ownership_transfer
```
