# 扩展公开题审查

补充题源实际取得 4,982 条记录，加上首轮 192 条，合并后有 5,173 条。合并依据题干、代码和选项去掉完全重复的记录，逐题读取时再把同一判断的不同问法归到对应规则。首轮题源和细项见 [C++ 核心机制审查](CORE-COVERAGE.md)。

| 新来源 | 实取题目 | 内容 |
|---|---:|---|
| 中文面经与备考题集 | 1,413 | C++ 面试与备考题 |
| 英文面试与专项测评 | 2,601 | C++ 基础、对象、模板和标准库 |
| 现代 C++ 专题 | 968 | 现代面试、自测、FAQ 和公开技术问答 |

主要来源包括中文 C++ 面试题集、英文专题测评、CppQuiz 和针对新标准的具体问答。[JavaScript 中文网](https://www.javascriptcn.com/interview-cpp/677e70111d1414718e5f5581.html) · [Cranes Varsity](https://cranesvarsity.com/cplusplus-programming-mcq-interview-questions/) · [ExamVeda](https://www.examveda.com/what-is-the-extension-of-a-c-plus-plus-source-file-264787/) · [CppQuiz](https://cppquiz.org/quiz/question/1) · [C++26 错误行为问答](https://stackoverflow.com/questions/78238726/what-is-erroneous-behavior-how-is-it-different-from-undefined-behavior)

## 实际核对范围

按来源和领域选择 1,600 道新题逐条核对。1,578 道能明确归入 C++ 规则，22 道因题面不完整或依赖范围外的知识记录了排除原因。协程、工程实践和 C++26 同时检查专题题源。

| 题源类型 | 选入 | 归入 C++ 规则 |
|---|---:|---:|
| 面试题 | 1,050 | 1,043 |
| 备考题 | 254 | 248 |
| 自测题 | 97 | 97 |
| 常见问题 | 44 | 44 |
| 公开技术问答 | 155 | 146 |
| 合计 | 1,600 | 1,578 |

核查时检查正文和示例能否支持题目要求的判断。十组初查合计 657 条已覆盖观察、312 条部分覆盖观察和 18 条缺口。各组独立归并，同一条规则在不同组中可能重复出现。需要继续核对的 134 条核心观察在修订时合并到相应课节。

## 修订结果

| 知识域 | 补入课件的观察 | 已有依据 | 留作参考 |
|---|---:|---:|---:|
| 语言基础 | 26 | 0 | 0 |
| 对象与资源 | 22 | 3 | 0 |
| 模板与泛型 | 13 | 0 | 0 |
| 标准库 | 31 | 1 | 2 |
| 工程实践 | 7 | 0 | 0 |
| 并发 | 18 | 0 | 1 |
| 协程 | 4 | 0 | 0 |
| C++26 | 6 | 0 | 0 |
| 合计 | 127 | 4 | 3 |

集中修订涉及 87 节课，其中 85 节已有、2 节新增。八项需要跨章处理的规则放入相关课节。`std::deque` 的内部布局、C++11 标准库历史清单和自定义线程池关闭协议留作参考。

- 命名转换新增可运行对照。通过基类指针访问同一个对象时，分别验证静态转换的适用条件、多态检查、访问限定和指针往返。[四种命名转换](index.html#ch03-08)
- 字符数组输入新增单点实验。改变 `std::setw` 观察数组容量、终止零和下一次读取位置。C++17 的字符指针和 C++20 的数组引用重载分别验证。[字符数组提取](index.html#ch22-13)
- 容器集中补齐搬迁、元素构造、擦除和迭代器规则。并发补充互斥量所有权、同步边界、原子内存序和进展保证。[标准库课程目录](CATALOG.md) · [条件变量](index.html#ch34-04)

独立抽查使用集中修订后的冻结课件，验收结果与本次公开题检查分别记录。[全课验收](VERIFICATION.md) · [独立逐轮记录](ITERATION.md)

## 标准库补查

第 123、124 轮结算后，近 12 轮的标准库题为 2/23。余下题源中还有 264 条初步归为标准库的记录。先从其中选取四个与现有课节直接相关的判断，核对标准契约并做最小对照。

- 优先队列的堆比较次数与底层容器操作成本分别计算。验证了范围构造和插入、移除前后的堆顶。[题源](https://www.geeksforgeeks.org/cpp/cpp-stl-interview-questions/#50-how-is-priority_queue-implemented-in-c-stl-what-is-the-time-complexity-of-basic-operations-in-it) · [优先队列](index.html#ch25-19)
- 链表只删除连续等价组中的重复节点。C++20 的 `unique` 返回删除数，C++17 返回 `void`。[题源](https://www.geeksforgeeks.org/quizzes/cpp-forward-list/) · [链表](index.html#ch25-05)
- 对临时向量直接调用 `std::ranges::begin` 会因借用约束被拒绝。具名向量和 `std::begin` 的合法对照均已执行，未使用失效的迭代器。[题源](https://stackoverflow.com/questions/62183286/what-is-the-difference-between-stdrangesbegin-and-stdbegin) · [视图与迭代器寿命](index.html#ch27-14)
- 向量上的 `filter_view` 用可更新状态的视图访问只读元素。核对了 `const` 视图的诊断及对常量底层范围的合法遍历。[题源](https://stackoverflow.com/questions/67667318/why-must-a-stdrangesfilter-view-object-be-non-const-for-querying-its-element) · [筛选视图](index.html#ch27-16)

## 补查借用范围

从已收集的公开标准库题中核对了七个题面。字符串读取参数选型、范围管道、`deque` 端部操作和二分查找已有课节依据。另补两项借用边界。[字符串视图](index.html#ch22-02) · [容器和算法目录](CATALOG.md#24-容器与迭代器)

- `int*` 数组可用指针加计数构造 `span<const int* const>`。通过原变量修改整数后，视图读到 `8`，仍有两项。只限定被指整数时，视图可以改写指针槽，构造不满足限定转换。Clang 20.1.8 与 GCC 16.2 均运行了指针加计数的正例。直接传内建数组的写法在受测 GCC 16.2 通过，Clang 20.1.8 的标准库没有选到对应数组构造函数。[题源](https://stackoverflow.com/questions/79264902/can-you-convert-intn-to-stdspanconst-int-const) · [span 课节](index.html#ch10-03)
- `string_view{nullptr, 0}` 构造空范围。Clang 20.1.8 按 C++17 与 C++23 均实跑 `size()` 为 `0`。课程保留 C++23 的单参数 `nullptr` 构造为已删除重载的对照。[题源](https://stackoverflow.com/questions/79676156/is-string-view-nullptr-0-valid)
