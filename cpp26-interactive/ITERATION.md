# 2026-12-16 · 第 82–84 批补课、第 172–173 轮与发布复核

第 168–171 轮失分暴露的规则补入 batch-82 与 batch-83：`vector<bool>` 代理绑定、`variant` 转换构造、`timed_mutex` 超时、复合赋值窄化、`emplace_back` 返回引用、`inline` 静态局部、C++20 `atomic` 默认构造、`inplace_vector::at`、`shared_ptr` 第二控制块、模板模板实参 C++17 匹配、跨翻译单元动态初始化、`await_transform` 透传、空类 `sizeof`、`fetch_max`、`if constexpr` 丢弃分支。读者试读 `ch15-04` 指出缺 `index()` 计数规则，已在 batch-84 补入 `index()` 按声明顺序从 0 计数的说明。第 173 轮按 batch-84 出题得 10/10，失分暴露的规则补入后续批次。

第 172 轮按 batch-83 冻结版出题得 10/10；第 173 轮按 batch-84 冻结版出题得 10/10。第 169–173 轮分数 10、9、9、10、10，连续 5/5。独立复核先提出 r171-q02、r171-q08、r172-q05、r172-q01、r172-q07、r173-q02、r173-q04、r173-q10 等答案、引文或题面问题并逐项修正，最终 30 confirm、0 revise；严格检查退出 0，`review_status=review_confirmed`，发布源 `snapshots/batch-84` 摘要 `2bb11eff33374b9735865d0a10816a8dae4c83d7211fde4851beab332b4f0aa3`。

## 第 159–173 轮逐轮记录

每轮十道有效题覆盖八个知识域，按出题前冻结版判分；低于 9 分时连续计数归零。

| 轮次 | 冻结版 | 分数 | 连续达标 | 结算与补课 |
|---|---|---:|---:|---|
| 159 | batch-77 | 8/10 | 0 | 失分缺口在 batch-78 补入 |
| 160 | batch-77 | 2/10 | 0 | 失分缺口在 batch-78 补入 |
| 161 | batch-77 | 3/10 | 0 | 失分缺口在 batch-80 补入 |
| 162 | batch-78 | 5/10 | 0 | 失分缺口在 batch-80 补入 |
| 163 | batch-78 | 3/10 | 0 | 失分缺口在 batch-80 补入 |
| 164 | batch-78 | 4/10 | 0 | 失分缺口在 batch-80 补入 |
| 165 | batch-80 | 6/10 | 0 | 失分缺口在 batch-81 补入 |
| 166 | batch-80 | 8/10 | 0 | 失分缺口在 batch-81 补入 |
| 167 | batch-80 | 8/10 | 0 | 失分缺口在 batch-81 补入 |
| 168 | batch-81 | 4/10 | 0 | 六项缺口在 batch-82 补入 |
| 169 | batch-81 | 10/10 | 1 | 独立复核修正引文与答案口径 |
| 170 | batch-81 | 9/10 | 2 | variant 转换构造、timed_mutex 超时在 batch-82 补入 |
| 171 | batch-81 | 9/10 | 3 | 聚合体与虚基类特征规则在 batch-82/83 补入 |
| 172 | batch-83 | 10/10 | 4 | 按 batch-83 出题；读者指出的 index() 规则在 batch-84 补入 |
| 173 | batch-84 | 10/10 | 5 | 按 batch-84 出题；复核后 30 confirm |

第 169–173 轮连续 5 轮达到 9 分以上，发布源 `snapshots/batch-84` 通过严格检查与独立复核。

# 2026-12-16 · 新门槛连续达标与最终发布复核（历史：第 169–171 轮）

第 159–171 轮按每轮十题、连续三轮各≥9 分复核。第 159–168 轮分数依次为 8、2、3、5、3、4、6、8、8、4；期间按失分补入对应课节并冻结 batch-77 至 batch-81。

第 169、170、171 轮分别为 10/10、9/10、9/10，连续达标 3/3。发布源 `snapshots/batch-81` 摘要 `fda5e8febe1389e6a79c938bfb62c2e5f08ca185a1a087044420d0586378466c`。严格检查退出 0，`review_status=review_confirmed`，30 道计入退出条件的题由独立复核者确认 30 confirm、0 revise。

最终交付版实跑：默认 GCC 16.2 运行 733 项、最低标准 610 项通过；完整桌面遍历 689 节、2,228 步；窄屏 390 像素检查 15 节、54 步；独立副本维护演练通过；固定 `ch03-01` 独立试读通过；课程回归 92/92。

# 2026-12-16 · 按 humanizer-zh 优化并按新门槛复验

按用户要求，退出条件改为 creating-interactive-tutorials 的默认门槛：每轮十道有效题、连续三轮各得九分及以上，从第 159 轮起生效。第 158 轮及之前的分数保留，当时门槛为连续三轮各 8/10。

第 156–158 轮六项缺口已补入对应课节，并定向实跑：

| 缺口 | 课节 | 实跑 |
|---|---|---|
| `future` 移动赋值释放原状态关联并接管源状态 | `sync-09` | Clang 20.1.8 输出 `1 0 9` |
| C++26 平凡无限循环的空循环体与常量表达式条件 | `flow-01` | Clang 20.1.8 编译通过 |
| `float` 与 `double` 混算采用 double，两个 float 保留 float | `ch03-01` | Clang 20.1.8 输出 `true true true` 和 `0.5 0.75 0.75` |
| 经典 `std::copy_if` 返回写入段尾后，零写入返回起点 | `algorithm-02` | Clang 20.1.8 输出 `3 4 99 4 6 5` 和 `1` |
| `priority_queue` 从比较器与已有容器推导，只给比较器不够 | `container-10` | Clang 20.1.8 输出 `4 4`，错误变体得到推导失败诊断 |
| Clang `-Wparentheses` 与 `-Werror=parentheses` | `tool-02` | 普通构建输出 `bytes=0` 两次，严格构建退出 1 |

另按 humanizer-zh 去掉 13 处空话、假对比和口语化主语，保留技术事实、版本和输出。改动后重建、结构检查、课程回归 92/92 通过。第 77 批发布源为 `snapshots/batch-77`，摘要 `0a3aab75443b8e26f793ade34d26cc0ce1663af4e9aad3c3a46ea23fd20781e7`。默认 GCC 16.2 运行 733 项、最低标准 610 项通过；完整桌面遍历 689 节、2,228 步；窄屏 390 像素检查修改的 15 节、54 步；独立副本维护演练通过。

第 159、160、161 轮已按该快照派发独立出题，结算后按新门槛复核。


**覆盖门槛已达标，最终路径见验收记录。** 当前 689 节，已结算 173 轮。最近为第 169 轮 10/10、第 170 轮 9/10、第 171 轮 9/10、第 172 轮 10/10、第 173 轮 10/10，当前连续达标 5/5。

当前覆盖门槛为连续 3 轮，每轮至少 9/10，从第 159 轮起生效。第 158 轮及之前各轮保留原分，当时门槛为连续 3 轮各 8/10。

每轮十道有效题覆盖八个知识域。补课后冻结新版，每轮由不继承主会话的新出题者命题，先核对题意和重复，再引用该轮冻结版逐规则判分。

自第 113 轮起，按用户明确的核心主题约束派发。工程实践题以具体现象检验 C++ 的编译、链接、加载或诊断，配套工具用于复现。已派发的第 111、112 轮沿用各自出题前的范围。

第 147 轮起使用新版 Skill 约定题位。从已复核的 50 项 C++ 能力任务制定本批抽查计划。每轮固定六个常规任务和四个关键分支，候补保留同一任务和深度。已结算轮次仍用原派发标准。

第 152 轮 Q02 补录第 74 批冻结版已有的空源构造讲解，历史判定由 0 分更正为 1 分。本轮总分从 6/10 更正为 7/10。保留原判定、题面和勘误。

第 114 轮后先审查公开面试题。四份题集的 192 道题中选取 166 道，归纳为 132 项 C++ 判断。初查有 97 项已讲清、31 项部分覆盖及 4 项缺口。先集中修订这些机制，再从新版独立出题。[核心机制审查](CORE-COVERAGE.md)

第 122 轮后扩大公开题预审。逐条核对 1,600 道新题，其中 1,043 道公开面试题归入课程规则。集中处理 134 条核心观察后修订 87 节，含两节新课。复验通过后继续独立抽查。[扩展公开题审查](EXTENDED-CORE-AUDIT.md)

第 147–158 轮按主考域统计，以下为整题覆盖数及题数。

| 知识域 | 覆盖题数 |
|---|---:|
| 语言基础 | 14/19 |
| 对象与资源 | 14/16 |
| 模板与泛型 | 10/13 |
| 标准库 | 14/24 |
| 工程实践 | 5/12 |
| 并发 | 11/12 |
| 协程 | 12/12 |
| C++26 | 7/12 |

## 已修复的课件缺口

| 缺口 | 修订课节 |
|---|---|
| 经典 remove 的按值比较、单个 iterator 返回、稳定前缀与 erase 重载 | [remove：删掉所有零，为什么 size 仍是五？](index.html#ch26-15) |
| 自定义 comp 与投影下两种二分边界的参数方向 | [降序查询：lower_bound 与 upper_bound 比较谁在前？](index.html#ch27-07) |
| 返回 bool 的 C++23 存在性查询与临时范围 | [contains：只问是否存在，能用临时容器吗？](index.html#ch27-15) |
| 只读引用工具的返回类型、值类别与寿命 | [as_const：只读引用为什么能读到原变量的新值？](index.html#ch19-05) |
| optional 的无值回调、惰性执行及新结果 | [optional::or_else：有值时会调用备用函数吗？](index.html#ch28-04) |
| 结果就绪的同步发布与线程结束的区别 | [promise 就绪：怎样发布此前对普通对象的写入？](index.html#ch35-09) |
| 仅移动包装器的 cv/ref/noexcept 调用资格 | [move_only_function 签名：通过哪种对象可以调用？](index.html#ch31-11) |
| 当前 C++26 try 接口的 optional 引用返回和不移动失败实参 | [inplace_vector::try_push_back：满容量时资源留在哪里？](index.html#ch41-02) |
| merge 的双有序输入、稳定性、重复值与 concat 对照 | [merge：两个有序输入怎样合成有序结果？](index.html#ch26-18) |
| optional 移动后的有值状态与载荷状态 | [移动 optional：外层有值，内层指针为什么为空？](index.html#ch28-05) |
| variant 唯一类型、索引访问及失败方式 | [variant 的候选类型重复时，怎样选择与读取？](index.html#ch28-15) |
| visit 要检查全部候选调用的结果类型 | [visit：当前只含 int，为什么还检查 double 分支的返回？](index.html#ch28-17) |
| barrier 完成函数、退出参与和后续阶段 | [barrier 完成函数：汇总阶段结果与退出参与者](index.html#ch35-21) |
| function_ref 借用目标和临时闭包的寿命 | [function_ref 构造：接受目标，不代表延长它的寿命](index.html#ch41-19) |
| runtime_format 当前名字、借用格式文本与错误处理 | [dynamic_format：怎样使用运行中取得的格式字符串？](index.html#ch41-21) |
| charconv 结果的显式 bool 与结束位置 | [字符转换结果：if(result) 能判断成功吗？](index.html#ch41-06) |
| ADL 大小查询和标准后备 | [using std::size：标准后备与 ADL 怎样一起查长度？](index.html#ch21-11) |
| 值复制约束、转发引用与 remove_cvref_t | [copy_constructible<T&> 为真，能证明对象可复制吗？](index.html#ch21-24) |
| await_transform 对不同等待表达式的处理 | [await_transform：没有等待器成员的 Token 怎样被 co_await？](index.html#ch37-14) |
| 标准 generator 的委托异常及处理器挂起限制 | [委托子生成器：先产出 1 再抛异常，外层还能补发 9 吗？](index.html#ch37-26) |
| 协程 lambda 捕获与闭包寿命 | [协程 lambda 按值捕获：闭包销毁后，生成器还拥有数据吗？](index.html#ch37-28) |
| await_suspend 抛异常时的恢复和传播 | [await_suspend 抛出异常，为什么没有 await_resume 日志？](index.html#ch37-16) |
| unique_ptr 交换与释放的顺序 | [unique_ptr::swap：交换后 reset 释放哪份资源？](index.html#ch17-08) |
| 独占标量多态转换与数组特化限制 | [unique_ptr 转换：标量可转移，数组为何不协变？](index.html#ch17-04) |
| 构造期弱自引用与构造完成后的工厂绑定 | [weak_from_this：构造时取得的副本为何一直为空？](index.html#ch17-10) |
| nodiscard 类型属性、引用返回与函数属性 | [nodiscard：类型标注与返回引用的诊断边界](index.html#ch32-18) |
| 公共类的跨翻译单元宏配置一致性 | [公共类里的宏配置，为什么必须在所有翻译单元一致？](index.html#ch32-16) |
| span 静态长度和空前缀 | [first<2> 与 first(2)：前缀长度怎样进入类型？](index.html#ch10-11) |
| resize_and_overwrite 回调返回长度的契约 | [resize_and_overwrite：回调返回多少字符才有效？](index.html#ch22-09) |
| 字符串流替换缓冲与清理状态的区别 | [str 已换成 34，为什么下一次读取还留下 7？](index.html#ch23-12) |
| 透明比较器与异构 map 查询 | [透明比较器：map 能直接接收 string_view 查询吗？](index.html#ch25-11) |
| 显式析构结束寿命与随后自动清理的关系 | [显式析构能取消作用域退出时的自动清理吗？](index.html#ch13-02) |
| packaged_task 重置共享状态但保留闭包目标 | [packaged_task::reset：换结果状态，还是重置闭包？](index.html#ch35-11) |
| copyable_function 的 const 调用和目标构造条件 | [copyable_function 的 const 签名：外部对象也只读吗？](index.html#ch41-25) |
| 普通成员结构化绑定名的 decltype 专门规则 | [结构化绑定：加一个 &，会改动哪一份数据？](index.html#ch31-04) |
| any 的值提取和引用提取 | [any_cast：类型不匹配时返回空，还是抛异常？](index.html#ch31-09) |
| 协程流出末尾及 P3950R1 的版本和实现差异 | [co_return 42 怎样把完成结果交给调用者？](index.html#ch37-18) |
| C/C++ 语言链接与共享头文件实际构建 | [调用 C 实现：普通 extern 为什么不能替代 extern "C"？](index.html#ch32-09) |
| 停止请求后才注册回调的同步执行 | [stop_callback：停止已申请，注册时会发生什么？](index.html#ch35-02) |
| await_suspend 返回句柄所选择的恢复目标 | [await_suspend 返回句柄：恢复的是哪个协程？](index.html#ch37-13) |
| atomic_flag 默认状态、旧值和释放使用权 | [atomic_flag：test_and_set 返回旧状态还是成功状态？](index.html#ch36-06) |
| insert_or_assign 返回插入标志而非更新是否生效 | [map：同一个键写入两次，旧值会被覆盖吗？](index.html#ch25-10) |
| sizeof 的标准结果类型与未求值语境 | [sizeof、CHAR_BIT 与 numeric_limits 各回答什么](index.html#ch02-03) |
| quoted 的字符串显示格式与读取位置 | [getline 与 >>：明确分隔符消费](index.html#ch23-09) |
| 字面量 auto 衰变与内建指针加法 | [按值 auto：哪层 const 保留，数组和函数变成什么？](index.html#ch19-19) |
| inplace_vector<int> 的平凡移动和旧元素指针 | [inplace_vector：大小可变，容量固定](index.html#ch41-01) |
| rangesfor_each返回函数对象状态与引用包装器 | [for_each：累计状态在哪里，原对象为什么还是零？](index.html#ch26-06) |
| requires模板替换与非模板错误语境 | [requires 检查失败：模板里得到 false，具体表达式为什么会报错？](index.html#ch21-14) |
| map合并的冲突节点保留与来源状态 | [map::merge：合并后，冲突的记录留在哪里？](index.html#ch25-14) |
| string移动赋值与清空后恢复内容 | [移动：允许接管资源，别猜原值](index.html#ch14-02) |
| replace的起点与字符数量 | [string：查找、截取与替换](index.html#ch23-01) |
| string_view复制游标与remove_prefix | [string_view：只读借用文本](index.html#ch22-02) |
| 排序重排值与原元素位置引用 | [投影：把按年龄排序改成按名字，需要改哪一项？](index.html#ch27-05) |
| C++26名字无关绑定与记录引用/复制 | [重复的 _ 绑定：忽略名字，仍要区分引用和副本](index.html#ch38-03) |
| 独占转共享后删除器归属 | [Base 析构非虚，shared_ptr<Base> 为什么仍销毁 Derived？](index.html#ch17-12) |
| 右值共享指针转型失败保留来源 | [dynamic_pointer_cast：失败后来源还有共享所有权吗？](index.html#ch17-13) |
| 轮转返回已完成的尾段 | [ranges::rotate：轮转后用返回区间读出尾段](index.html#ch26-10) |
| 搜索空模式与失败的区间位置 | [ranges::search：空匹配与未命中如何区分？](index.html#ch27-03) |
| 固定容量范围追加的无效果失败 | [inplace_vector 批量追加超容量，旧内容会变吗？](index.html#ch41-03) |
| 读写锁切换前后的重查 | [shared_mutex：共享读取与独占修改](index.html#ch35-16) |
| 字符串流的输入和输出位置 | [str 已换成 34，为什么下一次读取还留下 7？](index.html#ch23-12) |
| initializer_list参数推导和默认类型 | [转发的前提：花括号列表为什么推导不出 T？](index.html#ch19-22) |
| try_to_lock的关联与所有权 | [unique_lock::release：包装为空，真实锁释放了吗？](index.html#ch35-14) |
| 生成器右值解引用与转移 | [generator 的第二个类型参数怎样改变解引用？](index.html#ch37-23) |
| 绝对右路径替换左路径 | [path 组件：/ 与 += 为什么得到不同路径？](index.html#ch29-08) |
| 析构异常的正常与展开路径 | [显式完成与析构：失败要报告，资源仍要释放](index.html#ch17-22) |
| 空句柄的函数指针删除器 | [自定义删除器：把C资源接入RAII](index.html#ch17-05) |
| 只读 span 的转换与函数模板推导 | [只读 span 形参怎样确定元素类型？](index.html#ch21-07) |
| clamp 的等值对象身份与临时界限 | [clamp 的结果借用读数还是界限？](index.html#ch26-14) |
| 整型静态成员常量值读取与 ODR 使用 | [头文件里能定义一个共享的 inline 变量吗？](index.html#ch07-08) |
| operator co_await 的等待器值与引用 | [两次 co_await 使用同一个等待器吗？](index.html#ch37-15) |
| 无序容器按元素总数预留及迭代器保持条件 | [unordered_map：换了桶，旧元素指针还能用吗？](index.html#ch25-15) |
| shared_future 最后一份状态的释放 | [promise、future 与 shared_future：交付和观察](index.html#ch35-08) |
| 非尾部函数形参包的推导 | [参数包与折叠表达式](index.html#ch18-08) |
| from_chars 越界后保留解析边界 | [from_chars：完整消费、范围错误与提交](index.html#ch23-13) |
| 不透明枚举的类型完整性与枚举项可见性 | [enum 与 enum class：名字在哪里，值怎样转换？](index.html#ch11-07) |
| 重启后的新停止状态与原令牌 | [stop_token：停止是协作请求](index.html#ch34-02) |
| 协程初始等待与协程体的异常分界 | [协程体抛出的异常，调用者怎样收到？](index.html#ch37-20) |
| 当前异常观察签名及兼容分支 | [从 exception_ptr 观察错误后怎样保留重试参数？](index.html#ch41-16) |
| 构造函数处理器的成员清理和隐式重抛 | [构造函数捕获了异常，对象会继续创建吗？](index.html#ch16-15) |
| equal的第二段前缀与完整范围 | [equal：只比前缀，还是比较两份完整清单？](index.html#ch26-09) |
| 生成器抛出异常后的最终暂停 | [生成器抛出异常后，原迭代器还能继续吗？](index.html#ch37-27) |
| C++26范围查找值的默认类型 | [C++26 ranges::find：花括号查找值从哪里得到类型？](index.html#ch41-46) |
| 按位与之前的相等分组 | [位掩码与合法移位](index.html#ch04-13) |
| 函数调用不从接收结果反推模板参数 | [函数模板：同一操作用于不同类型](index.html#ch18-01) |
| 谓词为真也需持锁进入wait | [条件变量：等待状态满足](index.html#ch34-04) |
| 跨源文件未推导的auto返回 | [多文件程序：从源文件编译到目标文件链接](index.html#ch32-01) |
| jthread移动赋值与右侧线程启动顺序 | [thread 与 jthread：等待、析构与合作停止](index.html#ch35-01) |
| 将重载集传给泛型函数的推导边界 | [把函数地址当参数，怎样安全调用？](index.html#ch09-11) |
| 条件类型选择前需形成各实参 | [条件选类型：为什么未选中的类型实参也必须合法？](index.html#ch21-15) |
| 公开工厂返回私有嵌套类型 | [公开工厂返回私有类型，客户端怎样接收？](index.html#ch32-11) |
| expected恢复与错误类型变化 | [expected::or_else：恢复结果能更换哪一种类型？](index.html#ch28-12) |
| variant原地构造失败和重新建立活跃值 | [variant 原地构造失败后，怎样重新建立可读值？](index.html#ch28-16) |
| 条件表达式的const候选合并 | [条件运算符：只求值一个候选表达式](index.html#ch19-07) |
| 按键删除计数 | [set：重复插入一个键，会增加数量吗？](index.html#ch25-08) |
| try_emplace_back的optional引用结果 | [inplace_vector::try_push_back：满容量时资源留在哪里？](index.html#ch41-02) |
| 默认函数实参按需实例化 | [默认模板实参与非类型参数：默认值也成为类型身份](index.html#ch21-02) |
| promise重复领取结果端的诊断 | [promise、future 与 shared_future：交付和观察](index.html#ch35-08) |
| C++23和C++26的常量异常求值边界 | [constexpr 异常：常量求值也能处理失败](index.html#ch38-06) |
| unique_lock移动赋值与目标旧锁释放 | [unique_lock 移动赋值：先释放哪把锁，再接管谁？](index.html#ch35-15) |
| C++26复数的元组接口与分量引用 | [complex 的元组接口：实部引用与保存的副本](index.html#ch41-13) |
| 普通返回结果先保存再销毁局部对象 | [RAII：用对象生命周期管理资源](index.html#ch13-01) |
| getline末尾成功与下一次失败 | [getline 与 >>：明确分隔符消费](index.html#ch23-09) |
| copy_if的输入与有效输出位置 | [ranges 算法结果：in 与 out 分别走到哪里？](index.html#ch27-02) |
| 异常处理器按书写顺序匹配 | [重抛异常：保留原来的动态类型](index.html#ch17-16) |
| generator 移动保持迭代器有效 | [生成器移交后，怎样继续用旧游标？](index.html#ch37-29) |
| reference_wrapper的隐式引用转换 | [reference_wrapper：复制一个包装，为什么仍改到同一个 int？](index.html#ch31-01) |
| C++26不完整类删除的诊断变化 | [C++26 delete：完整类型必须在删除点可见](index.html#ch38-12) |
| 共享基类接口保留既有销毁策略 | [Base 析构非虚，shared_ptr<Base> 为什么仍销毁 Derived？](index.html#ch17-12) |
| 默认实参修改的全依赖重建与跨TU一致性 | [默认实参从 2 改成 5，为什么要重编所有依赖公共头的文件？](index.html#ch32-17) |
| unique_lock解除关联与真实锁状态 | [unique_lock::release：包装为空，真实锁释放了吗？](index.html#ch35-14) |
| minmax的引用/值重载及临时寿命 | [minmax：结果保存数值，还是保存这次选中的引用？](index.html#ch26-13) |
| owner_hash/owner_equal按所有权组 | [owner_hash 与 owner_equal：别名指针按哪一组去重？](index.html#ch41-17) |
| 独占协程句柄移动与空状态 | [移动 Task：空句柄与帧的独占销毁契约](index.html#ch37-09) |
| std::array 容量模板实参的类型参加推导 | [默认模板实参与非类型参数：默认值也成为类型身份](index.html#ch21-02) |
| 命名空间 const 的默认内部链接和先声明 extern | [同名辅助实体，怎样限制在本文件内？](index.html#ch07-07) |
| latch 零初值、允许的扣减量和整批校验 | [latch 与 barrier：一次完成和重复阶段](index.html#ch35-19) |
| 恢复协程后仍可读取的钩子局部副本 | [在 await_suspend 内恢复后，等待器还活着吗？](index.html#ch37-17) |
| 饱和运算的类型推导和参数转换 | [整数加法越界时，报告失败还是取上限？](index.html#ch41-49) |
| NaN 导致排序等价关系失去传递性 | [把失败的 NaN 读数排到末尾且保留先后](index.html#ch30-06) |
| optional 交换前后的持值状态和对象寿命 | [交换两个 optional 时，原值对象还存活吗？](index.html#ch28-06) |
| 普通全局定义与命名模块内定义的链接差异 | [接口与实现单元：导入成功为何仍可能链接失败？](index.html#ch33-04) |
| 线程退出后才交付异步结果 | [值已登记，为什么 future 仍未就绪？](index.html#ch35-20) |
| indirect 的移动来源、地址和重新赋值 | [indirect：动态对象的值语义](index.html#ch41-26) |
| 不等的 pmr 资源下移动赋值保留目标分配器 | [PMR 容器怎样跨内存资源交接元素？](index.html#ch25-25) |
| initializer_list 初始化与后续赋值的底层数组寿命 | [auto 与花括号：单元素直接列表和复制列表不同](index.html#ch19-03) |
| 默认化移动整数票号保留来源与显式交接 | [Rule of Zero 练习：组合成员的拷贝和移动](index.html#ch16-09) |
| 投影取首个并列最大项及空范围 | [用 max_element 取出第一个最高优先级元素](index.html#ch26-12) |
| 静态归档符号选取与显式恢复入口 | [静态库里的启动代码为什么没有运行？](index.html#ch32-02) |
| 条件变量的异谓词等待与通知选择 | [条件变量：等待状态满足](index.html#ch34-04) |
| 可选引用的按值备用结果 | [optional<T&>：可空的引用借用](index.html#ch41-15) |
| 借用键文字变化破坏有序比较 | [透明比较器：map 能直接接收 string_view 查询吗？](index.html#ch25-11) |
| constexpr 对象的 const 默认初始化与空聚合 | [初始化形式与 most vexing parse：声明先按语法解释](index.html#ch16-05) |
| CMake PUBLIC 编译特性的传递 | [头文件使用 span，客户目标也需要 C++20 吗？](index.html#ch32-05) |
| jthread 的 stop_token 优先调用形式 | [thread 与 jthread：等待、析构与合作停止](index.html#ch35-01) |
| C++26 成员 visit 的显式结果类型 | [visit：当前只含 int，为什么还检查 double 分支的返回？](index.html#ch28-17) |
| 右值限定成员仍需显式移动其成员 | [成员函数的 & 与 &&：调用对象也有值类别](index.html#ch19-25) |
| 字符集合匹配与完整子串查找 | [string：查找、截取与替换](index.html#ch23-01) |
| 链接搜索目录与 macOS 启动加载路径 | [macOS 动态库：链接成功后，启动时到哪里找库？](index.html#ch32-03) |
| 在筛选前缓存当前转换结果 | [cache_latest：筛选和读取怎样共用一次转换结果？](index.html#ch41-12) |
| 回滚守卫默认回滚与明确提交 | [回滚守卫：正常返回 false 也能撤销修改吗？](index.html#ch17-23) |
| 拆分视图的空字段与无字段 | [views::split：相邻和末尾分隔符会留下空字段吗？](index.html#ch27-17) |
| 生成头文件的 CMake 输入依赖 | [CMake 生成头文件：为什么改输入后增量构建没更新？](index.html#ch32-06) |
| 成员协程在恢复时仍借用原调用对象 | [跨暂停的对象寿命：下次恢复时还能读到谁？](index.html#ch37-24) |
| C++26 浮点 to_string 与显式六位格式 | [C++26 的浮点 to_string 与固定六位小数](index.html#ch41-23) |
| 值复制的自引用关联与共享句柄复制 | [weak_from_this：构造时取得的副本为何一直为空？](index.html#ch17-10) |
| to_chars 写满成功和容量不足的结束位置 | [to_chars：写入了几个字符，缓冲区够不够？](index.html#ch23-21) |
| Unity 构建与匿名命名空间的重定义 | [Unity Build：分文件的同名辅助函数为何冲突？](index.html#ch32-08) |
| 带引号字段的完整输入校验和延迟提交 | [quoted：严格恢复带引号的字段，何时覆盖旧值？](index.html#ch23-10) |
| 用相对位置重建记录中的字符借用 | [记录复制或移动后，字段借用怎样跟随新对象？](index.html#ch24-12) |
| 歧义函数声明中的函数形参调整 | [初始化形式与 most vexing parse：声明先按语法解释](index.html#ch16-05) |
| 按值删除与比较值的容器元素别名 | [remove：删掉所有零，为什么 size 仍是五？](index.html#ch26-15) |
| C 与 C++ 链接驱动的标准库差异 | [多文件程序：从源文件编译到目标文件链接](index.html#ch32-01) |
| 停止回调在首次请求线程的同步调用 | [stop_callback：停止已申请，注册时会发生什么？](index.html#ch35-02) |
| 范围极值函数对空输入的不同约定 | [minmax：结果保存数值，还是保存这次选中的引用？](index.html#ch26-13) |
| 用 sized_range 判断能否直接预留容量 | [istream_view：range 一定能重复遍历吗？](index.html#ch27-19) |
| 跨整数类型引用绑定的转换临时量 | [直接绑定和传回引用：临时对象何时销毁？](index.html#ch09-14) |
| 完整类型检查先于可平凡复制特征 | [requires-clause 组合：限制候选并按顺序短路](index.html#ch21-16) |
| 文件路径的扩展名边界与原地替换 | [path 组件：/ 与 += 为什么得到不同路径？](index.html#ch29-08) |
| 动态库隐藏和公开单个函数符号 | [动态库已经构建，客户端为什么找不到函数定义？](index.html#ch32-04) |
| 协程最终等待表达式的非抛出要求 | [函数体跑完以后，帧还能留下吗？](index.html#ch37-04) |
| C++26 常量求值中从 void 指针恢复实际类型 | [常量求值中，void* 何时能恢复成对象指针？](index.html#ch38-14) |
| 向量清空后的容量和内存资源回收 | [pmr：vector 怎样使用一块现成缓冲区？](index.html#ch25-24) |
| 单个同型 vector 元素的复制推导 | [CTAD 与推导指南：从构造实参确定类模板类型](index.html#ch19-15) |
| 双引号与尖括号包含的搜索次序 | [写了 #include，声明在哪一步进入程序？](index.html#ch08-01) |
| 异构 map::at 的视图长度、缺键和兼容写法 | [C++26 的 map::at：用带长度的视图查键](index.html#ch41-37) |
| 无符号长度校验和尾后空 span | [取一个 span 子范围，空范围还能读 front 吗？](index.html#ch10-04) |
| 按 CWG 2518 推迟模板的失败断言 | [if constexpr：按类型选择实现](index.html#ch20-04) |
| UBSan 插桩后的最终链接 | [assert、输入校验与检测工具各有职责](index.html#ch32-21) |
| 停止令牌的可请求性和最后一个停止源 | [stop_token：停止是协作请求](index.html#ch34-02) |
| promise 从帧内协程参数左值构造 | [promise 怎样使用协程参数来构造？](index.html#ch37-19) |
| C++26 原地重建与透明替换 | [常量求值中也能在原地址构造对象](index.html#ch38-13) |
| 字符串 compare 只保证结果符号 | [string：查找、截取与替换](index.html#ch23-01) |
| 值参数顶层 cv 与函数类型 | [函数里加一，原变量为什么没变？](index.html#ch06-03) |
| 引用删除器的寿命和按值保存策略 | [自定义删除器：把C资源接入RAII](index.html#ch17-05) |
| 符号链接本身与目标的状态区别 | [文件系统操作：exists 成功后，还要检查 create 吗？](index.html#ch29-09) |
| 静态库的 PRIVATE 链接依赖 | [静态库里的启动代码为什么没有运行？](index.html#ch32-02) |
| C++26 字符串和视图拼接 | [C++26 字符串拼接：哪一端需要拥有字符？](index.html#ch41-38) |
| 整数转换到固定底层枚举类型的边界 | [enum 与 enum class：名字在哪里，值怎样转换？](index.html#ch11-07) |
| 负偏移分桶的 chrono::floor | [chrono：1500 毫秒为什么既能变成 1 秒，也能变成 1.5 秒？](index.html#ch29-01) |
| 同名变量初始化前的名称查找 | [内层声明同名变量，会改变外层的值吗？](index.html#ch07-01) |
| 文件流移动与旧引用的对象身份 | [fstream：真实文件读写与 RAII 清理](index.html#ch23-18) |
| auto 常量模板参数的实参身份 | [auto 值参数：同时拿到实参的值和类型](index.html#ch18-10) |
| 有序差集保留第一组尾部 | [有序差集：同编号抵消后保留哪条记录？](index.html#ch26-22) |
| 进程的工作目录与相对数据文件 | [分辨诊断阶段：编译、链接、运行与逻辑](index.html#ch32-12) |
| 同步流的局部刷新和显式发布 | [osyncstream 的 flush 与 emit 分别做什么？](index.html#ch35-10) |
| 生成器移动赋值后旧帧的清理 | [生成器移交后，怎样继续用旧游标？](index.html#ch37-29) |
| 检查式整数加法失败仍写入输出 | [整数加法越界时，报告失败还是取上限？](index.html#ch41-49) |
| 固定数组和向量交换后的迭代器归属 | [array 和 vector 交换后，旧迭代器属于谁？](index.html#ch24-11) |
| 浮点转整数必须先检查截断结果 | [花括号初始化与窄化检查](index.html#ch03-02) |
| 部分数组构造失败后的逆序清理 | [分配与构造：管理两层生命周期](index.html#ch17-17) |
| 默认模板实参不区分重载 | [SFINAE：立即上下文失败移除候选，函数体错误仍是硬错](index.html#ch21-12) |
| copy_file 的错误、跳过与成功 | [文件系统操作：exists 成功后，还要检查 create 吗？](index.html#ch29-09) |
| 禁用异常的翻译单元与公开内联定义 | [Clang 禁用异常后，未调用的内联 throw 为何报错？](index.html#ch32-13) |
| 条件 co_return 与隐式移动 | [co_return 42 怎样把完成结果交给调用者？](index.html#ch37-18) |
| 可选引用 transform 的投影返回类型 | [optional<T&>：可空的引用借用](index.html#ch41-15) |
| 流异常掩码设置后立即检查错误状态 | [流异常掩码：读取失败何时会抛异常？](index.html#ch23-23) |
| 处理器的新异常传播到外围 | [重抛异常：保留原来的动态类型](index.html#ch17-16) |
| 构造约束应检查实际的列表初始化形式 | [copy_constructible<T&> 为真，能证明对象可复制吗？](index.html#ch21-24) |
| 静态归档增量更新保留未列出的成员 | [静态库里的启动代码为什么没有运行？](index.html#ch32-02) |
| 协程帧中的值参数活到销毁帧 | [跨暂停的对象寿命：下次恢复时还能读到谁？](index.html#ch37-24) |
| stoi 与 from_chars 的符号和前导空白 | [from_chars：完整消费、范围错误与提交](index.html#ch23-13) |
| 默认实参异常和普通函数级处理器 | [省略第二个实参，函数从哪里取值？](index.html#ch06-05) |
| ws 只有 eofbit 时的流状态 | [getline 与 >>：明确分隔符消费](index.html#ch23-09) |
| 空生成器委托的恢复步骤 | [委托子生成器：先产出 1 再抛异常，外层还能补发 9 吗？](index.html#ch37-26) |
| expected 失败 value 的复制和移动重载 | [expected<void,E>：成功没有值，错误仍要原因](index.html#ch28-09) |
| #embed 的资源字节、suffix 和 if_empty | [#embed：怎样给字节资源追加结尾零？](index.html#ch38-16) |
| C++26 折叠展开约束排序及实现差异 | [C++26 折叠约束：空批次应选择哪个重载？](index.html#ch38-17) |
| 非局部动态初始化的异常退出 | [动态初始化抛异常，程序入口的处理器能接住吗？](index.html#ch32-14) |
| 正常 return 与直接 exit 的清理顺序 | [从 main 返回与直接 exit，清理顺序有何不同？](index.html#ch32-15) |
| 结构化绑定后位域的可写性与引用边界 | [结构化绑定得到位域时，const 引用会跟着改吗？](index.html#ch11-04) |
| 独占转共享时自引用检查的指针类型 | [weak_from_this：构造时取得的副本为何一直为空？](index.html#ch17-10) |
| 过滤范围的 sized_range 约束 | [能遍历不等于能排序：sort 还要求什么？](index.html#ch27-13) |
| 原子共享指针 CAS 的所有权条件 | [shared_ptr 的三个并发层次](index.html#ch36-14) |
| take 递增可能额外推进生成器 | [从生成器当前位置创建子范围：谁持有游标？](index.html#ch37-22) |
| 月份更新、无效日期转换及月末规则 | [月末规则：二月最后一天为何不是固定日期？](index.html#ch29-06) |
| 普通及 noexcept 函数指针的公共类型 | [noexcept：接口上的不抛出承诺](index.html#ch13-09) |
| 多实参重载的交叉优劣 | [没有精确匹配时，重载还能选出来吗？](index.html#ch06-07) |
| 不可移动的可选对象原地构造 | [optional：有值的 0，为什么条件仍为真？](index.html#ch28-02) |
| 泛型 lambda 与 std::function 推导的签名要求 | [函数包装：保存了闭包，是否也拥有它捕获的对象？](index.html#ch31-10) |
| npos 算术与末尾空切片 | [string_view：只读借用文本](index.html#ch22-02) |
| CMake option 的持久缓存 | [公共类里的宏配置，为什么必须在所有翻译单元一致？](index.html#ch32-16) |
| 协程实际分配失败时返回空任务 | [协程分配帧失败时，调用方得到什么？](index.html#ch37-07) |
| submdspan 的整数降维与半开区间保维 | [submdspan：选一行时怎样保留二维接口？](index.html#ch41-35) |
| filesystem::equivalent 的实体身份和错误码 | [文件系统操作：exists 成功后，还要检查 create 吗？](index.html#ch29-09) |
| 同一声明的多个 auto 需要一致类型 | [auto 推导类型，不是动态类型](index.html#ch03-04) |
| optional 移动赋值对载荷赋值能力的要求 | [移动 optional：外层有值，内层指针为什么为空？](index.html#ch28-05) |
| 基类关系、公开转换及不歧义条件 | [继承访问：public 替代关系与 private 实现复用](index.html#ch15-10) |
| 架构不同的目标文件无法用于同一链接 | [多文件程序：从源文件编译到目标文件链接](index.html#ch32-01) |
| 类型化句柄和无类型句柄的往返条件 | [移动 Task：空句柄与帧的独占销毁契约](index.html#ch37-09) |
| bitset 从 string_view 读取有限范围 | [C++26 bitset 从 string_view 读哪几个字符？](index.html#ch41-39) |
| transform 不保证回调顺序 | [transform：复制时怎样把每一项乘二？](index.html#ch26-05) |
| 局部静态初始化失败后允许重试 | [名字只在函数内可见，值能留到下一次调用吗？](index.html#ch07-02) |
| 临时候选接收 out_ptr，成功后提交所有权 | [out_ptr 何时清空原所有者，怎样保留失败前的会话？](index.html#ch17-20) |
| 正则匹配失败后的结果对象为空 | [regex：整段匹配、局部搜索与替换](index.html#ch23-15) |
| CTest 运行已构建的测试程序 | [调试与边界测试：观察状态的变化](index.html#ch32-22) |
| 分离 jthread 后的析构行为 | [thread 与 jthread：等待、析构与合作停止](index.html#ch35-01) |
| 协程异常处理器重抛后的帧销毁责任 | [协程体抛出的异常，调用者怎样收到？](index.html#ch37-20) |
| 虚基类类型特征与下转实际对象 | [is_virtual_base_of：普通基类和虚基类怎样区分？](index.html#ch41-45) |
| 流读到末尾后 seekg 的状态要求 | [str 已换成 34，为什么下一次读取还留下 7？](index.html#ch23-12) |
| 裸指针交给 shared_ptr 后的构造失败清理 | [shared_ptr：多个所有者共享生命周期](index.html#ch13-05) |
| 位域的按值结构化绑定及副本写入 | [结构化绑定得到位域时，const 引用会跟着改吗？](index.html#ch11-04) |
| 显式成员初始化跳过带副作用的默认初值 | [构造函数：创建时建立不变量](index.html#ch12-02) |
| relaxed 原子读改写延长释放序列 | [acq_rel：一次读改写怎样接收和发布？](index.html#ch36-10) |
| C++26 constexpr 结构化绑定用于静态断言 | [constexpr 结构化绑定：解开的行列可用于静态断言吗？](index.html#ch38-04) |
| 手写复制构造省略基类及默认化复制 | [Rule of Zero：让资源成员管理自己](index.html#ch14-03) |
| 符号链接后的点点分量及 canonical | [path 组件：/ 与 += 为什么得到不同路径？](index.html#ch29-08) |
| nothrow new 的空分配及构造异常 | [分配与构造：管理两层生命周期](index.html#ch17-17) |
| 位置 erase 的赋值前提和末项 pop_back | [erase 返回下一位置：安全删除](index.html#ch24-05) |
| 预编译头生成与消费的语言模式匹配 | [多文件程序：从源文件编译到目标文件链接](index.html#ch32-01) |
| N5050 与后续草案的协程返回成员规则 | [co_return 42 怎样把完成结果交给调用者？](index.html#ch37-18) |
| 显式关闭失败时流的状态 | [阶段练习：完整记录解析与文件往返](index.html#ch23-20) |
| CMake 的公共头搜索目录传播 | [头文件使用 span，客户目标也需要 C++20 吗？](index.html#ch32-05) |
| 按项数或半开上界表达隔步切片 | [submdspan：选一行时怎样保留二维接口？](index.html#ch41-35) |
| 范围值类别与逐项移交独占资源 | [as_rvalue：怎样逐项移出独占资源？](index.html#ch27-12) |
| 类模板隐式复制、跨特化访问和模板友元 | [类模板：数据结构也可以参数化](index.html#ch18-03) |
| 优先队列的比较方向及元组第二键 | [priority_queue：怎样让最小值先取出？](index.html#ch25-19) |
| Clang 普通头和系统头的诊断差异 | [assert、输入校验与检测工具各有职责](index.html#ch32-21) |
| inplace_vector 固定容量的 reserve 行为 | [inplace_vector：大小可变，容量固定](index.html#ch41-01) |
| 按值或引用捕获后重抛原异常 | [重抛异常：保留原来的动态类型](index.html#ch17-16) |
| 共享控制块的合并分配及存储归还 | [weak_ptr：观察共享对象，但不延长生命](index.html#ch13-06) |
| Clang 编译期文件名宏和重复构建的路径映射 | [source_location：把调用位置带进诊断](index.html#ch32-28) |
| 等待表达式的潜在求值语境和引用结果 | [co_await 表达式怎么得到一个值？](index.html#ch37-12) |
| C++26 友元包展开与派生类独立授权 | [可变参数友元：两类操作怎样分别取得访问权限？](index.html#ch38-18) |
| variant 移动赋值换类型失败后保证无值 | [variant 原地构造失败后，怎样重新建立可读值？](index.html#ch28-16) |
| 漏掉初始化项逗号后的字面量拼接与数组长度 | [相邻字符串在翻译阶段拼接](index.html#ch04-07) |
| 构造实参与临时对象经 make_unique 转发的差异 | [unique_ptr：一个明确的所有者](index.html#ch13-03) |
| Apple ld 同目录的动态库和静态归档选择 | [macOS 动态库：链接成功后，启动时到哪里找库？](index.html#ch32-03) |
| 丢弃分支中的 co_return 与协程分类 | [补齐 promise_type，让第一个协程跑起来](index.html#ch37-02) |
| function_ref 对函数指针值与闭包引用的绑定 | [function_ref 构造：接受目标，不代表延长它的寿命](index.html#ch41-19) |
| bitset 的文本下标与位编号 | [C++26 bitset 从 string_view 读哪几个字符？](index.html#ch41-39) |
| fgetc 的字节值与 EOF | [fgetc：怎样区分字节 255 和输入结束？](index.html#ch23-25) |
| 引擎重新播种和独立的分布 reset | [随机引擎状态：复制以后会得到独立随机流吗？](index.html#ch29-11) |
| GNU Make 同名文件和伪目标启动 | [调试与边界测试：观察状态的变化](index.html#ch32-22) |
| await_suspend 的当前 promise 句柄入参 | [co_await 表达式怎么得到一个值？](index.html#ch37-12) |
| C++26 原生数组比较删除及完整范围对照 | [C++26 原生数组：直接比较为什么要改？](index.html#ch38-19) |
| list 跨分配器时的插入与清空顺序 | [list::splice：节点换了容器，原来的引用还在吗？](index.html#ch25-07) |
| 显式枚举分支的 Clang 构建诊断 | [assert、输入校验与检测工具各有职责](index.html#ch32-21) |
| 两种 make_unique 工厂的值初始化与默认初始化 | [unique_ptr：一个明确的所有者](index.html#ch13-03) |
| 有界 ranges::advance 返回未走的步数 | [next、advance、distance：位置与移动成本分开看](index.html#ch24-09) |
| CMake 的源文件 glob 在配置阶段形成 | [CMake 生成头文件：为什么改输入后增量构建没更新？](index.html#ch32-06) |
| 成员与自由 operator co_await 共同重载 | [两次 co_await 使用同一个等待器吗？](index.html#ch37-15) |
| C++26 hypot 常量求值及避免中间上溢 | [舍入与稳定计算：floor、trunc、round、hypot 各解决什么？](index.html#ch30-09) |
| 范围 for 对 begin 和 end 的类作用域查找 | [范围 for：逐个访问元素](index.html#ch05-10) |
| 两个类模板偏特化的交集与歧义 | [全特化、偏特化与函数重载：按不同机制定制](index.html#ch21-03) |
| error_code 与 error_condition 的类别映射 | [文件系统操作：exists 成功后，还要检查 create 吗？](index.html#ch29-09) |
| 多编译单元混用 Clang RTTI 选项 | [多文件程序：从源文件编译到目标文件链接](index.html#ch32-01) |
| 同步流在异常展开时析构并提交缓冲 | [osyncstream 的 flush 与 emit 分别做什么？](index.html#ch35-10) |
| text_encoding 的名称匹配与原拼写 | [text_encoding：标签拼写不同，怎样识别同一个编码？](index.html#ch41-40) |
| 复合乘法反复写回及链式赋值的中间类型 | [显式转换：把转换意图写出来](index.html#ch03-03) |
| 自移动时 unique_ptr 与 string 的不同后置条件 | [移动：允许接管资源，别猜原值](index.html#ch14-02) |
| 从类模板基类推导或显式选定类型 | [函数模板：同一操作用于不同类型](index.html#ch18-01) |
| Clang 的 -x 输入模式及恢复自动识别 | [多文件程序：从源文件编译到目标文件链接](index.html#ch32-01) |
| 异步提交准备函数对象与领取运行异常 | [future：等待异步计算的结果](index.html#ch34-06) |
| 带初值的包含式和排除式扫描 | [扫描与差分：包含当前项和排除当前项有何区别？](index.html#ch30-04) |
| 同签名闭包转换到统一的函数指针 | [泛型 lambda：让参数类型自动推导](index.html#ch18-06) |
| 隐式成员赋值失败留下已写状态 | [六个特殊成员：构造新对象与修改旧对象](index.html#ch16-06) |
| 整类显式特化与单个成员函数特化 | [全特化、偏特化与函数重载：按不同机制定制](index.html#ch21-03) |
| CMake 目标创建时读取默认语言标准 | [头文件使用 span，客户目标也需要 C++20 吗？](index.html#ch32-05) |
| 带 void 表达式的 co_return | [补齐 promise_type，让第一个协程跑起来](index.html#ch37-02) |
| 花括号定界的十六进制转义 | [转义字符与字符串中的内嵌零](index.html#ch04-05) |
| C++26 引用包装器通过底层值比较 | [引用包装器：直接按字符串值查找](index.html#ch41-47) |
| C++26 编译期稳定排序 | [编译期稳定排序：怎样保留同组配置的先后？](index.html#ch41-48) |
| 无捕获与带捕获闭包作为模板实参的条件 | [泛型 lambda：让参数类型自动推导](index.html#ch18-06) |
| 相邻对的前项与最长有序前缀的终点 | [partition：把偶数放前面，是否已经完成排序？](index.html#ch26-20) |
| Make 目录依赖只约束准备顺序 | [调试与边界测试：观察状态的变化](index.html#ch32-22) |
| 普通线程移动覆盖及线程自身 join 的错误 | [thread 与 jthread：等待、析构与合作停止](index.html#ch35-01) |
| 协程须写确定的返回类型 | [调用者收到的对象从哪里来？](index.html#ch37-03) |
| search_n 连续匹配的半开区间 | [ranges::search：空匹配与未命中如何区分？](index.html#ch27-03) |
| 静态成员地址与非静态成员指针 | [头文件里能定义一个共享的 inline 变量吗？](index.html#ch07-08) |
| 裸字符串字面量在条件中的转换 | [逻辑或 || 的短路求值](index.html#ch05-03) |
| 切换联合体活动成员前显式关闭资源 | [union：同一存储换了成员，谁记得当前类型？](index.html#ch28-19) |
| 结构类型保存可按值比较的模板标签 | [类类型值参数：一次传入一个 Point](index.html#ch18-12) |
| 将独占堆顶放到末尾再移动 | [priority_queue：怎样让最小值先取出？](index.html#ch25-19) |
| 依赖文件是否收录系统头 | [默认实参从 2 改成 5，为什么要重编所有依赖公共头的文件？](index.html#ch32-17) |
| 从长度生成同类型索引与空范围 | [views::indices：怎样从容器长度得到索引？](index.html#ch41-08) |
| 在处理器外记录异常文字或保存异常 | [throw 与 catch：异常如何越过调用边界](index.html#ch13-07) |
| 源码八进制与文本流自动识别进制 | [整数进制与数字分隔符](index.html#ch04-01) |
| 动态转换到最派生对象的 void 指针 | [dynamic_cast 与 typeid：运行期类型要有多态前提](index.html#ch15-17) |
| 模板实参扩充实参关联查找的命名空间 | [using std::size：标准后备与 ADL 怎样一起查长度？](index.html#ch21-11) |
| Make 目标专属配置和失败产物的清理 | [调试与边界测试：观察状态的变化](index.html#ch32-22) |
| 原子 += 的新值和 fetch_add 的旧值 | [RMW：fetch_add 的旧值与修改顺序](index.html#ch36-05) |
| 成员协程的隐式对象和 promise 构造回退 | [promise 怎样使用协程参数来构造？](index.html#ch37-19) |
| const indirect 将只读限制传递给目标 | [indirect：动态对象的值语义](index.html#ch41-26) |
| optional 回调结果嵌套与扁平化 | [optional::or_else：有值时会调用备用函数吗？](index.html#ch28-04) |
| const_cast 恢复访问与实际对象可修改性 | [const 对象 move 后通常仍走复制](index.html#ch19-13) |
| 枚举同值标签的 switch 诊断 | [switch 与 break：离开分支](index.html#ch05-05) |
| 泛型 lambda 递归前须确定返回类型 | [泛型 lambda：让参数类型自动推导](index.html#ch18-06) |
| peek 重置 gcount 并保留读取位置 | [read 与 gcount：短读失败，已读字节还能用吗？](index.html#ch23-22) |
| 帧分配省略与存活 promise 不是同一计数 | [协程分配帧失败时，调用方得到什么？](index.html#ch37-07) |
| C++26 路径转义及通用路径表示 | [C++26 路径格式化：文件名含换行时怎样保留一行日志？](index.html#ch41-41) |
| hh_mm_ss 的幅度、符号和完整时长 | [chrono：1500 毫秒为什么既能变成 1 秒，也能变成 1.5 秒？](index.html#ch29-01) |
| make_shared 与类专属分配日志 | [shared_ptr：多个所有者共享生命周期](index.html#ch13-05) |
| 同一次包展开要求等长 | [参数包与折叠表达式](index.html#ch18-08) |
| 将 span 按元素或字节截取前缀 | [first<2> 与 first(2)：前缀长度怎样进入类型？](index.html#ch10-11) |
| CMake 用当前配置求值编译定义 | [assert：调试断言与 NDEBUG](index.html#ch32-20) |
| 条件等待只释放传入的锁对象一次 | [条件变量：等待状态满足](index.html#ch34-04) |
| 生成器后置递增的返回类型 | [从生成器当前位置创建子范围：谁持有游标？](index.html#ch37-22) |
| 输入视图对元素引用、size 和下标的支持 | [as_input：降低迭代能力后，还能修改底层元素吗？](index.html#ch41-09) |
| 尾斜杠影响文件名和父路径 | [path 组件：/ 与 += 为什么得到不同路径？](index.html#ch29-08) |
| 过期弱引用提升失败的两种形式 | [weak_ptr：观察共享对象，但不延长生命](index.html#ch13-06) |
| 数组所有者必须保留分配首址 | [动态数组：数组所有者使用正确删除形式](index.html#ch17-03) |
| 两次文件大小查询覆盖错误码 | [文件系统操作：exists 成功后，还要检查 create 吗？](index.html#ch29-09) |
| 对象库文件与公开编译用法的传播 | [头文件使用 span，客户目标也需要 C++20 吗？](index.html#ch32-05) |
| await_suspend 要求确切的返回类型 | [await_suspend 返回句柄：恢复的是哪个协程？](index.html#ch37-13) |
| 异常匹配不应用枚举到整数的提升 | [重抛异常：保留原来的动态类型](index.html#ch17-16) |
| fdopen 只接管副本而 dup 共享文件偏移 | [自定义删除器：把C资源接入RAII](index.html#ch17-05) |
| 文件权限的替换和追加 | [文件系统操作：exists 成功后，还要检查 create 吗？](index.html#ch29-09) |
| configure_file 的两种变量替换时点 | [CMake 生成头文件：为什么改输入后增量构建没更新？](index.html#ch32-06) |
| 硬件并行度提示为零及应用上限 | [jthread：自动等待线程结束](index.html#ch34-01) |
| 构造函数和全局 main 禁止使用协程体 | [调用者收到的对象从哪里来？](index.html#ch37-03) |
| 非空 constexpr 异常指针不可保留本次创建的异常 | [constexpr 异常：常量求值也能处理失败](index.html#ch38-06) |
| Clang 变长数组扩展的警告和严格构建 | [assert、输入校验与检测工具各有职责](index.html#ch32-21) |
| typeid 的多态空指针与不求值操作数 | [dynamic_cast 与 typeid：运行期类型要有多态前提](index.html#ch15-17) |
| using enum 导入两个同名枚举项 | [enum 与 enum class：名字在哪里，值怎样转换？](index.html#ch11-07) |
| unique_ptr 的自定义可空指针表示 | [自定义删除器：把C资源接入RAII](index.html#ch17-05) |
| 按目标函数指针类型推导模板参数 | [把函数地址当参数，怎样安全调用？](index.html#ch09-11) |
| vector 缩容请求和旧地址失效条件 | [vector：插入以后，先前保存的引用还能读吗？](index.html#ch25-02) |
| CMake 标准级别和扩展开关 | [头文件使用 span，客户目标也需要 C++20 吗？](index.html#ch32-05) |
| join 后的线程标识和标识复用 | [thread 与 jthread：等待、析构与合作停止](index.html#ch35-01) |
| C++26 指针对齐检查与有条件的对齐承诺 | [指针对齐检查：跳过一个元素后还能走对齐路径吗？](index.html#ch41-10) |
| format_to_n 的实际写入和完整长度 | [dynamic_format：怎样使用运行中取得的格式字符串？](index.html#ch41-21) |
| 模板模板参数匹配种类，默认容量仍是非类型参数 | [别名模板：简化类型名字，不创建新的类型](index.html#ch21-05) |
| chunk_by 按相邻元素切分 | [管道顺序：先筛选再取两项，与先取两项相同吗？](index.html#ch27-21) |
| Make 包含依赖文件后选取默认目标 | [调试与边界测试：观察状态的变化](index.html#ch32-22) |
| await_ready 结果的上下文布尔转换 | [co_await 表达式怎么得到一个值？](index.html#ch37-12) |
| 编译期 bind_front 与 not_fn 的非空实参 | [编译期绑定函数指针：空值何时会被拒绝？](index.html#ch41-20) |
| drop_while 只移除匹配前缀 | [管道顺序：先筛选再取两项，与先取两项相同吗？](index.html#ch27-21) |
| 多字符字面量与完整文本字段 | [转义字符与字符串中的内嵌零](index.html#ch04-05) |
| 传给 emplace 的旧成员引用会失效 | [移动 optional：外层有值，内层指针为什么为空？](index.html#ch28-05) |
| create_directory 未新建与出错的区分 | [文件系统操作：exists 成功后，还要检查 create 吗？](index.html#ch29-09) |
| 线程退出通知在 TLS 析构后的锁交接 | [条件变量：等待状态满足](index.html#ch34-04) |
| co_await 不能写进默认实参 | [调用者收到的对象从哪里来？](index.html#ch37-03) |
| 用户指引抑制聚合类模板推导候选 | [CTAD 与推导指南：从构造实参确定类模板类型](index.html#ch19-15) |
| 反斜杠续行先于单行注释 | [写了 #include，声明在哪一步进入程序？](index.html#ch08-01) |
| 对齐存储上的构造失败与重新尝试 | [分配与构造：管理两层生命周期](index.html#ch17-17) |
| 位图转无符号整数的值范围 | [byte 与 bitset：一个掩码值，与一组布尔位有什么区别？](index.html#ch30-15) |
| Clang 双引号包含和普通搜索目录 | [写了 #include，声明在哪一步进入程序？](index.html#ch08-01) |
| 线程交换时停止源的对应关系 | [thread 与 jthread：等待、析构与合作停止](index.html#ch35-01) |
| 带协程参数的帧分配与普通释放 | [协程帧用了带参数分配，销毁时会传回参数吗？](index.html#ch37-08) |
| 不同无作用域枚举位或的标准变化 | [enum 与 enum class：名字在哪里，值怎样转换？](index.html#ch11-07) |
| 投影比较中的双输入结束位置与最小值复制 | [算法返回位置：何时才能解引用？](index.html#ch26-11) |
| 同名函数隐藏类名时只查找类型 | [两个函数都叫 twice，怎样指明要调用谁？](index.html#ch07-03) |
| do-while 的 continue 继续位置 | [do-while：循环体至少执行一次](index.html#ch05-12) |
| 共同类型和共同引用的所有权区别 | [共同类型与共同引用：选中的配置要复制吗？](index.html#ch19-23) |
| CMake 成对的编译参数参与去重 | [头文件使用 span，客户目标也需要 C++20 吗？](index.html#ch32-05) |
| 文件流原生句柄的前置条件与失效时点 | [C++26 文件流：读到末尾还能查询原生句柄吗？](index.html#ch41-42) |
| lambda 捕获默认项与函数指针转换 | [泛型 lambda：让参数类型自动推导](index.html#ch18-06) |
| 相邻差分原地写回与首项次序 | [扫描与差分：包含当前项和排除当前项有何区别？](index.html#ch30-04) |
| 初始化捕获去除源上的顶层 const | [lambda 初始化捕获与 mutable：闭包也有自己的状态](index.html#ch19-17) |
| 类专属分配的对齐重载与缓冲区连续预留 | [分配与构造：管理两层生命周期](index.html#ch17-17) |
| 成员模板特化不能覆盖基类虚函数 | [override、final 与隐藏：先查名字再选函数](index.html#ch15-15) |
| mdspan 两种连续维度映射 | [不重排连续数据，能用二维下标访问吗？](index.html#ch10-09) |
| Make 独立配方进程与切换目录 | [调试与边界测试：观察状态的变化](index.html#ch32-22) |
| 比较交换读取浮点值表示 | [compare_exchange：失败更新 expected 与循环](index.html#ch36-07) |
| 协程不能声明 constexpr | [调用者收到的对象从哪里来？](index.html#ch37-03) |
| 整数序列的 const 绑定仍可得到值 | [C++26 拆分整数序列：从 const 源拆出的值能改吗？](index.html#ch41-14) |
| 共享所有权实际持有的删除器 | [shared_ptr：多个所有者共享生命周期](index.html#ch13-05) |
| 不能用 sizeof 检查位域表达式 | [结构化绑定得到位域时，const 引用会跟着改吗？](index.html#ch11-04) |
| integral 包含 bool 与 make_unsigned 的输入限制 | [concept：直接约束模板参数](index.html#ch20-01) |
| 单遍输入抽样的迭代要求与实际尾位置 | [洗牌与抽样：哪些结果可以跨实现验证？](index.html#ch29-12) |
| atomic_flag::clear 接受的内存序 | [atomic_flag：test_and_set 返回旧状态还是成功状态？](index.html#ch36-06) |
| 真实协程形参进入 promise 类型查找 | [补齐 promise_type，让第一个协程跑起来](index.html#ch37-02) |
| 恢复 Philox 块计数及块内索引 | [C++26 Philox：恢复计数器后怎样接着读块内结果？](index.html#ch41-50) |
| 带顶层 const 的纯右值构造与赋值 | [返回值：C++17 必选消除与可选 NRVO](index.html#ch16-12) |
| 常量求值中构造带虚基类的对象 | [C++26 常量求值：能构造带虚基类的对象吗？](index.html#ch38-15) |
| CMake 读取生成器发现的依赖文件 | [CMake 生成头文件：为什么改输入后增量构建没更新？](index.html#ch32-06) |
| 条件运算第三操作数为赋值表达式 | [条件运算符：只求值一个候选表达式](index.html#ch19-07) |
| 零长度数组的存储与所有权 | [动态数组：数组所有者使用正确删除形式](index.html#ch17-03) |
| 从调用表达式推导显式对象形参 | [显式对象形参：同一个成员怎样读到派生对象？](index.html#ch19-24) |
| GNU Make 重链接时仍需完整的 C++ 目标文件 | [Make 启动目标与链接输入：为何构建成功却没有运行？](index.html#ch32-23) |
| 独立到达和等待时的屏障阶段令牌 | [latch 与 barrier：一次完成和重复阶段](index.html#ch35-19) |
| 协程禁止 C 风格尾随省略号 | [调用者收到的对象从哪里来？](index.html#ch37-03) |
| 按 SIMD 掩码选择归约通道 | [SIMD 掩码归约：哪些通道会加入合计？](index.html#ch41-29) |
| copyfmt 保留已有缓冲区内容 | [流格式状态：精度、fixed 与恢复](index.html#ch23-16) |
| consteval 函数的地址与常量结果 | [constexpr 函数：允许常量求值](index.html#ch20-05) |
| 单调资源默认上游和固定容量 | [pmr：vector 怎样使用一块现成缓冲区？](index.html#ch25-24) |
| 逆向查找起点与匹配区间的边界 | [string_view::data 不保证视图末尾零终止](index.html#ch23-04) |
| 指针原子加法按元素计数 | [RMW：fetch_add 的旧值与修改顺序](index.html#ch36-05) |
| 协程普通释放函数的大小重载优先 | [协程帧用了带参数分配，销毁时会传回参数吗？](index.html#ch37-08) |
| C++26 指针零填充与显式对齐 | [C++26 指针格式化：零填充写在前缀的哪一边？](index.html#ch41-22) |
| 模块声明名称不展开对象式宏 | [命名模块：export 与 import 划分接口](index.html#ch33-01) |
| 共享删除器按精确类型查询 | [shared_ptr：多个所有者共享生命周期](index.html#ch13-05) |
| 缩写概念将推导类型作为首参数 | [concept：直接约束模板参数](index.html#ch20-01) |
| join_with 在空组两侧插入分隔符 | [join_with 拼接分组：空组旁边还有分隔符吗？](index.html#ch27-18) |
| CMake 默认目标与安装目的地 | [调试与边界测试：观察状态的变化](index.html#ch32-22) |
| atomic_flag 的只读查询和读改写区别 | [atomic_flag：test_and_set 返回旧状态还是成功状态？](index.html#ch36-06) |
| 生成器迭代器移动及子范围所有权 | [从生成器当前位置创建子范围：谁持有游标？](index.html#ch37-22) |
| 未求值字符串中的转义限制 | [static_assert：用常量表达式生成诊断文字](index.html#ch38-10) |
| weekday 的 C 编码和 ISO 编码 | [月末规则：二月最后一天为何不是固定日期？](index.html#ch29-06) |
| 定位构造失败时寻找匹配的删除函数 | [分配与构造：管理两层生命周期](index.html#ch17-17) |
| 同类模板作为唯一初始化项的 CTAD | [CTAD 与推导指南：从构造实参确定类模板类型](index.html#ch19-15) |
| 跨线程移动锁守卫不转移实际持锁线程 | [unique_lock::release：包装为空，真实锁释放了吗？](index.html#ch35-14) |
| 等待器协议通过左值调用 | [co_await 表达式怎么得到一个值？](index.html#ch37-12) |
| 窄字符流 ignore 的 char 分隔符重载 | [C++26 ignore 的 char 分隔符：高位字节会在哪停下？](index.html#ch41-43) |
| 正则捕获组未参与和匹配零字符 | [regex：整段匹配、局部搜索与替换](index.html#ch23-15) |
| 重写的相等比较必须返回 bool | [六个之外：语言提供什么，又不会自动补什么？](index.html#ch21-25) |
| 移动生成器后继续使用已有迭代器 | [生成器移交后，怎样继续用旧游标？](index.html#ch37-29) |
| using 声明与后续增加的重载 | [缩短命名空间名字，会复制里面的变量吗？](index.html#ch07-04) |
| 分配器销毁对象与单调资源批量归还 | [pmr：vector 怎样使用一块现成缓冲区？](index.html#ch25-24) |
| 从静态函数指针类型推导 noexcept | [noexcept：接口上的不抛出承诺](index.html#ch13-09) |
| next_permutation 到末尾后重排为首项 | [算法返回位置：何时才能解引用？](index.html#ch26-11) |
| GNU Make 同名配方覆盖与缺失头的依赖 | [调试与边界测试：观察状态的变化](index.html#ch32-22) |
| 通过 relaxed 读写连接发布与获取栅栏 | [发布与获取栅栏：隔着 relaxed 读写怎样同步？](index.html#ch36-09) |
| span 计数类型决定推导范围 | [从起点和计数推导 span：同样是 2，为何类型不同？](index.html#ch41-34) |
| bit_ceil 超出原类型时先加宽 | [位工具：70 附近的二次幂、循环移位与字节交换](index.html#ch30-17) |
| 箭头代理递归及继承成员取址 | [运算符重载：保留操作原有含义](index.html#ch15-05) |
| 条件表达式的双向隐式转换冲突 | [条件运算符：只求值一个候选表达式](index.html#ch19-07) |
| 私有析构与默认删除器的访问权 | [new/delete 与独占所有者：先明确释放责任](index.html#ch17-01) |
| 单个结构化绑定名上的属性 | [结构化绑定包：把余下元素收进包](index.html#ch38-02) |
| 局部类引用外围变量时的 ODR 使用条件 | [内层声明同名变量，会改变外层的值吗？](index.html#ch07-01) |
| 在标准线程间串行恢复协程 | [从另一线程恢复协程：继续使用哪份线程局部值？](index.html#ch37-25) |
| 未初始化填充失败时析构已构造元素 | [分配与构造：管理两层生命周期](index.html#ch17-17) |
| 函数名括号与 ADL | [friend 与 ADL：非成员接口也能靠实参被找到](index.html#ch15-06) |
| forward_list 拼接使用开区间 | [forward_list：为什么插入、删除要给前一个位置？](index.html#ch25-06) |
| 按目标配置选择库 | [静态库里的启动代码为什么没有运行？](index.html#ch32-02) |
| CMake 安装后的导入名 | [安装后的程序为什么仍缺配置？](index.html#ch32-32) |
| 用于恢复的句柄地址与 promise 地址 | [移动 Task：空句柄与帧的独占销毁契约](index.html#ch37-09) |
| C++26 字符串视图输出流及初始写入位置 | [从 string_view 构造输出流：打开模式决定首个字符写在哪？](index.html#ch41-44) |
| 词法相对路径的点与空路径 | [path 组件：/ 与 += 为什么得到不同路径？](index.html#ch29-08) |
| 固定底层枚举需要直接列表初始化 | [enum 与 enum class：名字在哪里，值怎样转换？](index.html#ch11-07) |
| 默认赋值可能多次写同一虚基 | [菱形继承：virtual 基类由最派生类初始化](index.html#ch16-04) |
| 模板参数包显式前缀与后续推导 | [参数包与折叠表达式](index.html#ch18-08) |
| 回执编号的多重出现次数 | [算法返回位置：何时才能解引用？](index.html#ch26-11) |
| 实际完成链接的目标生成归档映射 | [静态库里的启动代码为什么没有运行？](index.html#ch32-02) |
| 包索引属于非推导上下文 | [包索引：直接取参数包中的一项](index.html#ch38-01) |
| 静态成员显式特化定义的初始化器 | [全特化、偏特化与函数重载：按不同机制定制](index.html#ch21-03) |
| 循环移位的实际类型宽度与反向步进 | [位工具：70 附近的二次幂、循环移位与字节交换](index.html#ch30-17) |
| Make 启动与链接 | [Make 启动目标与链接输入：为何构建成功却没有运行？](index.html#ch32-23) |
| Make 增量依赖 | [Make 增量构建：改了哪些输入才应重建？](index.html#ch32-24) |
| CTest 运行入口及标准输出 | [CTest 运行哪份程序，重定向由谁处理？](index.html#ch32-25) |
| 深层 const 转换要求中间指针限定 | [指针改地址，和通过指针写值有什么不同？](index.html#ch09-07) |
| 销毁式 delete 的析构责任和选中顺序 | [销毁式 delete：谁负责调用析构？](index.html#ch17-18) |
| 类显式实例化定义检查直接成员定义 | [模板定义与实例化：声明可见不代表能生成实现](index.html#ch21-01) |
| 公约数和公倍数的单边零结果 | [gcd 与 lcm：能求出公约数，就一定能求公倍数吗？](index.html#ch30-01) |
| CMake 接口源归消费方 | [头文件使用 span，客户目标也需要 C++20 吗？](index.html#ch32-05) |
| CMake 安装包的头文件搜索路径 | [安装后的程序为什么仍缺配置？](index.html#ch32-32) |
| 停止令牌按关联的状态比较 | [stop_callback：停止已申请，注册时会发生什么？](index.html#ch35-02) |
| 元组式绑定条件先判断后拆包 | [结构化绑定作条件时，判断的是什么？](index.html#ch38-09) |
| bit_width 的零输入 | [bit 工具：1010 的两个 1，与四位宽度怎样区分？](index.html#ch30-14) |
| 可变参数宏按记号选择分隔逗号 | [给宏传 2 + 3，为什么能得到两倍？](index.html#ch08-06) |
| PMR 普通移动构造使用源分配器 | [PMR 容器怎样跨内存资源交接元素？](index.html#ch25-25) |
| 嵌套 lambda 的协程归属和变参逗号弃用 | [调用者收到的对象从哪里来？](index.html#ch37-03) |
| readsome 零返回与短读区分 | [read 与 gcount：短读失败，已读字节还能用吗？](index.html#ch23-22) |
| 宏实参内逗号保护和发布版类型断言 | [assert：调试断言与 NDEBUG](index.html#ch32-20) |
| 条件表达式的纯右值分支与临时量 | [条件运算符：只求值一个候选表达式](index.html#ch19-07) |
| 单调内存资源 release 后复用原缓冲 | [pmr：vector 怎样使用一块现成缓冲区？](index.html#ch25-24) |
| CMake 目录排除与公开依赖导入 | [安装后的程序为什么仍缺配置？](index.html#ch32-32) |
| 信号量 try_acquire 的虚假失败 | [counting_semaphore：许可计数与发布](index.html#ch35-17) |
| 生成器显式 Val 改变迭代器解引用类型 | [generator 的第二个类型参数怎样改变解引用？](index.html#ch37-23) |
| 枚举式展开接受异构花括号 | [展开语句：逐项生成适合各类型的代码](index.html#ch38-05) |
| addressof 忽略重载地址运算符 | [运算符重载：保留操作原有含义](index.html#ch15-05) |
| case 标签到条件类型的非窄化转换 | [switch 与 break：离开分支](index.html#ch05-05) |
| 类模板的普通友元与模板特化友元 | [friend 与 ADL：非成员接口也能靠实参被找到](index.html#ch15-06) |
| 双范围交换只处理较短前缀 | [算法返回位置：何时才能解引用？](index.html#ch26-11) |
| 泛型原子的平凡复制约束 | [volatile 与 atomic：不同的访问语义](index.html#ch36-01) |
| 编译期包索引和运行期检查 | [包索引：直接取参数包中的一项](index.html#ch38-01) |
| 显式泛型 lambda 调用运算符模板 | [泛型 lambda：让参数类型自动推导](index.html#ch18-06) |
| 零长度 array 的 data 指针值未指定 | [原生数组的长度，也属于对象类型吗？](index.html#ch10-02) |
| CTest 的测试状态约定和空筛选检查 | [CTest 判定通过：退出码、输出匹配与空筛选](index.html#ch32-26) |
| CMake 的编译能力探测缓存 | [CMake 配置时的编译探针，为什么改了选项仍用旧结果？](index.html#ch32-07) |
| 赋值与相等比较的分组 | [优先级决定分组，括号表达意图](index.html#ch04-11) |
| 共享控制块使用的内存资源须覆盖弱观察者寿命 | [shared_ptr：多个所有者共享生命周期](index.html#ch13-05) |
| 按位置展开元组前缀 | [make_tuple 与 tie：保存值还是保存引用？](index.html#ch31-07) |
| 滑窗与分块对不足窗口长度的不同处理 | [C++23 窗口与折叠：分块、滑动、累积有何区别？](index.html#ch27-23) |
| 引用型异步结果与外部值的寿命 | [promise、future 与 shared_future：交付和观察](index.html#ch35-08) |
| 用只读视图借用可恢复的生成器 | [从生成器当前位置创建子范围：谁持有游标？](index.html#ch37-22) |
| 范围替换中的投影旧值与整项新值 | [C++26 ranges::find：花括号查找值从哪里得到类型？](index.html#ch41-46) |
| 在全局警告作错误时保留一个告警组 | [assert、输入校验与检测工具各有职责](index.html#ch32-21) |
| 用户定义字面量的整数和浮点形参 | [字面量加一个后缀，怎样调用函数？](index.html#ch06-09) |
| 记录实际分配数量并单独构造对象 | [分配与构造：管理两层生命周期](index.html#ch17-17) |
| 转发保持对象限定，指针成员的间接对象另行判断 | [forward 保留实参类别，move 转成 xvalue](index.html#ch19-11) |
| 正则零长度匹配时推进搜索 | [regex：整段匹配、局部搜索与替换](index.html#ch23-15) |
| 分开构建和安装并核对实际安装产物 | [安装后的程序为什么仍缺配置？](index.html#ch32-32) |
| 弱引用过期与原子中保存的值变化 | [atomic wait/notify：变化等待与安全发布](index.html#ch36-11) |
| 协程显式对象形参按值保存快照 | [跨暂停的对象寿命：下次恢复时还能读到谁？](index.html#ch37-24) |
| 整数对象表示与固定字节序的编码 | [位工具：70 附近的二次幂、循环移位与字节交换](index.html#ch30-17) |
| 屏障令牌有效阶段和移动 | [latch 与 barrier：一次完成和重复阶段](index.html#ch35-19) |
| atomic_ref 的目标地址 | [C++26 atomic_ref::address：两份包装访问的是同一个对象吗？](index.html#ch41-11) |
| mdspan 的填充、步幅与最小存储 | [带填充的 mdspan：三列记录为什么跨四个元素？](index.html#ch41-36) |
| 以首项为起点的归约及空输入 | [fold_left_first：首项、单项与空范围怎么处理？](index.html#ch27-24) |
| SIMD 尾部部分装载与对齐前置条件 | [SIMD 尾段载入：补出的零和实际零该怎样区分？](index.html#ch41-30) |
| 编译归档与链接可执行程序的探针差别 | [CMake 配置时的编译探针，为什么改了选项仍用旧结果？](index.html#ch32-07) |
| 空所有权、有值访问地址及弱锁定 | [shared_ptr 的访问地址为空，为什么还保活对象？](index.html#ch17-14) |
| 相同数值仍可发生原子读改写 | [原子 min/max：把比较与更新合为一步](index.html#ch41-31) |
| 条件表达式的 void 候选 | [条件运算符：只求值一个候选表达式](index.html#ch19-07) |
| 相对符号链接的解析基点 | [path 组件：/ 与 += 为什么得到不同路径？](index.html#ch29-08) |
| 目标私有告警 | [头文件使用 span，客户目标也需要 C++20 吗？](index.html#ch32-05) |
| 原子位登记与整体交换 | [RMW：fetch_add 的旧值与修改顺序](index.html#ch36-05) |
| 拼接视图的元素数量与随机访问条件 | [views::concat：把多个范围接在一起](index.html#ch41-07) |
| 输出流和读写流的默认打开模式 | [fstream：真实文件读写与 RAII 清理](index.html#ch23-18) |
| 不传播分配器时的容器交换条件 | [PMR 容器怎样跨内存资源交接元素？](index.html#ch25-25) |
| 直接推导偏特化参数后施加约束 | [别名模板：简化类型名字，不创建新的类型](index.html#ch21-05) |
| 跨回调包装类型的空状态 | [copyable_function：拥有并复制回调状态](index.html#ch41-24) |
| 联合体的活动成员和共同初始序列 | [联合体的共同初始序列：怎样先读标志再选记录？](index.html#ch16-18) |
| 部分排序复制的实际输出边界 | [部分排序复制：只读本轮写出的最短耗时](index.html#ch27-25) |
| 不同进制及后缀的整数字面量候选类型 | [整数进制与数字分隔符](index.html#ch04-01) |
| PMR 容器把资源传给内层 PMR 字符串 | [pmr：vector 怎样使用一块现成缓冲区？](index.html#ch25-24) |
| 从其他实参推导后选择函数指针目标 | [先推导 T，再判断指针实参能否转换](index.html#ch21-09) |
| CMake 生成器依赖的两个层次和列表实参传递 | [CMake 生成头文件：为什么改输入后增量构建没更新？](index.html#ch32-06) |
| 字符串 copy 的数量和终止符边界 | [string：查找、截取与替换](index.html#ch23-01) |
| 位域声明对重载选择与随后绑定的影响 | [结构化绑定得到位域时，const 引用会跟着改吗？](index.html#ch11-04) |
| C 字符串的指针比较与借用文本比较 | [string_view：只读借用文本](index.html#ch22-02) |
| 逗号折叠的重载入口和安全排除方式 | [参数包与折叠表达式](index.html#ch18-08) |
| C++20 累积值传入二元操作的值类别 | [reduce：没有并行策略，也能改变求和分组吗？](index.html#ch26-28) |
| 停止源移动会转交请求能力 | [stop_callback：停止已申请，注册时会发生什么？](index.html#ch35-02) |
| 调用形参与协程帧中参数副本的建立顺序 | [跨暂停的对象寿命：下次恢复时还能读到谁？](index.html#ch37-24) |
| 引用可选对象回退的返回类型与绑定 | [optional<T&>：可空的引用借用](index.html#ch41-15) |
| 递归删除的返回数、错误码和符号链接 | [文件系统操作：exists 成功后，还要检查 create 吗？](index.html#ch29-09) |
| 旧接口析构异常的处理器和显式退出 | [捕获旧成员的析构异常后，怎样继续执行？](index.html#ch17-24) |
| 饱和除法的极限商与零分母 | [饱和除法：最小整数和零分母分别怎样处理？](index.html#ch41-52) |
| 字符串字面量存储身份与文本比较 | [string_view：只读借用文本](index.html#ch22-02) |
| 带捕获的删除器能移动构造但不能赋值 | [unique_ptr 移动赋值时，谁清理目标原有资源？](index.html#ch17-06) |
| disjunction 保留选中类型值与布尔简写 | [条件选类型：为什么未选中的类型实参也必须合法？](index.html#ch21-15) |
| 互相独立的停止回调调用顺序 | [stop_callback：停止已申请，注册时会发生什么？](index.html#ch35-02) |
| 等待操作数与二元加法的优先级 | [co_await 表达式怎么得到一个值？](index.html#ch37-12) |
| 编译期稳定分组与分界位置 | [partition：把偶数放前面，是否已经完成排序？](index.html#ch26-20) |
| 范围 for 初始化语句和临时对象寿命 | [范围 for：逐个访问元素](index.html#ch05-10) |
| switch 的类条件与显式枚举转换 | [switch 与 break：离开分支](index.html#ch05-05) |
| 用空地址和自定义删除器建立共享组 | [shared_ptr 的访问地址为空，为什么还保活对象？](index.html#ch17-14) |
| 空目录与零字节文件的筛选 | [文件系统操作：exists 成功后，还要检查 create 吗？](index.html#ch29-09) |
| 交换 promise 后保留状态上的领取限制 | [promise、future 与 shared_future：交付和观察](index.html#ch35-08) |
| 固定容量容器的交换异常规格 | [inplace_vector：大小可变，容量固定](index.html#ch41-01) |
| 范围不等长时没有元素比较与投影 | [equal：只比前缀，还是比较两份完整清单？](index.html#ch26-09) |
| const 对象中引用成员仍保留指向目标 | [const 成员函数：承诺只读访问](index.html#ch12-04) |
| find_last 返回尾段及空范围边界 | [find_last：最后一次命中后的尾段怎样计数？](index.html#ch27-26) |
| visit 转发限定时普通重载与模板的选择 | [visit：当前只含 int，为什么还检查 double 分支的返回？](index.html#ch28-17) |
| 构建目标名与产物名 | [安装后的程序为什么仍缺配置？](index.html#ch32-32) |
| 切换 SDK 后的库缓存 | [CMake 配置时的编译探针，为什么改了选项仍用旧结果？](index.html#ch32-07) |
| 内建二维下标与 C++23 多实参下标 | [二维数组退化后，指针指向一个整数还是一行？](index.html#ch10-08) |
| 多态对象在两个公开基类之间的横向转换 | [菱形继承：virtual 基类由最派生类初始化](index.html#ch16-04) |
| 共同引用在不同算术类型上可能返回值 | [共同类型与共同引用：选中的配置要复制吗？](index.html#ch19-23) |
| any 原位构造的可复制类型要求 | [any_cast：类型不匹配时返回空，还是抛异常？](index.html#ch31-09) |
| 类分配函数的作用域与全局定位分配 | [分配与构造：管理两层生命周期](index.html#ch17-17) |
| 用空策略成员做地址键的限制 | [用空策略成员的地址做键，会得到两个不同地址吗？](index.html#ch16-19) |
| 流式停止时保留首个未输出的标记 | [流式 take_while：首个未输出的标记在哪里？](index.html#ch27-27) |
| lambda 未求值语境与需要捕获的数组实参 | [泛型 lambda：让参数类型自动推导](index.html#ch18-06) |
| 对象成员使隐式复制构造只能接收可写来源 | [六个特殊成员：构造新对象与修改旧对象](index.html#ch16-06) |
| 析构类型概念的不抛要求 | [标准 concepts 的语义边界：表达式成立不等于符合规律](index.html#ch21-18) |
| 平凡可复制与构造 const 来源副本的区别 | [requires-clause 组合：限制候选并按顺序短路](index.html#ch21-16) |
| 文件描述符复制时采用当前输出去向 | [分辨诊断阶段：编译、链接、运行与逻辑](index.html#ch32-12) |
| 类默认赋值逐元素处理数组成员 | [原生数组的长度，也属于对象类型吗？](index.html#ch10-02) |
| 信号屏障的同线程范围 | [发布与获取栅栏：隔着 relaxed 读写怎样同步？](index.html#ch36-09) |
| 空操作协程与空句柄的完成和判空条件 | [await_suspend 返回句柄：恢复的是哪个协程？](index.html#ch37-13) |
| 借用回调的构造和赋值资格 | [function_ref 构造：接受目标，不代表延长它的寿命](index.html#ch41-19) |
| 显式对象成员函数的普通函数指针 | [显式对象形参：同一个成员怎样读到派生对象？](index.html#ch19-24) |
| 浮点余数的截断商、最近整数商和转向 | [浮点余数：怎样把方向差化成最短转角？](index.html#ch30-18) |
| 可复制回调的返回引用和 noexcept 构造条件 | [copyable_function 的 const 签名：外部对象也只读吗？](index.html#ch41-25) |
| 通过对象访问静态成员仍会求值表达式 | [static 与 inline 成员：类共享状态的定义位置](index.html#ch15-02) |
| 普通 delete 遇到析构异常仍调用释放函数 | [销毁式 delete：谁负责调用析构？](index.html#ch17-18) |
| 范围 for 与 ranges::range 对后置递增的要求 | [范围 for：逐个访问元素](index.html#ch05-10) |
| 浮点字符转换的指数格式和消费完整性 | [from_chars：完整消费、范围错误与提交](index.html#ch23-13) |
| 虚函数静态访问检查和动态覆写 | [虚函数默认实参：参数按静态类型选，函数按动态类型选](index.html#ch16-03) |
| 类外默认构造和值初始化的零值条件 | [聚合的版本差异：= default 也算声明构造函数](index.html#ch16-16) |
| 泛型判别有作用域枚举 | [enum 与 enum class：名字在哪里，值怎样转换？](index.html#ch11-07) |
| 单遍 lazy_split 的分隔模式上限 | [views::split：相邻和末尾分隔符会留下空字段吗？](index.html#ch27-17) |
| 编码未报告、未登记与输入名称 | [text_encoding：标签拼写不同，怎样识别同一个编码？](index.html#ch41-40) |
| 递归扫描停止进入子树与当前条目保留 | [path 组件：/ 与 += 为什么得到不同路径？](index.html#ch29-08) |
| 条件 explicit 对构造候选的影响 | [explicit：阻止不经意的隐式转换](index.html#ch12-03) |
| 移位后的有效前缀与实际删除 | [shift_left：什么时候才真的缩短清单？](index.html#ch27-28) |
| 安装并导出公共头文件集合 | [安装后的程序为什么仍缺配置？](index.html#ch32-32) |
| 直接构造、隐式转换及不抛析构三个检查 | [copy_constructible<T&> 为真，能证明对象可复制吗？](index.html#ch21-24) |
| 多个对齐说明取最严格的非零要求 | [标准布局与对齐：对象大小不等于成员大小之和](index.html#ch16-01) |
| 批量引入基类调用运算符的 using 展开 | [参数包与折叠表达式](index.html#ch18-08) |
| for_each 投影返回值和引用的改写对象 | [for_each：累计状态在哪里，原对象为什么还是零？](index.html#ch26-06) |
| CMake 配置期写文件与生成期写文件 | [CMake 生成头文件：为什么改输入后增量构建没更新？](index.html#ch32-06) |
| CMake 子目录在被处理时继承编译宏 | [头文件使用 span，客户目标也需要 C++20 吗？](index.html#ch32-05) |
| 同步输出缓冲区与独立格式状态 | [osyncstream 的 flush 与 emit 分别做什么？](index.html#ch35-10) |
| 拼接视图时左值复制与右值移动的分配器 | [C++26 字符串拼接：哪一端需要拥有字符？](index.html#ch41-38) |
| decay 对函数类型和数组类型的转换 | [forward 保留实参类别，move 转成 xvalue](index.html#ch19-11) |
| 原始整数槽位的默认构造与值构造 | [分配与构造：管理两层生命周期](index.html#ch17-17) |
| 以 void 检查可调用性与要求实际 void 返回 | [requires 表达式：四类要求分别检查什么](index.html#ch21-13) |
| 成员 getline 在容量边界取得分隔符 | [read 与 gcount：短读失败，已读字节还能用吗？](index.html#ch23-22) |
| 打包任务当场执行与线程退出时才就绪 | [packaged_task：拿到 future 时任务执行了吗？](index.html#ch34-12) |
| 字符串视图查找的空模式和位置边界 | [string_view：只读借用文本](index.html#ch22-02) |
| 有作用域不透明枚举的默认底层类型 | [enum 与 enum class：名字在哪里，值怎样转换？](index.html#ch11-07) |
| 跨步代理写回和显式值切片副本 | [valarray 的跨步切片：写入时修改原序列吗？](index.html#ch30-19) |
| 限定的显式析构调用与虚析构 | [构造析构中的虚调用：只到当前阶段的类](index.html#ch16-02) |
| 从末尾查找非空白字符并确定截取长度 | [string_view：只读借用文本](index.html#ch22-02) |
| 系统头文件的实际搜索顺序 | [头文件使用 span，客户目标也需要 C++20 吗？](index.html#ch32-05) |
| 生成器左值产出副本和右值产出借用 | [generator 的第二个类型参数怎样改变解引用？](index.html#ch37-23) |
| 引用可选从拥有型可选的当时元素建立绑定 | [optional<T&>：可空的引用借用](index.html#ch41-15) |
| 局部静态初始化前后登记的退出回调 | [从 main 返回与直接 exit，清理顺序有何不同？](index.html#ch32-15) |
| 一个隐式转换序列中的用户定义转换限制 | [explicit：阻止不经意的隐式转换](index.html#ch12-03) |
| 非法负数组长度与合法零长度的分配 | [动态数组：数组所有者使用正确删除形式](index.html#ch17-03) |
| 从别名展开的类型形状推导类型参数 | [别名模板：简化类型名字，不创建新的类型](index.html#ch21-05) |
| 有序包含验证重复次数 | [lower_bound 指向 7，为什么仍没找到 4？](index.html#ch26-24) |
| 归档按文件基名替换同名成员 | [静态库里的启动代码为什么没有运行？](index.html#ch32-02) |
| 生成器的非同型区间与 common_view 限制 | [从生成器当前位置创建子范围：谁持有游标？](index.html#ch37-22) |
| 整数分段的词典序与真前缀 | [排序以后，同组记录还能保留原来先后吗？](index.html#ch26-17) |
| 默认内联命名空间与显式旧版本调用 | [内联命名空间：默认 API 版本怎样选择？](index.html#ch07-10) |
| 条件表达式的类型、值类别与抛出的异常类型 | [条件运算符：只求值一个候选表达式](index.html#ch19-07) |
| 捕获式 lambda 作为空资源槽的删除器 | [自定义删除器：把C资源接入RAII](index.html#ch17-05) |
| 分开声明的类模板默认实参与数组界限推导 | [默认模板实参与非类型参数：默认值也成为类型身份](index.html#ch21-02) |
| vector 缩小时的接口类型要求 | [vector：插入以后，先前保存的引用还能读吗？](index.html#ch25-02) |
| 单遍生成器使用同一游标探测空范围和继续迭代 | [从生成器当前位置创建子范围：谁持有游标？](index.html#ch37-22) |
| 弱观察者过期、清空和双空的所有权比较 | [owner_hash 与 owner_equal：别名指针按哪一组去重？](index.html#ch41-17) |
| 最佳重载与其访问权限检查 | [没有精确匹配时，重载还能选出来吗？](index.html#ch06-07) |
| 正则替换输出中的未匹配文本 | [regex：整段匹配、局部搜索与替换](index.html#ch23-15) |
| 线程调用器保存值与借用原左值 | [thread 参数：按值、std::ref 与移动所有权分别传了什么？](index.html#ch35-03) |
| 生成器委托的产出类型约束 | [委托子生成器：先产出 1 再抛异常，外层还能补发 9 吗？](index.html#ch37-26) |
| 单段和双段拼接结果的借用条件 | [views::concat：把多个范围接在一起](index.html#ch41-07) |
| 固定底层枚举的提升与重载排序 | [enum 与 enum class：名字在哪里，值怎样转换？](index.html#ch11-07) |
| 内组引用与 join 的前向遍历 | [展平多个范围：复制内组会改变遍历能力吗？](index.html#ch27-29) |
| 内建数组引用模板与指针模板的重载歧义 | [两个模板各有一个固定参数，为什么仍会歧义？](index.html#ch21-22) |
| promise 结果构造失败后交付异常 | [promise、future 与 shared_future：交付和观察](index.html#ch35-08) |
| C++26 透明比较器的异构插入 | [C++26 的 map::at：用带长度的视图查键](index.html#ch41-37) |
| 文本字面量推导出指针与复制为字符数组 | [原生数组的长度，也属于对象类型吗？](index.html#ch10-02) |
| 成员指针反向转换后对最派生对象的要求 | [运算符重载：保留操作原有含义](index.html#ch15-05) |
| 内建下标调换位置时的求值顺序 | [原生数组的长度，也属于对象类型吗？](index.html#ch10-02) |
| 数组默认构造中临时实参的寿命 | [直接绑定和传回引用：临时对象何时销毁？](index.html#ch09-14) |
| 多个特化实例化同签名友元导致重定义 | [friend 与 ADL：非成员接口也能靠实参被找到](index.html#ch15-06) |
| 按自身类型递增的 iota 种子 | [inner_product：累加器是 long long，乘法也自动加宽吗？](index.html#ch30-03) |
| 分类函数的编译浮点假设 | [浮点边界：min 为什么是正数，NaN 又该怎样识别？](index.html#ch30-05) |
| 定时等待与谓词读取的共享状态 | [条件变量：等待状态满足](index.html#ch34-04) |
| 零容量 inplace_vector 的可平凡复制性质 | [inplace_vector：大小可变，容量固定](index.html#ch41-01) |
| class 基类省略访问限定的含义 | [继承访问：public 替代关系与 private 实现复用](index.html#ch15-10) |
| Lambda 捕获列表初始化器的名字查找 | [lambda 初始化捕获与 mutable：闭包也有自己的状态](index.html#ch19-17) |
| invocable 对转发后的值类别做调用检查 | [标准 concepts 的语义边界：表达式成立不等于符合规律](index.html#ch21-18) |
| 有序多键容器未命中的两个查找端点 | [map：同一个键写入两次，旧值会被覆盖吗？](index.html#ch25-10) |
| 静态初始化与退出期析构的构建诊断 | [从 main 返回与直接 exit，清理顺序有何不同？](index.html#ch32-15) |
| 从原子计数读取值与按值返回原子包装器 | [atomic：让单个共享计数原子更新](index.html#ch34-05) |
| 可选值的范围格式化资格 | [optional 作为范围：零个或一个元素](index.html#ch41-05) |
| 默认化比较的引用成员条件 | [三种比较类别：strong、weak 与 partial](index.html#ch15-09) |
| 提取前与持有节点期间取得的元素指针 | [节点句柄改键：重新插入失败后，节点归谁？](index.html#ch25-13) |
| 复制列表 CTAD 选中显式推导指引 | [CTAD 与推导指南：从构造实参确定类模板类型](index.html#ch19-15) |
| 多重并集的重复元素数量与来源 | [merge：两个有序输入怎样合成有序结果？](index.html#ch26-18) |
| map 类型与范围循环的隐式构造 | [map：按键组织有序数据](index.html#ch24-06) |
| 用零宽位域划分并发内存位置 | [数据竞争与逻辑竞争：原子步骤不等于事务](index.html#ch36-03) |
| 对已为 view 的左值调用 views::all | [view 离开作用域后，保存的迭代器还能使用吗？](index.html#ch27-14) |
| reduce 需要可用的四种异构操作组合 | [reduce：没有并行策略，也能改变求和分组吗？](index.html#ch26-28) |
| C 风格基类转换的访问性例外 | [显式转换：把转换意图写出来](index.html#ch03-03) |
| if 条件临时量的释放与分支最外层的名字冲突 | [if 与 switch 的初始化语句](index.html#ch05-07) |
| 依赖异常说明单独实例化 | [SFINAE：立即上下文失败移除候选，函数体错误仍是硬错](index.html#ch21-12) |
| 前缀后缀查询如何要求范围能力 | [contains：只问是否存在，能用临时容器吗？](index.html#ch27-15) |
| 虚函数定义与 Clang 弱虚表诊断 | [inline 不等于强制展开调用](index.html#ch32-19) |
| 浮点 lerp 对区间外系数外推 | [midpoint：为什么不直接写 (low+high)/2？](index.html#ch30-02) |
| 转换临时共享指针与直接引用绑定的计数 | [Base 析构非虚，shared_ptr<Base> 为什么仍销毁 Derived？](index.html#ch17-12) |
| 从转发引用的推导类型查询容器元素 | [requires 表达式：四类要求分别检查什么](index.html#ch21-13) |
| 双输出 partition_copy 的尾后位置 | [partition：把偶数放前面，是否已经完成排序？](index.html#ch26-20) |
| promise 领取凭证与发布值的并发规则 | [promise、future 与 shared_future：交付和观察](index.html#ch35-08) |
| generator<int&> 要求可绑定的普通产出 | [generator 的第二个类型参数怎样改变解引用？](index.html#ch37-23) |
| 原地归并的常量求值和双向差额 | [merge：两个有序输入怎样合成有序结果？](index.html#ch26-18) |
| 零输入的低位连续零数 | [位工具：70 附近的二次幂、循环移位与字节交换](index.html#ch30-17) |
| 外部函数声明在定义翻译单元中的可见性 | [多文件程序：从源文件编译到目标文件链接](index.html#ch32-01) |
| 连续加法的分组与实参类型 | [优先级决定分组，括号表达意图](index.html#ch04-11) |
| 无值型 expected 的 transform 回调 | [expected<void,E>：成功没有值，错误仍要原因](index.html#ch28-09) |
| const 整数与浮点对象的常量求值资格 | [const 与 constexpr：不可改与可常量求值](index.html#ch03-05) |
| while 条件声明的重新初始化与转换 | [while：每轮先检查条件](index.html#ch05-11) |
| shared_ptr 右值别名构造移交所有权 | [shared_ptr 别名构造：管理对象与访问对象不同](index.html#ch17-11) |
| 泛型 lambda 转函数指针的返回类型 | [泛型 lambda：让参数类型自动推导](index.html#ch18-06) |
| 条件替换复制的输出长度与尾后位置 | [ranges 算法结果：in 与 out 分别走到哪里？](index.html#ch27-02) |
| 严格编译下的公共头名字引入诊断 | [两个函数都叫 twice，怎样指明要调用谁？](index.html#ch07-03) |
| 有符号整数原子的 fetch_add 边界 | [atomic：让单个共享计数原子更新](index.html#ch34-05) |
| 生成器的分配器标签和默认资源回退 | [协程帧用了带参数分配，销毁时会传回参数吗？](index.html#ch37-08) |
| 正则迭代器获取未匹配片段 | [regex：整段匹配、局部搜索与替换](index.html#ch23-15) |
| 成员析构异常规格影响外层析构 | [捕获旧成员的析构异常后，怎样继续执行？](index.html#ch17-24) |
| 空缓冲区的指针算术及下标的偏移类型 | [末尾之后的指针，为什么能减却不能读？](index.html#ch10-07) |
| 变体移动赋值在相同和不同索引下的资源状态 | [variant 原地构造失败后，怎样重新建立可读值？](index.html#ch28-16) |
| 过滤复制实际写出的区间及未写入的目标槽位 | [ranges 算法结果：in 与 out 分别走到哪里？](index.html#ch27-02) |
| 无限递归和歧义声明如何影响严格构建 | [分辨诊断阶段：编译、链接、运行与逻辑](index.html#ch32-12) |
| 契约谓词内的 const 规则与忽略语义 | [一个局部契约，四种求值语义](index.html#ch40-06) |
| C 分配扩容的成功、失败和接管 | [get、release 与 reset：借用、交付和替换](index.html#ch17-07) |
| 成员赋值模板与隐式复制赋值的选择 | [六个特殊成员：构造新对象与修改旧对象](index.html#ch16-06) |
| 关联容器转移节点后的迭代器归属 | [map::merge：合并后，冲突的记录留在哪里？](index.html#ch25-14) |
| 检查乘法按输出类型判断数学结果 | [整数加法越界时，报告失败还是取上限？](index.html#ch41-49) |
| 只读流查看下一字符与退回已读字符 | [读一个字符：>> 与 get 会不会跳过空格？](index.html#ch22-10) |
| 同一条声明中多个初始化的执行顺序 | [auto 推导类型，不是动态类型](index.html#ch03-04) |
| const T& 模式推导的值类型与独立副本 | [auto、auto&、const auto&：复制、借用与只读访问](index.html#ch19-02) |
| 同一流连续提取布尔单词的格式设置 | [读一个字符：>> 与 get 会不会跳过空格？](index.html#ch22-10) |
| C 语言链接限制与同名 C++ 重载 | [调用 C 实现：普通 extern 为什么不能替代 extern "C"？](index.html#ch32-09) |
| 元组逐项访问和范围 for 的区别 | [tuple 与 apply：怎样把一条记录展开成函数参数？](index.html#ch31-03) |
| expected 与普通值直接比较的状态约定 | [and_then：前一步失败时，倍增函数真的没调用吗？](index.html#ch28-11) |
| 逆序复制从尾端读和从输出起点写 | [ranges 算法结果：in 与 out 分别走到哪里？](index.html#ch27-02) |
| Clang 模块导入所需的间接 BMI | [export import：facade 导入 base，为何使用者不一定看见 Token？](index.html#ch33-03) |
| 合并后留在来源表的冲突节点迭代器 | [map::merge：合并后，冲突的记录留在哪里？](index.html#ch25-14) |
| 整数与单一浮点类型进行混合算术 | [整数除法与浮点除法](index.html#ch04-10) |
| macOS 动态库的装载位置与兼容替换 | [macOS 动态库：链接成功后，启动时到哪里找库？](index.html#ch32-03) |
| 常量模板参数绑定对象引用 | [auto 值参数：同时拿到实参的值和类型](index.html#ch18-10) |
| 前向链表的成员反转和通用算法要求 | [list：在节点前插入，原位置为什么没有移走？](index.html#ch25-05) |
| 未定序读写与 Clang 严格诊断 | [分辨诊断阶段：编译、链接、运行与逻辑](index.html#ch32-12) |
| 平方根的常量求值与域错误 | [sqrt：输入 9 和 -1，应该在哪一步分开处理？](index.html#ch30-08) |
| 空独占指针转共享时的计数和删除器 | [Base 析构非虚，shared_ptr<Base> 为什么仍销毁 Derived？](index.html#ch17-12) |
| 动态格式宽度及全串的参数编号 | [format：把数值放入格式字符串](index.html#ch22-06) |
| C++26 日历哈希的有效日期条件 | [日历：构造了二月三十日，为什么还要检查 ok？](index.html#ch29-05) |
| 分段视图外层的前向迭代能力 | [views::split：相邻和末尾分隔符会留下空字段吗？](index.html#ch27-17) |
| 默认化移动构造如何处理内建数组成员 | [六个特殊成员：构造新对象与修改旧对象](index.html#ch16-06) |
| 限定定义在编译阶段检查已声明的签名 | [多文件程序：从源文件编译到目标文件链接](index.html#ch32-01) |
| expected 从错误状态赋值为成功 | [默认构造：optional、expected、variant 都是空吗？](index.html#ch28-18) |
| 友元类型包如何处理非类类型 | [可变参数友元：两类操作怎样分别取得访问权限？](index.html#ch38-18) |
| find_first_of 的双输入迭代类别 | [contains：只问是否存在，能用临时容器吗？](index.html#ch27-15) |
| 只读引用如何从空列表得到零值 | [花括号初始化与窄化检查](index.html#ch03-02) |
| 弱指针复制与移动后两端的锁定 | [shared_ptr 别名构造：管理对象与访问对象不同](index.html#ch17-11) |
| vector 三参数插入的数量和位置 | [vector：插入以后，先前保存的引用还能读吗？](index.html#ch25-02) |
| 命名空间函数的内部链接与头文件声明 | [同名辅助实体，怎样限制在本文件内？](index.html#ch07-07) |
| 普通函数接收花括号时的重载排序 | [没有精确匹配时，重载还能选出来吗？](index.html#ch06-07) |
| future 移动赋值更换领取状态 | [promise、future 与 shared_future：交付和观察](index.html#ch35-08) |
| C++26 空循环的常量表达式条件 | [while：每轮先检查条件](index.html#ch05-11) |

## 桌面交互与维护

- 实验定位同时更新光标、高亮和同步提示，返回讲解保留草稿并恢复当前步骤定位。原锚点被编辑时明确提示实验位置已变化，保留当前草稿。
- 编辑器只保留最近八个课节 model，避免连续切课无限积累。近期的撤销栈保留，更早课节重新打开时从学习记录恢复草稿。
- 非零退出码明确显示程序已运行；输出与编译诊断仍分别呈现。
- Chromium 最近一次完整检查 689 节和 2228 个步骤，四条路线通过，结束保留八个 model，无页面错误。新增课节的网页实跑、合法变体、下载源码和最低标准本机构建另行记录。
- 官方发布列表与 Compiler Explorer 确认 GCC 16.2 为可用稳定版本；试作通过后更新默认配置，完整运行单独验收。GCC 16.1 保留为可选编译器。
- 独立副本按维护手册从模板新增课节，以实跑更新输出，再保留稳定 ID 移动到另一章，构建及目录检查通过。

## Skill 改进

将本次停止过早、混用快照、模型寿命与定位状态不一致、API 返回类型变更、新手迁移题先修等问题写入 [迭代问题总结](../skills/creating-interactive-tutorials/references/iteration-pitfalls.md)。Skill 现明确规定完整优化失分后继续修课、实跑、冻结与新题，用户明确要求时创建或接续 Goal，纯审查请求另按范围处理。

最近一次 Skill 工具测试共 51 项，全部通过。25 项独立试用核对了覆盖计分、交互验证和版本兼容等流程。以第 93、94 轮为输入重建全部记录和只追加新轮次，结果逐项一致，组装中位耗时分别为 2.40 秒和 0.04 秒。全量历史仍由 Skill 校验器核对。

## 当前运行与试读范围

GCC 16.2 默认原例 689/689、练习 44/44 匹配；LLVM 20.1.8 最低标准原例 610/610 匹配。同源码回执限于本 Goal 已真实运行、完整输入和选项相同的记录，新改源码单独执行。检测分支不计为标准接口已执行。

689 节版定向核对 8 页、27 个步骤及 4 条路线。最近的独立试读使用 689 节版，维护演练使用 689 节版。网页实跑和维护步骤见 [验收记录](VERIFICATION.md)。发布版已复核完整运行、桌面、试读和维护。

## 独立出题结果


### 第 6 轮 · 9/10

| 题目 | 主考域 | 独立解答 | 冻结课件依据及缺口 |
|---|---|---|---|
| 库存检查顺序怎样决定操作次数 | 语言基础 | 四个布尔值为 true false false false，stock=-1、calls=2。a/b短路不调用，c调用两次。改d后又调用一次，stock=-2、calls=3，d仍false。 | 1 分。[短路：先检查，再使用](index.html#ch05-02) · [前置与后置增量的结果](index.html#ch04-12) · [练习：无符号计数器从零递减](index.html#ch02-07) |
| 外层还有值时，内层资源是否已经移走 | 对象与资源 | 移动后输出 true false true true 1；b.reset后为 true false false 0；a.reset后为 false 0。外层a仍有unique_ptr对象，内层已空，访问需同时检查两层。 | 0 分。冻结版讲optional访问和reset，但未说明optional移动构造仍保持源has_value。[形参表达所有权：借用对象，还是交付所有者？](index.html#ch17-19) · [optional：有值的 0，为什么条件仍为真？](index.html#ch28-02) · [组合结果：操作失败与成功但未找到是同一状态吗？](index.html#ch28-13) |
| 改名插入失败后，记录留在返回对象里吗 | 标准库 | 第一次插入false 1 true blue，red由result.node持有。改键3重试后true 2 false，最后2:blue和3:red。不重试则非空句柄析构释放，容器里const键不能直接改。 | 1 分。[节点句柄改键：重新插入失败后，节点归谁？](index.html#ch25-13) |
| 通知发出之前没开始等，条件等待会卡住吗 | 并发 | 原版谓词首次在锁内检查已true，不阻塞，输出17。改无谓词后早到通知不计数，不保证完成。ready/value由同锁保护，主线程join后才读result。 | 1 分。[条件变量：等待状态满足](index.html#ch34-04) · [counting_semaphore：许可计数与发布](index.html#ch35-17) · [thread 与 jthread：等待、析构与合作停止](index.html#ch35-01) |
| await_suspend 返回 false 后，控制流走到哪 | 协程 | 原来依次 before 0 false、body、ready、suspend、resume、tail、after 9 true。改await_suspend为true首次只有到suspend，最后after 0 false；再resume执行到tail。最终暂停不可再恢复，析构destroy负责帧。 | 1 分。[能先拿到任务，稍后才执行函数体吗？](index.html#ch37-05) · [co_await 表达式怎么得到一个值？](index.html#ch37-12) · [函数体跑完以后，帧还能留下吗？](index.html#ch37-04) |
| 越界被拒绝时，索引递增是否撤销 | C++26 | 第一轮写values[2]=20且changes=1。越界一轮参数next先增到4，随后at抛，写入和++changes不执行。输出rejected 4 1、4 8 20 4 1。早期用显式size检查再下标访问；[]不保证同类异常。 | 1 分。[span::at：在借用范围之外读取时抛出异常](index.html#ch41-33) · [span 写入元素，会改到原数组吗？](index.html#ch10-03) · [参数之间的逗号也保证从左到右吗？](index.html#ch06-12) · [异常展开：已构造的所有者仍会释放](index.html#ch13-08) |
| 同一次虚调用，为什么有时只看到基类 | 对象与资源 | 依次base、derived、derived、base、base、derived、base。引用访问完整Derived，copy是切片后的独立Base；默认复制不执行Base()。构造析构中的虚分派只到当前层。只读接口应const Base&。 | 1 分。[对象切片：基类值参数只保存基类部分](index.html#ch15-16) · [构造析构中的虚调用：只到当前阶段的类](index.html#ch16-02) · [异常展开：已构造的所有者仍会释放](index.html#ch13-08) · [成员拷贝：对象拥有自己的数据](index.html#ch14-01) · [按成员复制：值独立，借用对象仍可能相同](index.html#ch14-05) |
| 同优先级任务的顺序由什么保证 | 标准库 | stable_sort保证BDAC，sort只保证优先级1组先于2组，同组内部顺序无保证。<=对自身为真违反严格弱序，应使用严格关系并以稳定算法保留同组次序。 | 1 分。[投影：把按年龄排序改成按名字，需要改哪一项？](index.html#ch27-05) · [排序以后，同组记录还能保留原来先后吗？](index.html#ch26-17) · [set 的等价键：11 与 19 为什么不能都插入？](index.html#ch25-09) |
| 参数包为空时，有序执行还能成立吗 | 模板与泛型 | 第一次包为两个闭包，逗号折叠先add3再scale9，end9；空包不修改且empty9。反转scale3再add5，end5。空一元加法不良构，用(0 + ... + numbers)空时返回0。 | 1 分。[参数包与折叠表达式](index.html#ch18-08) · [逗号怎样保证先加一、再计算？](index.html#ch06-11) · [值参数包：把一组整数写进尖括号](index.html#ch18-14) |
| 实现写在源文件里，为什么链接时还缺函数 | 工程实践 | main.o需twice<int/double>，仅保存定义的twice.cpp不自动生成全部实例。添加template int/double twice实例化定义后输出6 3。extern template仅声明抑制实例化不提供定义，不覆盖long；开放类型要让定义在调用处可见。链接阶段和报文来自实测，不是标准唯一指定诊断。 | 1 分。[模板定义与实例化：声明可见不代表能生成实现](index.html#ch21-01) |

本轮替换 2 道题；原题与替换原因保留。

### 第 7 轮 · 8/10

| 题目 | 主考域 | 独立解答 | 冻结课件依据及缺口 |
|---|---|---|---|
| 三份默认值与两项清单该用哪种初始化 | 语言基础 | 输出3 2、3 7、3。圆括号数量加初值，花括号列表两项。列表double到int窄化不良构；重复n项保留数量构造，外部输入先拒绝非整数并检查n范围。 | 1 分。[initializer_list 优先：vector 花括号与圆括号是两种任务](index.html#ch24-02) · [vector：预留一百项容量，为什么 size 还是零？](index.html#ch25-01) · [float、double、long double 的精度](index.html#ch02-08) · [怎样用函数和循环完成安全的整数统计？](index.html#ch06-14) |
| 访问器返回引用时谁能保住文字 | 对象与资源 | saved为string副本且可读；borrowed为const string&，Note在声明后销毁故悬空。const&重载返回成员引用，&&返回move(text_)，const&&返回副本。keep只延长返回字符串，非const右值可移动，const右值通常复制。 | 1 分。[练习：为函数选择返回值或引用](index.html#ch19-08) · [怎样拒绝临时对象调用借用成员接口？](index.html#ch19-26) · [成员函数的 & 与 &&：调用对象也有值类别](index.html#ch19-25) · [const 对象 move 后通常仍走复制](index.html#ch19-13) · [返回临时结果：引用为什么悬垂，值为什么安全？](index.html#ch09-04) |
| 类型条件为常量为何还要改 if | 模板与泛型 | 普通if检查两边，各实例都遇到不支持的操作；if constexpr后输出7和item。约束重载能在候选阶段拒绝无整数及label的第三类类型。非模板false分支仍有静态语义错误。 | 1 分。[if constexpr：按类型选择实现](index.html#ch20-04) · [requires-clause 组合：限制候选并按顺序短路](index.html#ch21-16) |
| 备选类型未命中与访问器不合法该如何区分 | 标准库 | 原输出true、type mismatch、9，number为const int*。visit<long>可把两分支转为long，完整输出true、type mismatch、2、9；基础visit需要统一结果，可把所有返回改long。重复int只能按索引访问，运行时index不修复get_if<int>。 | 0 分。冻结版讲全部候选可调用，但没有明确结果类型必须相同以及visit<R>的显式结果转换。 冻结版只展示不重复的候选类型，未解释重复类型的访问接口条件。[variant：一个结果怎样在整数与文本之间切换？](index.html#ch28-14) · [union：同一存储换了成员，谁记得当前类型？](index.html#ch28-19) |
| 头文件承诺不抛异常时实现应怎么改 | 工程实践 | 同一可见函数声明定义必须一致，当前noexcept不同应诊断。定义补noexcept但throw越界会terminate，需删头文件承诺让外层捕获。p潜抛到不抛非法，q逆向合法。 | 1 分。[调用前只有声明，为什么仍能检查参数？](index.html#ch07-05) · [函数指针上的 noexcept 会改变调用查询吗？](index.html#ch09-12) · [noexcept：接口上的不抛出承诺](index.html#ch13-09) |
| 停止请求与工作就绪是同一个返回值吗 | 并发 | 输出false true true。可取消wait返回最终谓词值，停止并不使ready真，返回时锁已持有。普通condition_variable不接stop_token，必须设计停止状态及通知；notify不修改受同锁保护的数据。 | 1 分。[可停止条件等待：谓词与 stop_token](index.html#ch35-23) · [条件变量：等待状态满足](index.html#ch34-04) |
| 保存了协程异常为何调用者没有捕获到 | 协程 | 原start、returned、true，异常已被promise保存。resume后检查error并rethrow_exception，改后start、caught: bad、true。最终暂停保留帧，done后不得resume，析构destroy释放。 | 1 分。[协程体抛出的异常，调用者怎样收到？](index.html#ch37-20) · [能先拿到任务，稍后才执行函数体吗？](index.html#ch37-05) · [函数体跑完以后，帧还能留下吗？](index.html#ch37-04) |
| 即时调用与延后保存该选哪种回调包装器 | C++26 | 输出1 1 2 2。function_ref借用counter，function复制它。即时调用可借用，长期保存要拥有或外部目标寿命覆盖。当前F&&能接受临时Counter但返回后悬空；改function拥有该对象。 | 0 分。冻结版只演示具名lambda借用，没有给出F&&构造的右值接受条件，不能从借用属性推测是否编译拒绝。[function_ref：借用可调用对象](index.html#ch41-18) · [函数包装：保存了闭包，是否也拥有它捕获的对象？](index.html#ch31-10) |
| 返回另一个结果类型时 transform 是否合并错误 | 标准库 | a为expected<expected<int,string>,string>，b为expected<int,string>，输出true false false。transform包装返回值，and_then直接传播下一结果且须同error_type；不同int错误需先映射。 | 1 分。[and_then：前一步失败时，倍增函数真的没调用吗？](index.html#ch28-11) · [显式传播错误：下一步为何没有执行？](index.html#ch28-10) · [组合结果：操作失败与成功但未找到是同一状态吗？](index.html#ch28-13) |
| 多态对象放进容器后保留了哪一部分 | 对象与资源 | 安全部分输出1，vector<Base>只保存Base，临时Derived资源随语句结束释放。改virtual Base析构并vector<unique_ptr<Base>>保多态，调用输出2并正确释放。默认删除的指针转换能编译不等于安全删除。 | 1 分。[对象切片：基类值参数只保存基类部分](index.html#ch15-16) · [虚函数：通过基类接口调用实际实现](index.html#ch15-12) |

本轮替换 1 道题；原题与替换原因保留。

### 第 8 轮 · 6/10

| 题目 | 主考域 | 独立解答 | 冻结课件依据及缺口 |
|---|---|---|---|
| 读取一次状态后为何累计了两次 | 语言基础 | 进入switch只调用next一次。case1累加10后贯穿case2再加code=1，输出1 16。删标注仍贯穿；code在switch后不可见。 | 1 分。[if 与 switch 的初始化语句](index.html#ch05-07) · [switch 与 break：离开分支](index.html#ch05-05) |
| 交换独占资源后 reset 释放哪一个 | 对象与资源 | swap后a有2、b有1，不销毁资源；b.reset先destroy1，输出2 false，最后a销毁destroy2。 | 0 分。冻结版演示数组和自定义类swap，但没有讲unique_ptr::swap的接口和所交换的层次。[形参表达所有权：借用对象，还是交付所有者？](index.html#ch17-19) · [unique_ptr 移动赋值时，谁清理目标原有资源？](index.html#ch17-06) |
| 同一长度函数怎样支持没有 size 成员的类型 | 模板与泛型 | 未限定调用保留ADL，Batch找到app::size，vector走标准后备，输出3 2；限定std::size会让Batch失败，vector继续成立。 | 0 分。冻结版讲ADL与std::swap，但没有解释std::size的容器及数组重载，不能仅凭名称推导其匹配条件。[ADL 与两阶段查找：后声明的普通重载不会自动加入](index.html#ch21-10) |
| 重哈希后迭代器和元素引用是否一起失效 | 标准库 | rehash后元素引用仍有效，输出new keep；旧it失效，erase1后value引用失效，不能读。 | 1 分。[vector：插入以后，先前保存的引用还能读吗？](index.html#ch25-02) · [set：重复插入一个键，会增加数量吗？](index.html#ch25-08) |
| C++26 模式与标准库功能宏该怎样配合 | 工程实践 | 三个宏值环境均输出5。202202走显式备用，202211及更大值走transform。语言模式不保证库接口，按功能宏>=所需门槛检测，不要求等于最新值。 | 1 分。[标准版本与特性检测：本次编译能用什么？](index.html#ch01-05) · [宏定义成 0，为什么 #ifdef 仍成立？](index.html#ch08-03) · [contains：只问是否存在，能用临时容器吗？](index.html#ch27-15) · [and_then：前一步失败时，倍增函数真的没调用吗？](index.html#ch28-11) |
| 两轮屏障如何保证汇总读取的是同一轮数据 | 并发 | 原两阶段完成函数各执行一次，总和3+7=10。a首阶段drop后槽0保持1，后续b独自到达，总和3+5=8。完成步骤读先于下一阶段写，主线程join后读total。 | 0 分。冻结版只有普通重复会合，没有完成函数的阶段顺序及drop对本轮和以后期待数的影响。[latch 与 barrier：一次完成和重复阶段](index.html#ch35-19) |
| 准备就绪为何完全跳过 await_suspend | 协程 | ready真时输出0 7 true，跳过await_suspend。改false后首次1 0 false，再resume后1 7 true，最终暂停不可再次恢复。 | 1 分。[co_await 表达式怎么得到一个值？](index.html#ch37-12) · [能先拿到任务，稍后才执行函数体吗？](index.html#ch37-05) · [函数体跑完以后，帧还能留下吗？](index.html#ch37-04) |
| 字符转换失败时结构化绑定条件测试谁 | C++26 | 首次缓冲失败输出true true，之后转换零仍成功输出0。条件判断隐藏返回对象，失败时目标内容未指定不能推断，ptr只表示结束位置而非零终止。 | 0 分。冻结版只讲ec检查和自定义Result布尔转换，没有标准charconv结果的bool接口。[结构化绑定作条件时，判断的是什么？](index.html#ch38-09) |
| 八位标志左移后为何先得到 256 | 语言基础 | uint8全部值可由int表示，先提升后左移为256，doubled为int；转换回uint8为0，flags复合赋值也为0，输出256 0 0 true。前置+使小整数提升以整数打印。 | 1 分。[plain、signed、unsigned char 是三个类型](index.html#ch02-04) · [位掩码与合法移位](index.html#ch04-13) · [混合符号比较与 std::cmp_less](index.html#ch04-09) · [练习：无符号计数器从零递减](index.html#ch02-07) · [auto 推导类型，不是动态类型](index.html#ch03-04) |
| 可能抛异常的移动构造为何改选拷贝 | 对象与资源 | 原move_if_noexcept返回const Item&，打印copy和7 7。改noexcept或删除可用copy都会返回Item&&并调用move，输出move和-1 7。转换本身不构造，初始化b才调用。 | 1 分。[vector 搬迁元素时，为什么可能宁可复制？](index.html#ch25-23) |

本轮替换 1 道题；原题与替换原因保留。

### 第 9 轮 · 7/10

| 题目 | 主考域 | 独立解答 | 冻结课件依据及缺口 |
|---|---|---|---|
| 平均值的小数在哪一步丢失 | 语言基础 | a为double且值2，整数除法先截断；b为double且值2.5。c由普通int表达式初始化double属于列表窄化，应拒绝。推荐先转double再除，仍需检查count不为0。 | 0 分。冻结版明确浮点到整数及int到unsigned窄化，但未解释整数到浮点的列表规则与常量精确例外。[整数除法与浮点除法](index.html#ch04-10) |
| 加了析构声明后独占资源还能入队吗 | 对象与资源 | default析构仍用户声明，阻止隐式移动；unique_ptr又使复制删除。显式保留默认构造、移动构造和移动赋值，明确禁止复制，入队后b.data空，队首拥有7。 | 1 分。[补回 move 后，为什么还要声明 copy assignment？](index.html#ch16-11) · [特殊成员的三个阶段：声明、定义与删除](index.html#ch16-08) · [六个特殊成员：构造新对象与修改旧对象](index.html#ch16-06) · [形参表达所有权：借用对象，还是交付所有者？](index.html#ch17-19) |
| 通用字符串构造函数为何抢走复制 | 模板与泛型 | T推导为Name&，参数折叠成Name&，比const Name&复制参数少const限定，模板胜出却无法由Name构造string。把a改const只让普通copy与模板同样匹配，非模板胜出，不修复接口。用requires检查std::string(forward<T>(s))可构造，让Name来源排除模板再走复制。 | 1 分。[转发引用与普通右值引用：检查 T 是否在当前调用推导](index.html#ch19-10) · [成员 const 重载：同名接口为何选中不同函数？](index.html#ch15-18) · [普通重载与函数模板同时匹配时，谁优先？](index.html#ch21-08) · [调用检查通过：为什么真正调用仍会编译失败？](index.html#ch21-23) · [requires-clause 组合：限制候选并按顺序短路](index.html#ch21-16) · [SFINAE：立即上下文失败移除候选，函数体错误仍是硬错](index.html#ch21-12) |
| 读一次缺货记录为何多出一个键 | 标准库 | A查询缺失键插入默认int0，输出0 2。const不能用[]潜在插入。只判断存在用contains，存在时读用find并查end，缺失视为异常可用at。 | 1 分。[map：按键组织有序数据](index.html#ch24-06) · [unordered_map：查找不依赖排序](index.html#ch24-07) · [成员 const 重载：同名接口为何选中不同函数？](index.html#ch15-18) |
| 换一个包含顺序后头文件还能独立使用吗 | 工程实践 | 头文件只有iosfwd不能定义含完整string值的Record。头加string，源加ostream，声明引用参数可仅前置，但put需要成员定义，必须自行包含依赖，不靠客户顺序。 | 1 分。[前置声明：什么时候指针够用，什么时候必须完整类型？](index.html#ch32-10) · [写了 #include，声明在哪一步进入程序？](index.html#ch08-01) · [多文件程序：从源文件编译到目标文件链接](index.html#ch32-01) |
| 双向转账的两把锁应怎样一起拿 | 并发 | 两方向逐锁可循环等待。先处理同对象自转账无动作，否则scoped_lock一次协调两锁。双线程各100次反向转1，最终各100。unique_lock defer_lock配std::lock适用于还需显式解锁/转移锁的接口。 | 1 分。[scoped_lock：同时保护复合事务](index.html#ch35-12) · [unique_lock：为什么锁内取任务，锁外做计算？](index.html#ch35-13) |
| promise 改写等待对象后结果类型由谁决定 | 协程 | 原await_transform把Token改成suspend_never，await_resume为void，不能初始化int所以编译失败。删转换后raw 1，改返回Token时adapt raw 1。initial/final和co_yield等待不走普通await_transform。 | 0 分。冻结版没有解释await_transform，不能从函数名推测编译器协议和绕过条件。[co_await 表达式怎么得到一个值？](index.html#ch37-12) |
| 配置里的格式字符串该走哪个入口 | C++26 | A普通动态pattern不能作consteval格式串，C字面量有效，B用当前dynamic_format有效得到0007。改{:d}接收string则格式化时format_error。辅助包装借用view，不要求pattern常量，但要存活。 | 0 分。冻结版没有dynamic_format接口，无法回答B能否编译及当前标准的入口选择。[format：把数值放入格式字符串](index.html#ch22-06) |
| 变换视图与导出副本会一起变化吗 | 标准库 | 惰性view后来读到30，snapshot保持10；复制view只复制借用句柄，不保存导出值。需要实时用view并保源存活，需要旧值用拥有容器复制元素。 | 1 分。[惰性 view：建立管道时有没有保存结果？](index.html#ch27-10) · [view 元素：返回引用还是新值，由谁决定？](index.html#ch27-11) · [先分所有权：值、引用包装和 span 复制了什么？](index.html#ch31-02) · [成员拷贝：对象拥有自己的数据](index.html#ch14-01) |
| 两个取号调用能保证参数从左到右吗 | 语言基础 | C++26两个参数可为0 1或1 0，调用后next=2。函数实参不保证从左到右，但初始化彼此不交错，next++两个参数也非UB。先分语句存first/second再调用固定0 1。 | 1 分。[参数之间的逗号也保证从左到右吗？](index.html#ch06-12) |

本轮替换 0 道题；原题与替换原因保留。

### 第 10 轮 · 4/10

| 题目 | 主考域 | 独立解答 | 冻结课件依据及缺口 |
|---|---|---|---|
| const 究竟锁住指针还是指向的数值 | 语言基础 | locked为int* const，read_only为const int*，输出3 2。锁定指针不能改地址，只读目标不能写4；调整对应const层即可。 | 1 分。[const 限制指针地址，还是所指整数？](index.html#ch09-09) · [指针类型别名加 const，会限制哪一层？](index.html#ch09-10) · [auto、auto&、const auto&：复制、借用与只读访问](index.html#ch19-02) · [decltype 与 decltype(auto)：括号决定引用保留](index.html#ch19-04) |
| 单个派生对象能转移，派生对象数组也能吗 | 对象与资源 | 标量Derived独占指针可转成Base，源移空，虚析构保证标量删除。Derived[]不能转成Base[]，可用vector<unique_ptr<Base>>逐个拥有派生对象。 | 0 分。冻结版讲数组智能指针和标量多态删除，但未给出数组转换条件，虚析构不能据此推成数组可转换。[抽象接口与虚析构：完成行为和销毁约定](index.html#ch15-14) · [虚函数：通过基类接口调用实际实现](index.html#ch15-12) |
| 函数体允许显式转换，约束为何仍拒绝实参 | 模板与泛型 | double可调用，Meter仅explicit转double，不满足convertible_to的隐式转换要求。约束改为requires检查static_cast<double>(value)且结果same_as<double>，两调用均2.0，单改body不会改变候选资格。 | 1 分。[explicit：限制隐式转换，保留条件判断](index.html#ch15-04) · [requires 表达式：四类要求分别检查什么](index.html#ch21-13) · [requires-clause 组合：限制候选并按顺序短路](index.html#ch21-16) |
| 运行时取两项，能否直接传给固定长度接口 | 标准库 | first<2>为span<const int,2>可直接传参；first(2)为动态span，不能隐式转固定。可显式构造span<const int,2>{full.first(2)}，取前缀需size至少2，固定构造来源须恰2。 | 0 分。冻结版说明固定/动态span，但未讲两个first重载的返回类型和动态到固定的显式转换。[固定与动态 span：数组长度什么时候能在编译期查错？](index.html#ch10-10) |
| 给结果类型加 nodiscard 能覆盖引用返回接口吗 | 工程实践 | 忽略run值返回建议warn，cached引用返回不因类型nodiscard建议warn，显式void不建议warn仍执行。要覆盖cached给函数本身加nodiscard，标准不要求忽略结果必编译失败。 | 0 分。冻结版只说明函数上的nodiscard，没有类类型属性与引用返回的边界。[显式传播错误：下一步为何没有执行？](index.html#ch28-10) |
| 原子发布指针为何仍能读到混合版本 | 并发 | 无数据竞争，两次load可能读不同版本，允许1 20。先保留一次load的局部shared_ptr，再取version/count，保证同一对象并保活旧快照。 | 1 分。[shared_ptr 的三个并发层次](index.html#ch36-14) · [数据竞争与逻辑竞争：原子步骤不等于事务](index.html#ch36-03) · [shared_ptr：多个所有者共享生命周期](index.html#ch13-05) · [seq_cst：全序保证的范围](index.html#ch36-12) |
| 产出子生成器本身还是产出它的每个元素 | 协程 | 必须co_yield ranges::elements_of(tail())，不是把generator对象当int；得到1 2 3 4，委托等待对象移入并保活子生成器，子结束恢复外层。 | 0 分。冻结版只有单个生成器逐项产出，没有elements_of接口、子生成器所有权和恢复关系。[co_yield：一次调用，逐个交出多个值](index.html#ch37-21) |
| 给 optional 引用赋值会改数值还是改绑定 | C++26 | chosen=second改绑定，const包装的*peek仍可写外部int，输出5 8 0；reset只解除绑定，不销毁first/second。 | 0 分。冻结版没有说明引用特化的const operator*返回类型，不能从普通optional或其他借用类型推测。[optional<T&>：可空的引用借用](index.html#ch41-15) |
| auto 保存一个布尔位时究竟保存了什么 | 标准库 | saved为vector<bool>::reference，value为bool，输出1 0 1。auto&不能绑定代理纯右值，auto或auto&&可保留可写代理，复制代理仍指同一位。 | 1 分。[vector<bool>：为什么 auto 取出的“副本”还能改原位？](index.html#ch25-21) · [转发引用与普通右值引用：检查 T 是否在当前调用推导](index.html#ch19-10) · [auto、auto&、const auto&：复制、借用与只读访问](index.html#ch19-02) |
| 把 future 改成共享结果后原入口还能取值吗 | 并发 | 输出0 1 9 9。share移走original状态，shared副本可重复get，返回const int&且不消费；无状态original不能依赖get抛future_error，返回引用需共享状态仍活。 | 0 分。冻结版只说共享读取结果，未明确get返回const引用的签名及引用存活边界。[promise、future 与 shared_future：交付和观察](index.html#ch35-08) · [future：等待异步计算的结果](index.html#ch34-06) |

本轮替换 0 道题；原题与替换原因保留。

### 第 11 轮 · 8/10

| 题目 | 主考域 | 独立解答 | 冻结课件依据及缺口 |
|---|---|---|---|
| 默认取号表达式在哪次调用求值 | 语言基础 | 输出11 12 20 20 12。默认表达式绑定全局next_id，在前两次省略参数时分别执行；第三次显式传局部20，不执行默认++。 | 1 分。[省略第二个实参，函数从哪里取值？](index.html#ch06-05) · [虚函数默认实参：参数按静态类型选，函数按动态类型选](index.html#ch16-03) · [内层声明同名变量，会改变外层的值吗？](index.html#ch07-01) · [四种存储期：自动、静态、动态与线程](index.html#ch35-05) |
| 原地替换构造失败后旧值是否还在 | 对象与资源 | emplace先毁旧Slot再构新Slot，失败后输出0，随后emplace8得到8。要保旧值先独立构候选，成功后检查提交的异常保证，不能靠catch复活已销毁对象。 | 0 分。冻结版讲optional reset和移动，没有解释emplace的先销毁以及失败后状态。[构造中抛出：谁已经存在，谁需要析构？](index.html#ch16-13) · [强异常保证：先准备候选，再提交](index.html#ch17-15) |
| 三种实参是否共用一个模板计数器 | 模板与泛型 | 四次T为int&、int、const int&、int，输出1 1 1 2。可把计数移入按值参数的辅助模板，由它从实参推导去cv/ref的int，四次共享一个计数，输出1 2 3 4，不必强制用remove_cvref。 | 1 分。[转发引用与普通右值引用：检查 T 是否在当前调用推导](index.html#ch19-10) · [模板推导与显式指定](index.html#ch18-02) · [名字只在函数内可见，值能留到下一次调用吗？](index.html#ch07-02) · [引用折叠：只有两个右值引用才保留 &&](index.html#ch19-09) · [按值 auto：哪层 const 保留，数组和函数变成什么？](index.html#ch19-19) |
| 修改被跳过的元素后过滤视图会重新找起点吗 | 标准库 | 输出4 4 2。现有filter缓存起点仍指4，不缓存独立值；重建的新view重新按当前值扫描得到2。 | 1 分。[filter_view 有状态：捕获值和缓存起点会怎样变化？](index.html#ch27-16) · [惰性 view：建立管道时有没有保存结果？](index.html#ch27-10) |
| 关闭断言后加载操作还会执行吗 | 工程实践 | 普通构建loads1，NDEBUG构建0。先loaded=load_config，再普通if失败return1，assert只检查loaded，两构建都执行业务。 | 1 分。[assert：调试断言与 NDEBUG](index.html#ch32-20) |
| 一次初始化抛异常后标志与业务状态各保留什么 | 并发 | 输出2 20。第一次throw使flag未完成但value已10；第二次重试加10正常完成；第三次被动不执行，不自动回滚业务对象。 | 1 分。[call_once：成功一次，异常后可重试](index.html#ch35-22) · [异常展开：已构造的所有者仍会释放](index.html#ch13-08) · [强异常保证：先准备候选，再提交](index.html#ch17-15) |
| 等待结果抛异常发生在第几次恢复 | 协程 | 输出0 1 3 1。首次调用初始暂停；第一次resume写1后停await；第二次await_resume抛7被局部catch设2，再设3，最终暂停done真，析构销毁帧。 | 1 分。[co_await 表达式怎么得到一个值？](index.html#ch37-12) · [能先拿到任务，稍后才执行函数体吗？](index.html#ch37-05) · [函数体跑完以后，帧还能留下吗？](index.html#ch37-04) · [异常展开：已构造的所有者仍会释放](index.html#ch13-08) · [协程体抛出的异常，调用者怎样收到？](index.html#ch37-20) |
| 常量求值捕获异常后还保留前面的修改吗 | C++26 | 两断言成立，正常2/失败内部捕获11。未捕获escape使constexpr初始化不合法；运行时probe(true)同样11，前面局部++不回滚。 | 1 分。[constexpr 异常：常量求值也能处理失败](index.html#ch38-06) · [constexpr 函数：允许常量求值](index.html#ch20-05) · [异常展开：已构造的所有者仍会释放](index.html#ch13-08) |
| 换了输入缓冲区为何仍然不能提取数字 | 标准库 | 输出12 1 7 34。EOF后的失败状态使提取不执行，str替换buffer不清状态，clear后才从新buffer读34。 | 0 分。冻结版有流恢复和字符串流生成，但没讲str替换缓冲不清错误状态。[流失败恢复：fail/eof、clear 与 ignore](index.html#ch23-11) |
| 重新抛出与抛出捕获变量保留哪种异常类型 | 语言基础 | 输出1 2 1。值捕获caught被切片成Base，裸throw重抛原Detail，throw caught新建Base异常。改内层throw caught后b=1。 | 1 分。[对象切片：基类值参数只保存基类部分](index.html#ch15-16) · [重抛异常：保留原来的动态类型](index.html#ch17-16) |

本轮替换 1 道题；原题与替换原因保留。

### 第 12 轮 · 7/10

| 题目 | 主考域 | 独立解答 | 冻结课件依据及缺口 |
|---|---|---|---|
| 只读独占指针接口为何仍能修改整数 | 语言基础 | 能编译并输出9。const约束unique_ptr包装，不递归给int加const；只读必定存在的int接口应const int&，由调用者保活。 | 1 分。[move_only_function 签名：通过哪种对象可以调用？](index.html#ch31-11) · [const 限制指针地址，还是所指整数？](index.html#ch09-09) · [形参表达所有权：借用对象，还是交付所有者？](index.html#ch17-19) |
| 独占资源为什么不能经花括号复制进向量 | 对象与资源 | initializer_list底层元素const，vector需从它们构造元素，不能复制或从const移unique_ptr。改为空vector后push_back两个make_unique，独占整数1/2正确入容器。 | 1 分。[auto 与花括号：单元素直接列表和复制列表不同](index.html#ch19-03) · [initializer_list 优先：vector 花括号与圆括号是两种任务](index.html#ch24-02) · [const 对象 move 后通常仍走复制](index.html#ch19-13) · [形参表达所有权：借用对象，还是交付所有者？](index.html#ch17-19) · [转移 unique_ptr 的所有权](index.html#ch13-04) |
| 参数可复制约束为什么放行了独占资源引用 | 模板与泛型 | T为unique_ptr<int>&，copy_constructible<T>检查可绑定的引用，未检查要保存的值。应约束copy_constructible<remove_cvref_t<T>>，int备份可用、unique值被排除，不转移原拥有者。 | 0 分。冻结版没有解释copy_constructible<T&>的引用构造语义及去cvref后的值类型约束。[转发引用与普通右值引用：检查 T 是否在当前调用推导](index.html#ch19-10) |
| 清单节点转移后旧迭代器该交给谁 | 标准库 | 输出0 1 9，splice转移节点而不移动unique_ptr。it仍指同节点却归ready，应用ready.erase；节点释放unique_ptr并删除整数，it失效。 | 1 分。[list::splice：节点换了容器，原来的引用还在吗？](index.html#ch25-07) · [erase 返回下一位置：安全删除](index.html#ch24-05) · [形参表达所有权：借用对象，还是交付所有者？](index.html#ch17-19) |
| 输出与输入是同一份清单时替换接口会留下什么 | 工程实践 | 原输出0，clear通过out别名也清了in。可先auto original=in再clear(out)并遍历original写回；准备副本失败前尚未修改out，满足题目准备阶段保证。此等价解不额外承诺后来push_back分配失败的强保证。 | 1 分。[const 限制指针地址，还是所指整数？](index.html#ch09-09) · [vector：预留一百项容量，为什么 size 还是零？](index.html#ch25-01) · [成员拷贝：对象拥有自己的数据](index.html#ch14-01) · [强异常保证：先准备候选，再提交](index.html#ch17-15) |
| 一次初始化失败后哪些状态会被自动回滚 | 并发 | 输出2 42。异常call_once未完成，attempts已增加不回滚；第二次成功，第三次被动跳过。成功主动返回同步于被动返回，可见发布的data。 | 1 分。[call_once：成功一次，异常后可重试](index.html#ch35-22) |
| 生成器已经返回为什么捕获的清单仍会消失 | 协程 | 按值捕获仍在局部闭包里，调用生成器不自动把闭包复制进帧；闭包销毁后恢复读成员会UB。用具名produce_values(vector<int> items)按值把容器放入帧，返回生成器可输出1/2。 | 0 分。冻结版讲普通lambda捕获和协程值参数，但未讲协程lambda的闭包与帧分离及隐式对象访问寿命。[跨暂停的对象寿命：下次恢复时还能读到谁？](index.html#ch37-24) · [co_yield：一次调用，逐个交出多个值](index.html#ch37-21) |
| 可选引用重新绑定后副本还指向哪里 | C++26 | 输出11 21 11 0。*chosen修改first，包装赋值改绑second，saved独立复制绑定仍指first；reset只清chosen，不销毁整数。 | 1 分。[optional<T&>：可空的引用借用](index.html#ch41-15) · [指针改地址，和通过指针写值有什么不同？](index.html#ch09-07) · [reference_wrapper：复制一个包装，为什么仍改到同一个 int？](index.html#ch31-01) |
| 移动赋值时旧资源由哪一个删除器释放 | 对象与资源 | 输出10:1、20 0、20:2。移动赋值先reset(b.release)，旧删除器10先释放1，再接收删除器20；b空不再释放，a最后用20释放2。 | 1 分。[unique_ptr 移动赋值时，谁清理目标原有资源？](index.html#ch17-06) · [get、release 与 reset：借用、交付和替换](index.html#ch17-07) |
| 直接写字符串时回调能否留下缓冲区指针 | 标准库 | 输出XY 2。返回2决定实际长度；保存p不能在调用后当有效缓冲，需重新text.data。返回6或callback抛异常违反前提，不是正常catch错误路径。 | 0 分。冻结版没有解释resize_and_overwrite的回调契约，不能根据string一般修改推断该接口的具体保证。 |

本轮替换 1 道题；原题与替换原因保留。

### 第 13 轮 · 4/10

| 题目 | 主考域 | 独立解答 | 冻结课件依据及缺口 |
|---|---|---|---|
| 向下转换失败时，空指针与异常怎样区分 | 语言基础 | 输出1 caught 3。多态base实际不是Derived，指针失败为空，引用失败bad_cast，不改base.count；static_cast不检查动态类型，不能代替验证。 | 1 分。[dynamic_cast 与 typeid：运行期类型要有多态前提](index.html#ch15-17) |
| 替换会话构造失败后，旧会话还能继续用吗 | 对象与资源 | 旧Session先close3，新Session构造抛异常不析构自身，输出failed及false。要保旧会话先准备独立候选，再以满足保证的提交方式替换，catch不撤销析构。 | 0 分。冻结版未解释optional emplace的失败保证，不能根据reset或赋值推断。[构造中抛出：谁已经存在，谁需要析构？](index.html#ch16-13) · [强异常保证：先准备候选，再提交](index.html#ch17-15) |
| 约束允许写入，为何右值提交仍编译失败 | 模板与泛型 | submit(box)可用。CanWrite<Box>检查的是命名左值，但右值调用body forward后选到deleted&&。约束也应检查forward<T>(value).write(1)，把实际右值拒绝提前到候选。 | 1 分。[值类别：具名的右值引用表达式仍是左值](index.html#ch19-01) · [成员函数的 & 与 &&：调用对象也有值类别](index.html#ch19-25) · [包装一次调用：参数和返回值都要保留](index.html#ch19-21) · [requires-clause 组合：限制候选并按顺序短路](index.html#ch21-16) · [调用检查通过：为什么真正调用仍会编译失败？](index.html#ch21-23) |
| 清掉输入错误位后，为什么还是读不到下一项 | 标准库 | 输出1 1 17。clear只清fail状态，不丢掉oops，第二次仍在同字符失败；clear后ignore至空格才从17重新读。 | 1 分。[getline 与 >>：明确分隔符消费](index.html#ch23-09) · [流失败恢复：fail/eof、clear 与 ignore](index.html#ch23-11) |
| 功能宏改变公共类型后，旧目标文件还能继续链接吗 | 工程实践 | Config两处定义经不同宏产生不同token，普通多TU类定义违反ODR且无需诊断。头保护不统一不同TU宏，成功构建不保证返回0。须统一配置并重编lib和app，旧app.o不能靠重新链接修复。 | 0 分。冻结版讲inline函数/变量定义一致，但没有完整说明公共类的多定义条件和无需诊断边界。[同一头文件展开两次，怎样只留一份定义？](index.html#ch08-05) · [分辨诊断阶段：编译、链接、运行与逻辑](index.html#ch32-12) |
| 生产者未交付结果就销毁，消费者会一直等吗 | 并发 | 输出1 0。放弃未就绪promise存broken_promise并令状态就绪，get抛出。抛已存异常后该future仍释放关联，不能再次get依赖no_state。 | 0 分。冻结版讲正常get消费和异常重抛，但未明确失败消费后的valid状态。[promise、future 与 shared_future：交付和观察](index.html#ch35-08) |
| 等待登记抛异常后，协程还会取等待结果吗 | 协程 | 输出caught、end。await_suspend抛后编译器恢复并在co_await点重抛，跳过await_resume和after，局部catch后仍执行end，final_suspend_never释放帧。 | 0 分。冻结版只有正常void/bool await_suspend路径和await_resume结果，没有登记异常路径。[补齐 promise_type，让第一个协程跑起来](index.html#ch37-02) · [函数体跑完以后，帧还能留下吗？](index.html#ch37-04) |
| 引用 optional 重绑定后，reset 会销毁哪一个整数 | C++26 | 输出1 7 0。包装赋值把slot改绑b，*slot才写7，reset只清绑定。optional<const int&>{42}会被删除构造拒绝，而不是合法保存临时引用。 | 0 分。冻结版只警告引用目标寿命，未说明这种临时构造被编译期删除的保证。[optional<T&>：可空的引用借用](index.html#ch41-15) |
| auto 保存布尔位后，为什么它还能跟着原位变化 | 标准库 | 输出1 0。saved是仍关联原位的代理，snapshot是独立bool。clear销毁元素后saved不能读，应显式bool保旧值。 | 1 分。[vector<bool>：为什么 auto 取出的“副本”还能改原位？](index.html#ch25-21) |
| 两种重新抛出写法会保留同一个异常类型吗 | 语言基础 | probe(false)输出base，true输出detailed；throw e用静态Error构新异常，throw重抛原Detailed。没有活动异常再裸throw触发terminate，不是普通错误返回。 | 0 分。冻结版说明重抛当前异常，但未明确无当前异常时的运行时终止规则。[重抛异常：保留原来的动态类型](index.html#ch17-16) |

本轮替换 2 道题；原题与替换原因保留。

### 第 14 轮 · 7/10

| 题目 | 主考域 | 独立解答 | 冻结课件依据及缺口 |
|---|---|---|---|
| 访问器返回引用后，调用处为何还可能改副本 | 语言基础 | 原2 7，返回未括号成员按声明类型int，再auto接收副本。改return(counter.value)并auto&接收得7 7；仅改返回，auto仍复制所以2 7。 | 1 分。[decltype 的成员名特例：const 对象的成员为何能推导出 int？](index.html#ch19-20) · [练习：为函数选择返回值或引用](index.html#ch19-08) · [auto、auto&、const auto&：复制、借用与只读访问](index.html#ch19-02) |
| 复制带有内部视图的对象，视图究竟指向哪份文字 | 对象与资源 | 原cat bat。默认复制text有独立字符，但label仍借用first.text。自定义复制ctor先text(other.text)再label(text)，修复后cat cat；不影响原first。 | 1 分。[按成员复制：值独立，借用对象仍可能相同](index.html#ch14-05) · [Rule of Zero：让资源成员管理自己](index.html#ch14-03) · [直接绑定临时字符串，为什么还能继续读？](index.html#ch09-03) · [构造顺序：先基类，再按声明顺序构造成员](index.html#ch15-11) |
| 泛型交换怎样同时调用定制接口和标准兜底 | 模板与泛型 | qualifiedstd::swap只走标准版本，输出2 1 4 3 0；usingstd::swap再未限定swap同时保留标准和ADL，输出2 1 4 3 1。 | 1 分。[ADL 与两阶段查找：后声明的普通重载不会自动加入](index.html#ch21-10) · [六个之外：语言提供什么，又不会自动补什么？](index.html#ch21-25) |
| 用字符串视图查询字符串键，需要改哪项容器配置 | 标准库 | 普通less<string>无透明异构contains，string_view不能隐式变string。改map<string,int,less<>>，泛型比较支持view，无需造键，输出1。 | 0 分。冻结版没有解释透明比较器和string_view的异构键重载条件。[unordered_map：查找不依赖排序](index.html#ch24-07) |
| 模块接口存在一个函数，为何导入者仍不能直接调用 | 工程实践 | 导出模块不自动导出所有函数，next应声明export。定义参与编译链接后main返回0；只调用导出的advance也可通过内部next得到3。 | 1 分。[export 边界：类型名字不可见，为何 auto 仍能接住返回值？](index.html#ch33-02) · [export import：facade 导入 base，为何使用者不一定看见 Token？](index.html#ch33-03) · [接口与实现单元：导入成功为何仍可能链接失败？](index.html#ch33-04) |
| 一次初始化的失败被内部捕获后，后续调用还会重试吗 | 并发 | 原1 0：lambda内部catch使call_once正常返回，flag完成，无后续重试。把catch移到call_once外，让异常逃出被调用函数，修复2 1；线程入口仍捕获避免terminate。 | 1 分。[call_once：成功一次，异常后可重试](index.html#ch35-22) · [future：等待异步计算的结果](index.html#ch34-06) · [thread 与 jthread：等待、析构与合作停止](index.html#ch35-01) |
| 嵌套生成器失败后，补发结果应放在 catch 内还是外 | 协程 | catch不是挂起上下文，co_yield9不合法。catch只记failed，处理器外yield9，嵌套leaf元素先1后异常，经委托等待恢复传到stream，完整1 9。 | 0 分。冻结版没有标准委托及handler挂起限制，不能从普通异常处理推断。[co_yield：一次调用，逐个交出多个值](index.html#ch37-21) · [异常展开：已构造的所有者仍会释放](index.html#ch13-08) |
| 常量求值遇到异常后，捕获并重新抛出还算处理完成吗 | C++26 | static_assert可通过，原cached异常重抛逃常量初始化不合法。改cached第二实参false得到0，运行时strict调用被main捕获，输出0 1。main不能补救已失败的常量初始化。 | 1 分。[constexpr 异常：常量求值也能处理失败](index.html#ch38-06) · [重抛异常：保留原来的动态类型](index.html#ch17-16) · [constexpr 函数：允许常量求值](index.html#ch20-05) |
| 比较器只看优先级时，三个不同编号会被当成几个键 | 标准库 | 原1 0 1，只按priority使三个键等价。改priority<或同priority时id<的表达式，两个任务均存入，查询id99缺失，输出2 1 0；不必强制采用tuple API。 | 1 分。[set 的等价键：11 与 19 为什么不能都插入？](index.html#ch25-09) · [set：重复插入一个键，会增加数量吗？](index.html#ch25-08) · [短路：先检查，再使用](index.html#ch05-02) · [优先级决定分组，括号表达意图](index.html#ch04-11) |
| 构造时复制出的弱引用，会在共享对象建立后自动补全吗 | 对象与资源 | 原1 0，构造期weak_from_this复制空弱状态，make_shared后内部关联建立，旧self副本不会更新。make_shared之后self=weak_from_this可变0 0，弱自引不造成强环。 | 0 分。冻结版未讲weak_from_this/enable_shared_from_this与构造阶段关联。[共享所有权的环：用弱观察打断](index.html#ch17-09) · [shared_ptr 的访问地址为空，为什么还保活对象？](index.html#ch17-14) |

本轮替换 1 道题；原题与替换原因保留。

### 第 15 轮 · 7/10

| 题目 | 主考域 | 独立解答 | 冻结课件依据及缺口 |
|---|---|---|---|
| 复制回调后，两份计数状态还会一起变化吗 | 语言基础 | 2 3 3 4 100。other复制next调用一次后的count=2，两闭包各自增加，外层seed单独改100。 | 1 分。[lambda 初始化捕获与 mutable：闭包也有自己的状态](index.html#ch19-17) |
| release 之后，资源由谁接着释放 | 对象与资源 | 0 7、destroy、0。release不销毁，second接管同一Item，raw置空不影响second；无人接管则泄漏。 | 1 分。[get、release 与 reset：借用、交付和替换](index.html#ch17-07) · [自定义删除器：把C资源接入RAII](index.html#ch17-05) |
| 数组能推导出长度，保存它的指针也可以吗 | 模板与泛型 | 3、0 0。T=int,N=3，raw为int*；raw实参匹配数组引用失败，不能实例化函数体。 | 1 分。[值模板参数：从数组类型推导长度](index.html#ch18-04) · [按值 auto：哪层 const 保留，数组和函数变成什么？](index.html#ch19-19) |
| 缩短向量后再扩长，删除的元素会回来吗 | 标准库 | 8 7 7、3 1。reserve不加元素，resize(4)补0，resize(1)删除尾部，再resize(3,7)新建两个7。 | 0 分。原冻结版只解释resize(n)，没有第二实参填充值重载的语义。[vector：预留一百项容量，为什么 size 还是零？](index.html#ch25-01) · [vector：连续存储与动态大小](index.html#ch24-01) |
| 自检函数返回 true，程序和脚本各怎样判断成功 | 工程实践 | 原check=1、REJECT，程序退出1、脚本退出0；main改passed?EXIT_SUCCESS:EXIT_FAILURE，失败分支exit1。修复真为ACCEPT且0，假为REJECT且非零。 | 0 分。冻结版没有解释这两个常量与布尔检查返回值的映射。 冻结版未讲Bash条件和脚本退出状态；输出REJECT不能替代失败状态。[分辨诊断阶段：编译、链接、运行与逻辑](index.html#ch32-12) |
| 工作线程里的异常怎样到达调用者 | 并发 | bad、0。worker任务函数抛出后packaged_task存异常，主线程get重抛并消费状态，不可再get。 | 1 分。[packaged_task：拿到 future 时任务执行了吗？](index.html#ch34-12) · [future 异常：为什么在 get 处重新抛出，而且状态只消费一次？](index.html#ch34-07) |
| 修改生成器产出的引用，恢复后会用到哪个值 | 协程 | 5 2、15 2、15 17 1。引用赋值改实参，递增后先first加10再产出second，最终second加10完成。 | 0 分。冻结版只有generator<int>，未解释引用特化元素与yield借用关系。[co_yield：一次调用，逐个交出多个值](index.html#ch37-21) |
| optional 保存 false 时，条件和范围循环各会做什么 | C++26 | false、1 1 false。if检查有值，循环含一个false；reset为空。改value_or(false)后0 1 false。 | 1 分。[optional<bool>：条件为真，里面为什么仍是 false？](index.html#ch28-03) · [optional：有值的 0，为什么条件仍为真？](index.html#ch28-02) · [optional 作为范围：零个或一个元素](index.html#ch41-05) |
| 断开循环引用后，为什么只先销毁一个节点 | 对象与资源 | 2、A、1、B。清空B.next令A最后所有者释放，A.next随后释放B一份所有权，外部b最终清理B；不破环则无自动释放。 | 1 分。[共享所有权的环：用弱观察打断](index.html#ch17-09) · [构造顺序：先基类，再按声明顺序构造成员](index.html#ch15-11) |
| unique 为什么没有一次删掉所有重复编号 | 标准库 | 2 1 2 1、1 2。unique只压缩连续重复；排序让同值相邻，erase才缩size，原序不能用排序保持。 | 1 分。[unique：隔着一个 2 的两个 1，为什么都留下？](index.html#ch26-19) |

本轮替换 2 道题；原题与替换原因保留。

### 第 16 轮 · 7/10

| 题目 | 主考域 | 独立解答 | 冻结课件依据及缺口 |
|---|---|---|---|
| 分支内的局部变量为何让另一个分支编译失败 | 语言基础 | case0内加块包围rounds和break；分支1输出skip。 | 1 分。[switch 的 case 标签与初始化边界](index.html#ch05-06) |
| 用 get 建立另一个独占指针能否转移所有权 | 对象与资源 | 改target(std::move(source))输出0 7，target只释放一次。原get不转移所有权，两独占者重复释放有未定义行为，不执行。 | 1 分。[get、release 与 reset：借用、交付和替换](index.html#ch17-07) · [自定义删除器：把C资源接入RAII](index.html#ch17-05) · [unique_ptr 移动赋值时，谁清理目标原有资源？](index.html#ch17-06) |
| 泛型读取函数怎样同时接收普通函数和成员指针 | 模板与泛型 | 改return std::invoke(f,object)，得到int&，赋值写record.count后输出8。 | 1 分。[函数包装：保存了闭包，是否也拥有它捕获的对象？](index.html#ch31-10) · [decltype 的成员名特例：const 对象的成员为何能推导出 int？](index.html#ch19-20) |
| 预留容量后变换结果应该写到哪个输出迭代器 | 标准库 | 改std::back_inserter(output)得2 4 6。reserve后size0，begin不能写现存元素，插入迭代器把写入变为push_back。 | 1 分。[copy：目标是空 vector，该把结果写到哪里？](index.html#ch26-04) · [transform：复制时怎样把每一项乘二？](index.html#ch26-05) |
| 头文件里的完整特化会继承主模板的 inline 吗 | 工程实践 | 完整特化自己加inline，两TU相同定义才可共存，修复main退出0；原违反ODR且无必须诊断。 | 0 分。冻结版讲完整特化和重载，但没有特化inline独立性的规则。[头文件里能定义一个共享的 inline 变量吗？](index.html#ch07-08) |
| 等待异步任务完成为什么没有捕获到任务异常 | 并发 | 原done、1；改(void)result.get()得到failed、0。wait只等就绪，get提取并重抛；异常后valid仍能查为空。 | 1 分。[promise 就绪：怎样发布此前对普通对象的写入？](index.html#ch35-09) · [future 异常：为什么在 get 处重新抛出，而且状态只消费一次？](index.html#ch34-07) · [promise、future 与 shared_future：交付和观察](index.html#ch35-08) |
| 生成器的空输入分支应该使用哪一种返回语句 | 协程 | 改co_return，空不产值，第二遍历2 3；co_return0不合法，generator使用return_void。 | 0 分。冻结版没有明确普通return在协程体中禁止，不能从含yield只推测空分支规则。[co_yield：一次调用，逐个交出多个值](index.html#ch37-21) |
| 拼接视图能否直接代替两个有序范围的归并 | C++26 | 原1 4 2 3，concat按源序不排序；改vector结果加ranges::merge及back_inserter得1 2 3 4。 | 0 分。冻结版未讲merge接口与两个输入各自有序的前提。[views::concat：把多个范围接在一起](index.html#ch41-07) · [copy：目标是空 vector，该把结果写到哪里？](index.html#ch26-04) |
| 零值参数为什么选中数量重载 | 语言基础 | 原count、text；把第一0改nullptr后text、text。0是int，精确匹配优于空指针转换；nullptr不能隐式转int。 | 1 分。[重载中传 0 和 nullptr，分别选谁？](index.html#ch06-08) |
| 查找返回的位置为什么不能直接当作是否找到 | 标准库 | 原no yes yes；改find('r')!=string::npos后yes no yes。首位0假，缺失npos非零真，位置1真。 | 1 分。[string：查找、截取与替换](index.html#ch23-01) · [bool 转换看零值，不看正负](index.html#ch02-01) |

本轮替换 0 道题；原题与替换原因保留。

### 第 17 轮 · 6/10

| 题目 | 主考域 | 独立解答 | 冻结课件依据及缺口 |
|---|---|---|---|
| 拆开的两个成员怎样随原对象变化 | 语言基础 | 9 6、7 5。x/y在隐藏副本，rx/ry借用point；未括号decltype(rx)为int，括号为int&，仍可写原对象。 | 0 分。原版只在map键示例提referenced type，未解释普通类成员绑定的该类型如何确定，不能把普通引用变量规则直接套用。[结构化绑定：拆开多个值](index.html#ch11-03) |
| 友元工厂为何仍不能用 make_unique 创建私有对象 | 对象与资源 | make_unique内部构造没有友元权限；改return unique_ptr<Ticket>{new Ticket(value)}，在issue自身构造并立即接管，输出7。 | 1 分。[friend 与 ADL：非成员接口也能靠实参被找到](index.html#ch15-06) · [get、release 与 reset：借用、交付和替换](index.html#ch17-07) · [new/delete 与独占所有者：先明确释放责任](index.html#ch17-01) |
| 批量检查失败后哪些对象还没有被访问 | 模板与泛型 | false 1 1 0、true 1。右折叠&&先a再b，b假跳过c，已经修改不回滚；随后c单独调用一次。 | 1 分。[参数包与折叠表达式](index.html#ch18-08) · [短路：先检查，再使用](index.html#ch05-02) · [通过引用赋值，会修改原来的整数吗？](index.html#ch09-01) |
| any 中的整数能否按另一种数值类型取出 | 标准库 | true 7 8、bad。值提取独立copy=8，int&提取把保存整数改7；long不自动转换，指针返回空而值抛异常。 | 0 分。冻结版没有引用any_cast语义，不能从stdref存储的另一个具体类型推断这项接口。[any_cast：类型不匹配时返回空，还是抛异常？](index.html#ch31-09) |
| using namespace 为何没有把定义放进接口命名空间 | 工程实践 | 两个源分别编译成功，链接缺meter::step；原函数是全局step。用void meter::step(Meter& object)定义，重编实现后输出1。 | 1 分。[缩短命名空间名字，会复制里面的变量吗？](index.html#ch07-04) · [两个函数都叫 twice，怎样指明要调用谁？](index.html#ch07-03) · [调用前只有声明，为什么仍能检查参数？](index.html#ch07-05) · [多文件程序：从源文件编译到目标文件链接](index.html#ch32-01) |
| 重置任务后旧结果与闭包计数分别属于谁 | 并发 | 1 2。旧future继续关联已就绪旧状态；reset新建共享状态但移动保存的闭包，n继续从1增2，不重求捕获表达式。 | 0 分。冻结版没有reset接口及任务对象保留的语义。[packaged_task：拿到 future 时任务执行了吗？](index.html#ch34-12) |
| 生成器还没开始迭代为何已经接管资源 | 协程 | false、drop、done。参数在调用建立状态时移入，正文未开始，内层g析构销毁帧及独占参数。 | 1 分。[跨暂停的对象寿命：下次恢复时还能读到谁？](index.html#ch37-24) · [get、release 与 reset：借用、交付和替换](index.html#ch17-07) · [co_yield：一次调用，逐个交出多个值](index.html#ch37-21) · [函数体跑完以后，帧还能留下吗？](index.html#ch37-04) |
| 回调的 const 签名能保证计数对象不变吗 | C++26 | 5 6、6。const调用的引用捕获仍可改外部value；mutable值捕获不能匹配const包装签名。改copyable_function<int()>后通过非const包装调用。 | 0 分。冻结版copyable_function课只讲复制状态，未解释该接口的const签名和目标构造约束，不能按别的包装器名称推断。[move_only_function 签名：通过哪种对象可以调用？](index.html#ch31-11) · [lambda 初始化捕获与 mutable：闭包也有自己的状态](index.html#ch19-17) |
| 对 const 对象使用 move 会留下哪条构造日志 | 对象与资源 | copy、move、6 -1 6。move(a)保留const，所以不能绑定Box&&，选constBox&；b非const可移动，状态由exchange代码定义。 | 1 分。[lambda 初始化捕获与 mutable：闭包也有自己的状态](index.html#ch19-17) · [移动：允许接管资源，别猜原值](index.html#ch14-02) |
| 队头副本改了优先级堆里何时才会改变 | 标准库 | B5、B8。job是副本，top返回const引用，不能改priority；pop去旧队头，push修改副本后重新维护堆。 | 1 分。[priority_queue：怎样让最小值先取出？](index.html#ch25-19) |

本轮替换 2 道题；原题与替换原因保留。

### 第 18 轮 · 8/10

| 题目 | 主考域 | 独立解答 | 冻结课件依据及缺口 |
|---|---|---|---|
| if 能接受标志对象，为何赋给 bool 却报错 | 语言基础 | 改bool saved=static_cast<bool>(flag)后1。explicitbool可作if上下文转换，但复制初始化bool不接受，直接初始化也可。 | 1 分。[explicit：限制隐式转换，保留条件判断](index.html#ch15-04) |
| 显式调用析构后，局部对象还会在作用域结束时清理吗 | 对象与资源 | 显式析构不取消退出作用域的隐式析构，未重建时再次清理有UB。改内层块包住Guard，之后打印continue，输出close、continue。 | 0 分。冻结版未说明显式析构与编译器自动清理安排的关系。[构造顺序：先基类，再按声明顺序构造成员](index.html#ch15-11) · [RAII：用对象生命周期管理资源](index.html#ch13-01) |
| 后声明的重载会参与模板中的普通名字查找吗 | 模板与泛型 | 原3，apply返回int；普通查找只有早int重载，double无ADL。移动double定义到模板前后得到2.5和double。 | 1 分。[ADL 与两阶段查找：后声明的普通重载不会自动加入](index.html#ch21-10) · [练习：为函数选择返回值或引用](index.html#ch19-08) |
| 数字解析成功为何仍会放过带后缀的输入 | 标准库 | 原1 42 2，补ec成功且ptr=end后0 42 2。空格前缀无匹配，invalid_argument，number仍-1；拒绝不等于回滚已解析载荷。 | 1 分。[from_chars：从字符范围解析整数前缀](index.html#ch22-05) · [from_chars：完整消费、范围错误与提交](index.html#ch23-13) |
| 实现文件既被包含又单独编译，为什么链接时重复定义 | 工程实践 | main包含calc.cpp后已有twice定义，独立编译calc.cpp又定义一次；改包含calc.hpp后只声明，保留两源构建输出8。保护宏不跨TU同步。 | 1 分。[宏和 constexpr 都输出 9，机制也相同吗？](index.html#ch08-02) · [写了 #include，声明在哪一步进入程序？](index.html#ch08-01) · [阶段练习：编译、链接与多文件接口](index.html#ch32-31) · [多文件程序：从源文件编译到目标文件链接](index.html#ch32-01) |
| 创建了锁守卫，为何下一行仍可能发生数据竞争 | 并发 | 原临时守卫在分号处解锁，后++无保护有数据竞争。命名lockguard后覆盖到work退出，join后输出2；join不能同步两个递增。 | 1 分。[mutex 与 lock_guard：保护共享修改](index.html#ch34-03) |
| 整数协程漏掉一个返回分支，会自动得到默认值吗 | 协程 | 仅return_value的协程漏出口，不会合法读默认-1；改found真co_return7否则co_return0，输出7 0。 | 0 分。冻结版没有解释流出末尾路径；状态成员默认值不能替代完成协议。[co_return 42 怎样把完成结果交给调用者？](index.html#ch37-18) |
| 短路判断为何仍救不了空参数包的首项索引 | C++26 | 普通&&短路不跳过空包索引表达式的实例化；用ifconstexpr空包returnfalse，else形成索引，输出true false。 | 1 分。[包索引：直接取参数包中的一项](index.html#ch38-01) · [if constexpr：按类型选择实现](index.html#ch20-04) |
| 删除当前元素后，下一次递增会跳过谁 | 标准库 | 原0 5；删除当前位置时不递增，未删时再++i，修后5。元素前移使新零来到原下标，原代码重新构造iter且界内，是逻辑漏删。 | 1 分。[vector：插入以后，先前保存的引用还能读吗？](index.html#ch25-02) |
| 原子读取和原子写入为何仍会丢掉一次累计 | 并发 | 原确定1，无数据竞争，屏障使两load读0，两store都写1；用屏障后fetch_add(relaxed)修后2，无其他数据发布。 | 1 分。[数据竞争与逻辑竞争：原子步骤不等于事务](index.html#ch36-03) · [relaxed：独立计数与完成边界](index.html#ch36-04) |

本轮替换 3 道题；原题与替换原因保留。

### 第 19 轮 · 6/10

| 题目 | 主考域 | 独立解答 | 冻结课件依据及缺口 |
|---|---|---|---|
| 负的调整量拆成整组和余量时该怎样修正 | 语言基础 | 原-3 -2、-17；rest负时groups减1、rest加5，改后-4 3、-17，题给业务余量范围作为输入约定。 | 1 分。[负数整除与余数：商往哪里截断？](index.html#ch04-14) · [整数除法与浮点除法](index.html#ch04-10) · [if：根据条件选择一条路径](index.html#ch05-01) |
| 复制共享指针后改值和重新绑定会影响哪份对象 | 对象与资源 | 8 2、8 12 1 1。复制共享同一整数，解引用写共享值；改绑second仅更新该句柄，旧组仍有first，新组只有second。 | 1 分。[shared_ptr：多个所有者共享生命周期](index.html#ch13-05) · [struct：把相关字段放在一起](index.html#ch11-01) |
| 只返回整数的两个读取函数为何可能走不同重载 | 模板与泛型 | 原4 -1。Fast有效且noexcept，Plain未声明noexcept潜在抛出不满足SafeRead；补const noexcept后4 4。 | 1 分。[requires 表达式：四类要求分别检查什么](index.html#ch21-13) · [concept：直接约束模板参数](index.html#ch20-01) · [约束重载与 subsumption：复用同一个原子约束](index.html#ch21-17) · [noexcept：检测、条件声明与失败封闭](index.html#ch32-30) |
| 更新接口返回 false 时旧配置是否已经改变 | 标准库 | unchanged 9。flag仅报告新插入，旧键实际赋9；if输出inserted、else输出replaced才对应操作。 | 0 分。冻结版没有解释该API的返回布尔值，不能借用try_emplace的规则判断。[map：同一个键写入两次，旧值会被覆盖吗？](index.html#ch25-10) |
| C 目标文件已经存在为何 C++ 调用仍链接失败 | 工程实践 | 公共头在__cplusplus条件下包externC；两端重新编译后链接，输出4。已有adjust.o不补C++侧错误语言链接声明。 | 0 分。冻结版没有语言链接说明与__cplusplus保护的接口规则。[多文件程序：从源文件编译到目标文件链接](index.html#ch32-01) |
| 停止已经请求后才注册回调会漏掉通知吗 | 并发 | 0 1 false 1。停止状态先有请求，callback构造同步调用一次，析构注销，二次请求不产生新事件。 | 0 分。冻结版没有stop_callback注册接口及停止已发生时的行为。[stop_token：停止是协作请求](index.html#ch34-02) · [thread 与 jthread：等待、析构与合作停止](index.html#ch35-01) |
| 返回空操作协程句柄后本协程走到了哪里 | 协程 | 0AS1RB2。第一次恢复到S后返回noop的目标，原协程仍暂停；第二次才R和B，最终暂停待Task清理。 | 0 分。冻结版只解释void和bool返回，没有句柄返回分支及标准noop句柄。[co_await 表达式怎么得到一个值？](index.html#ch37-12) |
| 更新峰值后返回值记录的是哪一次状态 | C++26 | 6 9 9。两次fetchmax返回各自旧值，较小4不能降低9；返回值不能统一作更新后值。 | 1 分。[原子 min/max：把比较与更新合为一步](index.html#ch41-31) |
| 指定成员初始化能否按填写表单的顺序排列 | 语言基础 | 原1 6 0，倒序指定非法。改.minimum=3,.used=2，未指maximum用9，得3 9 2。 | 1 分。[指定初始化：直接写出成员名](index.html#ch11-02) |
| 两份已排序清单的交集会保留几份重复项 | 标准库 | 2 2 4，交集按较小重复次数保留；用common.erase(std::unique(common.begin(),common.end()),common.end())可得2 4，无须强制采用参考答案ranges::unique。 | 1 分。[两个已排序序列做交集，会保留几个重复值？](index.html#ch26-21) · [unique：隔着一个 2 的两个 1，为什么都留下？](index.html#ch26-19) |

本轮替换 0 道题；原题与替换原因保留。

### 第 20 轮 · 5/10

| 题目 | 主考域 | 独立解答 | 冻结课件依据及缺口 |
|---|---|---|---|
| 测量返回值的大小会先取一个编号吗 | 语言基础 | 0 1 1。sizeof不调用next，bytes为size_t；先auto number=next()再sizeof(number)才实际取号。 | 0 分。冻结版讲字节单位和未求值，却没有明确其结果类型，不能从已声明size_t的变量反推运算符结果。[sizeof、CHAR_BIT 与 numeric_limits 各回答什么](index.html#ch02-03) |
| 默认成员值会在另一个成员修改后重新计算吗 | 对象与资源 | 9 6 1 3。custom.low显式4，high随后算4+2，修改low不重算high；defaults按默认成员初值1与3。 | 1 分。[struct：把相关字段放在一起](index.html#ch11-01) · [指定初始化：直接写出成员名](index.html#ch11-02) · [构造顺序：先基类，再按声明顺序构造成员](index.html#ch15-11) |
| 批量扣减应该把初始余额放在折叠的哪一侧 | 模板与泛型 | 左式(100-10)-20=70符合，右式10-(20-100)=90；左式空包剩初值100。 | 1 分。[参数包与折叠表达式](index.html#ch18-08) |
| 把已有区间向右挪一格该把目标位置传在哪里 | 标准库 | 选copy_backward，result是目标尾后values.end()，N4写下标1至4，得1 1 2 3 4。copy目标起点在源区间内非法，不执行。 | 1 分。[输入与输出重叠：为什么要按算法规定选方向？](index.html#ch26-07) · [copy：目标是空 vector，该把结果写到哪里？](index.html#ch26-04) |
| 链接时提供常量定义能让另一源文件的数组长度通过编译吗 | 工程实践 | main编译看不到width初始化，链接不能补救模板常量；改公共头inline constexpr width=4，移除cpp旧定义，重编两端再链接返回0。 | 1 分。[值模板参数：从数组类型推导长度](index.html#ch18-04) · [extern 声明和变量定义各负责什么？](index.html#ch07-06) · [const 与 constexpr：不可改与可常量求值](index.html#ch03-05) · [头文件里能定义一个共享的 inline 变量吗？](index.html#ch07-08) · [多文件程序：从源文件编译到目标文件链接](index.html#ch32-01) |
| test_and_set 返回 true 表示拿到了标志还是标志原来已被占用 | 并发 | false true false。test_and_set设true但返回旧状态，false才按约定取得使用权；失败者不能clear别人使用的标志。 | 0 分。冻结版没有atomic_flag的初始化及接口返回规则。 冻结版没有该标志的取得和释放使用权协议，不能从atomic<int>默认猜测。 |
| co_return 交付结果时局部对象已经清理了吗 | 协程 | result、drop、final、back7。returnvalue先保存结果，完成函数体先清理Local，再到最终暂停；Task后来销毁的是仍保留的帧。 | 1 分。[co_return 42 怎样把完成结果交给调用者？](index.html#ch37-18) · [RAII：用对象生命周期管理资源](index.html#ch13-01) · [函数体跑完以后，帧还能留下吗？](index.html#ch37-04) |
| 移动固定容量容器后原来的元素指针会跟着目标走吗 | C++26 | 标准要求9 4 false。int的容器move是平凡，source存储保留在原对象，saved仍写source，target有自己4；不推广非平凡元素。 | 0 分。冻结版没有其平凡移动性质和源元素/指针的保证，不能套用vector外部存储转移规则。[inplace_vector：大小可变，容量固定](index.html#ch41-01) |
| 两段字符串字面量用 auto 保存后怎样拼接 | 语言基础 | 两个constchar*不可相加。可std::string joined{left}; joined+=right得redblue，left+1仍同字面量字符指针，输出ed。 | 0 分。冻结版演示数组指针偏移，但没有说明两个指针不能相加的类型规则。[按值 auto：哪层 const 保留，数组和函数变成什么？](index.html#ch19-19) · [char 与字符串：一个代码单元和一组代码单元](index.html#ch02-02) · [CTAD 与推导指南：从构造实参确定类模板类型](index.html#ch19-15) · [string：拥有并管理字符](index.html#ch22-01) · [C 字符串：零终止与内嵌零](index.html#ch23-02) |
| 先读数量再读整行时该跳过哪一段输入 | 标准库 | 原3和两个引号。成功读数后ignore到换行再getline保留两个前导空格；ws会吃掉它们。 | 0 分。冻结版没有这个显示接口，无法仅从头文件或函数名确定引号输出。[getline 与 >>：明确分隔符消费](index.html#ch23-09) |

本轮替换 3 道题；原题与替换原因保留。

### 第 21 轮 · 3/10

| 题目 | 主考域 | 独立解答 | 冻结课件依据及缺口 |
|---|---|---|---|
| 给数组写入编号时，为什么落在下一格 | 语言基础 | 2 10 20 1。C++17起右侧index++先产生1并更新index2，左侧再选values2；拆values[index]=index再++index可写原位置。 | 0 分。冻结版讲函数实参和移位流顺序，未说明内置赋值右先左。[前置与后置增量的结果](index.html#ch04-12) |
| 共享指针换成基类接口后，派生部分还会清理吗 | 对象与资源 | 1、Derived、Base。make_shared<Derived>建立的控制块保持Derived销毁策略，转为shared<Base>不改；先擦Base*再建立默认所有权则危险，不运行。 | 0 分。原课未解释shared_ptr转换与Derived*/Base*构造的销毁策略差别，不能套unique_ptr默认删除。[shared_ptr 别名构造：管理对象与访问对象不同](index.html#ch17-11) · [shared_ptr 的访问地址为空，为什么还保活对象？](index.html#ch17-14) |
| 容器有 value_type，局部变量为何仍声明失败 | 模板与泛型 | 改typename T::value_type value=items.front()，value为int，输出4。当前局部声明需明确依赖名称表示类型，仍检查vector确有该成员。 | 1 分。[typename 与 template：告诉解析器依赖名字的用途](index.html#ch21-04) · [vector：连续存储与动态大小](index.html#ch24-01) |
| 带零字节的片段应该传字符串还是传长度 | 标准库 | 1 3、true true。append(ptr)遇首零停止，append(ptr,3)复制A/零/B，要求三字符范围可读。 | 0 分。冻结版只解释string构造及+=，没有append两种接口的参数契约，不能只由名字推断。[C 字符串：零终止与内嵌零](index.html#ch23-02) |
| 默认数量改了，部分重建后的程序符合标准吗 | 工程实践 | 首次20；中间main默认2、shipping默认5，在C++23为IFNDR，无标准保证输出，旧Clang20只是观察；全重编一致5后50。 | 0 分。冻结版没讲默认实参自身的跨TU ODR规则，不能承诺中间混合构建有固定输出。[省略第二个实参，函数从哪里取值？](index.html#ch06-05) · [虚函数默认实参：参数按静态类型选，函数按动态类型选](index.html#ch16-03) · [多文件程序：从源文件编译到目标文件链接](index.html#ch32-01) |
| 锁守卫交出了指针，工作线程何时才能继续 | 并发 | false、9。guard.release清除管理但mutex仍由main持锁，raw.unlock才让worker进，join后读9；删unlock则join无完成路径，不跑。 | 0 分。冻结版没有这个具体release接口，不能按unique_ptr.release或unique_lock.unlock名称类推。[mutex 与 lock_guard：保护共享修改](index.html#ch34-03) |
| 生成三项数据后，能否直接把生成器交给排序 | 协程 | 不能直接sort单遍生成器；可逐项push_back到vector再ranges::sort，得1 2 3，不必强制ranges::to。 | 1 分。[co_yield：一次调用，逐个交出多个值](index.html#ch37-21) · [能遍历不等于能排序：sort 还要求什么？](index.html#ch27-13) · [list：在节点前插入，原位置为什么没有移走？](index.html#ch25-05) · [单遍输入：复制流迭代器等于复制输入吗？](index.html#ch26-03) · [transform：复制时怎样把每一项乘二？](index.html#ch26-05) |
| 指向两个不同字段的指针，会成为两个共享键吗 | C++26 | false true 1。普通shared相等按不同成员地址，owner_equal比较同控制块；owner_hash同组同hash，set第二次不增加键。 | 0 分。冻结版没有这两个新接口，不能仅从shared别名或owner相关名称认定Hash语义。[shared_ptr 别名构造：管理对象与访问对象不同](index.html#ch17-11) · [shared_ptr 的访问地址为空，为什么还保活对象？](index.html#ch17-14) |
| 最小最大值保存后，为什么最小项反而变大了 | 标准库 | 10 7、3 7。双参返回pair<constint&,constint&>绑定原a/b，列表返回pair<int,int>保存调用时值；绑定不重新比较。 | 0 分。冻结版没有minmax及两种结果类型，不能把其他min/max函数行为替代该接口。[auto、auto&、const auto&：复制、借用与只读访问](index.html#ch19-02) |
| 同一成员函数在线程里执行，为什么只一次改到原计数器 | 并发 | 0、4。first存counter副本，second的stdref保存原对象引用；读取在各join后无需猜调度。 | 1 分。[thread 参数：按值、std::ref 与移动所有权分别传了什么？](index.html#ch35-03) · [成员函数：把操作放进类型](index.html#ch11-06) · [thread 与 jthread：等待、析构与合作停止](index.html#ch35-01) |

本轮替换 0 道题；原题与替换原因保留。

### 第 22 轮 · 7/10

| 题目 | 主考域 | 独立解答 | 冻结课件依据及缺口 |
|---|---|---|---|
| 枚举状态怎样交给整数编码接口 | 语言基础 | selected为Mode，不隐式转换unsigned。改send_code(static_cast<unsigned>(selected))，输出2，保留enumclass对象。 | 1 分。[enum class：让状态有类型](index.html#ch11-05) |
| 更新数量时为什么记录的整体赋值被拒绝 | 对象与资源 | 只改a.quantity=b.quantity，得101 7 101 7。constid让默认赋值被删；copy=a是构造新对象，const成员可初始化。 | 1 分。[const 成员：能拷贝构造，为何不能赋值？](index.html#ch16-07) · [特殊成员的三个阶段：声明、定义与删除](index.html#ch16-08) · [struct：把相关字段放在一起](index.html#ch11-01) |
| 怎样为通用分类函数补上指针分支 | 模板与泛型 | 删除函数名后<T*>，成kind(T*)重载。pointer实参选T*版本2，普通int只选T版本1；函数模板不允许部分特化。 | 1 分。[全特化、偏特化与函数重载：按不同机制定制](index.html#ch21-03) · [函数全特化：先选主模板，再使用它的特化](index.html#ch21-21) · [值模板参数：从数组类型推导长度](index.html#ch18-04) |
| 批量编辑的元组怎样保留原数量的引用 | 标准库 | 原tuple<int>、4 9；用make_tuple(stdref(quantity))为tuple<int&>、9 9，元组不拥有外部整数。 | 0 分。冻结版只讲make_tuple值和tie引用，没有该特殊解包；普通存入wrapper不等于tuple<int&>。[make_tuple 与 tie：保存值还是保存引用？](index.html#ch31-07) |
| 只读实现为何没有满足头文件声明的链接接口 | 工程实践 | main只有read_value(int*)声明，api定义另一个constint*重载，链接缺前者。H改constint*声明并重建两源后8。包含H不阻止合法新重载。 | 1 分。[同名函数，编译器怎样选中一个？](index.html#ch06-06) · [const 限制指针地址，还是所指整数？](index.html#ch09-09) · [调用前只有声明，为什么仍能检查参数？](index.html#ch07-05) · [多文件程序：从源文件编译到目标文件链接](index.html#ch32-01) |
| 一次信号量释放能让两个任务都完成吗 | 并发 | 一次release只供一个acquire，另一项永久等；改release(2)，正常完成后7 9。许可不是广播，两个计数合法且join后读取。 | 1 分。[counting_semaphore：许可计数与发布](index.html#ch35-17) · [thread 与 jthread：等待、析构与合作停止](index.html#ch35-01) · [mutex 与 lock_guard：保护共享修改](index.html#ch34-03) |
| 移动任务后协程帧应该由哪个句柄销毁 | 协程 | 原move只是复制同帧句柄，会重复destroy。改exchange(other.handle,Handle{})，first空second有，false true，帧销毁一次。 | 0 分。冻结版Task明确不提供移动，只使用固定有效句柄，没讲标准handle空值/bool与exchange取旧写新接口。[把销毁交给 Task：谁负责释放帧？](index.html#ch37-06) · [移动：允许接管资源，别猜原值](index.html#ch14-02) |
| 可选引用相等能证明引用的是同一个对象吗 | C++26 | 原true只是两个被引用整数值都5；改&*selected==&*current，地址不同false，不改变绑定。 | 0 分。冻结版没有optional值比较规则，不可由引用特化名字推出。[optional<T&>：可空的引用借用](index.html#ch41-15) |
| 小数序列的累加器类型由哪一个实参决定 | 标准库 | 原int、0 false；初值0.0则double、1.5 true。每步保存回init类型，事后转double无法补小数。 | 1 分。[accumulate：初值只差 0 与 0.0，为什么总和不同？](index.html#ch26-27) |
| 类模板推导时怎样让标签保存文字副本 | 模板与泛型 | 原Label<char*>借用text，bat false；加Label(char*)->Label<string>，构造复制文本后cat true。 | 1 分。[按值 auto：哪层 const 保留，数组和函数变成什么？](index.html#ch19-19) · [CTAD 与推导指南：从构造实参确定类模板类型](index.html#ch19-15) |

本轮替换 3 道题；原题与替换原因保留。

### 第 23 轮 · 5/10

| 题目 | 主考域 | 独立解答 | 冻结课件依据及缺口 |
|---|---|---|---|
| 循环里的分支结束后，哪些记录还会进入收尾处理 | 语言基础 | 1 1 1 2；case1把break改continue后1 1 1 1。break仅结束switch，continue结束外层for本轮，只有普通跳出switch才做after。 | 1 分。[break：只退出最内层目标](index.html#ch05-13) |
| 析构函数提前返回后，局部守卫与子对象怎样清理 | 对象与资源 | ~Derived local second first ~Base base done。析构体return先清理local，再正常自动清理成员与基类，不需手动析构。 | 1 分。[RAII：用对象生命周期管理资源](index.html#ch13-01) · [委托构造抛异常：目标构造是否已经返回？](index.html#ch16-14) · [构造顺序：先基类，再按声明顺序构造成员](index.html#ch15-11) · [显式析构能取消作用域退出时的自动清理吗？](index.html#ch13-02) |
| 通用递增函数换成右值引用后，变换结果会保存在哪里 | 模板与泛型 | 原第二次auto&绑定临时int失败；auto&&后2 3，竖线，4 6，第一调用写vector，第二只改临时结果，下一遍视图重算。 | 1 分。[转发引用与普通右值引用：检查 T 是否在当前调用推导](index.html#ch19-10) · [练习：通过具名右值引用访问同一对象](index.html#ch19-06) · [能遍历不等于能排序：sort 还要求什么？](index.html#ch27-13) · [view 元素：返回引用还是新值，由谁决定？](index.html#ch27-11) |
| 累计器交给遍历算法后，应该从哪份对象取结果 | 标准库 | 0 6 true。返回fun是被算法修改的副本；用stdref后原sum6，返回fun为wrapper，get().value读6。 | 0 分。冻结版没有此算法返回结构及字段语义，不能仅从成员名推断。[函数包装：保存了闭包，是否也拥有它捕获的对象？](index.html#ch31-10) |
| 实现已经编译成功，为何最终程序仍然找不到函数 | 工程实践 | 两源编译成功，main.o单独链接缺twice定义；加calc.o后8。include头只供声明，不自动编译链接实现。 | 1 分。[多文件程序：从源文件编译到目标文件链接](index.html#ch32-01) · [写了 #include，声明在哪一步进入程序？](index.html#ch08-01) |
| 结果已经交付后，后续状态还能只靠取结果来同步吗 | 并发 | 8 true。第二setvalue抛already_satisfied不覆盖首值；join前读duplicate无充分同步，因为该写在首次交付之后。 | 0 分。冻结版未讲promise重复交付的具体错误及状态不替换。[promise 就绪：怎样发布此前对普通对象的写入？](index.html#ch35-09) |
| 等待接口返回引用时，协程内保存的结果会改到谁 | 协程 | 8 3，saved为int；改auto&后8 8，saved为int&。ready真都不执行suspend，立即执行的Task在调用返回前完成这些修改。 | 0 分。冻结版只说明返回int值/void时的类型来源，未讲等待表达式引用值类别。[co_await 表达式怎么得到一个值？](index.html#ch37-12) · [补齐 promise_type，让第一个协程跑起来](index.html#ch37-02) · [auto、auto&、const auto&：复制、借用与只读访问](index.html#ch19-02) |
| 拼接可写清单与只读清单后，能否统一原地修改 | C++26 | rangevalue int、rangeref constint&；不可++。收集到vector按值保存再+1得2 3 4，原数组不变，auto&&不去const。 | 0 分。冻结版只要求相容，没有共同引用和值类型的计算规则。[views::concat：把多个范围接在一起](index.html#ch41-07) |
| 先处理可用记录时，分区算法保证哪种顺序 | 标准库 | boundary3，普通partition只保证偶数在前，stable原输入为2 4 6 3 1 5且boundary3。不稳定重排后不能恢复原始顺序。 | 0 分。冻结版讲经典iterator结果，没有ranges返回子范围的begin/end语义。[partition：把偶数放前面，是否已经完成排序？](index.html#ch26-20) |
| 两个头文件相互包含，为什么指针成员仍然认不出类型 | 工程实践 | A头先includeB而A尚未声明，保护跳过第二A导致B中的A*失败。删互include、各forward类声明、maininclude两头；B.read定义放同时见完整A/B的cpp并链接。 | 1 分。[同一头文件展开两次，怎样只留一份定义？](index.html#ch08-05) · [前置声明与不完整类型](index.html#ch12-06) · [多文件程序：从源文件编译到目标文件链接](index.html#ch32-01) |

本轮替换 0 道题；原题与替换原因保留。

### 第 24 轮 · 7/10

| 题目 | 主考域 | 独立解答 | 冻结课件依据及缺口 |
|---|---|---|---|
| 给标志对象重载逻辑与后，第二次检查还会短路吗 | 语言基础 | 重载时0 2，删重载后内置&&为0 1；函数体短路不能撤销已求值check，explicitbool允许此内置布尔上下文。 | 0 分。冻结版明确if和!，未说明内置逻辑运算的此转换语境，不能当成普通bool参数转换。[短路：先检查，再使用](index.html#ch05-02) |
| 聚合引用成员改用圆括号后，临时对象在哪条语句结束 | 对象与资源 | braces +X-Y，parens +-XY；圆括号临时在初始化完整表达式结束销毁，后用view.label调用成员不合法，现程序没访问。 | 1 分。[聚合体的引用成员：花括号与圆括号寿命不同](index.html#ch09-05) |
| 把能力检测从 concept 移到普通断言后，还会只得到 false 吗 | 模板与泛型 | concept中int替换失败得到false，取反assert成立；固定非模板requires表达式无效是需诊断错误，外部!不吸收。 | 0 分。冻结版未说明requires语境边界，不能泛化任何无效表达式都返回false。[requires 表达式：检查可用操作](index.html#ch20-02) · [requires 表达式：四类要求分别检查什么](index.html#ch21-13) |
| 容量够用时，中间插入仍会让哪些旧迭代器失效 | 标准库 | 中插10 20，first有效second/oldend失效；尾插10 30，first/second有效oldend失效。reserve保障容量足够但不保护插入点后的旧借用。 | 1 分。[vector：插入以后，先前保存的引用还能读吗？](index.html#ch25-02) · [vector：预留一百项容量，为什么 size 还是零？](index.html#ch25-01) |
| 匿名命名空间里的变量能否满足头文件的外部声明 | 工程实践 | 两源编译成功，匿名namespace的count不是外部count，通常链接缺全局定义；移出匿名namespace后4。pragmaonce不建立外部定义。 | 1 分。[同名辅助实体，怎样限制在本文件内？](index.html#ch07-07) · [extern 声明和变量定义各负责什么？](index.html#ch07-06) |
| 原子等待只收到通知时，能否越过零值继续读取 | 并发 | 原无data race且42；只notify不store时值一直0，wait不能正常返回，早notify不会改持续值判断。 | 1 分。[atomic wait/notify：变化等待与安全发布](index.html#ch36-11) |
| 恢复挂起点与直接销毁帧，会怎样清理等待临时对象 | 协程 | 一恢复SD加竖线，二恢复SRDA加竖线。挂起未完成等待表达式，Pause仍活；销毁frame只清理，不执行resume。二恢复取结果后表达式结束临时先D再A。 | 1 分。[co_await 表达式怎么得到一个值？](index.html#ch37-12) · [直接绑定临时字符串，为什么还能继续读？](index.html#ch09-03) · [直接绑定和传回引用：临时对象何时销毁？](index.html#ch09-14) · [停在 co_await 时销毁，局部对象会怎样？](index.html#ch37-11) |
| 删除函数遇到前置声明时，后面的完整定义能补救吗 | C++26 | C26delete处不完整类illformed需诊断，移函数定义到完整类后clean；仅null实参不修复类型问题。CPP23执行本例非平凡对象删除是UB不跑。 | 0 分。冻结版只有不完整对象/sizeof和Pimpl，未讲P3144的标准变化及nullptr静态边界。[前置声明与不完整类型](index.html#ch12-06) |
| 把线程局部计数改成静态计数后，第二个线程从几开始 | 并发 | TLS2 1，串行static2 3无data race；若并行static普通++会竞争，TLS各自独立。初始化保护不保护后续static更新。 | 1 分。[四种存储期：自动、静态、动态与线程](index.html#ch35-05) · [名字只在函数内可见，值能留到下一次调用吗？](index.html#ch07-02) · [thread 与 jthread：等待、析构与合作停止](index.html#ch35-01) |
| 不带执行策略的 reduce，还会按顺序逐项扣减吗 | 标准库 | accumulate4，reduce可重组重排允许(10-1)-(2-3)=10，不保证4但不是UB；换整数加法无溢出16。 | 1 分。[reduce：没有并行策略，也能改变求和分组吗？](index.html#ch26-28) |

本轮替换 2 道题；原题与替换原因保留。

### 第 25 轮 · 5/10

| 题目 | 主考域 | 独立解答 | 冻结课件依据及缺口 |
|---|---|---|---|
| 两次范围循环为何只有一次保存了修改 | 语言基础 | 输出3 5 3 5；第一轮修改副本，第二轮引用修改数组。 | 1 分。[范围 for：逐个访问元素](index.html#ch05-10) |
| 转移文字后重新填写原变量会改到已保存的文字吗 | 对象与资源 | 输出draft updated；移动赋值目标取得原文字，源随后重新赋值，不保证源中间为空。 | 0 分。冻结版讲string移动构造与自定义Trace移动赋值，未讲标准string移动赋值的目标内容。[移动：允许接管资源，别猜原值](index.html#ch14-02) |
| 只读原值交给泛型更新函数后为何仍能递增 | 模板与泛型 | T为int，副本可递增，输出4 3，原const对象不变。 | 1 分。[先推导 T，再判断指针实参能否转换](index.html#ch21-09) · [函数里加一，原变量为什么没变？](index.html#ch06-03) · [auto、auto&、const auto&：复制、借用与只读访问](index.html#ch19-02) |
| 合并映射后重复记录留在哪一份清单 | 标准库 | 输出10 22 1 11；键2转移，键1冲突留在来源，目标原键1不覆盖。 | 0 分。冻结版没有map::merge接口及节点筛选规则。 extract/insert失败返回句柄不说明merge冲突节点留在源容器。[map：同一个键写入两次，旧值会被覆盖吗？](index.html#ch25-10) |
| 声明了两种模板实例为何仍少一份可链接实现 | 工程实践 | 各源可编译，缺double实例定义不能形成完整程序；实现尾补template double adjusted<double>(double)，重编译链接输出5 3.5。 | 1 分。[模板定义与实例化：声明可见不代表能生成实现](index.html#ch21-01) |
| 两个领取者同时清零会领走多少已保存数量 | 并发 | 输出7 0；两领取结果为7与0，first归属不固定，join后读普通结果安全。 | 1 分。[用 exchange 取走旧状态并写入新状态](index.html#ch36-02) · [relaxed：独立计数与完成边界](index.html#ch36-04) · [thread 与 jthread：等待、析构与合作停止](index.html#ch35-01) |
| 产出递增表达式时暂停前已保存和修改了哪些值 | 协程 | 三行2、2 3、2 3 4；每次后置递增先供旧值再交yieldvalue保存，saved是第一次的独立整数。 | 1 分。[co_yield：一次调用，逐个交出多个值](index.html#ch37-21) · [前置与后置增量的结果](index.html#ch04-12) · [参数之间的逗号也保证从左到右吗？](index.html#ch06-12) · [auto、auto&、const auto&：复制、借用与只读访问](index.html#ch19-02) · [函数里加一，原变量为什么没变？](index.html#ch06-03) |
| 连续拆开两条记录时重复占位名会挡住保存总额吗 | C++26 | C26输出7 4；引用绑定修改first，值绑定副本不随second变化；C23同作用域重复_不合法。 | 0 分。冻结版没有名字无关声明及重复占位结构化绑定规则。[结构化绑定：加一个 &，会改动哪一份数据？](index.html#ch31-04) |
| 排序后保存的记录副本与首位引用各读到谁 | 标准库 | 输出A 4 B 1；排序以quantity投影，first仍引用首位置对象，不跟随A也未悬空；saved独立。 | 0 分。冻结版讲插入/重分配失效，未说明排序重排值与原元素位置引用的关系。[投影：把按年龄排序改成按名字，需要改哪一项？](index.html#ch27-05) · [Rule of Zero：让资源成员管理自己](index.html#ch14-03) |
| 替换文字的第二个位置参数代表终点还是数量 | 标准库 | 输出AxyE ABCDE；第二参数3是从1起替换BCD的数量，saved独立。 | 0 分。冻结版给出replace操作及结果，但没解释第二参数count，不可从同名位置参数猜测。[Rule of Zero：让资源成员管理自己](index.html#ch14-03) |

本轮替换 1 道题；原题与替换原因保留。

### 第 26 轮 · 8/10

| 题目 | 主考域 | 独立解答 | 冻结课件依据及缺口 |
|---|---|---|---|
| 补充额度后取旧值，保存结果与当前额度为何不同 | 语言基础 | 输出5 4；逗号先加至5，再后置递减提供旧值5，credit变4。 | 1 分。[逗号怎样保证先加一、再计算？](index.html#ch06-11) · [前置与后置增量的结果](index.html#ch04-12) |
| 移动字符串后再清空源对象，哪些结果可以确定 | 对象与资源 | 输出ready !；clear后才确定为空，删clear不能保证只剩!，target保存原内容。 | 0 分。冻结版只讲流clear和容器clear，未讲stringclear的内容状态；不能混用同名接口。[移动：允许接管资源，别猜原值](index.html#ch14-02) |
| 整数记录能先使用数量，再调用清空成员吗 | 模板与泛型 | 原5 true；类特化检查成员声明不同时检查依赖成员体，新增count.clear实例化体时int无clear失败。 | 1 分。[模板定义与实例化：声明可见不代表能生成实现](index.html#ch21-01) |
| 连续写入三个字段时，宽度与填充字符各保留多久 | 标准库 | 字符串0078009；每个整数前重设setw3，setfill0仍持续。 | 1 分。[流格式状态：精度、fixed 与恢复](index.html#ch23-16) |
| 实现文件多出一个重载，旧调用会在链接时重新选择吗 | 工程实践 | 原L；加int声明重编main后I，沿用旧maino仍L。api定义不会加入另一TU调用候选，链接不重选。 | 1 分。[ADL 与两阶段查找：后声明的普通重载不会自动加入](index.html#ch21-10) · [多文件程序：从源文件编译到目标文件链接](index.html#ch32-01) · [普通重载与函数模板同时匹配时，谁优先？](index.html#ch21-08) |
| 第二次交付被拒绝后，第一次结果还能领取吗 | 并发 | 输出true 5 false；二次交付拒绝不替换，get消费关联，此后不得重复get。 | 1 分。[promise、future 与 shared_future：交付和观察](index.html#ch35-08) |
| 写好结果再恢复协程，还会重新检查等待条件吗 | 协程 | 输出1 7 1；值变7不自行恢复，手动resume后取awaitresume，不重复ready计数。 | 1 分。[co_await 表达式怎么得到一个值？](index.html#ch37-12) |
| 写了删除理由的重载，会自动改选另一个接口吗 | C++26 | int精确匹配被删函数导致编译错误，不改选long；3L输出L。删除理由C26新语法用于诊断，推荐文字不是固定格式要求。 | 1 分。[删除原因：让接口错误说明更清楚](index.html#ch38-07) · [普通重载与函数模板同时匹配时，谁优先？](index.html#ch21-08) · [没有精确匹配时，重载还能选出来吗？](index.html#ch06-07) |
| 右侧计算抛异常时，赋值与先前扣减分别留下什么 | 语言基础 | 输出8；函数先扣2再抛，外部赋值没取得结果，不回滚已经完成的扣减。 | 1 分。[参数之间的逗号也保证从左到右吗？](index.html#ch06-12) · [函数里加一，原变量为什么没变？](index.html#ch06-03) · [基本异常保证：没有泄漏，为何内容还是变了？](index.html#ch17-21) |
| 两份文字视图各自前进后，还会看到同一次原文修改吗 | 标准库 | 输出coXe Xe coXe；cursor前移2只改自身位置长度，两view共借字符，原地字符写不使失效。 | 0 分。冻结版有substr但未教remove_prefix修改当前视图状态及前提。[string_view：只读借用文本](index.html#ch22-02) · [auto、auto&、const auto&：复制、借用与只读访问](index.html#ch19-02) |

本轮替换 1 道题；原题与替换原因保留。

### 第 27 轮 · 6/10

| 题目 | 主考域 | 独立解答 | 冻结课件依据及缺口 |
|---|---|---|---|
| 同一个分支写好数量后，为何还会执行下一项调整 | 语言基础 | 输出7；进入case1赋4后贯穿case2加3，fallthrough只标意图，break退出switch。 | 1 分。[switch 与 break：离开分支](index.html#ch05-05) |
| 返回成员值时，析构中的修改会进入返回结果吗 | 对象与资源 | 输出6 1；返回int先由report.value初始化，随后析构改本地成员及cleaned，已保存结果不变。 | 0 分。冻结版讲正常return清理和独立值，但未讲结果初始化与局部析构的先后。[函数里加一，原变量为什么没变？](index.html#ch06-03) · [RAII：用对象生命周期管理资源](index.html#ch13-01) |
| 运行时选中的返回分支能决定模板的返回类型吗 | 模板与泛型 | int调用两return推导int/double冲突，即使raw为true也失败；double调用推导double。只把首return改return static_cast<double>(value)可统一，类型double。 | 1 分。[if constexpr：按类型选择实现](index.html#ch20-04) · [显式转换：把转换意图写出来](index.html#ch03-03) · [整数除法与浮点除法](index.html#ch04-10) |
| 读到文件末尾的最后一行为什么仍会进入循环 | 标准库 | 三行red:false、blue:true、2 true true；末行提取字符后只eof仍成功，下次sentry失败添fail。 | 0 分。冻结版讲整数读取末尾和getline消费换行，未说明getline无末尾换行的成功条件。[遇到 EOF 仍可能读成功：eof、fail 与 bool](index.html#ch22-11) |
| 通过统一读取接口调用时，为什么没有得到直接调用的结果 | 工程实践 | 原3 12，有隐藏虚函数警告；加override需诊断，签名改int一致后12 12。跨TU不会补出正确override。 | 1 分。[override、final 与隐藏：先查名字再选函数](index.html#ch15-15) |
| 共享结果已经就绪，为什么用 auto 领取独占指针仍然编译失败 | 并发 | auto尝试复制const unique_ptr而失败；用const auto&读取9，shared仍valid可再次get，保留状态所有者。 | 1 分。[promise、future 与 shared_future：交付和观察](index.html#ch35-08) · [auto、auto&、const auto&：复制、借用与只读访问](index.html#ch19-02) · [转移 unique_ptr 的所有权](index.html#ch13-04) |
| 筛选条件不成立时，等待表达式还会读取结果吗 | 协程 | 两行0 0、1 1；false整个coawait跳过，true才readytrue跳过suspend但resume增reads并co_return。 | 1 分。[短路：先检查，再使用](index.html#ch05-02) · [co_await 表达式怎么得到一个值？](index.html#ch37-12) · [await_suspend 抛出异常，为什么没有 await_resume 日志？](index.html#ch37-16) |
| 单项记录拆出空尾包后，汇总会读取哪一部分 | C++26 | C26合法7 5；单项空尾包读head，三项尾包只加2/3不加head。 | 1 分。[结构化绑定包：把余下元素收进包](index.html#ch38-02) · [if constexpr：按类型选择实现](index.html#ch20-04) · [参数包与折叠表达式](index.html#ch18-08) |
| 筛选复制结束后，该用输入位置还是输出位置读取数量 | 标准库 | 输出true 2 0；in是输入尾后，out是两次写后的输出位置，output2是未写的初始化0。 | 0 分。冻结版只提copy_if可条件追加，未说明其相对顺序保证。 copy的同名成员解释不能自动代表copy_if的精确返回契约。[ranges 算法结果：in 与 out 分别走到哪里？](index.html#ch27-02) |
| 异常类型更具体时，结果会自动走更具体的处理分支吗 | 语言基础 | 输出1，基类引用先匹配；交换catch顺序后2，处理器不会贯穿。原警告是具体类型已被前面的基类处理器覆盖。 | 0 分。冻结版讲重抛保留动态类型，没说明多个匹配catch的先后选择规则。[重抛异常：保留原来的动态类型](index.html#ch17-16) |

本轮替换 1 道题；原题与替换原因保留。

### 第 28 轮 · 6/10

| 题目 | 主考域 | 独立解答 | 冻结课件依据及缺口 |
|---|---|---|---|
| 写入下一项时，哪次调用也改变了调用者的指针 | 语言基础 | 两行1 21、1 22 30；值参数移动指针副本也能改原元素，引用参数再改调用者指针，两次写values1。 | 1 分。[函数里加一，原变量为什么没变？](index.html#ch06-03) · [指针改地址，和通过指针写值有什么不同？](index.html#ch09-07) · [通过引用赋值，会修改原来的整数吗？](index.html#ch09-01) |
| 通过基类引用赋值后，派生对象还保留哪一部分 | 对象与资源 | 输出7 10 17 27；Base赋值只改Base.amount，原Derived.tag10与动态类型保留；original=replacement才改全对象。 | 1 分。[补回 move 后，为什么还要声明 copy assignment？](index.html#ch16-11) · [对象切片：基类值参数只保存基类部分](index.html#ch15-16) · [通过引用赋值，会修改原来的整数吗？](index.html#ch09-01) · [override、final 与隐藏：先查名字再选函数](index.html#ch15-15) |
| 泛型交接选择右值分支后，旧记录为何还保持原值 | 模板与泛型 | 三行true、copy、5 9；trait真但用户复制声明抑制move，T&&可绑定constT&，纯右值直接建saved无额外copy。 | 1 分。[析构声明会抑制隐式 move，trait 却可能仍为 true](index.html#ch16-10) · [删除 move 与没有 move：为什么复制回退不同？](index.html#ch16-17) · [返回值：C++17 必选消除与可选 NRVO](index.html#ch16-12) · [dynamic_format：怎样使用运行中取得的格式字符串？](index.html#ch41-21) |
| 同名 substr 返回的两份片段会一起保存修改吗 | 标准库 | 输出sTock xo To；saved是string独立内容，viewed是string_view借用原字符，独立导出用text.substr。 | 1 分。[string：查找、截取与替换](index.html#ch23-01) · [string_view：只读借用文本](index.html#ch22-02) |
| 实现已编译时，按值结果为何仍不能在客户端创建 | 工程实践 | 客户端调用按值返回需完整Report，实现自带定义可编译；链接不补编译类型。把完整类放公共头、移除源重复类后输出7。 | 1 分。[前置声明与不完整类型](index.html#ch12-06) · [多文件程序：从源文件编译到目标文件链接](index.html#ch32-01) |
| 移动锁守卫后，哪把锁已释放、哪一份守卫还能解锁 | 并发 | 两行false true true true、false true；目标释放right后接管left，源空不持锁，second.unlock后仍关联left。 | 0 分。冻结版讲release/adopt/defer，未讲unique_lock移动赋值的旧锁释放与接管。 冻结版无unique_lock移动状态的具体后置条件，不能照搬其他所有者。 冻结版讲unlock释放并清owns，但未明确mutex关联仍保留；release的不同后置条件不能代替这条契约。 |
| 取过首项再移动生成器，已有迭代器还能继续推进吗 | 协程 | 默认实现支持时输出4 6 true；旧it保持有效，移动转移帧所有者，不回到初始状态，不能在saved重做begin。 | 0 分。冻结版只讲Task句柄移动，未讲标准generator的迭代器移动保证。[co_yield：一次调用，逐个交出多个值](index.html#ch37-21) · [移动 Task：空句柄与帧的独占销毁契约](index.html#ch37-09) |
| 把复数交给元组接口后，修改实部究竟改到谁 | C++26 | 输出3 10 3；realcopy是double，realref是double&，设置实部后副本仍2，引用看到8再增2；C23无这两get标准接口。 | 0 分。冻结版只有complex算术及real/imag读取，未讲C26元组协议和get接口。[auto、auto&、const auto&：复制、借用与只读访问](index.html#ch19-02) |
| 另一项实参检查失败时，独占资源是否已经交出 | 对象与资源 | 允许1 0或0 1，不会submitted；若先move参数则失败清理已建unique参数，若先check则owner未移。拆check为前一语句保证失败1 0。 | 1 分。[参数之间的逗号也保证从左到右吗？](index.html#ch06-12) · [形参表达所有权：借用对象，还是交付所有者？](index.html#ch17-19) · [移动：允许接管资源，别猜原值](index.html#ch14-02) · [转移 unique_ptr 的所有权](index.html#ch13-04) · [noexcept：检测、条件声明与失败封闭](index.html#ch32-30) · [异常展开：已构造的所有者仍会释放](index.html#ch13-08) · [基本异常保证：没有泄漏，为何内容还是变了？](index.html#ch17-21) |
| 引用参数进元组后，哪种赋值是在重新绑定 | 模板与泛型 | 输出8 8 11；linked为tuple<int&>，wrapped为tuple<reference_wrapper<int>>；前者对a赋8，后者重绑b随后观察11。 | 0 分。冻结版解释get取得引用，未解释wrapper隐式转换使int赋值可读取所引用整数。[make_tuple 与 tie：保存值还是保存引用？](index.html#ch31-07) · [CTAD 与推导指南：从构造实参确定类模板类型](index.html#ch19-15) · [pair 的 CTAD 和 make_pair，谁会展开 std::ref？](index.html#ch31-06) · [reference_wrapper：复制一个包装，为什么仍改到同一个 int？](index.html#ch31-01) |

本轮替换 2 道题；原题与替换原因保留。

### 第 29 轮 · 6/10

| 题目 | 主考域 | 独立解答 | 冻结课件依据及缺口 |
|---|---|---|---|
| 条件选择含有只读候选时，选中可写对象还能直接赋值吗 | 语言基础 | 两种条件都编译失败，chosen是const int&。保留只读选择，另在enabled分支直接写quantity。 | 0 分。冻结版讲相同类型左值和混合纯右值，未教const与非const左值候选如何统一。[auto、auto&、const auto&：复制、借用与只读访问](index.html#ch19-02) |
| 从工厂结果取出裸指针后，条件分支还保有整数吗 | 对象与资源 | load返回临时所有者，初始化完整表达式结束就释放整数；value若解引用则UB。具名if初始化所有者贯穿分支并输出7。 | 1 分。[unique_ptr：一个明确的所有者](index.html#ch13-03) · [直接绑定临时字符串，为什么还能继续读？](index.html#ch09-03) · [指针改地址，和通过指针写值有什么不同？](index.html#ch09-07) · [if 与 switch 的初始化语句](index.html#ch05-07) |
| 检查函数声明在模板后，记录类型为何仍能带来专用结果 | 模板与泛型 | true false；非限定依赖调用可由Record的关联命名空间加入后声明专用重载，同等匹配非模板优先，限定调用只用全局后备。 | 1 分。[ADL 与两阶段查找：后声明的普通重载不会自动加入](index.html#ch21-10) · [using std::size：标准后备与 ADL 怎样一起查长度？](index.html#ch21-11) · [普通重载与函数模板同时匹配时，谁优先？](index.html#ch21-08) |
| 撤销重复编号时，删除数量能直接按一条成功来判断吗 | 标准库 | other 2 1 false；按键erase移除两个等价键。改removed != 0便能判断至少删一项。 | 0 分。冻结版描述删除范围，但未明确按键erase返回实际数量。[set：重复插入一个键，会增加数量吗？](index.html#ch25-08) |
| 调用文件打开了条件宏，实现目标文件会自动补上定义吗 | 工程实践 | 两个编译均通过，链接找不到read_quantity。main中的宏不会影响reader单元，给reader编译加-DENABLE_READER，链接实跑3。 | 1 分。[公共类里的宏配置，为什么必须在所有翻译单元一致？](index.html#ch32-16) · [多文件程序：从源文件编译到目标文件链接](index.html#ch32-01) |
| future 有共享状态时，能否把 valid 当作结果已经就绪 | 并发 | true true 0 false；valid只检查有共享关联，初次未就绪；get成功后关联释放，值是0不影响判断。 | 1 分。[promise、future 与 shared_future：交付和观察](index.html#ch35-08) |
| 就绪检查抛出异常后，还会登记等待并领取结果吗 | 协程 | 三行check、caught、1 4；就绪检查抛出触发体内catch，未登记或取值，co_return后到最终挂起。 | 1 分。[await_suspend 抛出异常，为什么没有 await_resume 日志？](index.html#ch37-16) · [throw 与 catch：异常如何越过调用边界](index.html#ch13-07) · [函数体跑完以后，帧还能留下吗？](index.html#ch37-04) |
| 固定容量插入零值后，结果条件和原元素各怎样变化 | C++26 | 1 4 false；两次均optional<int&>，先插0仍有值，借用改成4，满容量后nullopt。 | 0 分。冻结版对try_push_back确切说明，对try_emplace_back只说明实参先求值和满时无效果。[inplace_vector::try_push_back：满容量时资源留在哪里？](index.html#ch41-02) · [optional<bool>：条件为真，里面为什么仍是 false？](index.html#ch28-03) |
| 工厂返回的临时记录，能否直接保存它的只读片段 | 对象与资源 | 临时选中已删除的const&&，不退回const&，编译失败。先具名保存record再借用片段，输出ok。 | 1 分。[怎样拒绝临时对象调用借用成员接口？](index.html#ch19-26) · [删除 move 与没有 move：为什么复制回退不同？](index.html#ch16-17) |
| 类型选择条件为假时，无成员类型的候选还要先成立吗 | 模板与泛型 | vector的item_t为int；int的第三方类型查询无法组成conditional_t的类型实参，requires=false不短路其形成。可用有效主模板和带requires类型条件的偏特化，成功输出3。 | 0 分。冻结版未讲conditional_t的类型实参形成与条件选择先后。[requires 表达式：四类要求分别检查什么](index.html#ch21-13) · [requires 检查失败：模板里得到 false，具体表达式为什么会报错？](index.html#ch21-14) · [全特化、偏特化与函数重载：按不同机制定制](index.html#ch21-03) · [requires-clause 组合：限制候选并按顺序短路](index.html#ch21-16) |

本轮替换 0 道题；原题与替换原因保留。

### 第 30 轮 · 4/10

| 题目 | 主考域 | 独立解答 | 冻结课件依据及缺口 |
|---|---|---|---|
| 恢复值分支返回整数后，保存的引用还会跟随原数值吗 | 语言基础 | true时4 0 9，false时2 1 9；只执行所选分支，混合左右值产生独立临时，saved保持它。 | 1 分。[条件运算符：只求值一个候选表达式](index.html#ch19-07) · [直接绑定临时字符串，为什么还能继续读？](index.html#ch09-03) |
| 接收函数进入后抛异常，原独占指针还能用于重试吗 | 对象与资源 | 输出1 destroy catch 0；值形参持有资源，抛出时销毁并释放，原指针仍空，不能用它重试。 | 1 分。[形参表达所有权：借用对象，还是交付所有者？](index.html#ch17-19) · [异常展开：已构造的所有者仍会释放](index.html#ch13-08) · [基本异常保证：没有泄漏，为何内容还是变了？](index.html#ch17-21) · [转移 unique_ptr 的所有权](index.html#ch13-04) |
| 显式提供恢复值时，模板的数值默认值也必须能构造吗 | 模板与泛型 | 两次调用成功，count为int、label为string_view，输出3 ready。省略显式string_view特化的函数参数后才需要形成string_view{3}，故失败。 | 0 分。冻结版讲省略时求值和默认模板类型，未讲未使用的依赖默认表达式不会被实例化。[默认模板实参与非类型参数：默认值也成为类型身份](index.html#ch21-02) |
| 错误恢复换了错误类型后，原结果和后续变换分别是什么 | 标准库 | recovered和total均expected<int,int>，输出0 6 7；or_else允许换错误类型但要求相同值类型，改long失败。 | 0 分。冻结版仅提及or_else处理错误，没有回调的类型契约。 冻结版无expected::or_else的对象状态规则，optional同名接口不能替代。[显式传播错误：下一步为何没有执行？](index.html#ch28-10) · [and_then：前一步失败时，倍增函数真的没调用吗？](index.html#ch28-11) |
| 工厂跨源文件返回私有结果类型，客户端用 auto 能编译吗 | 工程实践 | 分源生成并链接输出7；auto可推导私有名称所指完整类型并读其public成员，显式命名Store::Ticket在客户端编译失败。 | 0 分。冻结版的模块可达性案例是名称导出，不能作为私有嵌套类型的访问规则。 冻结版未对照私有嵌套类名称与公开工厂客户端的检查位置。[auto 推导类型，不是动态类型](index.html#ch03-04) · [前置声明与不完整类型](index.html#ch12-06) |
| 领取到异常后，能否向同一个 promise 再申请领取入口 | 并发 | error 0 1；get在重抛后消费结果端，重复get_future抛future_already_retrieved，新一轮应创建新配对。 | 0 分。冻结版解释重复set_value和重复get，未讲promise重复get_future的条件和错误码。[promise、future 与 shared_future：交付和观察](index.html#ch35-08) |
| 调用者处理首项时抛异常，生成器还能从原挂起点继续吗 | 协程 | start 1 recover 1 next 2 done 1；外部处理器不销毁或推进仍存活的生成器，二次解引用仍读1，之后正常推进。 | 1 分。[co_yield：一次调用，逐个交出多个值](index.html#ch37-21) · [异常展开：已构造的所有者仍会释放](index.html#ch13-08) |
| 编译期检查抛异常后，作用域守卫会恢复活动计数吗 | C++26 | C++26断言通过，先加一、栈展开析构减一、catch后返回0；C++23求值执行throw不构成常量表达式，普通运行仍0。 | 0 分。冻结版给出C++26原例和提案，但未说明C++23拒绝的边界。[constexpr 异常：常量求值也能处理失败](index.html#ch38-06) · [异常展开：已构造的所有者仍会释放](index.html#ch13-08) · [RAII：用对象生命周期管理资源](index.html#ch13-01) · [基本异常保证：没有泄漏，为何内容还是变了？](index.html#ch17-21) |
| 通用重试两次转发同一独占指针，第二次还能收到资源吗 | 模板与泛型 | 7 retry empty 0；转发引用一直绑定同一个源，两次forward都只恢复类别，第一次按值接收已移走，第二次只得空状态。 | 1 分。[转发引用与普通右值引用：检查 T 是否在当前调用推导](index.html#ch19-10) · [forward 保留实参类别，move 转成 xvalue](index.html#ch19-11) · [形参表达所有权：借用对象，还是交付所有者？](index.html#ch17-19) · [转移 unique_ptr 的所有权](index.html#ch13-04) |
| 变体原地构造失败后，恢复成整数能否重新获得可访问的值 | 标准库 | 第一行可能0或1，第二行0 7；失败后不能假定能读旧int，先查状态或用get_if，成功emplace重建索引和值。 | 0 分。冻结版仅泛称某些替换操作可能无值，没有具体到emplace的异常保证。 冻结版展示两个活跃值之间的emplace，没讲可在无值状态重新构造。[variant 的候选类型重复时，怎样选择与读取？](index.html#ch28-15) |

本轮替换 1 道题；原题与替换原因保留。

### 第 31 轮 · 6/10

| 题目 | 主考域 | 独立解答 | 冻结课件依据及缺口 |
|---|---|---|---|
| 检查权限位时等号会先比较什么 | 语言基础 | first为true，second为false。前者按flags & (required == required)分组，true转成整数1；后者先掩码再比较完整掩码。 | 0 分。冻结课件展示带括号的位测试，但未明确去掉括号后这两类运算的分组。[位掩码与合法移位](index.html#ch04-13) |
| 构造标签时什么时候能读取文字长度 | 对象与资源 | 正常bytes为2。移成员后bytes先初始化，尚未开始构造text对象便调用size，属于UB，不运行。 | 1 分。[构造顺序：先基类，再按声明顺序构造成员](index.html#ch15-11) |
| 写出接收容器的类型后工厂能确定元素类型吗 | 模板与泛型 | 原调用失败，T没有从形参实参匹配中确定；接收变量vector<int>不会替这次调用推导T。改empty_buffer<int>(32)。 | 0 分。冻结版举出形参推导例和非推导上下文，但未明确返回结果接收类型不参与此调用。[函数模板：同一操作用于不同类型](index.html#ch18-01) · [非推导上下文：type_identity 让一处决定 T](index.html#ch21-06) |
| 比较两份清单时第三个迭代器会限定哪一段 | 标准库 | 三迭代器equal比较incoming整段与saved的等长前缀，same为真。ranges::equal比较完整范围时长度不同，结果假。 | 0 分。冻结版未讲std::equal三迭代器重载的第二范围长度条件。 冻结版未讲ranges::equal的完整范围契约。 |
| 纯虚析构函数还需要在源文件里定义吗 | 工程实践 | 两源可分别编译，链接常见缺Sink析构定义。只在实现写Sink::~Sink()=default即可，仍为纯虚。 | 1 分。[抽象接口与虚析构：完成行为和销毁约定](index.html#ch15-14) · [多文件程序：从源文件编译到目标文件链接](index.html#ch32-01) |
| 条件已经成立时可以把未加锁的锁交给 wait 吗 | 并发 | ready为真也不能把defer_lock的未持锁包装交给wait；移除defer_lock或先lock。危险路径不运行。 | 0 分。冻结版展示持锁等待并重查，没有写入谓词已经为真时前置条件仍然生效。[unique_lock::release：包装为空，真实锁释放了吗？](index.html#ch35-14) |
| 生成器已经交出第一页还能用 begin 重读吗 | 协程 | first为3，同一cursor越过初始挂起后不能再begin。另建replay重读3，同时原pos仍可以继续原进度。 | 1 分。[co_yield：一次调用，逐个交出多个值](index.html#ch37-21) · [移动 Task：空句柄与帧的独占销毁契约](index.html#ch37-09) |
| 截取中间两项后 at 会允许访问原数组的下一项吗 | C++26 | middle.at(1)得samples[2]的引用，值13；middle.at(2)超出视图，不可凭底层数组长度，抛out_of_range。 | 1 分。[取一个 span 子范围，空范围还能读 front 吗？](index.html#ch10-04) · [span::at：在借用范围之外读取时抛出异常](index.html#ch41-33) |
| 查询成功但没有记录时要检查哪一层 | 标准库 | missing进真分支，再查optional得空；failed进假分支并取offline。missing内部value抛bad_optional_access；查到时两层都检查后双解引用。 | 1 分。[组合结果：操作失败与成功但未找到是同一状态吗？](index.html#ch28-13) · [optional：有值的 0，为什么条件仍为真？](index.html#ch28-02) |
| 同一个线程何时能直接读被 atomic_ref 引用的计数 | 并发 | A不能普通读，引用期间以count.load读5；B无原子引用存活，直接读5，底层int寿命仍继续。 | 1 分。[atomic_ref：对齐与同一对象访问协议](index.html#ch36-13) |

本轮替换 0 道题；原题与替换原因保留。

### 第 32 轮 · 5/10

| 题目 | 主考域 | 独立解答 | 冻结课件依据及缺口 |
|---|---|---|---|
| 每个分支都有 break，为什么状态分派仍编译失败 | 语言基础 | 词法case不是块，进入retry可能绕过count的初始化，故编译失败；把ready标签后的三条放入独立花括号。 | 1 分。[switch 的 case 标签与初始化边界](index.html#ch05-06) |
| 检查失败进入 else 时，恢复函数为何还拿不到槽位 | 对象与资源 | else中claim还持槽，recover拒绝。成功分支commit后return，失败自然离开整个if后再recover，槽已由析构释放。 | 1 分。[if 与 switch 的初始化语句](index.html#ch05-07) · [RAII：用对象生命周期管理资源](index.html#ch13-01) · [异常展开：已构造的所有者仍会释放](index.html#ch13-08) |
| 同样保存指针，为什么空值检查策略会不同 | 模板与泛型 | 1 0；decltype保留两种声明结构，T*可匹配const int*但不匹配int* const。入口needs_check<remove_cv_t<T>>后1 1。 | 1 分。[decltype 与 decltype(auto)：括号决定引用保留](index.html#ch19-04) · [全特化、偏特化与函数重载：按不同机制定制](index.html#ch21-03) · [copy_constructible<T&> 为真，能证明对象可复制吗？](index.html#ch21-24) |
| 固定大小读取失败后，最后一个字符去哪了 | 标准库 | 只写出abcd，最后一次read读到e后遇EOF，已设置fail所以不进循环。循环后用gcount的1写出e。 | 1 分。[read 与 gcount：短读失败，已读字节还能用吗？](index.html#ch23-22) |
| 实现已能编译，调用方为何还不知道返回类型 | 工程实践 | 实现单元有定义可推导int，客户端只有auto声明，调用在编译失败。公共头和定义都写int后分编链接输出7。 | 0 分。冻结版演示带定义的auto返回推导，未教仅见auto声明时拒绝该调用。[多文件程序：从源文件编译到目标文件链接](index.html#ch32-01) |
| 覆盖 jthread 以后，新扫描一定等旧扫描释放设备吗 | 并发 | 不保证。右侧jthread构造已启动新扫，再进入移动赋值处理旧线程。先对旧线程request_stop，join确认结束，再构造和赋值。 | 0 分。冻结版讲jthread析构自动停止等待，未讲赋值处理旧线程的精确顺序。[参数之间的逗号也保证从左到右吗？](index.html#ch06-12) · [thread 与 jthread：等待、析构与合作停止](index.html#ch35-01) · [stop_token：停止是协作请求](index.html#ch34-02) |
| 生成器产出下一项时失败，原迭代器还能重试吗 | 协程 | 打印4 true；异常由++恢复传播，顶层生成器此时视为最终挂起，不能重推。重新建fallback生成器，读首项后推进可取6。 | 0 分。冻结版已讲传播和正常final_suspend，未讲异常退出时的最终挂起特殊规则。[co_yield：一次调用，逐个交出多个值](index.html#ch37-21) · [委托子生成器：先产出 1 再抛异常，外层还能补发 9 吗？](index.html#ch37-26) · [函数体跑完以后，帧还能留下吗？](index.html#ch37-04) |
| 查找坐标时，花括号里的两个数字靠谁确定类型 | C++26 | C++26 ranges::find可从默认投影值类型Cell确定花括号的类型，命中下标1；C++23显式写Cell{3,1}。 | 0 分。冻结版讲投影查找和末尾结果，没有这项C++26默认实参规则。[转发的前提：花括号列表为什么推导不出 T？](index.html#ch19-22) |
| 选出前三名以后，前两名已经按分数排好了吗 | 标准库 | 第三格4，前两格7和9但顺序不保证。可只改该调用为sort并保留降序比较器，前三格是9 7 4。 | 1 分。[只取最高 K 项，怎样避免对全量排序？](index.html#ch26-23) · [降序查询：lower_bound 与 upper_bound 比较谁在前？](index.html#ch27-07) |
| 直接调用选得到文本重载，交给通用探测器却为何失败 | 模板与泛型 | 直接调用文本重载得到1；probe(decode)无法唯一推导F。可传lambda由其内部带实参调用decode，或显式转换到文本函数指针类型，得到1。 | 0 分。冻结版教授函数指针和lambda，但没有明确重载集形参的这项推导边界。[同名函数，编译器怎样选中一个？](index.html#ch06-06) · [没有精确匹配时，重载还能选出来吗？](index.html#ch06-07) · [把函数地址当参数，怎样安全调用？](index.html#ch09-11) |

本轮替换 2 道题；原题与替换原因保留。

### 第 33 轮 · 6/10

| 题目 | 主考域 | 独立解答 | 冻结课件依据及缺口 |
|---|---|---|---|
| 整数件数经过区间校验，为什么小数也能通过 | 语言基础 | 原输出三次true，三个输入分别转成0、10、7。accept({10.5})窄化报错；接收double后先检查范围，再用trunc和值比较，输出false false true。 | 1 分。[显式转换：把转换意图写出来](index.html#ch03-03) · [花括号初始化与窄化检查](index.html#ch03-02) · [舍入与稳定计算：floor、trunc、round、hypot 各解决什么？](index.html#ch30-09) |
| 独占句柄交给重试队列后，原清理器何时执行 | 对象与资源 | 四行0、7、release 7、done。创建共享组时取得独占指针及自定义删除器；retry.reset是最后一份，才释放。 | 0 分。冻结版有独占到独占以及共享多态控制块，没有独占转共享的删除器移交规则。[Base 析构非虚，shared_ptr<Base> 为什么仍销毁 Derived？](index.html#ch17-12) |
| 给记录指针写了显式特化，为什么直接调用还走通用指针入口 | 模板与泛型 | pointer、record、default。显式特化不新建候选，普通调用选指针主模板；指定int*时该候选需int**，改选通用主模板的特化。加普通route(int*)同级优先。 | 1 分。[函数全特化：先选主模板，再使用它的特化](index.html#ch21-21) · [普通重载与函数模板同时匹配时，谁优先？](index.html#ch21-08) |
| 已执行任务轮转到末尾后，怎样取出留待核对的区间 | 标准库 | 51 52 53 41 42、3、41 42。返回区间从原first移到的新位置开始。middle=begin时无移动，返回末尾空段，待处理为5。 | 0 分。冻结版未讲rotate及分界点语义。 冻结版未讲该算法的返回区间或边界参数。 |
| 报价和库存各能单独编译，合用时为什么少了一份声明 | 工程实践 | quote和stock实现各自可编译；check少stock声明先失败，交换包含则少quote声明。改为各头唯一且配对的宏，重新编译链接输出2 5。 | 1 分。[同一头文件展开两次，怎样只留一份定义？](index.html#ch08-05) · [多文件程序：从源文件编译到目标文件链接](index.html#ch32-01) |
| 从只读查询切到写锁时，为什么要重新检查缓存 | 并发 | 原5；拿到独占锁后重新查cache为空才写可保留8。持共享锁时再独占同一shared_mutex违反前提，不运行。 | 0 分。冻结版区分读/写权限，未明示同线程不能用两把守卫递归获得同一shared_mutex。[shared_mutex：共享读取与独占修改](index.html#ch35-16) · [条件变量：等待状态满足](index.html#ch34-04) |
| 批次产出可以挂起，为什么直接等待同一个对象类型却报错 | 协程 | 三行1 42 0、2 42 0、3 42 1。yield先保存再挂起不通过await_transform；改显式suspend_always时定制重载不匹配而失败。 | 1 分。[await_transform：没有等待器成员的 Token 怎样被 co_await？](index.html#ch37-14) · [补齐 promise_type，让第一个协程跑起来](index.html#ch37-02) · [函数体跑完以后，帧还能留下吗？](index.html#ch37-04) · [co_yield：一次调用，逐个交出多个值](index.html#ch37-21) |
| 构建校验失败时，怎样只带出当前分页配置的提示片段 | C++26 | 默认编译无输出；失败消息截为zero quota、too large；仅传note.data()的指针不满足消息接口。 | 1 分。[static_assert：用常量表达式生成诊断文字](index.html#ch38-10) |
| 回填报文长度时，为什么新长度被写到了末尾 | 标准库 | 原输出00abc03；第一次应seekp(0)，把写位置回到起点覆盖00，后面seekg给读位置复位，输出03abc。 | 0 分。冻结版讲文件seekp和字符串缓冲/状态，未讲stringstream的独立读写位置。[文件打开模式：截断、app 与 ate 分别改变什么？](index.html#ch23-24) |
| 两次请求发同一批货，为什么默认比较仍判为不同 | 语言基础 | 默认比较覆盖trace_id，得false true；业务函数只比较warehouse与quantity，结果true。 | 1 分。[默认比较：按成员生成一致关系](index.html#ch15-08) · [六个之外：语言提供什么，又不会自动补什么？](index.html#ch21-25) |

本轮替换 0 道题；原题与替换原因保留。

### 第 34 轮 · 2/10

| 题目 | 主考域 | 独立解答 | 冻结课件依据及缺口 |
|---|---|---|---|
| 把输入放进花括号后，为什么正数也过不了编译 | 语言基础 | a合法为7，b因非恒定的普通int表达式窄化被拒，c合法。删b后7返回7，负一转成unsigned最大值。 | 1 分。[花括号初始化与窄化检查](index.html#ch03-02) · [混合符号比较与 std::cmp_less](index.html#ch04-09) |
| 把共享指针交给向下转型，失败时还保留原对象吗 | 对象与资源 | 两次selected都是shared_ptr<Text>，源shared_ptr<Content>。成功选择原Text后源空；失败selected空但源仍拥有原Image。 | 0 分。冻结版没有共享指针右值转型的成功状态。 冻结版讲裸指针失败给空，未讲右值共享指针的失败保留契约。 |
| 空清单能用默认元素类型，混合清单为何不能 | 模板与泛型 | 第一项T=int得2，空项用默认int得0，混合int与long推导冲突；显式batch_size<long>得2。 | 0 分。auto的列表推导及裸花括号推导失败的规则不能代替对initializer_list形参的特例。 冻结版有普通默认模板实参但未讲空initializer_list<T>的推导行为。 |
| 搜索返回空区间时，怎样区分空模式与未命中 | 标准库 | 四项0..0命中、1..3命中、3..3失败、0..0命中。pattern.empty()或结果起点不等于text.end才算命中。 | 0 分。冻结版未讲ranges::search的这两个边界返回值。 冻结版未给出search返回匹配子区间的契约。 |
| 实现已经编译，限定调用为什么仍找不到友元函数 | 工程实践 | A在客户端编译失败；B靠Level的ADL找到友元声明并链接返回0。保留A需在api命名空间中Level之后加int quota(Level);。 | 1 分。[friend 与 ADL：非成员接口也能靠实参被找到](index.html#ch15-06) · [多文件程序：从源文件编译到目标文件链接](index.html#ch32-01) |
| 锁守卫已关联互斥量，为什么仍不能解锁 | 并发 | 两个值true false，probe关联m但本次无法持锁；unlock抛system_error，标准错误条件operation_not_permitted。 | 0 分。冻结版讲defer_lock和adopt_lock，未讲try_to_lock失败的状态。[unique_lock::release：包装为空，真实锁释放了吗？](index.html#ch35-14) |
| 生成器交出独占指针，在哪个操作才真的转移所有权 | 协程 | decltype(*pos)是unique_ptr<int>&&；两次先观察都为7。取值时picked接管，seen所引用的slot为空；恢复后不取是true，取过是false。 | 0 分。冻结版有按引用产出和一般暂停规则，但未讲generator<T>的这一右值引用返回类型。[移动：允许接管资源，别猜原值](index.html#ch14-02) · [转移 unique_ptr 的所有权](index.html#ch13-04) · [co_yield：一次调用，逐个交出多个值](index.html#ch37-21) |
| 固定容量清单追加两项失败，会先留下能装下的一项吗 | C++26 | append_range返回void。超容量抛bad_alloc且本例无部分插入，大小2值10 20；随后单项成功，大小3值10 20 30。 | 0 分。冻结版未讲该范围成员的精确接口与失败类型。 逐项try的满容量规则不说明批量操作是否部分完成。 |
| 把文件名拼到目录后，哪些输入会改变目标目录 | 标准库 | POSIX下依次/srv/out/daily.csv、/archive/daily.csv、/srv/daily.csv；绝对右侧替换左边，相对组件追加，再规整普通组件与..。 | 0 分。冻结版说明绝对路径可能影响结果，但未讲绝对右侧的替换规则。[time_point：两个时间点相减，为什么得到时长？](index.html#ch29-03) |
| 清理函数抛出异常，两种退出路径还能返回错误码吗 | 对象与资源 | 正常离开时noexcept(false)析构抛CloseError可捕获，返回2。已经为ReadError展开时析构抛出，调用terminate，无返回码1或2。 | 0 分。冻结版建议把结束操作与析构分开，没有正常销毁中允许抛出后的捕获对照。 冻结版只提醒不能让异常从析构逃出，未明确此路径的终止语义。 |

本轮替换 0 道题；原题与替换原因保留。

### 第 35 轮 · 3/10

| 题目 | 主考域 | 独立解答 | 冻结课件依据及缺口 |
|---|---|---|---|
| 重试次数构造器是 explicit，只写花括号实参够吗 | 语言基础 | A 不考虑 explicit 构造器。B 复制列表初始化选到 explicit 后拒绝。C 直接列表创建 Attempts，调用成功并得 3。 | 1 分。[explicit：阻止不经意的隐式转换](index.html#ch12-03) |
| 会话先为空，带函数指针删除器的句柄要怎样初始化 | 对象与资源 | Session s; 无可用默认构造。用 Session s{nullptr, &end_session}，成功离开时清理一次，失败零次。 | 0 分。冻结课件有自定义删除器与失败零清理，但没说明函数指针删除器的构造约束。[自定义删除器：把C资源接入RAII](index.html#ch17-05) |
| 函数形参是只读 span，直接传 vector 或推导 span 能调用吗 | 模板与泛型 | A 不能从 vector 推导 span 的 T，B 得 span<int> 而非 span<const T>，也不能靠转换救推导。first<int>(v) 或 first(std::span<const int>{v}) 均得 7。 | 0 分。冻结课件讲了推导与隐式转换的先后，但未讲这个参数类型与元素限定的匹配边界。 冻结课件未说明动态只读 span 的范围构造可隐式用于此调用。 |
| 显示被限制在区间内的数值，该保存 clamp 的引用吗 | 标准库 | -5 选中临时下界而悬空，0 与下界相等仍选存活的 reading。按值保存两种都安全，上界小于下界先拒绝。 | 0 分。冻结课件无 clamp 的精确返回与边界契约。[直接绑定和传回引用：临时对象何时销毁？](index.html#ch09-14) |
| 同一个页大小能声明数组，传给另一个源文件却为何缺定义 | 工程实践 | A 可用常量值编译且单用 A 不缺符号。B 绑定引用需要静态对象定义，通常两单元编译成功但链接失败。类外补 const int Page::limit; 或用 inline static constexpr 成员。 | 0 分。冻结课件讲外部常量不能倒补编译期值，未讲类内常量读取与取对象身份的区别。 冻结课件讲 inline 变量同头跨单元，但欠非 inline 静态常量类外定义规则。 |
| 连续启两个 async，把返回值丢掉后还能重叠吗 | 并发 | 临时 future 在第一条完整表达式结束释放最后一份状态并等待扫描 A，B 才能启动。先保存两个 future 再 get；是否实际重叠由调度决定。 | 1 分。[丢弃 async 的 future，为什么两个任务会串行？](index.html#ch34-09) |
| 对同一张票等待两次，计数会留在票里吗 | 协程 | 按值时两个等待分别复制 poll，得到 1 1 0。改成 Poll& 后使用成员本身，得到 1 2 2。 | 0 分。冻结课件提到选择实际等待器，却没说明此转换返回值和引用的状态差异。[co_await 表达式怎么得到一个值？](index.html#ch37-12) |
| 调用者已经保管原字符串，返回 string_view 的引用为何仍报错 | C++26 | 隐式从 string 构造的临时 string_view 绑定到返回引用，C++26 不合式。按值返回 string_view，保留对调用方存活字符的借用。 | 1 分。[C++26 拒绝在 return 中把返回引用绑定到临时量](index.html#ch38-11) · [怎样拒绝临时对象调用借用成员接口？](index.html#ch19-26) · [string_view：只读借用文本](index.html#ch22-02) |
| 批量插入前该预留元素数还是桶数，旧迭代器何时取 | 标准库 | 先设置最大负载因子、再 reserve(m.size()+2)、再取 held。reserve(2) 不表示再增两项，可能重哈希；成功预留后两项不超过实际负载容量。 | 0 分。冻结课件未说明插入保持迭代器的精确条件。[unordered_map：换了桶，旧元素指针还能用吗？](index.html#ch25-15) |
| 共享异步结果已就绪，把最后一份 future 移进去还能借用字符串吗 | 并发 | A 复制参数，调用端仍保活结果。B 移走最后一份所有权，参数销毁后 name 悬空。改返回 std::string，调用者接收独立字符串。 | 0 分。冻结课件讲了复制共享与普通 future::share 失效，未明确 shared_future 移动与最终释放契约。[promise、future 与 shared_future：交付和观察](index.html#ch35-08) |

本轮替换 0 道题；原题与替换原因保留。

### 第 36 轮 · 3/10

| 题目 | 主考域 | 独立解答 | 冻结课件依据及缺口 |
|---|---|---|---|
| 一条编号无效后，余下编号还会被处理吗 | 语言基础 | 顺序为 4、-1。把 try/catch 放到循环体内，每次处理一个编号，处理器正常结束后下一轮继续，变为 4、-1、9。 | 1 分。[throw 与 catch：异常如何越过调用边界](index.html#ch13-07) · [构造失败：调用者什么时候拿不到对象？](index.html#ch12-08) · [范围 for：逐个访问元素](index.html#ch05-10) |
| 会话通过校验前，谁负责释放已经建好的对象 | 对象与资源 | 没有释放。new 后先生成 unique_ptr 所有者（或 make_unique），借用它校验，成功返回所有者。抛出时自动清理。 | 1 分。[异常展开：已构造的所有者仍会释放](index.html#ch13-08) · [unique_ptr：一个明确的所有者](index.html#ch13-03) |
| 重试策略放在附加字段后，编译器还能推导字段类型吗 | 模板与泛型 | a 为 0,false；b 无法推导，c 显式指定包的两个类型后为 2,true。把 Retry 及其默认值放在形参列表首位，使包在末尾，传 Retry{true},42,5 可恢复自动推导。 | 0 分。冻结课件讲过末尾包与一般非推导，未讲非尾部函数形参包规则。 冻结课件的空包示例没有这个推导边界。[参数包与折叠表达式](index.html#ch18-08) |
| 第一项数字超界后，逗号和输出值各留在哪里 | 标准库 | ec 为 result_out_of_range，ptr 在逗号处，value 仍为 7。确认 ptr 未到 end 且 *ptr 为逗号，再从 ptr+1 解析次项并独立检查。 | 0 分。冻结课件分别展示范围错误和成功解析前缀，未说明越界时 ptr 的位置。[from_chars：完整消费、范围错误与提交](index.html#ch23-13) |
| 库已经返回重试状态，客户端为何无法写重试分支 | 工程实践 | 可以接收，固定底层类型的不透明枚举声明已给出完整类型；客户端不知道 retry，编译时失败。把完整枚举定义放入公开头并移除实现的重复定义，运行返回 2。 | 0 分。冻结课件讲了底层类型和枚举值，未讲 opaque enum 的完整性。[enum 与 enum class：名字在哪里，值怎样转换？](index.html#ch11-07) · [多文件程序：从源文件编译到目标文件链接](index.html#ch32-01) |
| 取消旧扫描后，新扫描带哪一个令牌才能开始 | 并发 | 0、0、1；新线程应使用 fresh。旧令牌关联已停止的旧状态，赋给 source 的默认构造新来源不改旧令牌。 | 0 分。冻结课件未讲替换停止来源的旧令牌语义。[stop_token：停止是协作请求](index.html#ch34-02) · [stop_callback：停止已申请，注册时会发生什么？](index.html#ch35-02) |
| 同一种启动错误发生在两个位置，谁能捕获它 | 协程 | 首次 0 0 1，initial_suspend 抛出直接到调用端，体未执行；再次 1 1 0，体内未捕获 Fault 由 promise 处理，不被调用端 catch。 | 0 分。冻结课件说明协程体与帧初始化不同，未讲初始等待 await_resume 的准确分界。[协程体抛出的异常，调用者怎样收到？](index.html#ch37-20) |
| 清除错误句柄前，怎样留下可用于重试的额度 | C++26 | detail 借用异常 Overflow 的 LimitError 基类部分，needed 为 6；other 为空。清空最后一份 ticket 后不能借助 detail 读对象，先检查匹配并按值复制 needed。工作草案为 optional<const E&>，GCC 16.2 实跑旧指针分支。 | 0 分。冻结课件只有保存和重新抛出 exception_ptr，没有当前转换接口及匹配规则。 冻结课件未把异常对象的持有者与观察引用的寿命分别说明。 |
| 构造函数记录了错误，客户端对象还建得起来吗 | 对象与资源 | 0 1 1。进入构造函数处理器前已销毁 lease，处理器到末尾重新抛出。把恢复放进为 limit 求值的辅助函数或 lambda，使它捕获并正常返回 8。 | 0 分。冻结课件未讲这一特殊处理器及其时序、重新抛出。[构造顺序：先基类，再按声明顺序构造成员](index.html#ch15-11) |
| 解码失败前先取槽位，为什么留下了一条零值记录 | 标准库 | A 只剩 3:8，B 留下 3:8 和 4:0，C 只剩 3:8；成功重试 C 得 3:8 和 4:15。 | 1 分。[参数之间的逗号也保证从左到右吗？](index.html#ch06-12) · [throw 与 catch：异常如何越过调用边界](index.html#ch13-07) · [map：同一个键写入两次，旧值会被覆盖吗？](index.html#ch25-10) · [花括号初始化与窄化检查](index.html#ch03-02) |

本轮替换 1 道题；原题与替换原因保留。

### 第 37 轮 · 4/10

| 题目 | 主考域 | 独立解答 | 冻结课件依据及缺口 |
|---|---|---|---|
| 整数除法挡住零以后，哪组输入仍不能算 | 语言基础 | 0 除数返回空；INT_MIN 除以 -1 商无法用 int 表示，原代码会发生 UB；-7 / 3 得 -2。计算前合并检查两种失败条件。 | 1 分。[整数除法与浮点除法](index.html#ch04-10) · [整数除法：不能计算时，怎样返回“没有结果”？](index.html#ch28-07) |
| 会话指针没变，reset 还会关闭当前会话吗 | 对象与资源 | reset 仍删除旧对象，保留的同一地址变为悬垂，之后还可能重复释放。若 incoming 等于 current.get()，直接跳过；其余用 reset 接管或清空。 | 1 分。[get、release 与 reset：借用、交付和替换](index.html#ch17-07) · [unique_ptr 移动赋值时，谁清理目标原有资源？](index.html#ch17-06) |
| 数组长度明明是 0 或 3，模板为什么推导不出它 | 模板与泛型 | A、B 推导失败，因为 array 实参的长度参数是 size_t 而形参声明 int。C 显式指定 3 后匹配，最小改法改 N 声明为 std::size_t。 | 0 分。冻结课件给出 size_t 长度示例，但未讲这种非类型模板实参的推导精确类型约束。[函数模板：同一操作用于不同类型](index.html#ch18-01) · [默认模板实参与非类型参数：默认值也成为类型身份](index.html#ch21-02) |
| 编号没找到时，两个 erase 重载分别允许什么 | 标准库 | 找到 4，A 删除首项，得 7、4；找不到 9 时 A 不满足前置条件。B 两次均为空区间，不删。检查 pos!=end 才调用单位置 erase。 | 1 分。[算法返回位置：何时才能解引用？](index.html#ch26-11) · [remove：删掉所有零，为什么 size 仍是五？](index.html#ch26-15) |
| 页上限的名字和类型一致，链接器为什么仍找不到 | 工程实践 | 两个源分别编译通过，链接缺外部 max_batch。实现应包含 limits.hpp 后再定义同名 const int，或给该定义加 extern。 | 0 分。冻结课件在跨文件例中讲 extern、匿名命名空间和 inline 变量，但未说明普通命名空间 const 的默认链接和此前声明影响。[extern 声明和变量定义各负责什么？](index.html#ch07-06) · [同名辅助实体，怎样限制在本文件内？](index.html#ch07-07) |
| 已完成和已取消分别上报，哪次倒计数可能越界 | 并发 | 0、0、0 合法并就绪；3、2、1 合法，到零；3、2、2 第二次超过剩余 1，原实现违规。两次更新前检查 finished<=total 且 cancelled 等于 total-finished，避免有符号和溢出。 | 0 分。冻结课件展示到零就绪和分阶段屏障，但未完整说明 latch 的计数边界。[latch 与 barrier：一次完成和重复阶段](index.html#ch35-19) |
| 同步恢复协程后，await_suspend 还能读票号吗 | 协程 | 不能读 id。先把 id 复制为 await_suspend 局部整数，再 resume，最后只打印副本。顺序为 destroy ticket、continue、record 7。 | 0 分。冻结课件讲到调用 hook 前暂停及之后恢复，但没有同步立即恢复的关键路径。[直接绑定和传回引用：临时对象何时销毁？](index.html#ch09-14) · [co_await 表达式怎么得到一个值？](index.html#ch37-12) |
| 亮度应该饱和到 255，为什么结果会绕回低值 | C++26 | a 为 4；默认按 int 饱和后再转 8 位。第二组在进函数前把 260 转成 4，b 为 14。先 saturating_cast<uint8_t>(increment)，再以同一类型饱和相加。 | 0 分。冻结课件讲饱和加法，未讲该饱和转换及组合。[整数加法越界时，报告失败还是取上限？](index.html#ch41-49) · [函数模板：同一操作用于不同类型](index.html#ch18-01) · [混合符号比较与 std::cmp_less](index.html#ch04-09) |
| 失败读数一起排序时，怎样保留原顺序并选出有效首项 | 标准库 | 混合 NaN 和任意有限数时，直接小于比较无法保证严格弱序。先判 isnan，有限排在失败之前；都有限比较分数，都失败返回 false。stable_sort 保留等价到达顺序，非空且首项非 NaN 才返回编号。 | 0 分。冻结课件分别讲 NaN 和严格弱序，未解释比较器诱导等价必须传递的这项必要条件。[排序以后，同组记录还能保留原来先后吗？](index.html#ch26-17) · [把约定放进接口：类型帮助但不包办安全](index.html#ch32-29) |
| 访问字段时加哪一对括号，才能改原记录又能保存临时值 | 语言基础 | 前者返回值不能赋值，改 return (reading.value);。后者先返回左值引用，调用后源临时 Reading 销毁使 archived 悬垂，改 return reading.value;，直接接收独立的 int 结果并延寿。 | 1 分。[decltype 的成员名特例：const 对象的成员为何能推导出 int？](index.html#ch19-20) · [decltype 与 decltype(auto)：括号决定引用保留](index.html#ch19-04) · [值类别：具名的右值引用表达式仍是左值](index.html#ch19-01) · [直接绑定和传回引用：临时对象何时销毁？](index.html#ch09-14) |

本轮替换 0 道题；原题与替换原因保留。

### 第 38 轮 · 4/10

| 题目 | 主考域 | 独立解答 | 冻结课件依据及缺口 |
|---|---|---|---|
| 写入槽位时，右侧递增会改变本次用到的下标吗 | 语言基础 | next 为 1，右侧先做前置递增，左侧下标为 1，slots 得 10、1、30。先保存 old=next，再 ++next 并将 next 写进 slots[old]。 | 1 分。[参数之间的逗号也保证从左到右吗？](index.html#ch06-12) · [前置与后置增量的结果](index.html#ch04-12) |
| 交换两份可选配置后，旧引用还指向有效对象吗 | 对象与资源 | ① active 空，backup east，old 已悬垂；② active east，backup west，watch 引用原 active 中仍存活的 string，读 east。 | 0 分。冻结课件未讲 optional::swap 的两条路径和原引用寿命。 |
| 泛型编辑器清空槽位时，实际调用的是哪一个 reset | 模板与泛型 | 裸 reset 在定义处普通查找找到全局函数，得 7 1；this->reset 使名称依赖模板，实例化后通过基类调用，得 0 0。 | 1 分。[依赖基类查找：为什么需要 this->？](index.html#ch21-20) |
| 双端队列尾部加单后，首项还能通过哪种方式修改 | 标准库 | first += 10 有效，首项变 21；旧 cursor 失效，不执行解引用。push_back 完成后重新取 begin。 | 1 分。[deque：两端增长后，原元素和下标怎样变化？](index.html#ch25-04) |
| 模块已经导出了取号接口，现有实现能供客户端调用吗 | 工程实践 | 两个定义归属实体不同，常见构建在链接时找不到模块的 take。实现首行写 module inbox; 后定义对应接口，隐式获得主接口。两次输出 1 2。 | 0 分。冻结课件展示正确附着与遗漏目标文件两种情况，未说明链接已含全局定义却不匹配的原因。[接口与实现单元：导入成功为何仍可能链接失败？](index.html#ch33-04) · [名字只在函数内可见，值能留到下一次调用吗？](index.html#ch07-02) |
| 工作线程登记了结果，为什么退出放行前仍不能领取 | 并发 | state 为 timeout，放行线程退出后 value 为 7。把 get 提前会导致主线程等就绪、工作线程等主线程放行，双方不能推进。 | 0 分。冻结课件讲 set_value 和状态就绪，未讲线程退出才交付的接口。[latch 与 barrier：一次完成和重复阶段](index.html#ch35-19) · [promise、future 与 shared_future：交付和观察](index.html#ch35-08) |
| 把控制交给子协程后，父协程会自动接着执行吗 | 协程 | ① 为 AB，child done 为真、parent 为假。恢复 parent 才执行 await_resume 并追加 C。 | 1 分。[await_suspend 返回句柄：恢复的是哪个协程？](index.html#ch37-13) · [函数体跑完以后，帧还能留下吗？](index.html#ch37-04) |
| 间接值搬走后，原包装器与原地址分别还能用吗 | C++26 | ① active 无值，不解引用；saved 和 queued 读 sent，snapshot 读 ready。② 复制赋值使 active 独立保存 ready。 | 0 分。冻结课件只提 valueless_after_move，未讲对象地址转移、访问条件和重建。[indirect：动态对象的值语义](index.html#ch41-26) |
| 短期内存池的向量移给长期队列后，旧元素地址还能缓存吗 | 标准库 | dst 保持 long_pool，首项 42。不同资源时不能把 src 地址当 dst 地址；short_pool 已销毁，remembered 不可解引用。赋值完成后从存活 dst 取指针。 | 0 分。冻结课件讲 pmr 资源寿命，未讲不同资源容器间移动赋值的精确前提和语义。[pmr：vector 怎样使用一块现成缓冲区？](index.html#ch25-24) |
| 内层清单出作用域后，预先留存的两个读法还有效吗 | 语言基础 | ① 合法读 9，最初 backing array 仍随原声明的作用域存活。② 不能访问已离域的 batch 数组。要在其存活时把元素复制到独立 vector。 | 0 分。冻结课件讲复制句柄不再次延长，未明确直接列表初始化本身的延寿周期。[auto 与花括号：单元素直接列表和复制列表不同](index.html#ch19-03) |

本轮替换 1 道题；原题与替换原因保留。

### 第 39 轮 · 4/10

| 题目 | 主考域 | 独立解答 | 冻结课件依据及缺口 |
|---|---|---|---|
| 加载四条待办后，角标为什么只增加一条 | 语言基础 | 输出11。整个右侧比较先产生true，再使auto count成为bool，加法用1。改成 if (auto count = read_count(); count > 0) 后输出14，仍只读一次且count只在选择语句中可见。 | 1 分。[auto 推导类型，不是动态类型](index.html#ch03-04) · [范围比较：为什么不能把两个小于号连写？](index.html#ch04-15) · [bool 转换看零值，不看正负](index.html#ch02-01) · [if 与 switch 的初始化语句](index.html#ch05-07) |
| 把编辑票交给保存步骤，两份对象各会登记几次释放 | 对象与资源 | 原输出1 1、1、2。默认移动复制编号和引用的绑定，两个票都记录释放。手写 EditTicket(EditTicket&& other) noexcept : registry(other.registry), id(std::exchange(other.id, -1)) {} 后输出0 1、1、1。 | 0 分。课件讲逐成员移动与数组元素按值处理，未明确默认化移动的标量成员源值保持原样。[Rule of Five：深复制与安全移动维护唯一所有权](index.html#ch17-02) |
| 状态当前在线，离线分支为什么也会让访问器报错 | 模板与泛型 | 原代码对Offline实例化时找不到value。访问器改成 [](auto& current) { if constexpr (requires { ++current.value; }) { ++current.value; return true; } else { return false; } }，输出1 4、0。 | 1 分。[variant：一个结果怎样在整数与文本之间切换？](index.html#ch28-14) · [visit：当前只含 int，为什么还检查 double 分支的返回？](index.html#ch28-17) · [if constexpr：按类型选择实现](index.html#ch20-04) |
| 两条待展示提醒同分，哪条会先标成已显示 | 标准库 | 满足规则。按priority比较，首个最高项为编号11，空范围返回end，输出11、0。 | 0 分。旧课讲过投影、排序稳定与其他算法的空范围结果，未给 ranges::max_element 的精确返回契约。 |
| 恢复代码进了静态库，为什么应用仍显示默认状态 | 工程实践 | 题定的 Apple 构建中归档路径输出0，直接链接输出7。main 调用单独归档成员内有外部链接的 restore()，并在其中赋值，在读取前执行，得到7。 | 0 分。冻结课程介绍分源编译和目标文件链接，未教静态归档的按需抽取。[多文件程序：从源文件编译到目标文件链接](index.html#ch32-01) |
| 两个频道共用通知，发布零号状态会唤醒正确的读取者吗 | 并发 | 不保证。notify_one 可选1号，1号锁内见false后继续等；不能依赖虚假唤醒。换 notify_all 后两者都重新竞争锁并检查，各按自己的谓词决定，0号可以返回。 | 0 分。冻结课程解释谓词重查和通知先后，未说明使用同一条件变量的不同谓词与 notify_one 的选择。[条件变量：等待状态满足](index.html#ch34-04) |
| 刷新协程返回的是任务，读数会在返回前更新吗 | 协程 | 原输出2 3。改初始不挂起后进入函数体，返回Task时count已为3，句柄停在最终暂停点而advance不重复恢复，输出3 3。 | 1 分。[能先拿到任务，稍后才执行函数体吗？](index.html#ch37-05) · [函数体跑完以后，帧还能留下吗？](index.html#ch37-04) |
| 可选引用有备用值，给取出的值加一会改哪份状态 | C++26 | 原打印10 3 11 4。value_or 对引用特化也返回 int 值。两次分别写 ++(selected ? *selected : fallback)，reset前改live、后改fallback，打印11 4。 | 0 分。课件说明可选引用的解引用与改绑，但未明确该特化的 value_or 返回值。[条件运算符：只求值一个候选表达式](index.html#ch19-07) |
| 输入缓冲还活着，字典中原先的标签还能查到吗 | 标准库 | 改字符前 low 小于 mid，之后 zow 大于 mid，树的键比较不变量失效，两次查询均无标准保证。改为 std::map<std::string,int,std::less<>>，键保存原字符，原标签查到7，zow查不到，输出7、1。 | 0 分。课件讲有序键通过迭代器只读以及 string_view 生命周期，未说明键底层可修改数据使比较关系改变的边界。[透明比较器：map 能直接接收 string_view 查询吗？](index.html#ch25-11) |
| 只读状态句柄能不能留住刷新前的版本 | 对象与资源 | 输出4 busy。只读共享句柄仍指向同一个对象。改成 auto pinned = std::make_shared<const DisplayState>(*live); 创建独立的值副本，刷新后仍输出3 ready。 | 1 分。[Base 析构非虚，shared_ptr<Base> 为什么仍销毁 Derived？](index.html#ch17-12) · [as_const：只读引用为什么能读到原变量的新值？](index.html#ch19-05) · [shared_ptr 的三个并发层次](index.html#ch36-14) · [Rule of Zero：让资源成员管理自己](index.html#ch14-03) |

本轮替换 1 道题；原题与替换原因保留。

### 第 40 轮 · 6/10

| 题目 | 主考域 | 独立解答 | 冻结课件依据及缺口 |
|---|---|---|---|
| 编译期默认配置少写一对花括号，哪个字段过不了检查 | 语言基础 | constexpr 使 Limits 对象为 const。没有初始化器时要求 const 默认初始化合法，未给默认成员初值的 retries 不满足。改 constexpr Limits limits{};，空聚合初始化使 retries 为0，batch 使用默认3，输出0 3。 | 0 分。冻结版分别讲 const/constexpr 和空聚合初始化，未讲 const 类类型对象在没有初始化器时对成员的额外要求。[const 与 constexpr：不可改与可常量求值](index.html#ch03-05) · [指定初始化：直接写出成员名](index.html#ch11-02) · [初始化形式与 most vexing parse：声明先按语法解释](index.html#ch16-05) |
| 临时转交对象释放后，登记的弱引用为何锁不住仍在使用的资源 | 对象与资源 | 原两行为 true、false 17。带空删除器的裸指针构造建了新控制块，pass 是它唯一的强所有者，reset 后原整数继续由 owner 保活但 watch 所属组已失效。改 auto pass = owner; 后为 true、true 17。 | 1 分。[dynamic_pointer_cast：失败后来源还有共享所有权吗？](index.html#ch17-13) · [shared_ptr：多个所有者共享生命周期](index.html#ch13-05) · [weak_ptr：观察共享对象，但不延长生命](index.html#ch13-06) · [owner_hash 与 owner_equal：别名指针按哪一组去重？](index.html#ch41-17) |
| 把已知记录改成泛型参数后，成员调用里的尖括号为何报错 | 模板与泛型 | 改为 return row.template as<long>();，让依赖对象上的 as<long> 按成员模板解析，实例化时找到 Record::as，输出7。 | 1 分。[typename 与 template：告诉解析器依赖名字的用途](index.html#ch21-04) |
| 取消一个时段的一位预约，为什么同一时段被清空 | 标准库 | 原输出2 10:C。用 equal_range(9) 在其半开区间内找 second 等于 B 的迭代器，只在找到时 erase(it) 后停止，计数1，输出1 9:A 10:C。 | 1 分。[set：重复插入一个键，会增加数量吗？](index.html#ch25-08) · [map：同一个键写入两次，旧值会被覆盖吗？](index.html#ch25-10) |
| 库已按 C++20 编译，客户端为何仍认不出公开头文件里的 span | 工程实践 | 改 target_compile_features(core PUBLIC cxx_std_20)。PRIVATE 原本只让 core 用 C++20，app 仍由全局默认使用 C++17。PUBLIC 将对语言模式的要求发布给链接消费方，两者在题定工具链上均按 C++20 编译，输出6。 | 0 分。冻结课件包含分源编译、链接与编译选项，但未讲 CMake 目标用法要求传递。 |
| 报表任务改用 jthread 后，为什么从摘要入口切换到完整导出 | 并发 | jthread 构造优先尝试为可调用对象提供自己的 stop_token，因此选择记录5的重载。改为 std::jthread worker{[&rows] { ExportReport{rows}(); }};，包一层只接受零个实参的 lambda，输出2。join 后读取没数据竞争。 | 0 分。冻结课程说明 jthread 自有停止状态和无令牌任务可运行，未讲两种调用形式都有效时的优先顺序。[thread 与 jthread：等待、析构与合作停止](index.html#ch35-01) |
| 读取协程计数前，哪个挂起配置让结果已随帧销毁 | 协程 | 从原 resume 返回时，最终等待未暂停，帧已结束。随后的 done、promise 和析构 destroy 都不能使用这个句柄。把 final_suspend 改为 std::suspend_always，输出 true 11 1、0。 | 1 分。[函数体跑完以后，帧还能留下吗？](index.html#ch37-04) · [co_return 42 怎样把完成结果交给调用者？](index.html#ch37-18) |
| 当前只有缓存结果，成员 visit 为何仍拒绝两种返回类型 | C++26 | 当前活动类型改变不了编译期的备选检查。改为 result.visit<long>(read_remaining) 两处，通过后输出7 2。 | 0 分。冻结版只教授非成员 std::visit 及显式 R，未讲题目指定的 C++26 成员重载。[visit：当前只含 int，为什么还检查 double 分支的返回？](index.html#ch28-17) |
| 把两批有序任务归并回同一向量，预留容量能修复覆盖吗 | 标准库 | std::merge 要求输出不覆盖输入，reserve 只改容量仍使用重叠区间。用 std::inplace_merge(jobs.begin(), mid, jobs.end(), less_level)，也可单步改为 std::stable_sort(jobs.begin(), jobs.end(), less_level) 满足题面同容器和同级顺序。两者结果为1A 1C 2D 3B。 | 1 分。[merge：两个有序输入怎样合成有序结果？](index.html#ch26-18) · [排序以后，同组记录还能保留原来先后吗？](index.html#ch26-17) |
| 派生报告指针可以转换，为什么克隆的返回类型仍被拒绝 | 对象与资源 | 协变限于符合要求的类指针或引用，两个不同的 unique_ptr 特化不能用作协变覆盖。把派生签名改成 std::unique_ptr<Report> clone() const override，返回仍构造 Counter 副本并移动转为基类所有者，输出5 4。 | 1 分。[虚函数的协变返回：调用表达式使用哪个返回类型？](index.html#ch15-13) · [unique_ptr 转换：标量可转移，数组为何不协变？](index.html#ch17-04) |

本轮替换 3 道题；原题与替换原因保留。

### 第 41 轮 · 5/10

| 题目 | 主考域 | 独立解答 | 冻结课件依据及缺口 |
|---|---|---|---|
| 同一条记录改过以后，两个读取回调各读到什么 | 语言基础 | live() 为9，saved() 为4。this捕获读取仍然存活的row；捕获 *this 保存对象副本，适合保留生成时计数。 | 1 分。[this 捕获：指针借用与对象快照的寿命不同](index.html#ch19-18) |
| 右值批次已经交给 take，为什么返回成员仍要求拷贝 | 对象与资源 | take 的原写法尝试复制 unique_ptr 而编译失败。改 return std::move(count); 后交付整数7且原字段为空。load 中的 count 是满足隐式移动资格的局部对象，可保留具名返回。 | 0 分。课件分别讨论&&入口和局部返回后备移动，尚未明确成员返回不具备相同隐式移动资格。[返回值：C++17 必选消除与可选 NRVO](index.html#ch16-12) · [转移 unique_ptr 的所有权](index.html#ch13-04) |
| 计数能读成整数，为什么精确类型约束仍然拒绝 | 模板与泛型 | read 因约束不满足被排除。r.count() 的类型信息为 int&。用 { r.count() } -> std::same_as<int&>; 保留引用并允许 ++r.count()。 | 1 分。[requires 表达式：四类要求分别检查什么](index.html#ch21-13) |
| 扫描字段时，两个冒号为何会在第一个冒号处命中 | 标准库 | pos 为4。find_first_of 找候选字符集合的任一项，两个冒号只形成同一个候选字符。改用 find("::") 得9，先检查 npos，再 substr(pos+2) 取得 42。 | 0 分。冻结课程讲 find 子串及其结果，未讲 find_first_of 的候选字符语义。[string：查找、截取与替换](index.html#ch23-01) |
| 链接时找到了报表库，启动时为什么还要给运行路径 | 工程实践 | 链接成功；原可执行文件在默认环境启动时 dyld 无法解析 @rpath/libreport.dylib。在第二条命令加 -Wl,-rpath,@executable_path/lib，加载路径相对于可执行文件，换当前目录仍可运行并输出42。 | 0 分。已有课程讲静态目标和库链接，未讲 dylib 安装名及进程启动时搜索。 |
| 两个工作线程写不同的完成标志，按位容器能保证安全吗 | 并发 | 标准对 vector<bool> 不保证不同元素的并发写入安全。可用定长 std::array<unsigned char,2> 或预先定长的 std::vector<unsigned char>；两个线程写各自元素，不改容器结构，主线程 join 后读取。 | 1 分。[vector<bool>：为什么 auto 取出的“副本”还能改原位？](index.html#ch25-21) · [latch 与 barrier：一次完成和重复阶段](index.html#ch35-19) · [thread 与 jthread：等待、析构与合作停止](index.html#ch35-01) |
| 读完记录停在等待点时，协程是否仍持有锁 | 协程 | 初次 step 返回时守卫仍存活并持锁，result 为0。此时销毁帧，守卫析构释放锁，不执行后续写入，result仍为0。把快照变量放外层，内层创建守卫并赋值快照，离开内层后再挂起，第二次恢复交付7。 | 1 分。[停在 co_await 时销毁，局部对象会怎样？](index.html#ch37-11) · [mutex 与 lock_guard：保护共享修改](index.html#ch34-03) |
| 过滤结果已经算过一次，缓存应该放在筛选前还是后 | C++26 | 放在 transform 与 filter 之间。同一底层位置的谓词与首次读取共享缓存字符串；推进底层迭代器清空已缓存值，不能继续使用缓存引用。跨步保存需复制到独立 string。 | 0 分。冻结课件含普通变换、筛选与其位置缓存，尚无 cache_latest 的值缓存契约。 |
| 解码已经失败，为什么限额加载仍然发生 | 标准库 | result 持有原 malformed 错误，reads 为1。初始化捕获先运行 load_limit；and_then 不调用闭包体。改为捕获 &reads，在回调体中调用 load_limit(reads)；解码失败时 reads 为0，成功时 result 持有20且只加载一次。 | 1 分。[lambda 初始化捕获与 mutable：闭包也有自己的状态](index.html#ch19-17) · [and_then：前一步失败时，倍增函数真的没调用吗？](index.html#ch28-11) |
| 后置校验返回失败时，为什么回滚守卫没有恢复记录 | 对象与资源 | 原模式依次留下20、20、10。false不会增加正在传播的异常计数，守卫没有恢复。守卫默认在析构回滚，只有校验返回true后调用 commit() 才停用。新结果依次20、10、10。 | 0 分。冻结课件没有解释 uncaught_exceptions 或用异常计数判定回滚的盲区。 已有候选副本的强保证，未讲需要先改原对象时用默认回滚守卫等显式提交。[异常展开：已构造的所有者仍会释放](index.html#ch13-08) |

本轮替换 1 道题；原题与替换原因保留。

### 第 42 轮 · 6/10

| 题目 | 主考域 | 独立解答 | 冻结课件依据及缺口 |
|---|---|---|---|
| 把浮点读数改成正向校验后，哪种无效值会被挡住 | 语言基础 | 否定越界写法接收0.0、1.0和NaN，拒绝-0.1和正无穷。正向闭区间只接收0.0和1.0，符合约定。NaN各有序比较均为假。 | 1 分。[浮点边界：min 为什么是正数，NaN 又该怎样识别？](index.html#ch30-05) · [把失败的 NaN 读数排到末尾且保留先后](index.html#ch30-06) |
| 入队存储分配失败时，已经打开的资源由谁关闭 | 对象与资源 | 裸 new 在调用前已经打开资源，但容器申请空间可在构造其 unique_ptr 元素之前抛出。无其他所有者时泄漏。改成 leases.emplace_back(std::make_unique<Lease>());，在调用前取得所有权，异常时该临时所有者会释放资源。 | 1 分。[map：同一个键写入两次，旧值会被覆盖吗？](index.html#ch25-10) · [异常展开：已构造的所有者仍会释放](index.html#ch13-08) · [vector：连续存储与动态大小](index.html#ch24-01) · [容器销毁元素：unique_ptr 管的对象何时释放？](index.html#ch24-10) |
| 重复调用回调时，约束应该检查哪种值类别 | 模板与泛型 | 改 requires std::invocable<F&, int>。传入左值时 F 为 Counter&，F& 折叠为 Counter&；传临时时 F 为 Counter，F& 仍是 Counter&。两个调用把c累加到5。OneShot&没有合法调用，候选被约束排除。 | 1 分。[值类别：具名的右值引用表达式仍是左值](index.html#ch19-01) · [标准 concepts 的语义边界：表达式成立不等于符合规律](index.html#ch21-18) · [引用折叠：只有两个右值引用才保留 &&](index.html#ch19-09) · [copy_constructible<T&> 为真，能证明对象可复制吗？](index.html#ch21-24) |
| 迁移到 split 视图后，末尾逗号还会产生一个字段吗 | 标准库 | ok,,hold, 的字段长度为2、0、4、0，逗号自身为0、0，空串无子区间。split 已保留末尾空字段，不需手补。 | 0 分。冻结课件未讲 split_view 的空字段和空范围规则。 |
| 配额输入改了，为什么增量构建仍输出旧值 | 工程实践 | 仍可成功并打印5。OUTPUT 把生成文件注册给目标，但命令引用输入路径没有建立该输入的重建依赖。加 DEPENDS "${input}"；修改输入后重新生成头、重编包含它的源，输出8。 | 0 分。冻结版有真实构建及头文件变化的重编说明，未讲 CMake 自定义生成命令的文件依赖。 |
| 持锁校验抛异常后，该怎样让同一线程重试 | 并发 | false时已持有锁并绕过 unlock，不能在同线程再次加这把普通互斥锁。用 std::lock_guard guard(m);，其后校验并在成功时 ++published，删掉手动解锁。抛异常和普通返回均由守卫释放。 | 1 分。[mutex 与 lock_guard：保护共享修改](index.html#ch34-03) |
| 对象被移动后，先前创建的成员协程会读取哪一份状态 | 协程 | result 为0，任务恢复后仍访问最初调用对象 old。移动构造新对象并把 old 置零不会把调用关联迁到 now。让成员包装器普通返回 read_copy(value)，其中自由协程 read_copy(int value) 按值将7保存进帧。 | 0 分。冻结版讲显式引用形参与闭包寿命，尚未讲普通成员协程不把隐式对象复制进帧。[跨暂停的对象寿命：下次恢复时还能读到谁？](index.html#ch37-24) · [协程 lambda 按值捕获：闭包销毁后，生成器还拥有数据吗？](index.html#ch37-28) |
| 升级到 C++26 后，怎样保留原有的六位小数字段 | C++26 | N5050 的 std::to_string(double) 采用默认 format 表示，分别得到 7.25 和 2。若协议需要六位，写 std::format("{:.6f}", rate)，恢复 7.250000 和 2.000000。 | 0 分。冻结课件没有比较两种版本下 to_string 浮点格式。 |
| 加了一层日志包装后，怎样恢复业务调用位置 | 标准库 | where 记在 log_event 内调用 audit 的一行。在 log_event 的位置形参上加默认 std::source_location::current()，再显式 audit(msg, where)，此时从业务调用 log_event 的位置采集。 | 1 分。[source_location：把调用位置带进诊断](index.html#ch32-28) |
| 独占指针向量扩容后，槽位和资源地址还能各用到哪一步 | 对象与资源 | reserve 后 slot 指向旧向量槽位，已失效。lease 指向独立 Lease，unique_ptr 转移拥有时仍可访问。erase 删除唯一所有者后 lease 也失效。只保留按值保存的 id，在当前容器查找相同编号，遇 end 走未找到分支。 | 1 分。[vector：连续存储与动态大小](index.html#ch24-01) · [转移 unique_ptr 的所有权](index.html#ch13-04) · [容器销毁元素：unique_ptr 管的对象何时释放？](index.html#ch24-10) · [ranges::find：没排序的范围也能查到 4 吗？](index.html#ch27-04) · [算法返回位置：何时才能解引用？](index.html#ch26-11) |

本轮替换 0 道题；原题与替换原因保留。

### 第 43 轮 · 5/10

| 题目 | 主考域 | 独立解答 | 冻结课件依据及缺口 |
|---|---|---|---|
| 同一个取号函数为何总是保存编译期编号 | 语言基础 | 原先两个值都是4。if constexpr 要求其条件为常量表达式，is_constant_evaluated() 在该语境中为 true。改为 if consteval { return 4; } else { return 9; }，常量初始化为4，普通自动 int 初始化为9。 | 1 分。[常量求值检测：检查语境，不是检查优化](index.html#ch20-10) · [if consteval：在立即函数上下文中传递参数](index.html#ch20-11) |
| 复制记录后，从副本取回自己的共享句柄会指向谁 | 对象与资源 | A 中构造新 Record、建立新共享组，自身句柄与 saved 共享；old.reset 后 previous 过期。B 中三份强句柄最初共用原对象，重置 old 后 saved/self 仍保活原对象，previous 未过期。 | 0 分。冻结版说明首次创建与构造期弱观察，未明确复制该基类时内部 weak_this 的初始化。[weak_from_this：构造时取得的副本为何一直为空？](index.html#ch17-10) · [shared_ptr：多个所有者共享生命周期](index.html#ch13-05) |
| 把整数先存成局部变量，泛型快照为何拒绝它 | 模板与泛型 | 原约束拒绝 count 和 frozen 两个左值，接受 11 和 true。改为 template<class T> requires (std::integral<std::remove_cvref_t<T>> && !std::same_as<std::remove_cvref_t<T>, bool>)，保留 T&& 和 auto，接收两个左值与11，拒绝true。 | 1 分。[copy_constructible<T&> 为真，能证明对象可复制吗？](index.html#ch21-24) · [concept：直接约束模板参数](index.html#ch20-01) · [阶段练习：受约束的整数统计](index.html#ch21-19) |
| 两字节数字字段刚好写满时怎样确认保存成功 | 标准库 | 17 成功写两字符，无尾零，ptr等于buf+2，ec空，按长度2复制。170容量不足也是ptr等于buf+2，ec为value_too_large，不能使用失败缓冲。 | 0 分。冻结版说明失败的错误码及缓冲不能使用，但只写 ptr 非空，没有说明失败必返回 last。[to_chars：写入了几个字符，缓冲区够不够？](index.html#ch23-21) · [字符转换结果：if(result) 能判断成功吗？](index.html#ch41-06) |
| 两份保存逻辑分别能编译，合并构建为何报告重定义 | 工程实践 | 普通分源的两个匿名命名空间各属于自己的翻译单元。Unity 同一生成单元中两个定义冲突，编译失败。给其中一个源设 SKIP_UNITY_BUILD_INCLUSION ON 保持单独编译，另一个留在 Unity 中，最终输出7 9。 | 0 分。已有课讲各个翻译单元独立的内部实体，没有讲同一个翻译单元多处同作用域匿名命名空间合并。 课程没有介绍 CMake Unity 构建及该源文件属性。 |
| 已交付两次通知，单槽里的两份结果怎样各读一次 | 并发 | 不保证。许可记录次数，不保存槽位历史；第二次写可能与第一次读竞争。另用空槽信号量初值1。生产者每次先占空槽、写slot、release ready；消费者每次先acquire ready、读slot、release 空槽。两向同步后依次读取7和9。 | 1 分。[counting_semaphore：许可计数与发布](index.html#ch35-17) · [release/acquire：发布普通数据的条件](index.html#ch36-08) |
| 先保存首行的引用，协程交出第二行后它会读到什么 | 协程 | 第二次产出后 held 仍绑定同一个 line，读 second；saved 是独立副本，仍为 first。第三次恢复离开函数体并销毁 line，最终暂停保留帧不保留这局部对象，held 已不可读取。 | 1 分。[停在 co_await 时销毁，局部对象会怎样？](index.html#ch37-11) · [通过引用赋值，会修改原来的整数吗？](index.html#ch09-01) · [Rule of Zero：让资源成员管理自己](index.html#ch14-03) · [函数体跑完以后，帧还能留下吗？](index.html#ch37-04) |
| 恢复未命中时，C++26 怎样判定读出未填写的数量 | C++26 | N5050 下普通的 saved 未初始化时读取产生错误行为。标注后该未初始化值为 indeterminate，读取产生未定义行为。用 int saved{}; 或 return found ? 7 : 0;。 | 1 分。[未初始化读取：区分错误行为与未定义行为](index.html#ch38-08) |
| 怎样保存带引号的名称，并在恢复失败时保留旧值 | 标准库 | 用 out << std::quoted(label) 写入。直接提取不够，裸词也能提取成功。读取前先消费空白，检查 peek() == 双引号；再用 quoted(tmp) 提取，成功后消费尾部空白并确认 EOF，最后才替换 label。格式错误则保留原值。 | 0 分。课件讲 quoted 的输出转义，未讲输入时回退普通提取的行为。[强异常保证：先准备候选，再提交](index.html#ch17-15) · [from_chars：完整消费、范围错误与提交](index.html#ch23-13) |
| 把解析记录入队后，怎样让字段借用跟随各自记录 | 对象与资源 | 默认拷贝把 text 复制成新字符串，却让 field 仍借用原字符；默认移动也不能保证原地址变成目标成员的有效地址。保存偏移3与长度1，访问时从当前记录 text 构造 string_view 并切片。扩容后重新访问当前记录并重取视图。 | 0 分。已有非拥有视图和普通成员复制，未说明内含自借用经过对象移动的边界及怎样随新宿主重新定位。[vector：连续存储与动态大小](index.html#ch24-01) · [string_view：只读借用文本](index.html#ch22-02) |

本轮替换 0 道题；原题与替换原因保留。

### 第 44 轮 · 4/10

| 题目 | 主考域 | 独立解答 | 冻结课件依据及缺口 |
|---|---|---|---|
| 默认策略在访问字段时为何被当成函数 | 语言基础 | local 是返回 Policy 的函数声明，其未命名形参类型为指向无参并返回 RetryCount 的函数的指针。改 Policy local{RetryCount{}};，输出3。 | 0 分。课件讲最令人困惑的解析，没有说明这种函数形参的类型调整。[初始化形式与 most vexing parse：声明先按语法解释](index.html#ch16-05) |
| 构造失败后补写尾注时文字还活着吗 | 对象与资源 | 交换初始化列表无效，成员顺序由类中声明决定。先声明 text 再声明 footer，并按相同顺序初始化。构造函数体抛异常时先析构 footer，此时 text 仍活着，依次输出 closed、failed。 | 1 分。[构造顺序：先基类，再按声明顺序构造成员](index.html#ch15-11) · [构造函数捕获了异常，对象会继续创建吗？](index.html#ch16-15) |
| 无抛回调通过约束后，为什么采样仍可能终止 | 模板与泛型 | 原约束会接收 Unreliable。f() 自身不抛，隐式转int允许却可能抛，异常逃出 noexcept 函数会终止。可声明 void accept_int(int) noexcept;，改用 requires(F& f) { { accept_int(f()) } noexcept; }，检查隐式传参转换和调用的完整表达式。 | 1 分。[requires 表达式：四类要求分别检查什么](index.html#ch21-13) · [noexcept：检测、条件声明与失败封闭](index.html#ch32-30) · [noexcept：接口上的不抛出承诺](index.html#ch13-09) |
| 按第一项删标签时，删除条件会在途中改变吗 | 标准库 | 比较值是对 labels.front() 的引用。压缩时未删除项可能写回第一个槽位，改变后续所用的比较值。先写 const int target = labels.front(); 再 std::erase(labels, target)，留下3、4，返回2。 | 0 分。冻结课讲 remove 前缀压缩和 erase 返回数，未明确比较值按引用及其别名影响。[成员拷贝：对象拥有自己的数据](index.html#ch14-01) · [remove：删掉所有零，为什么 size 仍是五？](index.html#ch26-15) |
| 两份 C++ 对象文件都已生成，为何链接器缺少 iostream 符号 | 工程实践 | 缺的是 C++ 标准库的链接依赖，不是 report 的定义。保持现有 main.o 和 emit.o，改 clang++ main.o emit.o -o report，输出 report。 | 0 分。课程用 clang++ 示范链接，没有讲驱动与标准库的默认选择。[多文件程序：从源文件编译到目标文件链接](index.html#ch32-01) |
| 停止回调重用状态锁时，谁还持有这把锁 | 并发 | 不安全。首次请求会在调用线程同步执行已登记回调，回调企图取得本线程仍持有的普通 mutex。把 request_stop 移到外层锁作用域之后，保留回调自己的锁；调用结束 phase 为2。 | 0 分。冻结版明确迟注册构造时的同步回调和析构注销条件，未讲首次 request_stop 当场执行已注册回调。[mutex 与 lock_guard：保护共享修改](index.html#ch34-03) · [scoped_lock：同时保护复合事务](index.html#ch35-12) |
| 取消尚未触发的任务后，怎样让登记槽安全失效 | 协程 | Job 析构后 pending 是悬空句柄，并不能靠非空检测证明安全。Pause 析构时清空其在 ticket 的登记；fire 把 pending 交换到局部并置空，再仅恢复非空句柄。取消后动作跳过，正常触发使 count 变为1，重复触发跳过。 | 1 分。[移动 Task：空句柄与帧的独占销毁契约](index.html#ch37-09) · [停在 co_await 时销毁，局部对象会怎样？](index.html#ch37-11) · [在 await_suspend 内恢复后，等待器还活着吗？](index.html#ch37-17) · [await_suspend 返回句柄：恢复的是哪个协程？](index.html#ch37-13) |
| 重试计数漏初始化，改成堆对象后错误分类变了吗 | C++26 | 普通自动 retries 未初始化读取产生错误行为，动态分配 new int 的未初始化读取产生未定义行为。分别改 int retries{}; 和 new int{}。没有诊断不改变两者分类。 | 1 分。[未初始化读取：区分错误行为与未定义行为](index.html#ch38-08) |
| 空批次可直接取极值，还是必须先判断是否有数据 | 标准库 | ranges::minmax(readings) 的范围重载要求非空。先检查 empty()，空返回 nullopt，其余才计算；单个0得到0 0。ranges::minmax_element 空时两个迭代器都是 begin 即 end，先检查结果位置不等于 end 再解引用。 | 0 分。已有非范围的初始化列表 minmax，没有讲范围重载的空输入前提。 课件讲过 min_element 的空输入位置，没有讲 minmax_element 的二元返回。 |
| 为了提前分配而数一遍，最终为何收不到流里的记录 | 模板与泛型 | distance 遍历单遍流视图，耗尽底层流；后续遍历拿不到任何元素，结果数量为0。用 if constexpr (std::ranges::sized_range<R>) out.reserve(std::ranges::size(input));，只在可直接查大小时预留。仍保留同一个按元素收集的循环。 | 0 分。冻结版讲单遍输入风险和一般编译期分支，没有讲 sized_range 和 ranges::size 的能力对应。[istream_view：range 一定能重复遍历吗？](index.html#ch27-19) |

本轮替换 1 道题；原题与替换原因保留。

### 第 45 轮 · 3/10

| 题目 | 主考域 | 独立解答 | 冻结课件依据及缺口 |
|---|---|---|---|
| 两种只读引用会跟着库存改动吗 | 语言基础 | live 读9，report 读6。live 直接绑定原 int，report 绑定初始化时转换出来的 long 临时量。要在每次报表调用看到最新值，把 static_cast<long>(stock) 放到每次传参时，再按接口读取。 | 0 分。课件分别讲同型只读引用与对显式临时量的延寿，未讲这里的转换绑定规则。[as_const：只读引用为什么能读到原变量的新值？](index.html#ch19-05) |
| 会话登记完成后再拒绝接入，名额何时归还 | 对象与资源 | used 从0到1，委托构造体抛出后完整 Session 析构，used 回到0，然后进入 catch，仍为0。 | 1 分。[委托构造抛异常：目标构造是否已经返回？](index.html#ch16-14) |
| 只见到记录的声明时，怎样让入口选到兜底路径 | 模板与泛型 | 原草稿先实例化对未完成类不应使用的 trait，不能保证选择兜底。写 requires { sizeof(T); } && std::is_trivially_copyable_v<T>，Packet 得 true，Pending 先因完整性条件失效而选择非约束重载 false。 | 0 分。冻结课件讲需要完整定义的 sizeof 和约束短路，未讲此类型特征的前置条件。[requires-clause 组合：限制候选并按顺序短路](index.html#ch21-16) · [concept：直接约束模板参数](index.html#ch20-01) |
| 生成两个输出文件名后，原输入路径还在吗 | 标准库 | checksum 为 log/report.tar.sha256，preview 和 input 最后都为 log/report.tar.txt。两次 replace_extension 改同一个对象，每次 const auto 保存独立副本。先把 input 分别复制成 checksum、preview，再在对应副本上替换扩展名。 | 0 分。冻结版介绍路径的组件、extension 和拼接，没有讲 replace_extension 的修改与返回语义。[练习：为函数选择返回值或引用](index.html#ch19-08) |
| 取配额函数已经编进动态库，为什么客户端仍链接失败 | 工程实践 | 隐藏可见性令默认符号未导出，库可生成却无法让客户端解析 load_quota。给公开声明加 __attribute__((visibility("default"))) 并让实现包含它，保持隐式隐藏其余符号。用 nm -gU 观察导出并实际链接运行，输出7。 | 0 分。冻结版讲静态归档抽取、模块附着和动态库加载目录，未讲动态库公开符号。 |
| 一次等待经无关通知唤醒后，怎样保留原期限 | 并发 | 每次 wait_for 从该次调用重新计算100毫秒，无效唤醒后循环使预算重新开始。令 deadline=std::chrono::steady_clock::now()+100ms，返回 cv.wait_until(lock,deadline,[&]{return ready;});。谓词在锁内重查，所有等待使用同一截止。 | 1 分。[条件变量：等待状态满足](index.html#ch34-04) |
| 收尾等待器直接登记，完成计数会增加吗 | 协程 | 不接受。final_suspend 的整个 co_await 表达式都必须不潜在抛异常，即使 await_ready() 为 true 会在运行时跳过 await_suspend。给本例的 await_suspend 加 noexcept，单次调用使 completed 增1，随后正常销毁帧。 | 0 分。冻结课程的 final_suspend 示例均标 noexcept，却未讲语言约束覆盖等待器的几个钩子。[co_await 表达式怎么得到一个值？](index.html#ch37-12) |
| 编译期接口收到 void 指针，怎样恢复原字段 | C++26 | C++23 拒绝常量求值从 void* 转回具体对象指针。C++26 对这个非空指针所指对象 int 允许转回 int*，断言5成功。改为 unsigned* 即使不解引用也不符合常量求值的相似类型条件，断言2仍编译失败。 | 0 分。冻结课件讲 placement new 和一般常量求值，未讲 void* 的版本及所指类型条件。 |
| 观察者错过刷新脉冲后，怎样识别中间发生过更新 | 并发 | 不能。两次读取 false 可能错过中间的 true。换原子版本号，发布后 fetch_add(1, relaxed) 再 notify_all。观察者保存 seen，wait(seen, relaxed) 后 load 并更新 seen。只查看至少一次刷新，连续两次可以合并为一次返回。 | 1 分。[atomic wait/notify：变化等待与安全发布](index.html#ch36-11) · [relaxed：独立计数与完成边界](index.html#ch36-04) · [atomic：让单个共享计数原子更新](index.html#ch34-05) |
| 清空批次后，能否归还内存池再沿用同一个向量 | 标准库 | 不能。clear 销毁元素却保留容量，lines 仍持有从 pool 分配的缓冲。保留容量的方式只 clear 并继续填充。每批释放的方式先在内层作用域析构向量，再 pool.release，下一批重新构造向量。 | 0 分。冻结版只提醒 clear 不承诺容量清零，未明确保留容量与仍可重用。[pmr：vector 怎样使用一块现成缓冲区？](index.html#ch25-24) |

本轮替换 0 道题；原题与替换原因保留。

### 第 46 轮 · 5/10

| 题目 | 主考域 | 独立解答 | 冻结课件依据及缺口 |
|---|---|---|---|
| 四项数组参数为什么接收了一项 | 语言基础 | 会输出9。数组形参被调整为 int*，声明中的4不是参数类型的一部分。改 void show(int (&values)[4])，一项不匹配，四项可以绑定。 | 1 分。[数组形参写了方括号，会保留长度吗？](index.html#ch10-05) · [怎样让函数在编译时检查数组长度？](index.html#ch10-06) · [值模板参数：从数组类型推导长度](index.html#ch18-04) |
| 委托构造校验失败后会留下哪些清理日志 | 对象与资源 | 依次是 open close release caught。目标构造已完成，随后委托构造函数体抛出，会调用完整 Record 析构，析构体之后清理 Ticket，再进入外层处理器。不会输出 validated。 | 1 分。[委托构造抛异常：目标构造是否已经返回？](index.html#ch16-14) · [构造顺序：先基类，再按声明顺序构造成员](index.html#ch15-11) |
| 只有一行时，vector 推导结果是行还是行集合 | 模板与泛型 | rows 推导为 std::vector<int>，按 row 复制，size 为3。明确写 std::vector<std::vector<int>> rows{row}; 才建立包含一份行副本的向量，外层1项、内层3项。 | 0 分。冻结版介绍普通CTAD推导和指南，没有讲同类单元素列表的复制候选。 |
| 用 extension 筛选时，备份文件为什么被漏掉 | 标准库 | .env 无扩展名，logs. 得到点，backup.tar.gz 和 .tar.gz 都得到 .gz。直接对文件名检查 size 大于后缀长度并 ends_with(".tar.gz")，C++17 可在确认长度后比较尾段。 | 0 分。冻结版讲双扩展名最后一段，没有覆盖前导点文件与只有末尾点的结果。 |
| 生成配置排在第一个包含目录，程序为何仍打印旧值 | 工程实践 | 实测输出1。双引号形式先搜索包含者 src/main.cpp 所在目录命中 src/config.hpp。改为 #include <config.hpp>，走 -I 的顺序，generated 在前，输出2。 | 0 分。冻结课件讲两类写法用途，未给这个本地目录优先于 -I 的工具链规则。 |
| 两个账户编号匹配到同一个对象，要加几次锁 | 并发 | 传入别名会把同一非递归互斥量交给两次取锁。先判断对象地址是否相同。相同时只用一个 lock_guard 在锁内读取 funds >= n，余额不改。不同则保留两把锁及原业务检查。 | 1 分。[scoped_lock：同时保护复合事务](index.html#ch35-12) · [mutex 与 lock_guard：保护共享修改](index.html#ch34-03) · [数据竞争与逻辑竞争：原子步骤不等于事务](index.html#ch36-03) |
| 已经传入右值，为什么第一处 co_await 只查看余额 | 协程 | first=3，second=3，ticket.units=0。命名的右值引用 arg 是左值，先选 & 重载。std::move(arg) 才选择 && 重载，经 exchange 移交旧额度并置零。两个等待器都已就绪，直接获得保存的值。 | 1 分。[值类别：具名的右值引用表达式仍是左值](index.html#ch19-01) · [成员函数的 & 与 &&：调用对象也有值类别](index.html#ch19-25) · [两次 co_await 使用同一个等待器吗？](index.html#ch37-15) · [co_await 表达式怎么得到一个值？](index.html#ch37-12) |
| 只读 map 的 at 怎样按视图长度查找 | C++26 | N5050 中透明比较器允许从 string_view 调 const map::at，key 的长度为5，返回值为7且类型是 const int&，查 blue 抛 out_of_range。key.data() 丢弃视图长度，底层 C 字符串是 green,blue，本题会找不到。C++23 用透明 find(key)，在 end 分支显式抛，其他情况还回 it->second。 | 0 分。已有透明 find 及普通 at 的介绍，没有 C++26 异构 at 重载规则。[透明比较器：map 能直接接收 string_view 查询吗？](index.html#ch25-11) |
| 切片起点刚好在末尾时，怎样区分合法空结果和坏请求 | 标准库 | (SIZE_MAX,2) 的加法按模得到1，旧判断错误放行。先判断 offset <= data.size()，再判断 length <= data.size()-offset，两者满足才调用 subspan。结果依次为有值空子范围、nullopt、nullopt。 | 0 分。冻结课讲零长度及须检查范围，但未给尾后起点和剩余长度的不等式。[有符号范围与无符号模运算](index.html#ch02-06) |
| 函数返回了重试列表，为什么首项仍不能读取 | 对象与资源 | 两种返回都是 initializer_list 句柄，函数里的列表底层数组不会因把句柄返回而保活。下一条语句已不能读取。把函数返回类型改成 std::vector<int>，保留两处花括号和调用处 auto，调用结果各自拥有一项或三项。 | 1 分。[auto 与花括号：单元素直接列表和复制列表不同](index.html#ch19-03) · [单遍输入：复制流迭代器等于复制输入吗？](index.html#ch26-03) |

本轮替换 0 道题；原题与替换原因保留。

### 第 47 轮 · 3/10

| 题目 | 主考域 | 独立解答 | 冻结课件依据及缺口 |
|---|---|---|---|
| 数量 2 和 9 为何都能通过闭区间检查 | 语言基础 | 原三次均成功，输出1 2、1 6、1 9。前一关系式产生0或1，再与7比都成立。改 3 <= request && request <= 7 后为0 5、1 6、0 6。 | 1 分。[范围比较：为什么不能把两个小于号连写？](index.html#ch04-15) |
| 上传扣掉一份后，下载接口会看到哪份余额 | 对象与资源 | 第一行 4 9，第二行 4 8。单独的 Upload 自己初始化其 Quota；Session 最派生，只建一个共享 Quota 并用9初始化，消费能被读取侧观察。省略时 Quota 不可默认构造，编译失败。 | 1 分。[菱形继承：virtual 基类由最派生类初始化](index.html#ch16-04) |
| 模板里的拒绝断言会在处理整数时触发吗 | 模板与泛型 | 只加整数调用通过，a 为6。加入 double 调用时实例化 units<double>，选择 else，静态断言报 units requires an integral input。 | 0 分。冻结课讲依赖分支的丢弃及静态断言，未讲 CWG 2518 对非依赖假断言的规则。[if constexpr：按类型选择实现](index.html#ch20-04) |
| 按编号改过首条记录后，再查原编号会返回哪里 | 标准库 | 记录变为 (8,5)、(9,5)、(7,4)，next 指向下标2。改为只修改 auto copy 后，原记录保持 (7,2)、(9,5)、(7,4)，第二次命中下标0。 | 1 分。[ranges::find：没排序的范围也能查到 4 吗？](index.html#ch27-04) · [通过引用赋值，会修改原来的整数吗？](index.html#ch09-01) · [Rule of Zero：让资源成员管理自己](index.html#ch14-03) · [struct：把相关字段放在一起](index.html#ch11-01) |
| 目标文件已经生成，最终链接为何还缺少 UBSan 符号 | 工程实践 | 插桩目标文件包含对 UBSan 报告处理例程的未解析引用。改 clang++ -fsanitize=undefined quota.o -o quota，由驱动带相应运行库。安全程序无参输出4，有一个额外参数输出9。 | 0 分。冻结课说明检测器职责与普通标准库链接，未讲 Sanitizer 选项需要经过最终链接。[多文件程序：从源文件编译到目标文件链接](index.html#ch32-01) |
| 最后一个停止源销毁后，两个令牌各报告什么 | 并发 | 输出 1 1、1 0、0 0、1 1。两个令牌都保有原状态；未请求且无源的状态已不能再接收请求，另一个仍报告已请求且 stop_possible 为真。 | 0 分。冻结课讲旧令牌关联仍在，未讲 stop_possible 对已请求和有来源的判断。[stop_callback：停止已申请，注册时会发生什么？](index.html#ch35-02) |
| promise 构造时加的额度会写回调用者吗 | 协程 | 值参数版先 4 4 0，恢复后 4 4 18。引用版先 6 4 0，恢复后 6 4 18。promise 在初始挂起前拿协程参数副本的左值构造，值副本改动只在帧内，引用则写回调用者。 | 0 分。冻结课只讲无参 promise 创建及之后的初始挂起，没有参数化构造规则。[跨暂停的对象寿命：下次恢复时还能读到谁？](index.html#ch37-24) · [co_return 42 怎样把完成结果交给调用者？](index.html#ch37-18) |
| 同一个原地重建函数为何只能在一处用于常量初始化 | C++26 | N5050 下静态断言通过，before 为4、after 为9。运行期替换 saved 后旧名字及 p 均表示新同型对象，打印9 9。常量初始化 bad 时 saved 的存储不在该求值内开始，不能拿来作这次重建。 | 0 分。已有课使用 placement new 的返回值，未讲旧地址和旧名称作为访问路径的语言保证。[常量求值中也能在原地址构造对象](index.html#ch38-13) |
| 编号向前排序时，比较函数一定返回负一吗 | 标准库 | 不保证调用，负值不必恰好等于 -1。改 order < 0。比较仅观察字典序，分支只登记，不改两串，仍为110、910。 | 0 分。冻结课已有字符串等值比较、排序和修改，没有 compare 的准确返回约定。 |
| 把指针参数本身设为 const，能新增只读重载吗 | 语言基础 | a=5、b=9，count=5、archived=9。指向非 const int 的实参优先匹配非 const 所指版本，只读指针不能转到可写所指类型。把第二形参改 int* 后两者同一函数签名，保留两个定义违反重定义。 | 0 分。课程说明指针与所指限定层次，未讲创建函数类型时会丢弃顶层 cv。[先推导 T，再判断指针实参能否转换](index.html#ch21-09) |

本轮替换 0 道题；原题与替换原因保留。

### 第 48 轮 · 4/10

| 题目 | 主考域 | 独立解答 | 冻结课件依据及缺口 |
|---|---|---|---|
| 累计值已到上限，为什么相加后再检查来不及 | 语言基础 | 原 total+delta 在 INT_MAX 加1时已发生有符号溢出。C++26 用 int next{}; if (ckd_add(&next,total,delta)) return false; total=next; return true;，包括 INT_MIN 都先由接口检查。兼容旧标准也可先检查 delta>0 且 total>INT_MAX-delta、或 delta<0 且 total<INT_MIN-delta，再计算。 | 1 分。[有符号范围与无符号模运算](index.html#ch02-06) · [整数加法越界时，报告失败还是取上限？](index.html#ch41-49) · [函数能扣减原库存，同时保证失败不改吗？](index.html#ch09-06) |
| 资源已经移交，工厂里的关闭策略还能用吗 | 对象与资源 | 悬空的是工厂栈上 Close 对象。引用式删除器随所有者移动仍引用原对象，reset 会经失效引用调用。改返回 unique_ptr<int,Close>，把带编号的 Close 按值存入拥有者并与资源一起移动。 | 0 分。冻结版讲自定义删除器和按值移动，但未讲引用删除器及其寿命来源。 |
| 两个 auto 形参为什么放行了小数写入整数 | 模板与泛型 | 改为 template<class T> void copy_limit(T& dst, const T& src) { dst=src; }。int 与 double 为同一个模板参数推导出冲突，普通调用被拒绝；const int 源可绑定 const int& 且仍推导 T=int。 | 1 分。[泛型 lambda 的两个形参如何共享一个类型？](index.html#ch18-07) · [模板推导与显式指定](index.html#ch18-02) · [只读引用参数怎样借用一个字符串？](index.html#ch09-02) |
| 删除缓存入口时，为什么 exists 漏掉了悬空链接 | 标准库 | exists(p) 经 status 查目标，目标不存在时 false，即使链接入口还在。改 is_symlink(symlink_status(p)) 时调用 remove(p)，此操作删除链接入口，不删除有效目标；普通文件跳过。 | 0 分。冻结课有存在性、错误码和普通删除，未讲符号链接的区别。 |
| 静态库单独构建成功，为什么最终程序缺少策略符号 | 工程实践 | 在 quota 目标上加 target_link_libraries(quota PRIVATE policy)。静态库归档准备阶段并不解析 quota 对 read_policy 的引用；最终编 app 时必须带 policy。CMake 会把静态库所需的此项私有链接依赖交给最终消费者，而不需要把 policy 的编译接口当作 quota 的公共要求。 | 0 分。冻结版讲静态归档选取及 PUBLIC 编译特性，未讲静态库的私有链接依赖会传至最终目标。 |
| 后台刷新一直等不到 ready，哪种等待状态需要单独处理 | 并发 | 不会。deferred 状态的计时等待只查询，至首次非定时等待才在等待者线程开始。把创建改为 std::async(std::launch::async,refresh)；不保证立即 ready，但无需 get 才发起。 | 1 分。[deferred：异步接口为何不保证已经开始执行？](index.html#ch34-08) · [任务式并发：怎样避免两个任务共同修改一个总数？](index.html#ch34-10) |
| 任务已经最终挂起，为什么返回的标签仍可能悬空 | 协程 | promise 按值保存的是 string_view，只借用 label。离开协程函数体先析构 label，然后才最终挂起，任务保活帧和 promise，但字符已失效。把返回类型改为 Task<std::string>，让 promise 拥有字符串，并在任务仍活着时读取。 | 1 分。[函数体跑完以后，帧还能留下吗？](index.html#ch37-04) · [string_view：只读借用文本](index.html#ch22-02) · [Rule of Zero：让资源成员管理自己](index.html#ch14-03) |
| 拼接路径的一端换成视图后，怎样同时支持 C++23 与 C++26 | C++26 | C++26 新增 string + string_view，结果为拥有型字符串。两端均为 string_view 时没有此加法重载。跨版本写 std::string path(prefix); path.append(name);，对两种 prefix 类型都可用。 | 0 分。冻结版讲视图和字符串所有权，但未讲 C++26 的 operator+ 组合。 |
| 协议状态 258 为什么被误认成熟悉的状态 | 语言基础 | 固定底层 uint8_t 下，先转成底层值，258 对256取模变2，随后得到 Mode::run。raw=1 得可表示的枚举值1，它没有对应枚举项。应对原始 raw 先匹配0或2，其他包括258和1都拒绝，再转换。 | 0 分。课件介绍固定底层类型和显式类型转换，未讲该转换顺序与未命名值。[混合符号比较与 std::cmp_less](index.html#ch04-09) · [有符号范围与无符号模运算](index.html#ch02-06) |
| 基准前一毫秒为什么被归到零号桶 | 标准库 | duration_cast 用整数截断向零，-1ms 不能因此进入正确桶。写 std::chrono::floor<std::chrono::seconds>(offset).count()。-1ms 进-1桶，-1000ms 进-1桶，999ms 进0桶。 | 0 分。已有 duration_cast 的介绍，未讲 chrono::floor 的区别和业务边界。[chrono：1500 毫秒为什么既能变成 1 秒，也能变成 1.5 秒？](index.html#ch29-01) |

本轮替换 0 道题；原题与替换原因保留。

### 第 49 轮 · 1/10

| 题目 | 主考域 | 独立解答 | 冻结课件依据及缺口 |
|---|---|---|---|
| 保存下一版编号时，初始化表达式找到哪一个同名变量 | 语言基础 | 不会编译。内层 saved 在计算初始化式前已经进入作用域，式中的 saved 查到自己，auto 类型尚不可用。改成 auto next = saved + 1; 并输出 next，离开内层后输出外层 saved，依次为 9、8。 | 0 分。冻结课仅展示内层初始化完成后的遮蔽，没有说明初始化表达式中的查找。[auto 推导类型，不是动态类型](index.html#ch03-04) · [多文件程序：从源文件编译到目标文件链接](index.html#ch32-01) |
| 写入流交给保存步骤后，原引用还能打开另一份文件吗 | 对象与资源 | 输出 false true。移动构造把已打开的 saved.txt 关联交给 writer；watched 仍是 pending 的别名，不会随流关联改绑。pending 重开 next.txt，前一文件收 old，后一文件收 next。 | 0 分。冻结版讲普通移动与文件流 RAII，没有讲 ofstream 移动时打开文件的后置状态。[通过引用赋值，会修改原来的整数吗？](index.html#ch09-01) · [值类别：具名的右值引用表达式仍是左值](index.html#ch19-01) |
| 同一个版本号写成 1u，为什么没有命中格式模板 | 模板与泛型 | a 成立，1+0 是 int 类型的常量1。1u 是 unsigned，选择未定义的特化故 b 不成立。主模板改 template<unsigned Version> struct Codec;，已有 Codec<1> 和查询值都按 unsigned 转换，均命中 header 17。 | 0 分。已有课讲推导出不同类型并选择不同调用，但未讲常量模板实参的等价判定与固定参数的转换。 |
| 从待存清单抵消一条同编号记录，留下的是哪一条 | 标准库 | 依次输出 7 后、9 独。按投影比较 id。第一输入等价组两条、第二输入一条，差集保留第一输入该组末尾剩余的一条，id8 在第一输入没有不产生结果。 | 0 分。冻结课有归并和多重集交集，未讲差集保留尾部的约定。 |
| 同一个恢复程序从两个目录启动，为什么读到不同版本 | 工程实践 | A 打印3，B 打印8。数据相对路径按进程当前工作目录解析，不以二进制所在目录为基准。保留 B 目录运行 (cd build && ./read_checkpoint ../checkpoint.txt) 得3。 | 0 分。冻结版教路径组件和动态库相对可执行文件的位置，未讲相对数据路径的工作目录规则。 |
| 两个线程都执行了 flush，为何主线程还没有收到进度行 | 并发 | 修订版以 future 确认两次写阶段结束并让显式 emit 等待许可。普通 flush 只记录待刷请求，读到空为true；之后两次 emit 发布 rev=2 和 rev=5 的完整行，先后不固定。改 flush_emit 后，信号发出前已各自发布，第一次判断为false。 | 0 分。冻结课只讲普通 ostream 的 flush与缓冲，没有同步流发布契约。[promise 就绪：怎样发布此前对普通对象的写入？](index.html#ch35-09) |
| 用已启动的来稿替换当前生成器，哪一个帧先释放 | 协程 | 依次输出 10 20、回收 A、21、回收 B。赋值将 B 的帧交给 active，按值参数在该表达式结束前清理原 A 帧。old_position 失效，incoming_position 仍借用 B 并能推进。 | 0 分。冻结课已讲生成器转移来源和最终析构，未讲赋值时目标旧帧的处理。[co_yield：一次调用，逐个交出多个值](index.html#ch37-21) |
| 调整计数发生下溢时，检查函数会给暂存值写什么 | C++26 | 输出 true 4294967295 2、false 1 1。第一次数学值是负一，超出 uint32 范围，返回真但仍写入转换后的 uint32 结果；第二次从未改动的2减1成功。若输出直接指向 saved，第一步已污染它。 | 0 分。冻结课讲检查式加法错误码和跳过结果，未讲失败时输出照写及其数值。[整数加法越界时，报告失败还是取上限？](index.html#ch41-49) · [强异常保证：先准备候选，再提交](index.html#ch17-15) |
| 交换活动清单和快照后，保存的首项迭代器修改哪一份 | 标准库 | 固定数组输出18 1，向量输出8 11。array 两边逐元素交换值，旧迭代器仍在原容器首槽；vector 交换原元素缓冲，原迭代器仍指向原元素，现在属于 saved。 | 0 分。冻结课只讲容量与交换部分值，不含两容器的迭代器归属保证。 |
| 编译期默认值与运行时保存值为何要用 if consteval 区分 | 语言基础 | 输出12 2。if consteval 的真分支是立即函数上下文，可把普通形参传给 consteval 函数。普通 if 的条件即使用 is_constant_evaluated 也不提供这个上下文，make_default(version) 在该定义里不满足立即调用要求。 | 1 分。[if consteval：在立即函数上下文中传递参数](index.html#ch20-11) |

本轮替换 0 道题；原题与替换原因保留。

### 第 50 轮 · 1/10

| 题目 | 主考域 | 独立解答 | 冻结课件依据及缺口 |
|---|---|---|---|
| 截断后正好落在边界的数量可以转换吗 | 语言基础 | 先拒绝 !std::isfinite(value)，然后令 t=std::trunc(value)，与数值极限的 min 和 max 比较后才转换 int32_t。四个有限输入依次为 2147483647、空、-2147483648、空；无穷与 NaN 均空。 | 0 分。冻结课的列表窄化与浮点舍入规则未讲显式浮点到整数的严格可表示条件。[浮点边界：min 为什么是正数，NaN 又该怎样识别？](index.html#ch30-05) |
| 一批页面打开到一半失败，旧批次还在吗 | 对象与资源 | 依次输出 open 0、open 1、open 2、open 3、close 2、close 1、still 0、open 4、close 0、live 4、最后 close 4。失败数组从已完成的最后元素逆序析构，3 未完成其构造；右侧抛出时旧所有者还没被赋值。 | 0 分。旧课讲局部与子对象默认清理，未直接覆盖数组 new 失败时元素清理的次序。[强异常保证：先准备候选，再提交](index.html#ch17-15) · [参数之间的逗号也保证从左到右吗？](index.html#ch06-12) |
| 两种数值各有默认模板实参，为什么重载仍被拒绝 | 模板与泛型 | 默认模板值不参加区分，两份模板声明都形如 template<class T,class> int kind(T)，构成重复定义。改成同签名的 integral 约束版、floating_point 约束版和无约束版本，分别返回1、2、0。 | 0 分。冻结课讲默认类型怎样选择，但未说明为什么这种 enable_if 写法是同一个模板。[concept：直接约束模板参数](index.html#ch20-01) · [两个模板各有一个固定参数，为什么仍会歧义？](index.html#ch21-22) |
| 复制返回 false 时，怎样分清跳过和失败 | 标准库 | 三步依次是 false、true、7；false、false、7；true、false、3。先读 ec，非空为失败；ec 空且返回 false 为主动跳过；ec 空且返回 true 为复制成功。第二步会清掉上次错误。 | 0 分。冻结课讲 create 的错误码和存在状态，未讲 copy_file 的准确选项与返回规约。 |
| 禁用异常的目标未调用抛异常接口，为何仍拒绝编译 | 工程实践 | Clang 按翻译单元的选项检查 throw，内联定义即使未被调用也被解析。普通声明 read_port 放头文件，定义移到开启异常的 port.cpp。新客户用 -fno-exceptions 编译且只调用 noexcept try_port，失败时保留80；旧客户正常编译可捕获 out_of_range。把各客户端分别与同一实现目标文件链接。 | 0 分。课程讲分源、头文件与编译选项，但未说明 Clang 关闭异常时的解析规则。[多文件程序：从源文件编译到目标文件链接](index.html#ch32-01) |
| 临时取不到快照，能否认定有人正在改报表 | 并发 | false 只能说明没有取得锁，可能是伪失败，不能推出有人在编辑。尝试版持锁则复制 version 并返回 optional<int>，失败返回 nullopt，绝不无锁回退读取。允许阻塞时用普通 lock_guard 取得同一锁后再复制。 | 1 分。[unique_lock::release：包装为空，真实锁释放了吗？](index.html#ch35-14) · [mutex 与 lock_guard：保护共享修改](index.html#ch34-03) |
| 读取失败回退到缓存，合并 co_return 后为何要拷贝 | 协程 | 条件式两个候选都是 unique_ptr 左值，结果仍为左值；传给按值 return_value 会试图复制。可写 co_return std::move(fresh_ok ? fresh : cached);。拆开直接 co_return fresh 或 co_return cached 时，两条符合条件的局部名字可隐式移动。 | 0 分。冻结课讲普通 return 的隐式移动及 co_return 的结果转交，未讲该隐式移动资格也适用于 co_return。[co_return 42 怎样把完成结果交给调用者？](index.html#ch37-18) · [条件运算符：只求值一个候选表达式](index.html#ch19-07) |
| 定位可选配置的端口后，怎样修改原字段 | C++26 | saved.port 保持80，port 是保存8080的 optional<int>。使用 [](Settings& s) -> int& { return s.port; }，目标得到 optional<int&>，写入会修改 saved。输入为空时不运行投影，目标也为空。 | 0 分。冻结版讲引用特化的构造、比较和 value_or，未讲 transform 投影结果及空状态调用时机。[练习：为函数选择返回值或引用](index.html#ch19-08) |
| 失败后才打开流异常，哪一步立刻抛出 | 标准库 | 先在设置 exceptions 时抛 ios_base::failure，因为 failbit 已于提取失败置位。新掩码已经生效。捕获后 in.clear() 清状态，再 ignore 到换行，然后提取读到7。 | 0 分。冻结课明确设置操作会立即抛，但未解释抛出后新的掩码是否仍有效。[流失败恢复：fail/eof、clear 与 ignore](index.html#ch23-11) |
| 把解析错误转换成重试异常后，哪个处理器能接住 | 语言基础 | 只打印 translate、outer retry。第一处理器里创建的是新异常，会向动态外层传播，不继续匹配同一组的 Retryable 处理器。去掉外层后向函数调用者传播；没有匹配处理器则 terminate。 | 0 分。现课讲重抛和处理器匹配先后，未明确同组其他 catch 不是当前 catch 内 throw 的匹配范围。 |

本轮替换 0 道题；原题与替换原因保留。

### 第 51 轮 · 5/10

| 题目 | 主考域 | 独立解答 | 冻结课件依据及缺口 |
|---|---|---|---|
| 给派生类增加批量入口后，原有整数调用还会选哪一项 | 语言基础 | counter.tag(7) 返回 batch，base.tag(7) 返回 single。普通成员名字查找先用静态类型，派生声明遮蔽基类同名重载。添加 using Counter::tag; 后，两种实参由精确匹配分别选择 single 和 batch。 | 1 分。[override、final 与隐藏：先查名字再选函数](index.html#ch15-15) |
| 把共享句柄改传常引用后，回调清空入口会释放任务吗 | 对象与资源 | 值形参版记录 true、false；current 是独立强句柄，active 被清空时对象仍在。const 引用版记录 false、true；current 只借用同一个 active，最后一份强拥有已释放。保留值形参或在调用回调前复制到局部强句柄。 | 1 分。[shared_ptr：多个所有者共享生命周期](index.html#ch13-05) · [只读引用参数怎样借用一个字符串？](index.html#ch09-02) · [weak_ptr：观察共享对象，但不延长生命](index.html#ch13-06) |
| 把泛型工厂改用花括号后，为什么约束仍然放行小数 | 模板与泛型 | 原圆括号版本向零截断，返回2。已有 constructible_from<int,double> 检查的直接初始化允许该转换，但函数体花括号初始化禁止窄化，实例化后报错。用 requires(U&& candidate) { T{std::forward<U>(candidate)}; } 检查实际构造表达式。 | 0 分。冻结版用该 concept 约束其他操作，未讲它与列表初始化的判定差异。[花括号初始化与窄化检查](index.html#ch03-02) · [requires 表达式：检查可用操作](index.html#ch20-02) |
| 把限量移到筛选前，为什么只返回一条有效记录 | 标准库 | a 输出7、8；b 先取0、7再筛选，仅输出7。a 满足按输入顺序取得前两个有效编号。 | 1 分。[管道顺序：先筛选再取两项，与先取两项相同吗？](index.html#ch27-21) |
| 从静态库的构建清单删掉旧文件后，旧客户端为何还能链接 | 工程实践 | 能。llvm-ar rcs 对现有归档加入或替换列出的成员，未提到的 legacy.o 保留，链接器仍可选择它。用 llvm-ar t liblimits.a 查看实际成员。构建全新归档再替换旧文件，或显式删除旧成员后核对。 | 0 分。冻结版解释按需选取对象，但未讲更新既有归档的成员保留与检查。[静态库里的启动代码为什么没有运行？](index.html#ch32-02) |
| 把一次性初始化标记改成静态成员后，第二份缓存还会加载吗 | 并发 | 每个对象各有 flag 时额度为7 9。改静态后，同一 flag 的第一次成功请求写 a；b 的调用不执行回调，得7 0。保留每个缓存独有的非静态成员。 | 1 分。[call_once：成功一次，异常后可重试](index.html#ch35-22) · [static 与 inline 成员：类共享状态的定义位置](index.html#ch15-02) |
| 协程已到最终挂起，哪种写法仍占着传入的租约 | 协程 | 到最终挂起时原版 expired 为 false，租约仍由帧内形参拥有。重构版为 true，强所有权已移动进局部 guard，离开函数体时销毁。Task 析构后原版也过期，两边均 true。 | 0 分。冻结版讲值参数保存在帧和局部先清理，但未明确参数副本在最终挂起仍存活及其销毁次序。[函数体跑完以后，帧还能留下吗？](index.html#ch37-04) |
| 把文本数组换成 #embed 后，怎样同时处理空文件和结尾零 | C++26 | 原来长度2，末项66。写 #embed "banner.txt" suffix(, 0) if_empty(0)，非空为65、66、0，空为0。追加前的逗号由 suffix 提供。 | 0 分。冻结版预处理章节没有 #embed 资源与参数规则。 |
| 从 stoi 换成 from_chars 后，哪些已接受的写法现在会失败 | 标准库 | stoi 依次为7、7、-7。from_chars 前两项无匹配，value 均保持99，负号的有符号输入完全匹配后为-7。 | 0 分。冻结课未讲 stoi 对开头形式与其底层解析的约定。[from_chars：完整消费、范围错误与提交](index.html#ch23-13) |
| 基类回调改为捕获对象副本后，还会调用派生实现吗 | 对象与资源 | borrow 返回9，闭包内的 this 仍指向原派生对象的基类部分，动态分派到 SpecialReport。snapshot 返回3，在基类成员中复制 *this 的静态基类类型，闭包保存完整 Report 值。 | 1 分。[this 捕获：指针借用与对象快照的寿命不同](index.html#ch19-18) · [对象切片：基类值参数只保存基类部分](index.html#ch15-16) |

本轮替换 0 道题；原题与替换原因保留。

### 第 52 轮 · 3/10

| 题目 | 主考域 | 独立解答 | 冻结课件依据及缺口 |
|---|---|---|---|
| 没传配额时，默认值加载错误会落入哪个处理器 | 语言基础 | 依次为 read、caller catch 1、body、run catch 2。第一次在调用点求值默认实参就抛出，未进入 run。第二次有实参，异常从函数体进入函数级处理器，该普通 void 函数可从处理器末尾正常结束。 | 0 分。冻结版教构造处理器及普通 try，未讲普通函数级处理器末尾的退出规则。[省略第二个实参，函数从哪里取值？](index.html#ch06-05) · [noexcept：检测、条件声明与失败封闭](index.html#ch32-30) |
| 外层已开始展开，清理函数里的审计守卫会回滚吗 | 对象与资源 | 输出 audit 1->1 finish、work 0->1 rollback、caught。session 后构造因而先析构，audit 在已有异常传播时创建，基线为1且本身无新异常。work 进入时为0，析构时看到新增加的一项。 | 1 分。[异常展开：已构造的所有者仍会释放](index.html#ch13-08) · [回滚守卫：正常返回 false 也能撤销修改吗？](index.html#ch17-23) |
| 调度器的可调用检查会跳过空回调吗 | 模板与泛型 | int 不可调用，执行 skip。std::function<void()> 即使空也满足类型层面的可调用要求，执行 invoke，运行时调用抛 bad_function_call，处理器输出 empty callback。 | 1 分。[标准 concepts 的语义边界：表达式成立不等于符合规律](index.html#ch21-18) · [if constexpr：按类型选择实现](index.html#ch20-04) · [std::function：拥有闭包，不等于始终可调用](index.html#ch31-12) · [函数包装：保存了闭包，是否也拥有它捕获的对象？](index.html#ch31-10) |
| 配置只有空白，跳过空白后为什么流仍被当成成功 | 标准库 | 第一行 1 0 1，第二行 1 1 0 7。ws 在消费空白遇到流末尾只置 eofbit，流 bool 仍为真。随后的整数提取因已有 eofbit 进入 sentry 失败并置 failbit，不改 quota。 | 0 分。冻结课讲 ws 消耗空白、getline 只置 eofbit 的边界；未明确 ws 耗尽空白时自身的标志。[getline 与 >>：明确分隔符消费](index.html#ch23-09) |
| 把配额加载挪到全局变量，启动时还能走回退处理器吗 | 工程实践 | 在题定 macOS Clang 的实跑中，EAGER 先打印 load，再因非局部动态初始化异常调用 terminate，未进入 main。标准允许定义所涉初始化时间由实现选择，若推迟也不改变非局部初始化逃逸必终止。默认输出 main、load、recover，main 返回7。 | 0 分。冻结课讲常量初始化与一般异常传播，没有该非局部异常规则及何时进入 main。[重抛异常：保留原来的动态类型](index.html#ch17-16) |
| 提交者先抛异常，处理器还能读到工作线程写入的标记吗 | 并发 | 输出 caught 1, finished 1。栈展开析构唯一关联的显式 async future，释放前要等待线程完成，读取与写入同步。后台的2是存进共享状态的异常，没有 get 不会在这里替代原先的1。 | 1 分。[丢弃 async 的 future，为什么两个任务会串行？](index.html#ch34-09) · [异常展开：已构造的所有者仍会释放](index.html#ch13-08) · [promise、future 与 shared_future：交付和观察](index.html#ch35-08) |
| 可选扩展项为空时，一次递增会读到哪条记录 | 协程 | begin 到父协程首项10。一次递增输出 check extras、empty child、finish extras、20，子协程无产出，执行至最终挂起后同一次动作继续恢复父协程，故未到 end。 | 0 分。冻结课讲委托启动和错误传播，没有空子结束主动恢复父协程或同一次递增的说明。 |
| 空批次和可能失败的单条记录会进哪个重载 | C++26 | N5050 的三次调用依次打印 noexcept、noexcept、checked，末行 caught。空折叠为真，C++26 折叠展开约束比较内部包含，SafeRun 更强。MayFail 不满足 noexcept，只能普通重载。Clang20 实跑该规则，GCC16.2 在前两调用仍报歧义。 | 0 分。冻结课讲参数包及普通约束，未讲折叠展开约束在 C++26 的重载排序。 |
| 同一失败结果取值两次，第二次还能保留原错误吗 | 标准库 | 输出 copy: 7 7、move: 7 -1 0。左值 value 抛出的异常复制错误，右值 value 移动错误到异常并按 Error 的自定义规则改变源细节。包装仍含错误，has_value 为 false。 | 0 分。冻结课讲失败异常与 error 访问，但未讲 value 不同引用限定重载如何构造异常。[六个特殊成员：构造新对象与修改旧对象](index.html#ch16-06) |
| 发现缺少配置时直接调用 exit，会执行哪些清理 | 对象与资源 | 正常 return 输出 local、flush、saved；直接 std::exit 只输出 flush、saved。返回 main 先离开自动作用域，再走正常进程退出。atexit 在该局部静态对象初始化完成后登记，因此回调先于该静态对象析构。 | 0 分。冻结课讲作用域清理和退出码，没有直接 exit 的清理或 atexit 相对次序。 |

本轮替换 0 道题；原题与替换原因保留。

### 第 53 轮 · 3/10

| 题目 | 主考域 | 独立解答 | 冻结课件依据及缺口 |
|---|---|---|---|
| 拆出的通道位改了，为什么快照仍读到旧值 | 语言基础 | 5、2、1。结构化绑定的 channel 仍关联原位域，赋值写回 state；const unsigned& cached 绑定复制出来的临时值，继续读2。unsigned& 不能绑定该位域，写接口可接收独立整数后再赋回位域。 | 0 分。冻结课只有普通成员拆解和位域引用限制提示，没有讲结构化绑定上的位域或只读引用所绑定的临时对象。 |
| 交给同一种共享接口后，哪份报表还能取得自己的句柄 | 对象与资源 | 第一条 expired 为 false，可取得强自引用。第二条是 true，调用 shared_from_this 会抛 bad_weak_ptr，因为接管时静态指针已变成 Report*，没有启用 Detail 的基类关联。 | 0 分。已有同一类型的 make_shared 关联，未讲接管独占指针时按哪个类型建立自引用。 |
| 只保留有货记录后，为什么表头计数模板拒绝接收 | 模板与泛型 | 调用在约束选择处失败。过滤需要执行谓词才能知道剩余数量，通常没有直接 size；对这个左值向量的过滤视图可用 std::ranges::distance(available)，遍历得到2。 | 0 分。冻结课讲过滤后不保留随机访问，未讲它不提供本题需要的直接大小。[istream_view：range 一定能重复遍历吗？](index.html#ch27-19) |
| 顺手记录最低分后，哪条最高分报价会被发出 | 标准库 | best 的编号是31，low 是42，high 是57。不能直接替换发送入口：max_element 取首个最大，minmax_element 的最大位置取末个。 | 1 分。[用 max_element 取出第一个最高优先级元素](index.html#ch26-12) · [minmax：结果保存数值，还是保存这次选中的引用？](index.html#ch26-13) |
| 取配额的模块已经导入，为什么最终链接仍缺少实现 | 工程实践 | 前两步可以生成模块接口的 pcm 和调用方目标文件，最后只链接 main.o 时缺少模块实现。用 clang++ -std=c++20 -c quota.pcm -o quota.o，再与 main.o 一起链接，输出7。 | 1 分。[接口与实现单元：导入成功为何仍可能链接失败？](index.html#ch33-04) · [import std：标准库模块也需要支持条件](index.html#ch33-07) |
| 配置地址没变，旧租约的回收请求还能撤下新发布吗 | 并发 | 普通比较 old_lease == new_lease 为 true。CAS 为 false：虽存储地址相同，所有权组不同。current 不变，expected 改为新租约。 | 0 分。已有原子共享读写和普通比较契约，没有该指针特化的 CAS 比较规则。[owner_hash 与 owner_equal：别名指针按哪一组去重？](index.html#ch41-17) · [compare_exchange：失败更新 expected 与循环](index.html#ch36-07) |
| 页面限量显示两条，生成器为什么还读了第三条 | 协程 | 页面显示41、42；原写法 reads 还记录43。计数迭代器从第二项结束时先推进底层，才减少剩余计数。若要求只读两次，可在显示第二项后在循环体 break，从而跳过递增。 | 0 分。冻结版教 take 的输出数量，未说明这一实现对应的标准递增时序。[co_yield：一次调用，逐个交出多个值](index.html#ch37-21) |
| 复制在线限额给审计时，会保留哪种规则和哪份数值 | C++26 | active 限额12，audit 限额7。audit 独立持有一个 FixedRule 对象，虚调用仍经该类型的实现。 | 1 分。[polymorphic：保留动态类型的值拷贝](index.html#ch41-27) |
| 一月三十一日续一个月，账期为什么落到三月 | 标准库 | nominal 是无效的2024-02-31，ok 为 false。按 N5050 的 sys_days 转换，年月有效时从二月首日加30天，得到2024-03-02。业务先检查 nominal，有效即用，若此次目标月日号越界则用目标年月的 last，得到2月29日。 | 0 分。已有无效日期检测和 last 示例，但未讲按月相加保留日号及此类无效日期转换公式。[日历：构造了二月三十日，为什么还要检查 ok？](index.html#ch29-05) · [月末规则：二月最后一天为何不是固定日期？](index.html#ch29-06) |
| 已经选中不抛的读取器，为什么仍过不了 noexcept 接口 | 语言基础 | 当前 read() 得7。条件表达式统一成可能抛出的普通函数指针类型，所以 noexcept(read()) 为 false。普通指针不能隐式变回 noexcept 函数指针，指定赋值失败。 | 0 分。冻结版讲 noexcept 静态判断和部分条件公共类型，未讲这里的函数指针方向。[noexcept：接口上的不抛出承诺](index.html#ch13-09) |

本轮替换 0 道题；原题与替换原因保留。

### 第 54 轮 · 1/10

| 题目 | 主考域 | 独立解答 | 冻结课件依据及缺口 |
|---|---|---|---|
| 保留旧的写入入口以后，为什么用整数和字面量反而调不通 | 语言基础 | 两个候选交叉占优，调用有歧义。第一处 int 对新接口更好，第二处 C 字符串对旧接口更好。显式 record(12,std::string_view{"ok"}) 使旧签名的第二项不可用，选择新入口。 | 0 分。冻结课有单形参精确匹配和同级歧义，没有多实参交叉优劣规则。 |
| 设备暂不可用时能返回空，恢复后为什么返回不了会话 | 对象与资源 | 不能 return Session{42} 交给 optional 的值转换构造，里面仍要从这个 Session 参数构造另一个 Session，移动已删除。具名 optional 的 NRVO 可选，也不能用它绕开无移动。成功写 return std::optional<Session>{std::in_place,42};，失败仍 return std::nullopt;。 | 0 分。已有原地替换和同类型纯右值，不含 optional 构造时这个差异。[返回值：C++17 必选消除与可选 NRVO](index.html#ch16-12) |
| 重试动作改成泛型 lambda 后，为什么回调槽推不出签名 | 模板与泛型 | 泛型 lambda 有调用运算符模板，无目标签名时 &F::operator() 无唯一成员可用来让这条推导指引工作。改为 std::function<int(int)> retry = [](auto count){return count+1;};，retry(6) 得7。 | 0 分。课程讲拥有型函数包装器和 lambda 泛化，但未讲这条 std::function 推导指引。 |
| 缺少等号时，为什么字段读取器把整行当成值 | 标准库 | 在题定数据模型，token 未找到等号，npos 加1回绕为0而错误返回整行。token= 的等号在末位，substr(size()) 合法返回空。先判断 find 的位置是否 npos，未找到返回 nullopt；找到再返回 row.substr(pos+1)，空内容仍是有值。 | 0 分。冻结课讲 string_view 的子视图和下标限制，未给 substr(size()) 的明确边界。[string：查找、截取与替换](index.html#ch23-01) · [有符号范围与无符号模运算](index.html#ch02-06) |
| 救援配置的默认值改成开启后，为什么增量构建还是普通版 | 工程实践 | 仍输出 normal。初次配置时 option 创建 OFF 缓存项，修改源清单的默认值不覆盖已有项。重配时 cmake -S . -B build -DLOAD_RESCUE=ON，再 cmake --build build，得到 rescue。 | 0 分。有增量重建与宏传播讲解，未讲 CMake bool 缓存的重新配置行为。 |
| 第二把锁没拿到时，第一把需要手动归还吗 | 并发 | 返回1。算法释放已成功取得的第一把锁，第二把没有取得，两个守卫均不持锁。只在返回 -1 且持有两把锁的成功分支更新。 | 1 分。[scoped_lock：同时保护复合事务](index.html#ch35-12) · [unique_lock::release：包装为空，真实锁释放了吗？](index.html#ch35-14) |
| 协程帧分配失败时，调用方会拿到什么任务 | 协程 | 当所选不抛分配函数返回空指针，直接返回 get_return_object_on_allocation_failure() 产生的空 Task，不执行协程体也不进入初始挂起。先检查句柄，空时报告失败或重试，不能 resume。该钩子存在时所用分配函数须非潜在抛出，漏掉 noexcept 不符合要求。 | 0 分。冻结课讲正常 promise 与暂停，没有帧分配失败的专用规则。[移动 Task：空句柄与帧的独占销毁契约](index.html#ch37-09) |
| 截取一整行交给恢复函数，为什么两维接口拒收 | C++26 | 单个行索引把维度降到1，故不能给 rank==2 的接口。改 std::submdspan(grid,std::pair{row,row+1},std::full_extent)，在题给边界检查后得到 1×3 的两维视图。row=1 时写回原阵列 [1,0] 为42。 | 0 分。已有 mdspan 与一维 span 教学，未讲 C++26 子视图的切片种类及维度。[不重排连续数据，能用二维下标访问吗？](index.html#ch10-09) |
| 备份路径比较结果为 false 时，可以开始复制吗 | 标准库 | equivalent 为 true 且无错误表示同一实体；false 且无错误表示两个已找到但不同的实体；ec 非空为检查失败。对题中 ./settings.cfg 得 true，候选不存在时 false 且 ec 非空。不能只看 false 就复制。 | 0 分。冻结版文件系统课讲 exists、remove 和 error_code 的结构，没有 equivalent 契约。[文件系统操作：exists 成功后，还要检查 create 吗？](index.html#ch29-09) |
| 只读边界和可写游标合写后，为什么清理循环编译失败 | 语言基础 | 一条含多个声明符的 auto 声明必须要求替换 auto 的类型一致，first 需要 int*、last 需要 const int*，不一致。分成 auto first=slots+0; auto last=limit;，按 first!=last 遍历并经 *first 写入；比较的指针限定转换不改变可写游标变量。 | 0 分。冻结课讲每个 auto 对应初值，没有多个声明符共享同一推导占位的约束。[指针改地址，和通过指针写值有什么不同？](index.html#ch09-07) · [先推导 T，再判断指针实参能否转换](index.html#ch21-09) |

本轮替换 0 道题；原题与替换原因保留。

### 第 55 轮 · 4/10

| 题目 | 主考域 | 独立解答 | 冻结课件依据及缺口 |
|---|---|---|---|
| 报文第二字节的最高位为 1，为什么拼出来的编号多了高位 | 语言基础 | 如果普通 char 有符号，第二字节先以负值参与向较宽 unsigned 的转换，目标位宽取模会产生额外高位。先把两项各转为 unsigned char，再扩展为 unsigned，左移高字节8位后用位或，结果为 0x01B4。 | 1 分。[plain、signed、unsigned char 是三个类型](index.html#ch02-04) · [混合符号比较与 std::cmp_less](index.html#ch04-09) · [有符号范围与无符号模运算](index.html#ch02-06) · [字符分类：unsigned char 前提与 locale](index.html#ch23-08) · [位掩码与合法移位](index.html#ch04-13) |
| 暂存会话能移动构造，为什么仍不能赋给空的活动槽 | 对象与资源 | 不能。移动赋值参与条件涉及 T 既可从右值构造又可从右值赋值，当前为空不改变条件。检查 staged 有值后 active.emplace(std::move(*staged));，成功后 staged.reset()。仅移动其中对象不自动清掉有值标志。 | 0 分。已有移动后持值状态、emplace 与普通构造赋值之别，未说明 optional 移动赋值的完整参与条件。[移动 optional：外层有值，内层指针为什么为空？](index.html#ch28-05) · [optional：有值的 0，为什么条件仍为真？](index.html#ch28-02) |
| 只想发布可公开转换的报表，为什么基类约束放进了内部报表 | 模板与泛型 | 原约束认为 Hidden 有 Report 私有基类，故可以选中模板；函数体尝试转换到不可访问的基类引用才失败。改 requires std::derived_from<T, Report>，公开可访问且无歧义时才对外发布。 | 0 分。冻结课讲公开和私有继承的可访问性差异，但未讲这两个接口的判定合同。 |
| 工单键忽略大小写后，哈希也要改吗 | 标准库 | 不能。Equal 已把 PAY 与 pay 判同键，Hash 仍给不同值，违反无序容器前提。让两个函数使用同样的 ASCII 小写规范化，再对结果做哈希，仍把原键 PAY 存入容器。查找可命中，重复 emplace 不替代记录。 | 1 分。[unordered_map：换了桶，旧元素指针还能用吗？](index.html#ch25-15) · [哈希碰撞：同一个哈希值为什么仍能存两个键？](index.html#ch25-16) · [键已存在，emplace 还能保证源对象没有被移动吗？](index.html#ch25-12) |
| 配额实现已经有目标文件，为什么 arm64 应用仍找不到 quota | 工程实践 | arm64 链接不能使用 x86_64 Mach-O 目标文件里的 quota 定义。链接标志不能重编机器码。重新用 clang++ -arch arm64 -c quota.cpp -o quota.o，再与 arm64 的 client.o 链接，运行输出12。可用 file 或 lipo 查看架构。 | 0 分。课程讲链接阶段的符号与运行环境选择，未讲目标文件已生成时的架构匹配。 |
| 一个槽在生产者和消费者之间周转，消费后该归还哪种许可 | 并发 | 不合法，消费者不能解开生产者仍持有的普通 mutex。用可写信号量初值1、可读信号量初值0：生产者取得可写后写入，释放可读；消费者取得可读后读，再释放可写。保证先写后读、先读完后覆盖，结果为7和9。 | 1 分。[counting_semaphore：许可计数与发布](index.html#ch35-17) · [release/acquire：发布普通数据的条件](index.html#ch36-08) |
| 用同一个队列恢复两种任务后，怎样领取各自的结果 | 协程 | 可以把两份有类型句柄转成无类型句柄排队恢复。queue[1].promise() 不存在。把第二项地址按第一项的 Promise 类型恢复违反前置条件，不执行。领取用 quota.handle.promise().result 和 label.handle.promise().result，输出7 ready。 | 0 分。冻结课讲句柄借用及从 promise 创建，未讲类型擦除到 coroutine_handle<>、promise 访问和 from_address 前提。 |
| 从报文截出三位标志，为什么用 data 会读出四位 | C++26 | field 的三个字符是 011。视图构造保留长度，最后一个字符作为低位，前面补零得0011。指针写法按零终止串读取，前四个字符是0111，得0111。应传有界视图。 | 0 分。冻结课讲 string_view 的边界，没有 bitset 视图构造的版本和位排列约定。[string_view::data 不保证视图末尾零终止](index.html#ch23-04) · [string_view：只读借用文本](index.html#ch22-02) |
| 导出时给每行发递增编号，transform 能保证谁先拿号码吗 | 标准库 | 不能保证。transform 的输出与各自输入位置对应，但普通重载并未保证回调按输入顺序编号。用按下标递增的显式循环，或从头到尾的 ranges::for_each 并维护目标位置，输出才保证41、42、43。 | 0 分。冻结课示例纯变换，不含回调调用次序的标准允许范围。 |
| 通过不抛移动构造的类型特征，保存快照时还会拷贝吗 | 模板与泛型 | 检查为 true。用户声明拷贝构造抑制隐式移动，从右值仍选择不抛的 const Snapshot& 拷贝构造。copies=1，两个 quota 都为7。 | 1 分。[析构声明会抑制隐式 move，trait 却可能仍为 true](index.html#ch16-10) · [六个特殊成员：构造新对象与修改旧对象](index.html#ch16-06) |

本轮替换 1 道题；原题与替换原因保留。

### 第 56 轮 · 1/10

| 题目 | 主考域 | 独立解答 | 冻结课件依据及缺口 |
|---|---|---|---|
| 第一次配置读取抛错后，下一次还能填入不同的默认值吗 | 语言基础 | 第一次计数增到1后抛异常，该静态对象没完成初始化。第二次传7，计数增到2并保存7。第三次传9复用已成功值7，最终 attempts=2。 | 0 分。冻结课讲块静态成功后保存与 call_once 异常，不含块静态自身异常时重试的规则。[名字只在函数内可见，值能留到下一次调用吗？](index.html#ch07-02) |
| 打开新会话失败时，为什么旧会话也被关闭了 | 对象与资源 | 不能。std::out_ptr(active) 构造时会先 reset 这个 unique_ptr，旧会话随即释放；失败未写入，候选槽位为空。应把 out_ptr 用在独立空 candidate，C 操作及适配器析构完成后，仅在 rc==0 时 active=std::move(candidate)。 | 0 分。冻结版有 unique_ptr 重置和按值移交，没有 out_ptr 的重置时点及输出接管。[强异常保证：先准备候选，再提交](index.html#ch17-15) |
| 重试次数设为零，为什么重试约束仍然满足 | 模板与泛型 | 真，因为表达式能形成，简单要求不判断结果真假。改 concept Retry = requires { requires P::attempts > 0; };，正值满足，零值及缺成员均不满足。 | 1 分。[requires 表达式：四类要求分别检查什么](index.html#ch21-13) |
| 同一个正则结果对象查不到优先级后，还能读取票号吗 | 标准库 | 第二次搜索失败后，ready 为 true，size 为0，match[1].matched 为 false。第一次成功时就把 match[1].str() 拷贝成独立字符串，之后重用 match 也保留原票号。 | 0 分。冻结课讲正则匹配方式及提取结果，但未讲反复利用结果对象时的失败状态。 |
| 已经改了恢复函数，为什么 CTest 仍然报告通过 | 工程实践 | 普通 ctest 只运行登记的测试可执行程序，不重建源码。它运行旧的返回7的二进制，所以继续通过。同一目录先 cmake --build build，再 ctest --test-dir build，数字改为9后退出1，显示失败。 | 0 分。冻结课讲构建和运行级诊断，但没有 CTest 的运行与重建区别。 |
| 把 jthread 分离后，离开作用域还会自动请求停止吗 | 并发 | 记录 false。detach 后对象不再 joinable，析构不按自动停止和 join 的路径执行。它仍保留自己的停止源，可在 detach 之后析构之前调用 worker.request_stop()，让放行时查询为 true。 | 0 分。冻结课提到 detach 生命周期及析构停止，未讲 jthread detach 后停止源保留与自动停止条件。 |
| 恢复协程时捕获了异常，任务的帧还需要销毁吗 | 协程 | 可以捕获。局部守卫栈展开时已经销毁。promise.unhandled_exception 重抛时异常传到 resume 的调用方，协程视为已在最终暂停点，final_suspend 不执行，计数为0。持有者仍可销毁暂停帧；不能再次 resume。 | 0 分。冻结课分别讲保存异常和正常最终暂停，不含 promise 处理器主动重抛规则。[函数体跑完以后，帧还能留下吗？](index.html#ch37-04) |
| 基类检查已通过，为什么仍不能从槽位指针转回远程槽位 | C++26 | is_base_of 不区分普通与虚基类关系。Remote 的 Slot 是虚基，static_cast 从该基类指针下转被拒绝。C++26 用 std::is_virtual_base_of_v<Slot,Remote> 区分；对题中的动态对象用 dynamic_cast<Remote*>(slot)，不匹配得到空，再执行本地路径。 | 0 分。已有虚继承身份与动态转型，但没有该 C++26 特征及虚基类静态转换限制。[dynamic_cast 与 typeid：运行期类型要有多态前提](index.html#ch15-17) |
| 两次都读到末尾，为什么一次能直接 seekg 重读 | 标准库 | A 的成功提取仅有 eofbit，seekg 会先清它再定位，所以可重读。B 的第二次提取还置 failbit，seekg 清 eofbit 后仍失败。应在定位前 clear() 清全部状态，再 seekg(0) 和提取。 | 0 分。冻结课讲 g/p 位置及 clear 的区别，未说明 seekg 的具体先清规则。[getline 与 >>：明确分隔符消费](index.html#ch23-09) |
| 共享句柄构造分配失败后，重试还可以传同一个裸指针吗 | 对象与资源 | 捕获时已关闭一次。内部控制块分配失败会按约定调用传入删除器，释放 p 指向的原会话。p 此后不能复用，重试必须先取得一个新的有效资源，再交给共享构造。 | 0 分。冻结课讲已构造的共享控制块持有删除器，未讲控制块本身分配失败的清理合同。 |

本轮替换 0 道题；原题与替换原因保留。

### 第 57 轮 · 5/10

| 题目 | 主考域 | 独立解答 | 冻结课件依据及缺口 |
|---|---|---|---|
| 同一条撤权命令重试两次，读权限会恢复吗 | 语言基础 | 第一轮两种写法都输出2，第二轮逐项输出2和3。按位与清除读权限且重复保持，异或再次翻转为有读权限。 | 1 分。[位掩码与合法移位](index.html#ch04-13) · [按位和逻辑：一个 & 与两个 & 有什么区别？](index.html#ch04-16) |
| 已有会话交给对象，为何构造时还打开备用会话 | 对象与资源 | 初始化式版本输出 active 7、close 7。改成函数体赋值后在这两行前增加 fallback、close 0，备用会话在进入函数体前创建，赋值时被释放。 | 0 分。已有初始成员值与构造函数体的先后示例，未说明显式初始化式覆盖带副作用的默认成员初始化式。[构造函数：创建时建立不变量](index.html#ch12-02) · [unique_ptr 移动赋值时，谁清理目标原有资源？](index.html#ch17-06) |
| 把整数存到 short 后，记录函数还走专用入口吗 | 模板与泛型 | 传int字面量两种转换同等，输出 integer。short实参使模板的精确匹配优于提升到int，输出 generic。显式转换成int又选普通重载。 | 1 分。[整数提升发生在小整数运算之前](index.html#ch04-08) · [普通重载与函数模板同时匹配时，谁优先？](index.html#ch21-08) |
| 从尾部找到最后一条记录，传给 erase 的位置是哪一项 | 标准库 | 反向命中的7在 base() 的前一位。原版删 3，留下 7 2 7；使用 std::prev(hit.base()) 删第二个7，留下 7 2 3。 | 1 分。[把迭代器交给算法前，先确认它能做什么？](index.html#ch26-02) · [remove：删掉所有零，为什么 size 仍是五？](index.html#ch26-15) |
| 编译把审计宏设为 0，程序为何仍打印注册日志 | 工程实践 | 未定义时无输出；定义为0只输出 registered；定义为1输出 registered 和 logged。将第一处同样用 #if defined(ENABLE_AUDIT) && ENABLE_AUDIT。 | 1 分。[按宏的值选代码：#if、#elif 与 #error](index.html#ch08-10) · [宏定义成 0，为什么 #ifdef 仍成立？](index.html#ch08-03) |
| 中转线程把 fetch_add 改成 store 后，还能保证读到报表吗 | 并发 | 读取阶段2的 acquire 通过同一原子上的 relaxed fetch_add 形成的释放序列与头部 release 同步，保证42。普通 relaxed 写截断序列，没有该同步，仍全是原子操作，旧0可读到。 | 0 分。现有例子的 exchange 是 acq_rel，未说明序列成员不必带 acquire 或 release 内存序。[compare_exchange：失败更新 expected 与循环](index.html#ch36-07) · [acq_rel：一次读改写怎样接收和发布？](index.html#ch36-10) |
| 可空协程结果能否由两个 co_return 入口分别交付 | 协程 | C++23 原规则在定义层面拒绝同时找到两个名称，即便调用只选值分支。只留下 return_value(optional<int>)，两条路径分别交 nullopt 和7，明确由同一个协议保存。 | 1 分。[co_return 42 怎样把完成结果交给调用者？](index.html#ch37-18) · [补齐 promise_type，让第一个协程跑起来](index.html#ch37-02) |
| 拆开固定的网格尺寸后，什么时候能用 static_assert | C++26 | N5050 允许 constexpr 结构化绑定，断言成立且运行输出6。改 const 时隐含对象不能在该断言中提供元素值。C++23 用 constexpr pair 后直接读 first 和 second。 | 0 分。现有结构化绑定解释底层对象、成员和寿命，未讲 C++26 允许 constexpr 或 const 不等价于 constexpr。 |
| 手写复制构造时，为什么重试次数恢复成默认值 | 对象与资源 | 当前自写复制中只构造 name，基类 Settings 默认初始化得到重试次数1。显式写 Settings(from) 或默认化整个拷贝都会复制基类，得到4。 | 0 分。现有逐成员复制和基类构造介绍未给出两个构造入口的基类对照。 |
| 先清理路径里的点点，程序会不会换一份配置 | 标准库 | 保留原路径时 current 先解析到 archive/run，后续 .. 回到 archive，读 archived；词法先消掉 current/.. 则读 live。用 canonical(p) 对原路径解析，得到保留第一种目标的绝对路径。 | 0 分。未找到对现有路径执行 canonical 的约定及符号链接之后的点点行为。[path 组件：/ 与 += 为什么得到不同路径？](index.html#ch29-08) |

本轮替换 0 道题；原题与替换原因保留。

### 第 58 轮 · 7/10

| 题目 | 主考域 | 独立解答 | 冻结课件依据及缺口 |
|---|---|---|---|
| 配置未找到时，为什么走不到写 missing 的分支 | 语言基础 | 无花括号时 else 绑定内层尚未匹配的 if。外层条件假时什么也不执行；找到且校验失败时错误地返回 missing。对外层真分支加括号，将缺失和无效分别处理。 | 1 分。[嵌套 if：花括号怎样改变 else 的归属？](index.html#ch05-16) |
| 已经用了 nothrow new，为什么校验异常仍离开工厂 | 对象与资源 | 非抛分配返回空即不构造对象，工厂判空报告分配失败。若构造抛配置异常，匹配的释放函数回收存储，异常仍向外传播，应单独捕获。成功后立即交给所有者。 | 0 分。现有手工分配及构造异常没有这条标准非抛分配的空路径。[分配与构造：管理两层生命周期](index.html#ch17-17) |
| 队列已经选定元素类型，为什么不能传进有名字的字符串 | 模板与泛型 | T 已经是 std::string，调用 add 无新推导，参数只接右值。改为 T value，左值先复制初始化形参，再移动进队列，临时对象也可传入。 | 1 分。[转发引用与普通右值引用：检查 T 是否在当前调用推导](index.html#ch19-10) · [函数里加一，原变量为什么没变？](index.html#ch06-03) · [Rule of Zero：让资源成员管理自己](index.html#ch14-03) · [移动：允许接管资源，别猜原值](index.html#ch14-02) |
| 只删除向量末项时，为什么 erase 仍要求元素能赋值 | 标准库 | const 数据成员使隐式赋值被删除，erase 的 MoveAssignable 要求不会因为尾段前移零个元素而消失。非空向量用 pop_back，只删除最后一个，剩17和19。 | 0 分。已有 erase 移动后继元素和失效规则，未讲不可赋值时即使不移动元素也不满足契约，以及末项入口。[const 成员：能拷贝构造，为何不能赋值？](index.html#ch16-07) |
| 升级编译标准后，为什么预编译头一载入就报错 | 工程实践 | 生成 C++20 PCH 成功，C++23 加载 AST 时因语言模式不同拒绝，未到链接。分别生成两份 PCH，让选项一致的编译命令选择其一，C++23 版本可运行。 | 0 分。冻结课有模块 BMI 和增量构建，无 Clang PCH 的语言模式校验。 |
| 两个工作线程都由 jthread 管理，退出时为何仍会互等 | 并发 | b 后构造先析构，它只停止 b，然后等待 b 完成。b 需要 a 的许可，而 a 没收到请求；先对两者发出各自停止请求再等待即可。 | 1 分。[异常展开：已构造的所有者仍会释放](index.html#ch13-08) · [thread 与 jthread：等待、析构与合作停止](index.html#ch35-01) |
| 等待器的函数体是空的，为什么用于最终挂起仍编译失败 | 协程 | 只给 final_suspend 标 noexcept 不够，调用 await_suspend 的宣告仍可能抛。给该成员加 noexcept，仍在最终点暂停并由任务所有者销毁。 | 1 分。[函数体跑完以后，帧还能留下吗？](index.html#ch37-04) |
| 回调换成 copyable_function 后，注销过的槽还能用异常兜底吗 | C++26 | nullptr 赋值使包装器无目标。空 std::function 调用抛 bad_function_call；copyable_function 调用前先按 bool 检查目标，空时返回或执行回退。没有执行空的 copyable_function。 | 1 分。[copyable_function：拥有并复制回调状态](index.html#ch41-24) · [std::function：拥有闭包，不等于始终可调用](index.html#ch31-12) |
| 写入函数已准备返回 true，何时才能确认文件关闭成功 | 标准库 | 返回值在局部流析构前确定，调用方仍收到 true。显式调用 close 后检查流状态，默认异常掩码下关闭失败会把 failbit 留在流中，布尔判断为 false。 | 1 分。[RAII：用对象生命周期管理资源](index.html#ch13-01) · [阶段练习：完整记录解析与文件往返](index.html#ch23-20) · [遇到 EOF 仍可能读成功：eof、fail 与 bool](index.html#ch22-11) |
| 批次能用花括号直接创建，为什么传给 make_unique 就报错 | 模板与泛型 | 指定 Batch 只确定目标类型，转发参数包的类型仍需从实参推导，裸列表缺少可推导类型。显式构造 initializer_list<int> 后推导成功，调用原构造。 | 1 分。[转发的前提：花括号列表为什么推导不出 T？](index.html#ch19-22) |

本轮替换 2 道题；原题与替换原因保留。

### 第 59 轮 · 4/10

| 题目 | 主考域 | 独立解答 | 冻结课件依据及缺口 |
|---|---|---|---|
| 按批上传时，为什么最大记录数会算出零批 | 语言基础 | 9项两种都得2。32位 unsigned 的最大值加7按模回绕到6，第一种再整除8得到0。分开求商并在余数非零时补一批，得到536870912。 | 1 分。[有符号范围与无符号模运算](index.html#ch02-06) · [负数整除与余数：商往哪里截断？](index.html#ch04-14) |
| 把队列交给 std::move，循环里就能接管每份资源吗 | 对象与资源 | move(queue) 没有将普通迭代器的元素表达式改成右值，按值声明试图复制 unique_ptr 而失败。views::as_rvalue 允许逐项移动，输出7、9、2 0 0。两个空槽保留，移出的资源在各次循环结束时销毁。 | 0 分。已有 move 本身只转换表达式及独占移动结果，未讲 as_rvalue 如何改变范围的解引用结果。 |
| 可写游标可以复制，为何转成只读游标却报私有访问错误 | 模板与泛型 | 同类型 same 调用隐式复制，属于同一个特化。reader 的转换构造属于 Cursor<const int>，默认无权读 Cursor<int> 私有字段。加模板友元允许所有特化相互访问，输出7 7。 | 0 分。已有普通友元及类模板各特化示例，未讲模板友元的授权范围和跨特化私有访问。 |
| 重试队列用小于号比较，为什么先拿到最晚到期的任务 | 标准库 | 小于号让字典序最大的二元键先出，顺序101、103、102。改大于号得102、103、101，同时满足截止时间和序号规则。 | 0 分。现有 tuple 讲绑定、类型和下标，未讲关系运算按字段的顺序。[priority_queue：怎样让最小值先取出？](index.html#ch25-19) |
| 依赖头里的未使用参数，为什么换包含选项就能构建 | 工程实践 | 普通 -I 会报告第三方头的 unused parameter，-Werror 提升为错误，停在编译阶段。改用 -isystem ，该头内此类警告默认被抑制，程序输出48。 | 0 分。已有引入目录和真实编译诊断，未教 Clang 的系统头选项与 -Werror 的组合。 |
| 原子扣减重试成功了，为什么却少了两个名额 | 并发 | 首次 CAS 失败将 expected 更新成5。复用旧 desired=3 会多扣一个，第二次输出1 5 3。重新计算 desired=4 才只扣一个，输出1 5 4。 | 1 分。[compare_exchange：失败更新 expected 与循环](index.html#ch36-07) |
| 首张对账页已交出，下一页如何取决于调用方回执 | 协程 | 每条路径先交出第1页并暂停，记录1 false。第二次恢复时 await_resume 读取回执。假时直接结束到最终暂停，记录1 true。真时推进到第2个 yield，记录2 false。 | 1 分。[co_yield：一次调用，逐个交出多个值](index.html#ch37-21) · [co_await 表达式怎么得到一个值？](index.html#ch37-12) · [函数体跑完以后，帧还能留下吗？](index.html#ch37-04) |
| 固定容量清单还有空位，为什么预留四项会失败 | C++26 | capacity 一直是2且 size 一直是1。reserve(2) 无效果，输出 ok 1 2 7。reserve(4) 请求超过固定容量，抛 bad_alloc，输出 full 1 2 7。 | 0 分。已有固定容量、尝试插入和尾追加，未讲 reserve 的精确失败条件及异常类型。 |
| 重试间隔已经改成 10，为何外层仍可能读到 5 | 语言基础 | 按值捕获的 Retry 是独立参数，改成10后 throw; 仍重抛原异常，外层读5。按引用捕获写原异常对象，外层读10。 | 0 分。已有按基类引用保留动态类型和切片提醒，未具体说明同类型按值和可写引用对重抛字段的影响。[重抛异常：保留原来的动态类型](index.html#ch17-16) |
| 跳过标题前的换行后，为什么空标题也消失了 | 标准库 | ignore 只清除数量行剩余内容，下一空行仍读取成功，输出 []、[Draft]、2。ws 一直跳过两次换行，只读到 Draft，EOF 后下一 getline 失败，输出 [Draft]、1。 | 1 分。[getline 与 >>：明确分隔符消费](index.html#ch23-09) |

本轮替换 5 道题；原题与替换原因保留。

### 第 60 轮 · 5/10

| 题目 | 主考域 | 独立解答 | 冻结课件依据及缺口 |
|---|---|---|---|
| 快照校验失败后，为什么恢复函数仍返回成功 | 语言基础 | 先执行左侧检查及其副作用，检查失败值被丢弃。右侧常量1才是表达式结果，转换为 true。需要检查失败就直接交付检查返回值。 | 1 分。[逗号怎样保证先加一、再计算？](index.html#ch06-11) · [bool 转换看零值，不看正负](index.html#ch02-01) |
| 最后一个所有者已释放，为什么大对象的分配还在 | 对象与资源 | 最后一份强所有权清掉后对象析构，其观察者过期。若实现合并分配，弱引用活着时控制块和整块分配都保留，最后弱引用释放后归还。将对象资源和控制块分开分配可以早释放对象的存储。 | 0 分。冻结课讲对象和弱观察者寿命，未教合并存储及最后弱引用的归还时点。[shared_ptr：多个所有者共享生命周期](index.html#ch13-05) · [weak_ptr：观察共享对象，但不延长生命](index.html#ch13-06) |
| 更新主阈值后，为什么只是把引用切到了备用阈值 | 模板与泛型 | CTAD 让 first 成为包装器，赋另一个包装器会改绑。make_pair 展开为 int&，给 first 赋值是对原主阈值写入。保持包装器写其对象时用 first.get()。 | 1 分。[pair 的 CTAD 和 make_pair，谁会展开 std::ref？](index.html#ch31-06) · [reference_wrapper：复制一个包装，为什么仍改到同一个 int？](index.html#ch31-01) |
| 读取器写了一部分再失败，怎样保住旧的导出名称 | 标准库 | 回调返回0即让当前操作的字符串成为空串，失败不能从这个值恢复旧名。把操作放在独立候选上，依据解析状态仅在成功时提交；成功输出空也能明确提交。 | 1 分。[resize_and_overwrite：回调返回多少字符才有效？](index.html#ch22-09) · [强异常保证：先准备候选，再提交](index.html#ch17-15) |
| 两个目录编出的检查程序为何记录不同源码路径 | 工程实践 | __FILE__ 在编译的预处理阶段写入当前文件名，启动目录不修改已生成字符串。分别把各自绝对根目录用 Clang -fmacro-prefix-map 映射到 .，两套程序均打印 src/check.cpp。 | 0 分。已有工作目录对相对数据访问的说明，未讲 __FILE__ 和路径映射编译选项。 |
| 已经在读取前 join，为什么状态引用仍传不进线程 | 并发 | 原线程入口的 int& 不能绑定保存的值参数，哪怕调用方随后 join 也无法编译。用 std::ref(status) 明确借用并保持 status 活到 join 返回，之后读取写入的状态。 | 1 分。[thread 参数：按值、std::ref 与移动所有权分别传了什么？](index.html#ch35-03) · [thread 与 jthread：等待、析构与合作停止](index.html#ch35-01) |
| 检查等待结果的类型后，怎样仍然更新原槽位 | 协程 | decltype 的操作数不求值，co_await 在那里不允许。用 decltype(auto) result = co_await Ready{slot};，再对 decltype(result) 断言。这样 result 是 int&，赋值把原槽改为80。auto 会只改副本。 | 0 分。已有等待时点与结果类型，未讲等待表达式不得出现在 decltype 操作数。[await_transform：没有等待器成员的 Token 怎样被 co_await？](index.html#ch37-14) |
| 恢复器可以改私有字段，派生的巡检器为何仍读不到 | C++26 | friend Operators... 授权 Restore 和 Check，先写入并读到8。派生的 RetryInspector 不会继承权限。把它也加入恢复日志模板实参后，访问合法并读8。 | 0 分。已有独立友元和包展开，未讲 friend 类型列表的语法及展开语义。[friend 与 ADL：非成员接口也能靠实参被找到](index.html#ch15-06) |
| 从清单末尾撤销时，空清单和撤销首项后各会发生什么 | 语言基础 | 空表从 size()-1 得最大无符号数，条件依然成立而将越界。非空处理到0后同样回绕。改为从 size() 开始，i>0 时访问 i-1，再递减。 | 1 分。[倒序遍历时，怎样让下标循环正常退出？](index.html#ch05-09) · [分配元素前，怎样判断输入数量能否使用？](index.html#ch25-22) |
| 切换候选配置抛异常后，变体还能读回旧的重试次数吗 | 标准库 | 移动赋值要切换不同备选项时，旧 int 销毁，构造新项抛出后目标无值。get_if<int> 为空指针，之后 emplace<int>(42) 才重建状态。 | 0 分。已有 emplace 失败后两种允许状态，未讲此处移动赋值的确定保证。[variant 原地构造失败后，怎样重新建立可读值？](index.html#ch28-16) |

本轮替换 0 道题；原题与替换原因保留。

### 第 61 轮 · 4/10

| 题目 | 主考域 | 独立解答 | 冻结课件依据及缺口 |
|---|---|---|---|
| 少写一个逗号，检查项清单为什么照样能编译 | 语言基础 | 相邻串字面量在翻译时连接；少了分隔初始化项的逗号，因此只有 schemaquota 和 storage。加逗号后有 schema、quota、storage 三项。 | 0 分。已有字符数组由字符串内容决定总长的实例，未教用花括号初始化一组非字符数组元素时怎样确定界限。[相邻字符串在翻译阶段拼接](index.html#ch04-07) |
| 工厂收到会话配置和已打开的会话时，分别会移动几次 | 对象与资源 | make_unique<Session>(7) 直接用整数构造被管对象。传 Session{7} 时先构造一份临时对象，再由工厂转发为将亡值触发移动。源临时在创建语句末尾销毁，因其编号已清零，没有释放日志。 | 0 分。冻结课展示 make_unique 直接构造、移动和临时寿命，未连接工厂的转发规则及该精确对照。[dynamic_format：怎样使用运行中取得的格式字符串？](index.html#ch41-21) |
| 复制入口通过了泛型探测，为什么真正复制才报错 | 模板与泛型 | 无约束的复制声明让 A 的未求值探测为真，实际复制才实例化 vector 的复制并失败。B 的约束因元素不可复制而挡住候选，探测为假。C 的 int 可复制，探测为真。 | 1 分。[requires 检查失败：模板里得到 false，具体表达式为什么会报错？](index.html#ch21-14) · [模板定义与实例化：声明可见不代表能生成实现](index.html#ch21-01) · [requires 表达式：检查可用操作](index.html#ch20-02) · [转移 unique_ptr 的所有权](index.html#ch13-04) |
| 扫描日志能找到工单号，为什么提交字段却要判失败 | 标准库 | 完整字段的日志与提交匹配都为真。加前后文字后，regex_search 仍能找到 JOB-42，regex_match 要求覆盖整个输入，因此为假。 | 1 分。[regex：整段匹配、局部搜索与替换](index.html#ch23-15) |
| 同一目录同时提供两种库，链接选项会让程序读到哪个配额 | 工程实践 | 题设 Apple ld 在同目录可选两份库时，-lquota 选动态库，输出8并记录配额库依赖。显式 libquota.a 从对应归档提取实现，输出3，otool 没有该动态依赖。 | 0 分。冻结版有归档成员提取与动态库启动的独立规则，没有这个库名搜索优先级和显式静态路径的对照。 |
| 先注销停止回调和先请求停止，审计值会一样吗 | 并发 | 先注销时，首次请求仍设停止标志，但回调未运行，join 后为1 0。先请求时，回调写入7再注销，join 后为1 7。 | 1 分。[stop_callback：停止已申请，注册时会发生什么？](index.html#ch35-02) · [thread 与 jthread：等待、析构与合作停止](index.html#ch35-01) |
| 协程分支已经在编译期关闭，为什么仍使用 promise 返回对象 | 协程 | 普通函数走直接构造，记录 direct。即使 co_return 在 if constexpr(false) 内，另一个函数仍属于协程，调用端收到 promise 创建的对象。返回协议允许自然结束。普通 return 在协程体不合法。 | 0 分。课程解释协程的关键词和普通 return 限制，未明确丢弃语句仍参与协程识别。[调用者收到的对象从哪里来？](index.html#ch37-03) · [补齐 promise_type，让第一个协程跑起来](index.html#ch37-02) · [co_yield：一次调用，逐个交出多个值](index.html#ch37-21) |
| 更换函数指针变量后，两个 function_ref 各会调用谁 | C++26 | 直接绑定函数指针时保存构造时的指针值，得到4。另一个包装借用闭包，闭包每次读取 selected，重选后得到9。两次调用都发生在闭包和配置存活期间。 | 0 分。冻结和借用章节讲对象的寿命，没有说明函数指针按值绑定的重载。[function_ref 构造：接受目标，不代表延长它的寿命](index.html#ch41-19) |
| 权限字符串的第 2 个位置，为什么不是编号 2 的位 | 标准库 | 八位文本索引 2 对应位5，文本查询真，位2查询假。文本索引5对应位2，文本查询假，位5查询真。位置映射是7减i。 | 0 分。课件有文本至位串的映射，未讲 bitset 的按位查询成员。[C++26 bitset 从 string_view 读哪几个字符？](index.html#ch41-39) |
| 把有正有负的调整量减半，右移和整除会得到同一个数吗 | 语言基础 | -3 右移得到-2，除2得到-1。3两者都得1。若要求向0截断应除2。 | 1 分。[负整数右移和除以 2 的幂，结果为什么不同？](index.html#ch04-17) · [负数整除与余数：商往哪里截断？](index.html#ch04-14) |

本轮替换 0 道题；原题与替换原因保留。

### 第 62 轮 · 3/10

| 题目 | 主考域 | 独立解答 | 冻结课件依据及缺口 |
|---|---|---|---|
| 输入真的以 0xFF 开头，读取器为什么把它当成结束 | 语言基础 | 先用 int 接收 fgetc。有效字节255与 EOF=-1 可区分；先窄化到有符号8位会把255变成-1，先转无符号8位则把 EOF 也变成255。拿到有效字节后才转 unsigned char，若要区分输入结束和读取错误再查流状态。 | 0 分。冻结课讲字符宽度及其他 IO 接口，没有 fgetc 的返回合同。 |
| 关闭回调重入 reset 时，怎样只释放一次旧句柄 | 对象与资源 | 把原值用 exchange 保存到局部，成员先设为-1，条件为真才调用关闭。旧版本回调重入时仍可看到有值并重复关闭，新版本重入时看到空状态。 | 1 分。[Rule of Zero 练习：组合成员的拷贝和移动](index.html#ch16-09) · [if 与 switch 的初始化语句](index.html#ch05-07) |
| 重试策略有默认值，为什么省略它仍然推导失败 | 模板与泛型 | 没有传策略实参时，不从该函数默认实参推导 Policy。写 class Policy = DefaultRetry 补充模板类型，省略实参得到1；显式给闭包时推导其类型，得到3。 | 1 分。[默认模板实参与非类型参数：默认值也成为类型身份](index.html#ch21-02) |
| 模拟器重设种子后，为什么首个抽样仍沿用上一轮 | 标准库 | seed 只重置随机引擎。当前 libc++ 的 normal_distribution 尚存上一轮产生的另一抽样，因此可在引擎不推进时返回旧状态贡献。seed 后再 reset 分布，或两者都重建。具体缓存及小数不是标准承诺。 | 0 分。冻结课未讲随机分布的重置规则。 |
| 目录里多了一个 start 文件，为什么启动命令被 Make 跳过 | 工程实践 | 作为普通目标，若同名文件比 launcher 不旧，make 跳过启动配方。用 .PHONY: start，将 launcher 留作普通文件依赖；同名 start 文件不再阻断启动。 | 0 分。冻结课的构建工具部分有 CMake 与增量依赖，没有 GNU Make 此规则。 |
| 第二次请求停止已返回，旧会话的清理完成了吗 | 并发 | B 能先返回 false，闸门未开时完成状态仍为假。首次成功请求已经建立状态，回调在 A 的调用中同步执行。等待 A join 或独立完成信号后才启动下一会话。 | 1 分。[stop_callback：停止已申请，注册时会发生什么？](index.html#ch35-02) · [promise 就绪：怎样发布此前对普通对象的写入？](index.html#ch35-09) |
| 同一个等待点换到恢复任务后，为什么收不到协程句柄 | 协程 | 恢复任务的 promise 与原任务不同，不能将 coroutine_handle<OtherPromise> 当作 coroutine_handle<OldPromise>。当前等待器不访问 promise 可接 coroutine_handle<>；两任务先挂起，恢复后才计算等待结果。 | 0 分。冻结课讲无类型句柄和查询类型，但未明确 await_suspend 调用时传当前 promise 的有类型句柄。[移动 Task：空句柄与帧的独占销毁契约](index.html#ch37-09) · [co_await 表达式怎么得到一个值？](index.html#ch37-12) |
| 升级到 C++26 后，两份原生数组该怎样核对内容 | C++26 | 严格 C++26 不接受两个原生数组直接比较。C++23 走两个首指针的比较并已弃用。若显式让一边为指针，剩下的数组仍可转换，比较得到地址差异。用 ranges::equal 同时比较两份长度和各项。 | 0 分。现有课件讲数组衰减和地址关系，未教内建数组间比较的版本变更。[equal：只比前缀，还是比较两份完整清单？](index.html#ch26-09) |
| 两个批次各用一个内存池，为什么不能直接 splice 到活动队列 | 标准库 | 先用 get_allocator() 比较实际实例是否相等。相等可转移节点；不等时，例中的 int 可一次性复制插入目标，成功后才 clear 源。插入抛出时此调用无效果，源条目仍在。 | 0 分。冻结课只提示要满足分配器等前提，未说具体是要求两个 allocator 值相等。[强异常保证：先准备候选，再提交](index.html#ch17-15) |
| 枚举新增状态后，怎样让漏写分支在 Clang 构建时失败 | 工程实践 | 用 -Wswitch-enum 与 -Werror=switch-enum，使即便配置 default 也诊断缺少具名成员 blocked。补对应 case，保留 default 处理例如底层值255。 | 0 分。冻结版讲 switch 标签与诊断工具，未讲这项实际构建警告。[switch 与 break：离开分支](index.html#ch05-05) · [enum 与 enum class：名字在哪里，值怎样转换？](index.html#ch11-07) |

本轮替换 1 道题；原题与替换原因保留。

### 第 63 轮 · 4/10

| 题目 | 主考域 | 独立解答 | 冻结课件依据及缺口 |
|---|---|---|---|
| 升级到 C++20，UTF-8 横幅还能返回 string_view 吗 | 语言基础 | C++20 的 u8 字面量是 char8_t 数组，不能构造元素为 char 的 string_view。返回 u8string_view 后，水字的三个 UTF-8 单元使 size 得到3。 | 1 分。[char8_t 与 UTF-8 代码单元](index.html#ch23-05) |
| 接收缓冲改用 make_unique_for_overwrite 后，哪些默认值还能读 | 对象与资源 | make_unique 无实参时做值初始化，retries 为0。make_unique_for_overwrite 执行默认初始化，version 的默认初值生效，retries 必须由接收先写入。给定已写4，第二行为4 1。接收失败不读取尚未写的字段。 | 0 分。课件有普通默认初始化、值初始化及 make_unique，但未教 make_unique_for_overwrite 的语义。[初始化形式与 most vexing parse：声明先按语法解释](index.html#ch16-05) |
| 保存 span 时需要一份副本，能给存储类型别名单独写偏特化吗 | 模板与泛型 | 不能给 using 别名模板做偏特化。用类模板 StoreType 的 std::span<T,N> 偏特化选择 vector<remove_cv_t<T>>，别名统一取嵌套类型。 | 1 分。[别名模板：简化类型名字，不创建新的类型](index.html#ch21-05) |
| 清单只剩三条，要求前进五步时怎样知道还欠几步 | 标准库 | 到 end 只需走三步。三参数 ranges::advance 停在 end 并返回2。两参数前进5会超过有效范围，不能先走再判断。 | 0 分。冻结课解释尾迭代器和范围边界，未教该重载及返回值。 |
| 新增的扩展源文件已经存在，为什么增量构建仍缺符号 | 工程实践 | 首次配置时新源不存在。只增加文件和调用，不会让原先计算出的 glob 清单更新，调用目标文件生成后在链接丢 extension_limit。把文件明确列给 add_executable 后重新生成规则，运行输出7。 | 0 分。已有生成头命令和增量产物检查，未教 CMake 源文件 glob 的配置时列表。 |
| 后台线程拿到主线程缓存的地址后，会改哪一份 thread_local | 并发 | 直接使用变量名访问当前线程的缓存，后台赋值后值为8。捕获的指针仍指主线程存活的对象，写成9。join 后输出9 8。若删除跨线程指针写，主线程值仍3，输出3 8。 | 1 分。[四种存储期：自动、静态、动态与线程](index.html#ch35-05) · [thread 与 jthread：等待、析构与合作停止](index.html#ch35-01) |
| 缓存条目同时有成员和自由 co_await，读数会走哪个 | 协程 | 没有 await_transform，成员和自由 operator co_await 都参与对同一个实参的选择。两项同为匹配的精确候选，诊断歧义。只保留自由实现输出7，只保留成员实现输出3。 | 0 分。已有成员运算符和 await_transform 的先后，未教该运算符成员与非成员同时参与的选择。 |
| 把默认搜索半径改成 constexpr，为什么要用 hypot | C++26 | N5050 的双参数 std::hypot 可以在常量表达式内使用。得到约1.4142e200，断言通过，输出1。手写平方在 binary64 中超出范围，不能形成同一有限常量。 | 0 分。冻结课比较运行时 hypot，未讲 C++26 版本的 constexpr 支持。[舍入与稳定计算：floor、trunc、round、hypot 各解决什么？](index.html#ch30-09) |
| 把 1.0 写进二进制字段时，哪种转换会保留浮点位模式 | 标准库 | static_cast 进行数值转换得1。假定 binary32 和等宽目标，bit_cast 保留位模式，按十六进制显示3f800000。实际协议写入字节仍要使用协议规定次序。 | 1 分。[bit_cast：1.0 为什么会读出一个很大的整数？](index.html#ch30-16) |
| 报表窗口有 begin 和 end 字段，为什么范围 for 跳过自由函数 | 语言基础 | 同时找到类内 begin 和 end 的名字就尝试成员调用。它们是字段，因此编译失败；只改名一个后，类内不再同时满足，走 ADL 找到自由函数，打印20、30。 | 0 分。已有原生数组和容器范围 for，无类内同名字段影响查找及回退规则。 |

本轮替换 1 道题；原题与替换原因保留。

### 第 64 轮 · 5/10

| 题目 | 主考域 | 独立解答 | 冻结课件依据及缺口 |
|---|---|---|---|
| 八个状态位都到齐了，检查为什么还说缺项 | 语言基础 | uint8_t 先提升为 int，取反含额外高位，两次直接与零比较都为假。随后显式转回 uint8_t，保留低八位，满掩码得到零，不满得到非零。 | 1 分。[整数提升发生在小整数运算之前](index.html#ch04-08) · [位掩码与合法移位](index.html#ch04-13) · [有符号范围与无符号模运算](index.html#ch02-06) |
| 快照成员禁用移动后，检查点为何仍接受右值 | 对象与资源 | Checkpoint 的隐式默认化移动因 Snapshot 的已删除移动而不可用，从重载中忽略。右值走外层 const 引用复制，成员复制一次。保留默认构造和复制，再显式声明 Checkpoint(Checkpoint&&)=delete 时，删除候选仍匹配右值并使之报错。 | 1 分。[六个特殊成员：构造新对象与修改旧对象](index.html#ch16-06) · [析构声明会抑制隐式 move，trait 却可能仍为 true](index.html#ch16-10) |
| 给只读指针加缓存后，路由表为什么实例化失败 | 模板与泛型 | A 匹配缓存指针得1，B 匹配只读指针得2，C 同时匹配两个却无唯一更专门者。应在其使用前加入 Route<const T*,true>，这次从精确交集取得3。 | 0 分。冻结讲单轴更特化可胜出，未解释备选在不同参数各自更严格时，如何用交集解决。 |
| 错误编号相同，为什么权限恢复分支仍然没走 | 标准库 | 两个 code 的 category 不同，即使数值相同也不等。改与 make_error_condition(permission_denied) 比较，会触发类别映射并得到真，原 code 仍保有自己的 wire 来源。 | 0 分。冻结课讲 error_code 报错和分支，未教跨类别的 error_condition 对等调用。 |
| 两份目标文件都能编译，为什么仍然缺少 Event 的类型信息 | 工程实践 | 两个翻译单元能独立编译，但 main 的动态检查需要 Event 类型信息。恢复库源去掉 -fno-rtti 后重编，此构建提供了缺失 typeinfo，再链接并运行7 19。 | 0 分。已有 dynamic_cast 需要 RTTI，未讲不同对象文件选项不一致时的链接诊断和应重编哪个单元。 |
| 明细组装失败后，为什么监控里还出现半条日志 | 并发 | detail 抛出使已写 id=7 的同步流先析构。其缓冲尝试发布，之后 catch 中另一同步流提交 error 行，因此实际 id=7 后紧跟 error。先完整组装局部文本，组装成功后才交给同步流。 | 0 分。冻结版讲 flush 与显式 emit，未教析构自动发布造成半条记录。[异常展开：已构造的所有者仍会释放](index.html#ch13-08) |
| 等待票据时，为什么拿到的是兼容入口的默认号 | 协程 | 可见且适用的自由 operator co_await 返回保存9的等待器，因此观察9。移除它后，票据自己提供完整的等待器三方法，直接读取5。 | 1 分。[两次 co_await 使用同一个等待器吗？](index.html#ch37-15) · [await_transform：没有等待器成员的 Token 怎样被 co_await？](index.html#ch37-14) |
| 编码标签换了写法，恢复时怎样继续识别 UTF-8 | C++26 | u_t-f.0008、UTF-8 依照 N5050 的名称比较都能命中 UTF-8，另一编码拒绝。mib 表示匹配的注册编码，name 保留 u_t-f.0008 的原拼写。 | 0 分。冻结课有 UTF-8 字符类型说明，未讲发现的运行环境编码标签比较。 |
| 写了四个有效字符，为什么文本仍然带着第五位 | 标准库 | 返回 n=5 得 abcd#，长度5。改返回 written=4 得 abcd，全部为连字符时返回0，结果空。被保留的每个字符都有确定值。 | 1 分。[resize_and_overwrite：回调返回多少字符才有效？](index.html#ch22-09) |
| 重试导入器构造完成后，为什么还保存着普通配额 | 对象与资源 | 基类构造阶段调用基类实现，初值为2。完整对象在 restore 时重新虚分派到派生实现，改为7。若要求构造完成即可读7，由派生构造显式把7传给基类初始化成员。 | 1 分。[构造析构中的虚调用：只到当前阶段的类](index.html#ch16-02) · [构造函数：创建时建立不变量](index.html#ch12-02) |

本轮替换 2 道题；原题与替换原因保留。

### 第 65 轮 · 2/10

| 题目 | 主考域 | 独立解答 | 冻结课件依据及缺口 |
|---|---|---|---|
| 连续两轮扩大配额，合并为一次赋值会多出几个名额 | 语言基础 | 每次 *= 先把 int 转为 double 参与计算，再把这一次结果转回 int。5 乘 1.5 得7.5写7，7 再乘 1.5 得10.5写10。只在 5×1.5×1.5 的末尾写回则得11。 | 0 分。已有数值赋值转换和自定义加法，未解释这类混合算术及复合乘法每轮写回。[显式转换：把转换意图写出来](index.html#ch03-03) |
| 压紧队列时把首项移回原位，票号和名称都能保留吗 | 对象与资源 | 隐式移动赋值依次处理 name 与 ticket。unique_ptr 自移动保持所保存指针，所以保证9；string 保持有效但内容未指定。别名检查跳过整次赋值后保证9 ready。 | 0 分。课件解释普通移动后的源、目标状态和用户自移动守卫，未给这两个标准类型的自别名后置条件。 |
| 读取器收到带两种基类的记录时，怎样选定读数类型 | 模板与泛型 | 单个 Reading<int> 基类参与类型推导，得到7。混合来源有两个可推导基类，省略模板实参会失败。明确 T=long 后只需按该目标做正常基类引用转换，得到10。 | 0 分。冻结课讲继承及常见推导位置，未讲从派生类尝试基类推导并要求唯一结果。 |
| 任务还没收到编号，变体怎样先表示等待 | 标准库 | 默认初始化第一项 monostate，index 为0。emplace<Request>(42) 构造 index1 的请求，记录1 42。删掉 monostate 后首项 Request 不可默认构造，variant 的无参入口不可用。 | 1 分。[默认构造：optional、expected、variant 都是空吗？](index.html#ch28-18) · [variant 原地构造失败后，怎样重新建立可读值？](index.html#ch28-16) |
| 生成的源码需要指定语言，为什么目标文件也被当成源码 | 工程实践 | -x c++ 的作用延续，helper.o 也被当成源码。用 -x none 解除设置，后续已生成对象文件按普通链接输入处理，程序输出8。 | 0 分。冻结课讲源文件和目标文件阶段，未教这一选项的顺序作用。 |
| 异步读数抛错时，提交和领取各能接到哪种异常 | 并发 | launcher 在提交时按值保存 Job，复制抛7，调用未返回。cref 版本保存借用，线程运行原对象并抛9，异常存入共享状态，在 get 处重抛。 | 0 分。冻结课给 deferred 的衰减复制时点及 async 结果异常，未讲显式 async 的提交端复制失败。[reference_wrapper：复制一个包装，为什么仍改到同一个 int？](index.html#ch31-01) · [promise、future 与 shared_future：交付和观察](index.html#ch35-08) |
| 任务改成立即执行后，返回对象里的初始快照会更新吗 | 协程 | get_return_object 先把0复制进返回对象。初始挂起版首次0 0，恢复后0 7；立即执行版调用返回前 promise 已交付7，两次都0 7。 | 1 分。[调用者收到的对象从哪里来？](index.html#ch37-03) · [能先拿到任务，稍后才执行函数体吗？](index.html#ch37-05) · [co_return 42 怎样把完成结果交给调用者？](index.html#ch37-18) · [函数体跑完以后，帧还能留下吗？](index.html#ch37-04) |
| 升级到 C++26 后能直接按文字查找引用包装器吗 | C++26 | N5050 的比较重载让引用包装对象可与底层 string 按值比较。ranges::find 返回命中第一个包装的迭代器，读取并修改通过 get 指回原对象，打印 draft 和 done。C++23 用 get 投影后匹配底层值。 | 0 分。已有借用、get 与隐式引用转换，未讲 C++26 新比较重载。 |
| 每批货开始前和结束后，仓库已占用多少位置 | 标准库 | 独占前缀把初值10加上本项之前的批次数，得到10 12 13。包容前缀也加本项，得到12 13 16。 | 0 分。冻结版已有无初值的包含式及有初值的排除式，没有说明包含式也能接收初值及这个重载如何计入初值。[扫描与差分：包含当前项和排除当前项有何区别？](index.html#ch30-04) |
| 两个校验器签名一样，去掉一元加号后还能推导数组类型吗 | 模板与泛型 | 各 lambda 虽参数和返回同形，闭包类型不同。无捕获时一元 + 转到相同函数指针类型，array 才统一推导，结果0 1 1 0。移除 + 后类型不同；带捕获时 + 无适用转换。 | 0 分。现有闭包转换例没有结合一元加号和 std::array 同类型推导条件。 |

本轮替换 2 道题；原题与替换原因保留。

### 第 66 轮 · 3/10

| 题目 | 主考域 | 独立解答 | 冻结课件依据及缺口 |
|---|---|---|---|
| 两笔额度连着赋值后，哪笔丢了小数 | 语言基础 | requested = (effective = 2.75) 中内层把值截断为2，结果仍指向 effective，从它给 requested 得2.00。有效值在外层的写法先给 requested 原值，然后转为2，输出2.75 2。 | 0 分。冻结课说每次赋值转换及表达式求值，但未讲链式赋值的结合和结果类别。[显式转换：把转换意图写出来](index.html#ch03-03) |
| 配置的复制赋值被拒绝后，活动版本号为何已经变了 | 对象与资源 | 隐式复制赋值先把 version 写成2，再试 jobs。后者抛异常后第一项已写，不会回滚。先独立校验结果再做两次不会抛的提交，拒绝时保留1 8。 | 0 分。冻结课讲成员赋值与准备再提交，缺少声明顺序及此前写入仍在的对照。[强异常保证：先准备候选，再提交](index.html#ch17-15) |
| 只调整布尔列的显示，为什么连列宽都找不到了 | 模板与泛型 | 整类的显式特化只具备该定义声明的成员，因此 bool 版没有 width。使用主模板的 Field<bool> 类形状，只单独显式特化 text 后保留 width，输出 on 8 和 3 8。 | 0 分。冻结版讲类全特化独立定义成员，未讲非模板成员函数的单独显式特化写法。 |
| 把任务索引切成降序后，原来的截止时间还能直接查吗 | 标准库 | 容器构造后若比较关系随外部配置反转，旧结构不再满足同一对键比较一致的要求，find 无保证。以按值保存方向的比较器构造另一个集合，按旧集合输入批量重建，打印9 4。 | 1 分。[排序以后，同组记录还能保留原来先后吗？](index.html#ch26-17) · [set：重复插入一个键，会增加数量吗？](index.html#ch25-08) · [强异常保证：先准备候选，再提交](index.html#ch17-15) |
| 两个 CMake 目标编译同一文件，为什么先添加的目标找不到 span | 工程实践 | report 在 CMAKE_CXX_STANDARD 为17 时创建，属性仍17。check 创建时取23。应在创建后设置已有 report 的 CXX_STANDARD，重建输出2。 | 0 分。已有特性传播与命令核对，未讲 CMake 变量与目标属性的时序。 |
| 第二个工作线程启动失败时，异常处理器能看到首个线程完成吗 | 并发 | 后续启动模拟异常后栈展开，已建 jthread 析构时发停止请求并等待，catch 可读到首任务写入的1。std::thread 若仍关联，析构时 terminate。 | 1 分。[异常展开：已构造的所有者仍会释放](index.html#ch13-08) · [jthread：自动等待线程结束](index.html#ch34-01) · [thread 与 jthread：等待、析构与合作停止](index.html#ch35-01) |
| 记录函数新增返回值后，无结果协程为什么也要改 | 协程 | void 的 record 先执行，再走 return_void。改成 int 后选 return_value，而此 promise 没有它。先显式丢弃记录函数的结果再无值 co_return，副作用仍发生一次。 | 0 分。现有课演示无操作数及非void，未讲带 void 表达式那个入口。 |
| 编译期生成路由表时，怎样保留同优先级规则的配置顺序 | C++26 | C++26 的 classic stable_sort 可用于这次常量求值，比较按 rank 降序，等价的 x 在 y 前且 a 在 b 前，因此得到 xyab。 | 0 分。冻结版只展示运行期 stable_sort。[排序以后，同组记录还能保留原来先后吗？](index.html#ch26-17) |
| 在十六进制转义后追加数字，记录字段为何缩成一个字节 | 语言基础 | a 的 A9 同属转义，长度1且唯一单元0xA9。b 先独立解码再拼接，c 用 C++23 花括号定界，二者长2并符合协议。 | 0 分。已有字面量拆分规避吞字符，未讲花括号新语法。[转义字符与字符串中的内嵌零](index.html#ch04-05) · [相邻字符串在翻译阶段拼接](index.html#ch04-07) |
| 继承构造函数后，带审计引用的工作对象为何仍构造失败 | 对象与资源 | 继承的构造入口能初始化 Worker，但没有为新增引用绑定目标，故不能直接创建对象。指定派生类构造，初始化列表分别转发给 Worker、绑定 launches，输出3 1。 | 1 分。[继承构造：基类构造可用，派生成员怎么初始化？](index.html#ch15-20) · [const 成员：能拷贝构造，为何不能赋值？](index.html#ch16-07) |

本轮替换 1 道题；原题与替换原因保留。

### 第 67 轮 · 3/10

| 题目 | 主考域 | 独立解答 | 冻结课件依据及缺口 |
|---|---|---|---|
| 金额字段加宽后，五十亿为什么仍变成七亿 | 语言基础 | 两个操作数仍是32位无符号整数时，50亿先按模 2^32 得705032704，随后扩大接收类型不能恢复。先把一侧转为64位后再乘才得到5000000000。 | 1 分。[inner_product：累加器是 long long，乘法也自动加宽吗？](index.html#ch30-03) · [有符号范围与无符号模运算](index.html#ch02-06) |
| 重排清理成员后，审计会读到会话已关闭吗 | 对象与资源 | Audit 排在 Session 后时，先析构 Audit，读1；Audit 排在 Session 前时，Session 先关闭，Audit 读0。 | 1 分。[构造顺序：先基类，再按声明顺序构造成员](index.html#ch15-11) |
| 固定计算规则改成运行时系数，原模板调用还能用吗 | 模板与泛型 | 无捕获 doubled 允许按 C++20 结构类型的值使用，得6。显式捕获的闭包不是结构类型，即便被捕值是 constexpr。把它作为普通形参可推导并保留运行时状态，得9。 | 0 分。课件讲结构类的一般条件与 lambda 的捕获状态，未教闭包结构类型取决于是否捕获。 |
| 遇到第一处时间回退，截断位置应该是哪一项 | 标准库 | adjacent_find 给回退前的20及位置1，把它当截断边界只保留10。is_sorted_until 给回退后的15及位置2，保留10和20。完全有序返回末尾。 | 0 分。冻结版的算法边界课未说明这两个具体返回位置。 |
| 只在产物目录新建一份日志，为什么重新编译了程序 | 工程实践 | 普通依赖 out 改时间戳会触发 out/app 重编。放到竖线后后，make 仍先保证目录存在，却不使用该时间决定 app 过期。 | 0 分。已有显式头依赖和伪目标，没有竖线依赖的明确语义。 |
| 旧线程已经做完，为什么直接覆盖它的句柄会终止 | 并发 | 工作函数结束仍可联结。直接移动赋值到 current 会 terminate。swap 后由 replacement 等旧线程、current 等替班。若沿用赋值，先显式 join 旧线程。 | 0 分。冻结课有 thread 析构和 jthread 移动赋值，未给普通 thread 移动赋值或交换的契约。[thread 与 jthread：等待、析构与合作停止](index.html#ch35-01) |
| 把同步读取改成协程，怎样保留开头的 auto | 协程 | 写 auto read() { co_return 7; } 会因要推导协程返回类型被拒绝。用 auto read() -> Task 指定实际类型，不再推导。返回对象为 Task，数值7交 promise。 | 0 分。冻结课讲普通 auto 推导与协程返回协议，没有指出这项限制。[co_return 42 怎样把完成结果交给调用者？](index.html#ch37-18) |
| 复制多态规则作草稿，为什么修改草稿会改到在线额度 | C++26 | shared_ptr 复制后仍共享同一个 Fixed，改草稿会使两边都读7。polymorphic 按动态类型另建 Fixed，草稿改为7，原配置仍为5。 | 1 分。[shared_ptr：多个所有者共享生命周期](index.html#ch13-05) · [polymorphic：保留动态类型的值拷贝](index.html#ch41-27) |
| 告警要连续三次失败，累计三次为什么会误报 | 标准库 | count 两组都得到三个失败，但第一组不连续。search_n 第一组得空尾段，第二组得到索引2到5的首段。 | 0 分。冻结版有搜索及计数，未讲单一值连续匹配的子范围。 |
| 把重试次数改成实例字段后，保存的选择器该怎样赋值 | 语言基础 | 静态 retries 只有同一个对象，指针是 int*，两份都读7。实例字段时取到 int Policy::*，不能给 int*。从指定对象以 .* 访问，两个字段可分别得7及3。 | 0 分。冻结课有静态成员和投影中的成员指针，未教取地址类型对照及 .* 表达式。 |

本轮替换 0 道题；原题与替换原因保留。

### 第 68 轮 · 2/10

| 题目 | 主考域 | 独立解答 | 冻结课件依据及缺口 |
|---|---|---|---|
| 为什么未知状态也进入重试分支 | 语言基础 | tag 比较只发生在忙状态字面量。对 unknown 左侧假，右侧字面量作为非空指针可信为真，整体真。应对两个字面量分别完成 tag 比较。 | 0 分。冻结课讲数组到指针和整数的 bool 转换，未讲这个裸字面量指针在条件中的结果。[逻辑或 &#124;&#124; 的短路求值](index.html#ch05-03) |
| 拒绝请求已经写入错误码，为什么占用名额没有归还 | 对象与资源 | 第一次写 error 会结束旧 Lease 生存期，却不调用它的析构。第二次错误值为9，active 仍为1，对象析构也不会再归还。按标签检查并先 destroy_at，再写错误码，只归还一次。 | 0 分。冻结课演示标量间切换并提示复杂成员，未教旧类成员不会自动析构和活动标志处理。 |
| 两个拼写相同的编译期标签为什么产生不同路由类型 | 模板与泛型 | 字面量对象不能用作指针模板实参，两个独立数组的首元素指针也不同。把字符逐项存到 C++20 结构类值实参里，字符与长度都相同才是同一类型。 | 0 分。已有 Point 结构类值实参，没有指针字面量限制和按文字等价类型。 |
| 怎样从任务堆里取走优先级最高的独占任务 | 标准库 | top 是常引用，move 保留 const，不能移动其中的 unique_ptr。可以用向量存堆，pop_heap 将旧顶移到末尾，从 back 移出，再 pop_back。输出9 4。 | 0 分。冻结课未讲 堆算法 pop_heap 结果和前缀状态。[priority_queue：怎样让最小值先取出？](index.html#ch25-19) |
| 更新供应方配置头后为什么 Make 仍然执行旧程序 | 工程实践 | -MMD 排除视为系统头的目录文件，修改它不进入 Make 依赖判断，程序仍旧。改 -MD 后要重建以刷新依赖清单，下一次改头触发重新编译，退出由8改9。 | 0 分。已有 -MMD 项目头登记及 -isystem 的诊断属性，没有两者交互及 -MD 选择。 |
| 工作线程能在自己的收尾回调中 join 吗 | 并发 | 同一线程内部尝试 join 自己的句柄会抛 system_error，对应 resource_deadlock_would_occur。由协调线程在回调结束后 join，可联结状态随成功返回变为 false。 | 0 分。冻结课讲持锁等待死锁和线程关联，未讲 self-join 的规定诊断。[thread 与 jthread：等待、析构与合作停止](index.html#ch35-01) |
| 同一任务换线程恢复后为什么重试编号又从 1 开始 | 协程 | 交替恢复时，线程局部量分别从1开始，但任务的普通局部量跨当前帧的挂起点继续存在。这些读数为1 1 1 2。按任务计数使用局部 per_task。 | 1 分。[四种存储期：自动、静态、动态与线程](index.html#ch35-05) · [跨暂停的对象寿命：下次恢复时还能读到谁？](index.html#ch37-24) · [能先拿到任务，稍后才执行函数体吗？](index.html#ch37-05) |
| 从数组长度生成索引时怎样对齐整数类型 | C++26 | 整数端点需要一致符号性，C++23 可用和 size 同型的0。C++26 indices 从同类型零开始，到 size 前结束，非空输出0:9 1:4 2:1，空输入的结果为空。 | 0 分。冻结课有有限范围和 iota 使用，未教 C++26 indices 或混合端点的诊断。 |
| 全是负数时为什么最高读数却成了正数 | 标准库 | min 是正且小，所有负数都无法更新哨兵。lowest 可作下界但本身也可能是有效值。应从 max_element 的尾位置判断空批次，非空结果是真正的-7。 | 1 分。[浮点范围：为什么 min() 取不到负下界？](index.html#ch02-09) · [算法返回位置：何时才能解引用？](index.html#ch26-11) · [用 max_element 取出第一个最高优先级元素](index.html#ch26-12) |
| 异常处理器已经退出还能把报错文字交给日志线程吗 | 对象与资源 | 出 catch 后异常对象可能销毁，what 返回的文本也可能失效。用于日志应在 catch 内复制成 string。需要保留动态异常时，在 catch 内取 current_exception 后到消费端重抛，仍按原类型处理。 | 0 分。冻结课在处理器内立即打印 what，并教异常对象借用，未教 what 指针的实际寿命条款。[线程异常：exception_ptr 交付给等待者](index.html#ch35-06) · [string_view：只读借用文本](index.html#ch22-02) |

本轮替换 3 道题；原题与替换原因保留。

### 第 69 轮 · 1/10

| 题目 | 主考域 | 独立解答 | 冻结课件依据及缺口 |
|---|---|---|---|
| 配置常量写成 010，为什么文本输入 010 却不匹配 | 语言基础 | 源码 010 本身是八进制8，而默认流文本提取得10，不相等。源码改10得10 10 1，或对文本设置 setbase(0) 得8 8 1。 | 0 分。冻结课有源码字面量和流的格式，无 setbase(0) 的输入契约。[整数进制与数字分隔符](index.html#ch04-01) |
| 双路接入上报地址时，两个端口属于同一个对象吗 | 对象与资源 | 两个非虚基路径含不同同类型子对象，转普通 void* 比较为0。对指向有效多态子对象的指针动态转 void* 返回同一最派生对象地址，比较为1。 | 0 分。冻结课教下转和多态类型识别，未教 void* 动态转换的地址目标。 |
| 批次元素换成 int 后，审计为何用不上旁边的专用重载 | 模板与泛型 | vector<parser::Entry> 通过其类型实参把 parser 纳入 ADL，非模板专用重载在同等匹配时优先，得2。int 不引入 parser，得1。加全局限定后两次得1。 | 0 分。冻结版讲普通类与命名空间关联，未说明 vector 的类型实参会改变可见重载。[using std::size：标准后备与 ADL 怎样一起查长度？](index.html#ch21-11) · [普通重载与函数模板同时匹配时，谁优先？](index.html#ch21-08) |
| 验收改成查到一项有效就通过，空批次会怎样 | 标准库 | 空范围 all_of 真，any_of 假。含部分非空时 all_of 假、any_of 真，全有效时都真。要求非空且全通过时加 !empty，得到0 0 1。 | 1 分。[只想知道有多少个偶数，还是全部都是偶数？](index.html#ch26-08) |
| 两种运行目标怎么都拿到了同一份审计开关 | 工程实践 | target-specific 变量传播给共享依赖。一个调用只建 tool 一次，先 quiet 得0 0，先 trace 得1 1。把两种选项做成各自依赖产物即可分别得到正确状态。 | 0 分。冻结课有 Make 时间戳和目录依赖，未教目标变量作用范围及共用产物的次序效果。 |
| 最终发号计数没变，领取的区间为什么整体向后了 | 并发 | fetch_add 返回40和42两个起点，总数44。原子 += 仍读改写，但返回42及44两个新值。把新值直接当起点会令区间整体后移。 | 0 分。冻结课已有旧值和原子前置递增，未教 += 的明确结果。[RMW：fetch_add 的旧值与修改顺序](index.html#ch36-05) |
| 成员协程加上 const 后，为什么启动快照退回了默认值 | 协程 | 非 const 时匹配 promise(Reader&, int)，启动快照为13。给成员函数加 const 后隐式对象类型变为 const Reader&，匹配失败，使用无实参构造后为-1。 | 0 分。冻结课讲普通协程参数作为左值交给 promise，未教成员隐式对象与回退时点。 |
| 改用间接值保存配置后，同样的 const 入口还能改重试次数吗 | C++26 | 经 const shared_ptr 解引用仍可获得可写对象，auto&& 得到 int&。const indirect 的访问传播为 const int&。对前者增量得到3 2，对后者尝试赋值失败。 | 0 分。冻结课程讲间接值拷贝、移动与空状态，未教 const 访问合同。[转发引用与普通右值引用：检查 T 是否在当前调用推导](index.html#ch19-10) · [auto、auto&、const auto&：复制、借用与只读访问](index.html#ch19-02) |
| 校验器返回空时，怎样保留已收到输入这一状态 | 标准库 | transform 把通过校验或被拒绝的内层 optional 放到外层成功中。输入5内外非空，-1外有值内空，无输入外空。and_then 直接交内层，后两种合为空。 | 0 分。冻结版分别教 expected 组合和 optional 单值变换，未教 optional 两种组合的类型与状态。 |
| 校验入口已去掉引用的 const，配额还能累加吗 | 语言基础 | 访问使用 const 引用不表示对象实际 const。去掉访问类型的限定后可改原本可写的对象，输出7 7。对象本身为 const 时转换仍能形成，但写入是未定义行为。 | 0 分。冻结版提示不可用 const_cast 强迫移动 const 对象，未给原对象可写的合法对照。 |

本轮替换 0 道题；原题与替换原因保留。

### 第 70 轮 · 3/10

| 题目 | 主考域 | 独立解答 | 冻结课件依据及缺口 |
|---|---|---|---|
| 两种成功结果共用旧状态码，为什么加第二个 case 会报错 | 语言基础 | 两个枚举项都为0，case 转换后的值重复导致编译失败。只留 kept 时，restored 也命中它。要保留内部两个含义，用不同内部值，再用独立函数统一将两种成功映射为文件值0。 | 0 分。冻结课讲枚举名可共享值和 switch 选择，但未指出同值 case 必须拒绝。 |
| 标签校验失败就返回，谁能释放 C 分配的缓冲区 | 对象与资源 | C 分配的缓冲需交给 free 回收。以拥有型指针加对应删除器，早退、正常和异常展开都可由局部所有者释放。 | 1 分。[自定义删除器：把C资源接入RAII](index.html#ch17-05) · [异常展开：已构造的所有者仍会释放](index.html#ch13-08) |
| 递归回放已有停止条件，为什么泛型 lambda 仍然无法编译 | 模板与泛型 | 递归调用需要知道特化的返回类型。递归表达式先出现在首条 return 中，尚未得到类型。标 -> int，或在可用的特化中先放能推导 int 的有效停止分支。 | 0 分。冻结版教常规 lambda 的返回与不同参数推导，未讲递归采用占位返回类型的限制。 |
| 分隔符正确，为什么取出的两字节标签变成空串 | 标准库 | read 后有 AB 两个已读字节，peek 看到分号但不消费它，并将 gcount 设为0，导致原返回空串。read 成功后先保存计数再 peek，结果 AB，下一次提取仍取到分号。 | 0 分。冻结版提醒及时保存读计数，没有给 peek 的精确效果。 |
| 检查工具已恢复，为什么 Make 仍交付失败那次写下的状态 | 工程实践 | 检查失败曾写下 unchecked，Make 下次按存在与时间判断已更新，不会因命令行变量改变而自然重建。DELETE_ON_ERROR 会删除失败配方已改动的目标，下一次重新运行并得到正确状态。 | 0 分。冻结课有时间戳和源文件变化，未讲 .DELETE_ON_ERROR。 |
| 后台读取没有结果，为什么主线程先等住了 | 并发 | 后台任务需要同一把锁，主线程持锁 get 则互等。future 放在锁外，持锁启动并保存结果后离开锁作用域，再调用 get。最后唯一关联状态释放也可能等待，不能让它在锁内结束。 | 1 分。[future：等待异步计算的结果](index.html#ch34-06) · [thread 与 jthread：等待、析构与合作停止](index.html#ch35-01) · [丢弃 async 的 future，为什么两个任务会串行？](index.html#ch34-09) |
| 优化构建仍然重放一条记录，为什么帧分配日志消失了 | 协程 | 不同优化构建可分别走动态分配和省略路径，分配计数不等于有效帧数。最终暂停保留 promise，采样为1，destroy 后才归零。可直接在 promise 构造析构记录数量。 | 0 分。冻结版演示实际分配失败，没有解释何时可以省略分配与释放。[函数体跑完以后，帧还能留下吗？](index.html#ch37-04) |
| 恢复日志里的路径含换行，怎样用 C++26 保持每条记录一行 | C++26 | 用 {:?g} 请求格式化路径。? 以转义字符串显示原来有换行的文件名，g 选通用路径形式；日志本体只有一行，真实换行仅在末尾。 | 0 分。冻结课讲 path 和 format 的分别使用，未教路径 formatter 的这个规范。 |
| 剩余时间已是负数，为什么恢复器又存成正的二十五小时 | 标准库 | hours、minutes 和 seconds 表示幅度，25 小时不会小于0。用 is_negative 得真。to_duration 恢复原符号和精度，得到-90067秒。 | 0 分。冻结版讲 duration 与时点，未教这个分解接口。 |
| 去掉花括号前的等号，为什么恢复任务换了处理入口 | 语言基础 | 等号花括号推导 initializer_list<unsigned>，走批量；直接单元素花括号推导 unsigned，走单条，多元素直接形式编译失败。批量的两个状态都保留等号。 | 1 分。[auto 与花括号：单元素直接列表和复制列表不同](index.html#ch19-03) |

本轮替换 2 道题；原题与替换原因保留。

### 第 71 轮 · 1/10

| 题目 | 主考域 | 独立解答 | 冻结课件依据及缺口 |
|---|---|---|---|
| 二维数组的行尾指针能读下一行吗 | 语言基础 | row_end 是第一行尾后，和第一行首地址相减为3。grid[1][0] 正常读21。从 row_end 解引用无定义，即使地址与下一行开头一致。 | 1 分。[二维数组退化后，指针指向一个整数还是一行？](index.html#ch10-08) · [末尾之后的指针，为什么能减却不能读？](index.html#ch10-07) |
| 改用 make_shared 后还有类专属分配日志吗 | 对象与资源 | shared_ptr(new Session) 用类专属运算符分配和释放，输出 class new、open、close、class delete。make_shared 管理存储，在其中创建对象，最终只见 open、close。 | 0 分。已有共享构造和分配器记录，未明示 make_shared 直接在其存储中构造及销毁的钩子差异。 |
| 两列元数据长度不同时，模板会只配对到较短的一列吗 | 模板与泛型 | 两个 tuple 结构分别推导自己的包。等长时每个位置产生一个 pair，得到 int、bool 和 long、double。只缩短 V 包会使同一展开中的长度不等，编译失败。 | 0 分。冻结课讲单包展开、折叠和非尾包推导，未讲同时展开的等长条件。 |
| 先截取再转成字节视图，两种顺序各保留多少字节 | 标准库 | 先 first<2> 得两个整数，再 as_bytes 得8个字节。先把全部元素转换成字节视图后 first<2> 只保留两字节。类型分别是 span<const byte,8>、span<const byte,2>。 | 0 分。冻结课演示 span 长度和对象表示，未教 as_bytes 对静态范围的结果。[first<2> 与 first(2)：前缀长度怎样进入类型？](index.html#ch10-11) |
| CMake 已用 Release 配置，构建时传 --config Debug 会打印什么 | 工程实践 | Unix Makefiles 下 Release 和 Debug 在配置时决定，--config 不切换既有目录。A 判断当前配置不是 Debug，打印 regular。B 配置 Debug，生成器表达式使宏生效，打印 debug。 | 0 分。冻结版已讲单配置和 NDEBUG 差异，但未解释 CMake 配置生成器表达式如何决定定义。[assert：调试断言与 NDEBUG](index.html#ch32-20) |
| 用递归锁等后台结果时，wait 会放开几层锁 | 并发 | 单层 unique_lock 传给 condition_variable_any 时，wait 可释放锁让生产者取得并置 ready。双层时只释放传入包装持有的一层，仍阻止生产者取得，不能按原流程完成。 | 0 分。冻结课讲普通条件变量及持锁等待的风险，未教递归深度与这一 wait 接口。 |
| 生成器能用 *it++ 取当前值并推进吗 | 协程 | 先解引用读4，再前置递增后读9。后置递增会推进，却返回 void，所以 cannot dereference void，应该继续分开读取与推进。 | 0 分。已有生成器单遍、解引用和递增效果，未教后置形式的返回类型。 |
| 给向量套上 as_input 后，首项还能写回吗 | C++26 | views::as_input 降低迭代类别，底层解引用仍为 int&，首项可改成7，底层为 sized，仍可取3。调用 [] 要求随机访问接口，故编译失败。 | 0 分。冻结课无 as_input 的精确合同。 |
| 路径末尾的斜杠会改变 filename 和 parent_path 吗 | 标准库 | 尾部斜杠形成空文件名，去掉该空元素后 parent 的末项仍 archive。去掉斜杠文字后文件名为 archive，父路径的末项为 staging。 | 0 分。冻结课有普通文件名和后缀，未讲末尾斜杠。 |
| 缓存的 weak_ptr 已过期，两种提升方式会走同一分支吗 | 对象与资源 | 过期后 lock 得空指针，走 miss。直接 shared_ptr(weak) 的构造要求相应强所有权仍存在，过期时抛 bad_weak_ptr，走 expired。 | 0 分。冻结课讲 lock 和 shared_from_this 的失效，未教直接从 weak_ptr 构造的明确异常合同。 |

本轮替换 0 道题；原题与替换原因保留。

### 第 72 轮 · 5/10

| 题目 | 主考域 | 独立解答 | 冻结课件依据及缺口 |
|---|---|---|---|
| 两段采集缓冲拼到一起，为什么不能用首尾指针相减 | 语言基础 | 左区和右区是两个数组，跨数组指针相减即便地址看似相邻也不合法。分别同数组计算 3 与4 相加得7。 | 1 分。[末尾之后的指针，为什么能减却不能读？](index.html#ch10-07) |
| 只处理明细区后，该把哪一个地址交给独占指针 | 对象与资源 | 用 unique_ptr<Record[]> 保留数组 new 的起始指针，另外计算 +1 用于明细访问。标量 delete 与数组分配不配对，用内部地址执行数组 delete 也违反前置条件。 | 0 分。冻结课讲标量数组删除匹配，未明确内部地址不能移交给数组所有者。[动态数组：数组所有者使用正确删除形式](index.html#ch17-03) |
| 配置没有 port 时，为什么 requires 直接报错 | 模板与泛型 | requires 的调用要形成返回类型。auto 待推导时需实例化函数体，有成员访问硬错。把表达式写到尾置 decltype，缺成员时替换失败让候选不可用，概念为 false。 | 1 分。[调用检查通过：为什么真正调用仍会编译失败？](index.html#ch21-23) · [SFINAE：立即上下文失败移除候选，函数体错误仍是硬错](index.html#ch21-12) |
| 备用文件的大小查到了，为什么主文件的失败原因丢了 | 标准库 | 主文件失败返回 uintmax_t(-1) 且设置错误。后续正常空文件返回0，并清空传入的 ec。复用同一个 ec 会丢主路径原因；用两个变量各自检查后再决定使用返回值。 | 0 分。已有其他 filesystem 的错误码状态例，未说 file_size 返回和后续调用清空的合同。 |
| 对象库已经编译，应用为什么还收不到协议版本宏 | 工程实践 | TARGET_OBJECTS 让生成的目标文件进入链接输入，却不给 reader 应用 wire 的 PUBLIC 宏。通过 target_link_libraries(reader PRIVATE wire) 直接依赖对象库，编译定义和对象文件同时进入。 | 0 分。冻结课有静态库使用要求和最终链接，未教对象库路径的这一区别。 |
| 两路等待各自加锁，为什么仍不能共用一个条件变量 | 并发 | 同一个条件变量并发等待必须用同一互斥量，不能是每个 Channel 自己的锁。改为每频道独立条件变量，与生产方的状态更新及通知匹配。 | 1 分。[条件变量：等待状态满足](index.html#ch34-04) |
| 等待登记能返回是否入队，为什么协程拒收这个枚举 | 协程 | 自定义状态枚举不符合 await_suspend 的返回类型要求，即使能转成 bool。返回 bool 并显式判定是否排队，false 时当前协程不继续挂起。true 留到外部恢复。 | 0 分。现有课分别解释三种类型，但未说明必须恰好使用其中之一。[await_suspend 返回句柄：恢复的是哪个协程？](index.html#ch37-13) |
| 每隔三列取样，为什么索引 7 的列仍落在切片之外 | C++26 | 从1开始每隔3取一项。last=7 排除索引7，仅取1和4，长度2。last=8 纳入7，长度3并访问两行的相应值。 | 1 分。[submdspan：选一行时怎样保留二维接口？](index.html#ch41-35) |
| 旧错误码能转成 int，为什么 catch(int) 仍跳过去 | 语言基础 | throw 创建 Status 类型的异常对象。无作用域枚举通常可以提升到 int，但 catch(int) 不使用这样的类型转换。加 catch(Status) 后显式转换状态给重试逻辑。 | 0 分。冻结版教处理器顺序及基类匹配，未教枚举与整数之间这个边界。 |
| 审计时间已保存，为什么不能用它计算五秒重试期限 | 标准库 | steady_clock 时点不能减 system_clock 时点，time_point_cast 只换计数精度不会变成同一时钟。保留墙钟时间做日志，另记稳态时钟起点用于计算超时。 | 1 分。[time_point：两个时间点相减，为什么得到时长？](index.html#ch29-03) |

本轮替换 0 道题；原题与替换原因保留。

### 第 73 轮 · 2/10

| 题目 | 主考域 | 独立解答 | 冻结课件依据及缺口 |
|---|---|---|---|
| 从配置读取的恢复码，能直接写进 case 吗 | 语言基础 | case 要满足常量表达式要求，恢复码来自本次配置，不能作为标签。保留固定码的 switch，再用 if 比较运行时恢复码。输出 1 3 0。 | 1 分。[switch 的 case：为什么必须写编译时已知的值？](index.html#ch05-17) |
| 借来的文件描述符包成流后，谁有权把它关闭 | 对象与资源 | fdopen 成功后流会在 fclose 时关闭它持有的描述符。应 dup 原描述符，把副本交给流；若 fdopen 失败，手工关副本。原描述符仍有效，但两者共享同一打开文件描述，故读一次也会推进随后经原描述符观察的偏移，实测 A 1 B。 | 0 分。冻结课有自定义 fclose 所有者，无 POSIX fdopen 与 dup 的交接和偏移规则。 |
| 毫秒和重试次数各有别名，为什么模板仍只认出一种指标 | 模板与泛型 | 两个别名都等同 int，因此两份定义都是 metric_name<int>，会重定义。两个包装类形成不同类型后分别选择相应特化，输出 timeout_ms retry_count。 | 1 分。[别名模板：简化类型名字，不创建新的类型](index.html#ch21-05) · [全特化、偏特化与函数重载：按不同机制定制](index.html#ch21-03) |
| 给同组加读权限后，文件所有者的权限还在吗 | 标准库 | 默认 replace 用给定掩码替换现有权限，原所有者读写都消失、组读打开，显示001。传 perm_options::add 时只加入组读取，显示111。 | 0 分。冻结课讲文件存在、复制和异常状态，没有修改权限掩码的语义。 |
| 启动脚本要读运行时目录，为什么拿到 CMake 配置目录 | 工程实践 | 默认 configure_file 同时替换 @STAGE@ 和 ${REPORT_DIR}，脚本得到打包时目录。加 @ONLY 后只替换阶段，运行时 shell 从环境读取 ${REPORT_DIR}。实跑两条路径输出 /staging/out 与 /runtime/out。 | 0 分。冻结课有 CMake 生成头，无该模板替换选项及运行期变量。 |
| 硬件线程数查询返回 0，队列里五个任务该启动几个工作线程 | 并发 | hardware_concurrency 是实现提供的提示，无法确定时为0。非空任务可先取至少一，再按任务数裁剪，空批次不创建线程。实测输入返回1 2 0。 | 0 分。冻结课讲线程启动和同步，没有 hardware_concurrency 的零值约定。 |
| 把等待写进计量器构造函数，能先拿到对象再继续初始化吗 | 协程 | 构造函数里不能使用协程关键字使该构造过程变为协程。先正常构造 Meter，再至独立任务执行等待，按题设读取5后恢复成6。 | 0 分。冻结课有函数返回型协程约束，未明确构造函数限制。 |
| 编译期校验能暂存异常，能把异常指针也存成 constexpr 吗 | C++26 | with_default 在一次常量求值内捕获处理并结束异常对象，可以得到默认3。成功分支产生空异常指针可常量初始化。业务失败的非空异常指针会保留本次构造的异常对象，不能逃离该常量求值。运行期保存后重抛得到-1。 | 0 分。冻结课讲 constexpr throw/catch，而未讲异常指针所持对象需在本次求值结束。 |
| Clang 已开 -pedantic-errors，变长数组为什么仍能通过编译 | 工程实践 | 本机 Clang 的严格警告组合仍将 VLA 扩展作为警告。-Werror=vla 精确升为错误。标准 C++ 版本用 vector 按运行期大小构造，此例输出42 0。 | 0 分。冻结版讲一般警告与 -Werror 开关，无 VLA 的精确诊断实跑边界。 |
| 把静态类型日志改成 typeid(*p)，空指针会怎样 | 语言基础 | 通过多态 p 指向存活对象时 typeid(*p) 查询动态类型。多态空指针抛 bad_typeid。对非多态类型，typeid 的该操作数不求值，可以取得静态类型信息。访问可能为空时先检查再查询。 | 0 分。冻结版讲动态类型，无这两个空指针对照及 bad_typeid。 |

本轮替换 0 道题；原题与替换原因保留。

### 第 74 轮 · 1/10

| 题目 | 主考域 | 独立解答 | 冻结课件依据及缺口 |
|---|---|---|---|
| 两类状态都有 ready，为什么不能一起使用 using enum | 语言基础 | using enum 将全部枚举项带进当前作用域。两份 ready 声明冲突，即使不再直接使用非限定名。保留原限定名比较即可。 | 0 分。冻结课讲 enum class 的显式限定，未讲 using enum 的引入方式和冲突。 |
| 用 unique_ptr 接管文件描述符，怎样把 0 留作有效值 | 对象与资源 | 默认 pointer 为 int*，不能接收整数描述符。删除器应提供 pointer=Fd，值初始化及 nullptr 构造用-1 表示无资源，0 仍可用。析构只关闭非空句柄。 | 0 分。冻结课讲自定义删除器及空指针检查，未讲删除器提供自定义 pointer 的合同。 |
| 恢复回调改用 auto 声明后，为什么推不出函数地址 | 模板与泛型 | 具体目标类型 int(*)(int) 给出了函数签名，可从中推导 recover<int>。auto 声明缺少目标签名，需显式选 recover<int> 后再推导指针。 | 0 分。冻结版已有重载名需要目标类型，未教这个由目标签名反推函数模板参数的规则。 |
| 向量缩容后，先前保存的选中项地址还能写吗 | 标准库 | shrink_to_fit 是非约束请求。给定本次容量下降，重新分配使旧地址失效。只保存索引1，操作后按索引取新引用。没有发生重新分配时也可用这套访问。 | 0 分。冻结课讲缩容可请求释放及一般重分配，未明确这项接口的非约束合同。 |
| 同样配置 C++20，关闭编译器扩展后为什么找不到 typeof | 工程实践 | CXX_STANDARD 选择标准级别，CXX_EXTENSIONS 决定是否使用 GNU 扩展模式。原工具链由 gnu++20 改 c++20 后拒绝 typeof。改为 decltype 后严格版本运行输出7。 | 0 分。冻结版讲目标标准及公开传播，未讲扩展模式的单独开关。 |
| 两次恢复任务都跑完了，为什么收尾审计拿到同一个线程标识 | 并发 | 成功 join 后句柄没有关联，id 等于默认构造值。先保存可得到当前任务的线程标识；旧标识实现可复用，长期审计另生成任务 ID。 | 0 分。冻结版讲 joinable 和等待完成，没有线程 ID 的规则。 |
| 把恢复等待放进命令行入口后，为什么 main 编译失败 | 协程 | 全局 main 不允许成为协程。把 co_await 移到 Task 函数，普通 main 运行该任务并按同步接口返回退出码。 | 0 分。冻结课讲占位返回类型和协议，没有 main 的独立限制。 |
| 数组按 32 字节对齐，跳过一项后还能用对齐快路径吗 | C++26 | 行起点有32字节对齐，偏移4的指针不满足。先对实际访问地址检查 is_sufficiently_aligned，只有成功才使用 assume_aligned 返回值，后者不是检测。两个分支合法输出1 0 9。 | 0 分。冻结版有 alignof 和 alignas，但无运行时指针对齐接口和承诺的合同。 |
| 格式化写不下整个编号，怎样知道缺了多少字符 | 标准库 | format_to_n 最多写5字符，结果为 id=00，out 指向 buffer+5，size 仍7。仅在 buffer 另有足够空间时在 out 写终止零。完整输出缺2字符。 | 0 分。冻结课讲格式化和固定长度字符转换，没有这一重载返回语义。 |
| 任务已经能按编号排序，为什么比较相等仍然报错 | 语言基础 | 手写 <=> 只提供相应关系运算重写，不生成 ==。默认化 == 会把调试标签也纳入逐成员比较。按编号写等值函数可与自定义排序一致。 | 1 分。[六个之外：语言提供什么，又不会自动补什么？](index.html#ch21-25) · [默认比较：按成员生成一致关系](index.html#ch15-08) |

本轮替换 0 道题；原题与替换原因保留。

### 第 75 轮 · 4/10

| 题目 | 主考域 | 独立解答 | 冻结课件依据及缺口 |
|---|---|---|---|
| 默认限额函数去掉 constexpr 后，全局限额还能编译吗 | 语言基础 | constinit 要求静态初始化，原 constexpr 函数调用完成这项要求，后续仍可修改 int 并输出42。去掉 constexpr 后该调用需要动态初始化，编译失败。 | 1 分。[constinit：初始化必须静态完成，之后仍可修改](index.html#ch20-12) |
| 入口先锁住设备，换一种守卫构造标签后谁负责解锁 | 对象与资源 | adopt_lock 接管已经持有的锁，打印 guard=1，析构时解锁，再打印 locked=0。defer_lock 不接管，打印 guard=0、locked=1，最后由显式分支解锁。 | 1 分。[unique_lock::release：包装为空，真实锁释放了吗？](index.html#ch35-14) |
| 定长容器已经提供默认容量，为什么仍传不进泛型工厂 | 模板与泛型 | type 参数包匹配类型模板参数，非类型容量即使有默认值仍不属于该种类。调用 seed<Fixed> 被拒绝；Four<T> 把默认容量固定，仅暴露类型参数，可以实例化且输出 count=4 first=7。 | 0 分。已有别名模板及默认实参，没有模板模板参数的匹配规则。 |
| 允许五秒间隔后，为什么十秒内的三条记录可以合成一批 | 标准库 | chunk_by 比较相邻项。10到14满足小于5，14到19相差5不满足，所以前一段10 14、后一段19。改小于等于后两个相邻间隔都满足，即使首末相差9，也合成一段。 | 0 分。冻结课有过滤、切片、拼接，无 chunk_by 的相邻断点契约。 |
| 首次 make 生成了程序，删掉可执行文件以后为什么只检查了目标文件 | 工程实践 | 首次没有 app.d，默认 all 构建并运行 app。已有 app.d 后，include 处先出现 app.o 规则，普通 make 改用该目标。删除 app 再构建不会链接。用 .DEFAULT_GOAL := all 固定目标后恢复链接，运行 ready。 | 0 分。冻结课讲生成和读取依赖文件，未教导入规则怎样影响默认目标。 |
| 重置打包任务后，第一张领取凭证还能得到结果吗 | 并发 | reset 建立新状态。未运行的首任务状态被放弃，first.get 得 broken_promise。若先运行，原结果6已就绪仍可领取。新任务两版均返回8。 | 1 分。[packaged_task::reset：换结果状态，还是重置闭包？](index.html#ch35-11) · [promise、future 与 shared_future：交付和观察](index.html#ch35-08) |
| 票据就绪状态只能显式转成 bool，等待点还能用吗 | 协程 | await_ready 可以返回只提供显式 bool 转换的 Status。true 直接调用 await_resume，所以两行是9。false 挂起，第一次停在2，再恢复至9。 | 0 分。冻结课讲真和假控制流，无 await_ready 结果的精确转换规则。 |
| 未配置的空函数指针，为什么改用编译期绑定后不能构造请求 | C++26 | 运行期 bind_front 能保存该空函数指针，但不能以它执行调用。bind_front<step> 把它作为模板实参，N5050 要求非空，因此构造表达式直接编译失败。 | 0 分。冻结版未讲该 C++26 重载的 Mandates。 |
| 删掉开头的预热零值后，正式采样中的零还在吗 | 标准库 | drop_while 只去掉前缀零，遇到7后保留其余采样，输出7 0 8。逐项 filter 非零则又去掉中间的0，输出7 8。 | 0 分。冻结课教 filter 筛选及范围截取，未讲 drop_while 的停止点。 |
| 复制活动队列制作快照时，快照从哪个内存池分配 | 对象与资源 | PMR 容器普通复制从 select_on_container_copy_construction 得默认资源。显式传入原 pool 时使用该资源。两版都复制元素7，但 same_pool 分别为0、1。 | 1 分。[pmr：vector 怎样使用一块现成缓冲区？](index.html#ch25-24) |

本轮替换 5 道题；原题与替换原因保留。

### 第 76 轮 · 1/10

| 题目 | 主考域 | 独立解答 | 冻结课件依据及缺口 |
|---|---|---|---|
| 用单引号写两字节状态后，为什么比较失败 | 语言基础 | 多字符单引号字面量在支持的实现中是由实现决定值的 int，不能直接与 string_view 做文本等值判断。改用两个字符的字面量视图只接受完整的 OK。 | 0 分。冻结课讲普通字符和字符串字面量，未教多字符单引号的结果类型与实现限制。 |
| 原地重建配置时，怎样保留原端口 | 对象与资源 | 向 emplace 传 slot->port 绑定到旧对象的字段，不会在调用前复制值。emplace 先结束旧对象，再从转发引用读取字段时引用已悬空。先另存端口值，再以快照构建。 | 0 分。冻结版有旧值构造失败后的状态，无传入旧字段引用的前置顺序对照。 |
| 把启动自检移到前面后，为什么恢复特化编译失败 | 模板与泛型 | 在早期调用前先声明 needs_recovery<LegacyRecord>，避免让该调用触发默认模板实例化。定义可留到后面。被特化类型调用得到 true，普通类型仍 false。实际同文件 Clang 报特化晚于实例化，标准可达条件本身不要求诊断。 | 1 分。[全特化、偏特化与函数重载：按不同机制定制](index.html#ch21-03) |
| 创建缓存目录返回 false 时，什么时候还应继续 | 标准库 | 主判断是 ec。新建成功 true，已存在目录 false 且清空错误，两个可继续。普通文件占位失败时 false 且 ec 有错，应停止。 | 0 分。冻结课讲其他文件操作的布尔返回与错误，未教创建目录的这两条 false 路径。 |
| 加上 tee 保存日志后，为什么失败的自检显示通过 | 工程实践 | Bash 默认为最后一段 tee 成功的状态0。开启 pipefail 后返回7。若只需自检的状态，立即读取 PIPESTATUS[0]，之后的命令可覆盖该数组。 | 0 分。冻结版解释 if 和进程退出状态，没有管道状态契约。 |
| 把通知登记在线程退出时，主线程能读到最终审计吗 | 并发 | 调用把持锁责任交给退出通知机制。等 TLS 对象析构写完审计后才通知和解锁。主线程随后取得同一锁时可读取这些写入。 | 0 分。冻结课有结果于退出时就绪和普通条件变量，无此通知及解锁接口。 |
| 缺省配额可以写成带 co_await 的默认实参吗 | 协程 | co_await 需要放在允许的函数体语境，默认实参不能等待。用空 optional 表达缺省，函数体内仅在无值时走等待分支。值0仍可直接赋给配额。 | 0 分。冻结版讲不可用于未求值语境和部分函数，未说默认实参位置限制。[optional<bool>：条件为真，里面为什么仍是 false？](index.html#ch28-03) |
| 编译期注册拒绝谓词，空函数指针能先占位吗 | C++26 | not_fn<policy>() 否定策略调用结果。对200得假、503得真。not_fn<missing>() 的非空要求不满足，即使未调用也编译失败。可把可空指针存作业务配置，执行前分支。 | 0 分。冻结版讲空 function 和其他借用包装，无 not_fn 新重载。 |
| 只新增单参数推导指引，为何两参数调用失效 | 模板与泛型 | 加上任何用户推导指引后不会再合成聚合推导候选。单参数指引可选 configured，二参数语句找不到候选。补二参数指引后 restored 依首参得到 long，聚合初始化仍保留提供的重试次数。 | 0 分。旧课教一般 CTAD 指引，不含聚合候选抑制。 |
| 为什么源码里的重试计数没有递增 | 语言基础 | 翻译先续行，编译器识别注释时递增所在的物理行已连到 // 后面，输出0。删掉尾反斜杠后递增生效并输出1。 | 0 分。冻结课讲字面量与预处理，没有注释词法处理的阶段关系。 |

本轮替换 3 道题；原题与替换原因保留。

### 第 77 轮 · 2/10

| 题目 | 主考域 | 独立解答 | 冻结课件依据及缺口 |
|---|---|---|---|
| JSON 里有右括号和引号，原始字符串在哪里提前结束 | 语言基础 | 第一行保留反斜杠。空定界符在正文首个右括号加引号处关闭，残余标点使编译失败。定界符改成 json 后完整输出原文。 | 1 分。[原始字符串保留反斜杠和换行](index.html#ch04-06) |
| 在固定缓冲区构造会话失败后，何时可以重试和销毁 | 对象与资源 | 对齐字节数组仍活着。第一次构造未完成，不能销毁 Session。复用存储后输出 open 4 和 close。 | 0 分。仅教分配器取得 T 存储，未讲哪类局部字节数组可提供对象存储及保留后重试。[分配与构造：管理两层生命周期](index.html#ch17-17) |
| 跨格式构造能复制额度，为什么同格式备份仍被拒绝 | 模板与泛型 | 转换成员模板允许不同格式构造。它不替代隐式复制；成员 unique_ptr 使隐式复制被删除。同型时转换同等，非模板复制获选而报错。声明真正的深复制后输出 7 9 及 7 11。 | 1 分。[六个特殊成员：构造新对象与修改旧对象](index.html#ch16-06) · [删除 move 与没有 move：为什么复制回退不同？](index.html#ch16-17) · [普通重载与函数模板同时匹配时，谁优先？](index.html#ch21-08) · [类模板：数据结构也可以参数化](index.html#ch18-03) |
| 位图比机器整数更宽，为什么有时仍能转回整数 | 标准库 | 初始输出 5。置位下标 digits 后，to_ulong 抛 overflow_error；to_ullong 只在具有更多值位时够用。两类型同宽的实测机显示两次溢出。 | 0 分。讲位图下标与构造，未讲转机器整数的值范围和异常。 |
| 产品配额头已传给编译器，换成尖括号后为何读到默认值 | 工程实践 | Clang 双引号形式先查源目录，再查 -iquote 分组，然后查普通 -I；尖括号跳过前两组。源目录没有同名头时引号路径输出 8，尖括号输出 3。 | 0 分。已有源目录和 -I 的对照，未教 -iquote 分组。[写了 #include，声明在哪一步进入程序？](index.html#ch08-01) |
| 工作线程互换后，手里的旧令牌会收到哪次停止请求 | 并发 | 交换同时改变线程关联和停止源。事先取得的两个令牌身份不变。原例 0 1 等原 backup；去掉交换后 1 0 等原 primary。 | 0 分。只教移动与析构时的停止操作，未教交换的配对关系。[stop_callback：停止已申请，注册时会发生什么？](index.html#ch35-02) |
| 用临时票据启动协程，为什么帧分配重载仍收左值 | 协程 | 分配先尝试帧大小和各协程形参的左值，再尝试只传大小。实跑打印 ticket 7、default。若只有带参数的成员分配函数，plain 找到成员却不匹配，不再查全局。 | 0 分。现有失败返回与分配消除例没有参数值类别和两次匹配规则。 |
| 两个旧枚举各有一组权限位，升级后还能直接做位或吗 | C++26 | 同一枚举位或输出 3。不同无作用域枚举混用在 C++23 允许但弃用，在 N5050 不合式。显式转相同 unsigned 后得到 5。Clang 拒绝；GCC 在 C++26 给出诊断但扩展接收。 | 0 分。已有数组比较的跨标准示例及枚举转整数，未教此组合的版本规则。 |
| 交付记录已经核对到计划末尾，怎样发现多交的一项 | 标准库 | 分别输出 2 2 1、2 2 0、1 1 0、1 1 0。只查计划端会判错多交。两个索引都为 1 时，实际端是否已到末尾区分少交和编号不同。 | 0 分。课件讲投影和单端 end，未讲 mismatch 的双端返回契约。 |
| 桥接接口给状态新增同名函数后，限定名为何仍声明不了对象 | 语言基础 | 普通限定查找仍看非类型同名声明。用 struct bridge::status 声明对象绕开函数，只作类型查找；表达式 bridge::status(0) 仍调用函数，输出 7 和 200。 | 0 分。已有派生类名称隐藏和 C 语言链接，未讲同域函数隐藏类名。 |

本轮替换 2 道题；原题与替换原因保留。

### 第 78 轮 · 2/10

| 题目 | 主考域 | 独立解答 | 冻结课件依据及缺口 |
|---|---|---|---|
| 发送预算已经是零，为什么仍然检查了一次 | 语言基础 | do-while 对额度 0、2、3 分别检查与发送 1/0、2/0、3/1。continue 会求值尾部条件。改前测 while 后仅首组变为 0/0。 | 0 分。讲过 while 回条件、for 回迭代表达式，未说明 do-while 的目标位置。[do-while：循环体至少执行一次](index.html#ch05-12) |
| 同样用花括号初始化，堆上的任务为什么留不住标签 | 对象与资源 | local 的临时标签活到局部引用成员的寿命结束。new 里的字符串在该初始化语句结束时已销毁。将字段改为值即可继续接收临时标签。观测只读活着的对象。 | 1 分。[聚合体的引用成员：花括号与圆括号寿命不同](index.html#ch09-05) |
| 读取两份配置中的一份，为什么模板仍然要求复制 | 模板与泛型 | common_type 返回去掉引用与顶层 const 的 Config，从左值初始化函数返回结果因独占成员无法复制。共同引用可得 const Config&；约束 L 和 R 都推导为左值引用以拒绝临时量。 | 0 分。只有 concat 的元素共同引用示例，未说明 common_type 对两个同基类型引用的结果。 |
| 只比较优先级，为什么选最快任务仍要求复制整条记录 | 标准库 | ranges::min 的范围重载返回 Job 值，投影只改变比较键，不能免除复制结果的要求。用 min_element 得迭代器，检查 end 后再读取票据。 | 0 分。现有 min_element 和 minmax 课未讲这个重载的约束与返回类型。[算法返回位置：何时才能解引用？](index.html#ch26-11) |
| 目标已经列了两个强制包含选项，Clang 为什么把第二个头当成另一份输入 | 工程实践 | 两项 -include 独立写入编译选项，被 CMake 去重。第二个路径成为单独编译输入。用两个 SHELL: 分组后仍各有一对参数，实际构建运行输出 7 2。 | 0 分。公共编译特性课讲传播和宏，未讲 target_compile_options 的分组。 |
| 发布失败后拿到了别人的配置，为什么仍不能读配额 | 并发 | CAS 失败将 observed 指针写回 expected。把唯一序参数改为 acq_rel，成功仍能 release，失败以 acquire 读到已发布指针后可读普通 quota。原失败数据竞争路径不运行。 | 1 分。[compare_exchange：失败更新 expected 与循环](index.html#ch36-07) · [release/acquire：发布普通数据的条件](index.html#ch36-08) |
| 帧分配函数接收审计对象，为什么同形的删除函数仍无法构建 | 协程 | 带 Audit& 的分配函数可用，带 Audit& 的 placement 删除函数不能释放正常销毁的帧。promise 作用域已有 delete 名称，不能退回全局查找。补普通 operator delete(void*) 后编译运行。 | 0 分。原有只分配或销毁示例，未讲实际选择的释放函数集合和回退条件。 |
| 已经读到文件末尾，怎样用 C++26 查询原生文件句柄 | C++26 | 使用 is_open 检查文件是否仍关联。打开的 /dev/null 在提取失败后仍可向 fstat 提交描述符，返回 true；关闭或默认构造后不获取句柄，已取得的句柄随关闭失效。 | 0 分。冻结版讲打开、EOF、关闭与错误位，未教 C++26 原生句柄接口的前置与寿命。 |
| 已经不读取外部变量，为什么校验 lambda 仍不能传给旧回调接口 | 语言基础 | [=] 仍包含捕获默认项，即使没有读取需要捕获的实体，也不符合函数指针转换的语法条件。改 [] 后转换，运行输出 1。 | 0 分。课程只对比带捕获和不带捕获，未说明语法上有捕获默认项但实际无捕获的案例。[泛型 lambda：让参数类型自动推导](index.html#ch18-06) |
| 日用量已原地算出，为什么第二天突然多了 100 | 标准库 | 先扣首项时第二项被算成 112 减 5，输出 5 107 7。无执行策略重载允许输出首位置等于输入首位置。先原地差分得 105 7 7，再校准首项成为 5 7 7。 | 0 分。课件只用另一份输出缓冲区，未讲该重叠条件。[扫描与差分：包含当前项和排除当前项有何区别？](index.html#ch30-04) |

本轮替换 1 道题；原题与替换原因保留。

### 第 79 轮 · 1/10

| 题目 | 主考域 | 独立解答 | 冻结课件依据及缺口 |
|---|---|---|---|
| 默认重试次数是 const，回调里的副本能减一吗 | 语言基础 | 初始化捕获按 auto 从常量 2 推导出非 const int 副本。mutable 允许递减并输出 1 2。改用简单捕获时成员保持 const int，mutable 也不能递减。 | 0 分。有初始化捕获和 mutable 的原例，未教二者的类型差异与简单捕获遇到 const 时的结果。[lambda 初始化捕获与 mutable：闭包也有自己的状态](index.html#ch19-17) |
| 报文缓冲区改成 32 字节对齐后，分配和释放会走哪一组 | 对象与资源 | 普通对齐选只接受大小和只接受指针的类专属入口。32 超过默认阈值 16，改用带 align_val_t 的一对重载。 | 0 分。冻结课未讲对齐对于这些重载的传参和选择。[shared_ptr：多个所有者共享生命周期](index.html#ch13-05) |
| 派生类模板能处理 int，基类接口为什么还输出 plain | 模板与泛型 | 派生对象直接查到本类模板输出 compressed；模板特化不覆盖 Reporter 的虚函数，API 引用调用基类实现输出 plain。匹配的普通 override 在两条路径均打印 compressed。 | 0 分。有隐藏及匹配虚函数签名的规则，未给模板特化不覆盖的例外。 |
| 库存表换成列优先后，同一个坐标会读取哪一格 | 标准库 | 默认 layout_right 的 0,1 对应存储偏移 1，读到 11。layout_left 的首维连续、第二维步长 2，偏移为 2，读到 12。两种视图均借用同一数据。 | 0 分。冻版只解释默认映射，不能从名字推出列优先的步长规则。[不重排连续数据，能用二维下标访问吗？](index.html#ch10-09) |
| Make 配方已经 cd，为什么程序仍读到根目录配置 | 工程实践 | 每条独立 Make 配方逻辑行默认使用自己的 shell。分两行时第二条在根目录启动输出 3；同一行以 cd staging && ../show_limit 启动输出 9。 | 0 分。有 shell 工作目录解决办法，但未讲 Make 如何划分配方进程。[分辨诊断阶段：编译、链接、运行与逻辑](index.html#ch32-12) |
| 原子读数的正零和负零相等，为什么条件写入仍会失败 | 并发 | 正零和负零在指定浮点表示下数值相等但表示不同，CAS 比较的是值表示。正零版失败，写回负零并输出 0 1 0。负零版成功写 7 并输出 1 1 1。 | 0 分。已有 expected 写回及内存序，未讲对象值表示如何决定条件交换。 |
| 重试公式可以在编译期计算，更新协程也能标 constexpr 吗 | 协程 | initial_suspend 返回 suspend_never，例子实际调用更新和 co_return 后交付 6。普通 constexpr 函数须满足候选条件，而协程不满足，标注后编译拒绝。 | 0 分。协程识别课只讲 if constexpr 中包含 co_return，不讲协程声明本身禁止 constexpr。[补齐 promise_type，让第一个协程跑起来](index.html#ch37-02) |
| 从 const 整数序列拆出默认端口后，为什么可以改临时端口 | C++26 | 绑定到 const integer_sequence 时，tuple_element 仍提供 int，get 按值交付独立整数。写 http 不改类型携带的端口。赋值版输出 8080 80 443，删掉赋值输出 80 80 443。 | 0 分。现有绑定课只讲数组、成员或传统元组，未讲该标准库适配。 |
| 同一段货架从两头查找，为什么会选择不同的中间格 | 标准库 | 6 和 9 的数学中点为 7.5，整数 midpoint 朝第一个实参舍入，因此依序得到 7 和 8。 | 1 分。[midpoint：为什么不直接写 (low+high)/2？](index.html#ch30-02) |
| 清理配置改过标签后，共享对象会打印哪个标签 | 对象与资源 | 管理组保存了独立删除器，改工厂原对象清理仍输出 1。get_deleter<Delete> 返回共享组实际持有的删除器地址，修改它后最后释放输出 2。 | 0 分。已有最后释放和普通自定义清理，未教读取保存的删除器状态。 |

本轮替换 2 道题；原题与替换原因保留。

### 第 80 轮 · 2/10

| 题目 | 主考域 | 独立解答 | 冻结课件依据及缺口 |
|---|---|---|---|
| 三位通道编号写到线上时，为什么不能对位域取 sizeof | 语言基础 | 指定位域的表达式不能作 sizeof 操作数。读取独立数值后转换成 unsigned char，题设的八位字节保存 5。 | 0 分。教了不能直接取地址或绑定非 const 引用，未讲 sizeof 禁用的独立规则。 |
| 暂存两条记录时，对齐成功为什么还会选中同一块存储 | 对象与资源 | std::align 成功只扣去为了满足对齐而跳过的填充。游标仍在返回地址，所以原例后一次重复。成功后额外推进 sizeof(Entry) 并扣减容量，失败返回空且参数仍原值。 | 0 分。冻结课解释对齐与构造存储，无 std::align 的参数修改规则。 |
| 数量模板已约束为 integral，为什么布尔参数仍进入函数体 | 模板与泛型 | integral 会接受 bool，但 make_unsigned 对它不适用。对显式实参也去掉顶层 cv 限定后排除 bool，使接口在约束阶段拒绝而不是函数体实例化时出错。 | 0 分。未说明这一类型变换的合法输入和 bool 例外。[concept：直接约束模板参数](index.html#ch20-01) |
| 从输入流抽两条记录，为什么 back_inserter 传不进去 | 标准库 | 单遍 istream_iterator 不满足前向输入，经典 sample 要随机访问的输出。先建立两个元素给 begin，然后按返回尾从 vector 删除未写入部分。短输入只有 17。 | 0 分。原例只从 vector 抽取，用 back_inserter 且未依赖返回结果长度。 |
| 枚举里已把接口版本设为 3，为什么编出的程序仍打印 v2 | 工程实践 | enum 由语言编译阶段解释，预处理宏展开后没有其定义，api_level 在 #if 中按 0。去掉枚举，判断 API_LEVEL 并用 clang++ -DAPI_LEVEL=3 构建运行打印 v3。 | 1 分。[标准版本与特性检测：本次编译能用什么？](index.html#ch01-05) · [宏定义成 0，为什么 #ifdef 仍成立？](index.html#ch08-03) · [按宏的值选代码：#if、#elif 与 #error](index.html#ch08-10) |
| 为了统一内存序，清除原子锁标志也能用 acq_rel 吗 | 并发 | test_and_set 使用 acquire 进入，clear 只接受 relaxed、release、seq_cst。用 release 退出以把 ordinary completed 的写入发布给随后成功读到 clear 的线程。acq_rel 清理路径不运行。 | 0 分。已有旧状态和 clear 效果，未列出该成员的内存序前置条件。[atomic_flag：test_and_set 返回旧状态还是成功状态？](index.html#ch36-06) · [release/acquire：发布普通数据的条件](index.html#ch36-08) |
| 已经特化了 coroutine_traits，为什么恢复任务仍使用默认 promise | 协程 | free function 的实际 traits 参数为 Task,const Replay&，不命中 Task,Replay 特化，默认承诺输出 0。修改特化后命中 ReplayPromise，输出 1。 | 0 分。冻结课只举没有参数的返回类型查找，未讲引用与限定在 traits 参数中的保留。 |
| Philox 恢复时已设回原来的计数器，为什么抽检又从块首重做 | C++26 | set_counter 回到所设计数器的块首，下次取得第 0 项。重设后 discard(2) 消费同块前两项，续跑第 2 项。顺序反过来时重设会取消前一操作对当前块位置的影响。 | 0 分。原课只有传统随机引擎、种子和分布的状态，不提供 C++26 计数器接口。 |
| 只读返回的独占票据能初始化变量，为什么不能替换旧票据 | 对象与资源 | 同一去 cv 类类型的 prvalue 可直接初始化 first；此处无需 move。slot 已存在，赋值需要非 const 右值来调用独占指针移动赋值，而复制不可用。去掉返回类型的 const 后两处都通过。 | 0 分。讲了同类型纯右值直接构造，但未给带 const 的同基础类类型的判断。 |
| 链表节点不能搬动时，怎样按优先级重排又保住已登记地址 | 标准库 | list 的迭代器是双向，不能用于要求随机访问的 ranges::sort。改用 jobs.sort(earlier)，按节点稳定重排，等价项 1、3 保持相对顺序，登记地址仍指向 1。 | 1 分。[list：在节点前插入，原位置为什么没有移走？](index.html#ch25-05) |

本轮替换 1 道题；原题与替换原因保留。

### 第 81 轮 · 1/10

| 题目 | 主考域 | 独立解答 | 冻结课件依据及缺口 |
|---|---|---|---|
| 删掉备援选择的括号后，补货量加到了哪里 | 语言基础 | 带括号的条件表达式是选中库存的左值，给主仓加 3 后打印 7 7 9。去掉括号后，standby += 3 成为第三操作数。条件为真时不执行它，打印 4 4 9。 | 0 分。冻结课讲单选求值及引用结果，未讲条件运算符第三操作数的赋值边界。[条件运算符：只求值一个候选表达式](index.html#ch19-07) |
| 批次长度归零后，为什么数组句柄仍为真 | 对象与资源 | 零长度不构造元素，仍经过类专属数组分配。在本例成功得到非空地址，unique_ptr 转换为真，析构仍走数组释放。打印 allocate、non-null、release，记录数量另看 count。 | 0 分。已有数组释放形式及构造失败清理，无零长度 new[] 的分配语义。 |
| 把报表引用写成基类后，显式对象形参会推导成什么 | 模板与泛型 | json.report() 静态对象表达式为 JsonReport，self 推导为 const JsonReport& 选 json。改成经 const Report& 调用后 self 仅为 const Report&，输出 text。 | 0 分。已教转发与虚函数的静态、动态区别，未教显式对象形参。 |
| 毫秒改成就近取秒后，1.5 秒和 2.5 秒会显示几秒 | 标准库 | 1.4、1.5、2.5 秒截断后是 1、1、2。取最近秒后 1.4 得 1，两个中点均选偶数 2。 | 1 分。[时长舍入：-1500 毫秒为何既可能是 -1 秒又可能是 -2 秒？](index.html#ch29-02) |
| 链接配方只传更新的目标文件后，哪个定义丢了 | 工程实践 | 只把较新的 main.o 传给链接器，省掉仍负责定义 slot_limit 的 quota.o，链接失败。使用 $^ 传全部前置目标文件，继续让依赖图判断是否应重链。 | 0 分。冻结课已有依赖跟踪与默认目标，未讲链接配方中两个自动变量的区别。 |
| 把审计移到屏障等待之后，两条日志会怎样排序 | 并发 | 原版主线程到达后先输出 audit，再释放 latch，工作线程这才到达屏障并触发 merged。改版先释放 latch，再等待当前阶段完成，返回后才输出 audit，所以顺序相反。 | 0 分。已有 arrive_and_wait 与 arrive_and_drop，未讲令牌及分离等待入口。[latch 与 barrier：一次完成和重复阶段](index.html#ch35-19) |
| 给协程保留旧式省略号形参，还能编译吗 | 协程 | 加 C 风格尾随省略号后 co_return 仍让函数成为协程，编译不合法。参数包可参与协程声明，或用普通兼容函数把已解析的数据传给协程。 | 0 分。已有协程声明使用限制，未教这一形参边界。[补齐 promise_type，让第一个协程跑起来](index.html#ch37-02) |
| SIMD 求和加入大于 2 的掩码后，哪几路参与计算 | C++26 | 各通道为 1、2、3、4，无掩码用默认加法得 10。逐项大于 2 得掩码 false false true true，掩码归约得 7。 | 0 分。课程有 SIMD 通道和标量运算，未讲掩码归约。 |
| 从示例流复制格式后，输出里会留下哪段前缀 | 标准库 | copyfmt 复制源流的十六进制格式。目标仍用原来的缓冲区且保留 id=，后续输出 26 的十六进制 1a。改前为 id=26，改后为 id=1a。 | 0 分。已有流格式标志，无 copyfmt 对复制范围的约定。 |
| 把默认上限函数改成 consteval 后，还能登记为运行时回调吗 | 语言基础 | constexpr 版本可把函数地址存到普通回调，输出 3。改为 consteval 后普通 main 中不能形成可用于运行时的函数地址。可在编译期直接调用并保存整数结果。 | 0 分。已讲 constexpr 和 consteval 调用，不涵盖立即函数取址及结果逃逸。 |

本轮替换 0 道题；原题与替换原因保留。

### 第 82 轮 · 4/10

| 题目 | 主考域 | 独立解答 | 冻结课件依据及缺口 |
|---|---|---|---|
| 健康探针返回 false，为什么仍然放行 | 语言基础 | if(probe) 只读函数地址真假，已配置时即使被调函数会返回 false 也放行。改成 probe && probe()，先排除空值，再调用并使用返回值。 | 1 分。[逻辑或 &#124;&#124; 的短路求值](index.html#ch05-03) · [把函数地址当参数，怎样安全调用？](index.html#ch09-11) · [短路：先检查，再使用](index.html#ch05-02) |
| 给临时内存池 64 字节，为什么还能分配第 65 字节 | 对象与资源 | 65 字节放不进 64 字节初始区，无显式上游时使用当前默认资源申请新缓冲，可能成功。传 null_memory_resource 后上游分配抛出 bad_alloc。 | 0 分。冻结课用显式上游，复制分配器的默认规则不能当作池构造默认值。[pmr：vector 怎样使用一块现成缓冲区？](index.html#ch25-24) |
| 固定数组放进 const 局部变量，为什么又走通用分支 | 模板与泛型 | 临时 std::array 的 T 可直接匹配数组偏特化，具名只读数组的 T 是 const array 的左值引用，无法匹配同一参数模式。对传入特征的 T 用 remove_cvref_t 即可。 | 1 分。[共同类型与共同引用：选中的配置要复制吗？](index.html#ch19-23) · [copy_constructible<T&> 为真，能证明对象可复制吗？](index.html#ch21-24) · [全特化、偏特化与函数重载：按不同机制定制](index.html#ch21-03) |
| 倒查分隔符，为什么命中了跨过截断位置的一项 | 标准库 | rfind 的 pos 限制匹配开始位置，不限制结束位置，所以完整视图能命中 7 及之后的双冒号。先截成 [0,8) 的视图后，该项不完整，逆查回到 3。 | 0 分。冻版有 find 和 substr，但未教 rfind 的逆向位置契约。 |
| CTest 显示通过，为什么没生成标准输出文件 | 工程实践 | CTest 直接启动目标，重定向标记和文件名进入 argv，测试返回成功却未创建文件。显式运行 /bin/sh -c，以独立参数传递程序和输出路径，shell 才将 stdout 重定向。 | 0 分。已有 CTest 执行已构建产物，未讲参数是否由 shell 解释。 |
| 两个线程各领取一个槽位，为什么中间跳过三项 | 并发 | 原 fetch_add(sizeof(Slot)) 每次跨过四个 Slot，领取下标 0、4，游标到 8。改成 fetch_add(1) 后领取 0、1，游标到 2。relaxed 仍原子地交出不同旧指针。 | 0 分。现有课只介绍整型 fetch_add，没说明指针特化的步长。[RMW：fetch_add 的旧值与修改顺序](index.html#ch36-05) |
| 收尾审计写在单参数 delete 中，为什么销毁帧时漏记 | 协程 | 同时找到指针版和指针加大小版时，帧正常销毁选择带大小的普通释放函数。把审计放进去，输出从 sized 变为 audit、sized。 | 0 分。现有帧释放课只展示单参数合法函数，没有两种签名同时存在的优先级。 |
| 指针日志已加 0 选项，为什么仍在地址前补空格 | C++26 | {:>08P} 显式右对齐会忽略 0，用空格及大写 0X 前缀。{:08P} 去掉对齐后在前缀之后补零。{:01P} 的宽度低于文本长度仍完整显示。 | 0 分。课程已有文本与路径格式化，未讲指针新增格式。 |
| 随机抽一项，为什么偶尔抽到清单结尾 | 标准库 | 均匀整数分布包含上界，三项时原分布可能给 3。先处理空集，再对非空分布使用从 0 到 count-1 的闭区间。 | 1 分。[随机数：同一种子与取值范围，分别由谁负责？](index.html#ch29-10) · [倒序遍历时，怎样让下标循环正常退出？](index.html#ch05-09) |
| 有 volatile 和 join，为什么停止标志仍会发生数据竞争 | 并发 | volatile 读写仍非原子，停止位的读写存在竞争。join 同步从工作线程完成到调用端返回，无法排序工作线程之前的读取。使用 atomic<bool> 的 load/store 后再等待线程结束。 | 1 分。[volatile 与 atomic：不同的访问语义](index.html#ch36-01) · [promise 就绪：怎样发布此前对普通对象的写入？](index.html#ch35-09) |

本轮替换 0 道题；原题与替换原因保留。

### 第 83 轮 · 2/10

| 题目 | 主考域 | 独立解答 | 冻结课件依据及缺口 |
|---|---|---|---|
| 把备份参数改成基类引用后，还能读取重试次数吗 | 语言基础 | 原函数经 BackupJob 引用读取 protected retries 得 3。改成基类引用后，静态对象类型不满足派生类成员访问这一 protected 成员的条件，编译拒绝。 | 1 分。[protected：派生类能通过哪些对象访问？](index.html#ch15-19) |
| 共享句柄保存了派生删除器，按基类类型还能取到吗 | 对象与资源 | 控制信息保存的是 AuditDelete。查 AuditDelete 命中输出 1，查 Delete 不会做派生向基类转换，输出 0。 | 0 分。仅说明匹配得到地址、否则为空，未解释继承与匹配边界。 |
| 把缩写类型约束展开后，字符串为什么传不进日志函数 | 模板与泛型 | 缩写类型约束把 std::string 放到 CanSendAs 的第一个实参，string 到 string_view 可隐式转换，输出 backlog。反向约束不成立，调用失去重载资格。 | 0 分。现有复合要求的返回类型插入规则没有说明缩写函数参数的形式。 |
| 拼接导出分组时，空组会留下几个分隔符 | 标准库 | 首尾文本各为 edge 和 bulk。空组仍处于两个组间边界，所以加入两个竖线。删空组后只有一个分隔符。 | 0 分。仅有 split 的空段和 concat 的拼接，未讲 join_with 的分隔行为。 |
| 归档校验工具已经声明，默认构建时会生成吗 | 工程实践 | 带 EXCLUDE_FROM_ALL 的校验目标不随默认 all 构建，主动用 --target verify_tool 可以编译。去掉该选项后默认构建同时得到两个程序。 | 0 分。现有工程课无目标属性的这项行为。 |
| 监控线程只想读发送标志，能用 test_and_set 吗 | 并发 | 默认标志为 clear。监听用 test_and_set 时返回 false 但把标志设为 true。改成只读 test 后不修改标志，最终仍为 false。 | 0 分。冻结课讲 test_and_set 和 clear，无 test 的只读接口。 |
| 把生成器的当前位置交给子范围，游标可以直接传吗 | 协程 | std::generator 的迭代器不能复制。移动进 subrange 可以输出 4、7。删除 move 后要复制迭代器而失败；单遍 subrange 的 begin 可移出其保存的不可复制迭代器。 | 0 分。课件已有单遍生成器和 subrange，但未教这两接口组合的所有权动作。 |
| 配置断言已经通过，提示里的十六进制换行为什么仍会报错 | C++26 | static_assert 为真也会检查未求值字符串。普通反斜杠 n 可用，十六进制数值转义不合式。Clang 拒绝，GCC 实现会给警告而以扩展方式接受。 | 0 分。static_assert 消息课没有按语境讲这项词法限制。 |
| 周日写进日历接口时，编码是 0 还是 7 | 标准库 | 周日采用 C 编码得到 0，采用 ISO 编码得到 7。其他六个工作日和周六按周序用 1 至 6。 | 0 分。已有日历字段和日期转换，未教 weekday 编码接口。 |
| 给虚函数调用补上类名后，读到哪份配额 | 语言基础 | tool.quota() 虚派发到派生实现得 7。tool.Tool::quota() 把函数名限定为基类，抑制动态选择，得到 2。 | 1 分。[虚函数的协变返回：调用表达式使用哪个返回类型？](index.html#ch15-13) |

本轮替换 0 道题；原题与替换原因保留。

### 第 84 轮 · 2/10

| 题目 | 主考域 | 独立解答 | 冻结课件依据及缺口 |
|---|---|---|---|
| 二进制标记中间有零字节，为什么只发出了前两字节 | 语言基础 | strlen 在首个零处停止，只交付两个字符。字面量的其余内容以及最后的终止符都仍在数组中。用 sizeof(payload)-1 交付五个字节，显式内嵌零仍是数据。 | 1 分。[C 字符串：零终止与内嵌零](index.html#ch23-02) · [原生数组的长度，也属于对象类型吗？](index.html#ch10-02) |
| 票据校验抛异常后，怎样让定位分配把槽位归还 | 对象与资源 | 附加 Slot& 的分配已把 used 设为真。初始化抛出时，没有匹配的定位删除函数就不做那次清理。补普通地址加同型 Slot& 的定位删除后，原异常仍传播，而槽可重试。 | 0 分。已有一般构造失败说明，但未教定位删除签名的匹配条件和未匹配结果。 |
| 用一个现有向量创建批次，为什么推导结果仍是一维向量 | 模板与泛型 | 从 vector<int> 单项列表推导时，跳过先选 initializer_list 的阶段，拷贝推导候选得到 vector<int>，结果大小是 2。显式写 vector<vector<int>> 则大小为 1，内层大小为 2。 | 0 分。现有 CTAD 规则未给两项专门处理。 |
| 紧急记录混排后，为什么不能再用二分查首条 | 标准库 | 原范围没有按 normal 分区，partition_point 不满足条件。用已教的 ranges::find(entries, false, &Entry::normal) 线性判断等值并返回首条记录，实跑为 20。 | 1 分。[partition：把偶数放前面，是否已经完成排序？](index.html#ch26-20) · [ranges::find：没排序的范围也能查到 4 吗？](index.html#ch27-04) |
| 覆盖安装前缀后，检查程序为什么仍装进旧目录 | 工程实践 | 安装目的地参与生成安装规则。代码展开前缀后得到固定绝对目录，替换执行阶段前缀仍装到 live。目的地写相对 bin 后安装阶段使用 --prefix 的 stage，实际启动 checker。 | 0 分。已有 CMake 构建和运行路径，未教 install 规则。 |
| 把已加锁的守卫移进工作线程，能由工作线程解锁吗 | 并发 | 移动守卫转移所记录的关联和标志，却不改变 mutex 的实际持锁线程。工作线程不能为提交线程解锁。让工作线程独立取得和归还锁。原路径只编译。 | 0 分。冻结课明确不同的两种状态，但未给跨线程解锁的标准前置条件。[unique_lock 移动赋值：先释放哪把锁，再接管谁？](index.html#ch35-15) · [unique_lock::release：包装为空，真实锁释放了吗？](index.html#ch35-14) |
| 等待的是临时报文，为什么不能调用右值限定的结果入口 | 协程 | 临时候选成为实际等待器后，协议使用指代它的左值调用三个成员。await_resume() && 不能匹配。改为 & 限定并在函数体里移动 unique_ptr，成功输出 42。 | 0 分。已有等待器物化及返回值类别，未讲调用这三个成员时等待器是左值。 |
| 分隔字节为 0xA1 时，为什么升级后 ignore 会在报文中间停下 | C++26 | 在题设 signed char 实现及 GCC 16.2 C++26 下，两种分隔入参均消费 bad 加分隔字节四项并读得到 O。C++23 一致写法先用 traits::to_int_type。Clang 的直接提升路径读到 EOF。 | 0 分。旧课讲清流状态和以换行恢复，未讲新增重载及高字节。 |
| 显式写了空标签，为什么命令仍保留旧值 | 标准库 | 整体都匹配。省略标签时组未参与，显式空内容时组匹配了零个字符，两种 str 都为空。改用 m[1].matched 后依次保留 day、清空、改为 night。 | 0 分。已有整段匹配和部分搜索，没有子匹配状态契约。 |
| 读取记录能和阈值比较相等，为什么反过来比较不等会报错 | 语言基础 | 反向比较能从现有 == 合成反序的重写候选。被选中的重写相等函数必须返回可有 cv 限定的 bool；改返回类型后，!= 分别为 false 和 true。Clang 可发警告作为扩展接受，严格诊断模式拒绝。 | 0 分。现有只说明 != 可能从 == 重写，未讲反序候选和返回类型限制。 |

本轮替换 1 道题；原题与替换原因保留。

### 第 85 轮 · 1/10

| 题目 | 主考域 | 独立解答 | 冻结课件依据及缺口 |
|---|---|---|---|
| 后来增加整数重载，已经写好的 using 会看到它吗 | 语言基础 | 命名空间级 using 声明捕获声明点可见的 long 重载，后来增加 int 重载不加入，结果 40。using 指令让调用处的查找考虑命名空间当前重载，int 精确匹配，结果 20。 | 0 分。有 using 声明和 using 指令的作用范围，没有说明后添加重载的区别。 |
| 一次归还内存池的存储后，票据登记了关闭吗 | 对象与资源 | delete_object 先析构 Ticket 并增加计数，再归还存储，输出 1。release 直接释放池持有的存储，不调用票据析构，输出 0。本例随后不再访问票据。 | 0 分。已教资源接口及 construct_at 和 destroy_at，未教该 allocator 接口的顺序。[pmr：vector 怎样使用一块现成缓冲区？](index.html#ch25-24) |
| 取到同一个发送函数地址，为什么路由改走 guarded | 模板与泛型 | 不抛函数地址保留 noexcept 时推得 B=true 走 fast。存入可能抛出的函数指针后，指向同一函数，静态类型已改变，推得 B=false 走 guarded。 | 0 分。讲指针转换和调用 noexcept 查询，未教对异常规格表达式的模板推导。[noexcept：接口上的不抛出承诺](index.html#ch13-09) |
| 已经排到最后一组编号，取下一种排列会保留原顺序吗 | 标准库 | 3 2 1 是升序比较的末个排列，搜索失败会恢复升序范围第一种 1 2 3，found 为假。反向比较时原范围处于起点，可推进到 3 1 2，found 为真。 | 0 分。现有排序与比较器课未讲排列推进的失败状态。 |
| 给 check 补一条依赖后，为什么 make 成功却没有程序 | 工程实践 | 同名普通目标合并两个依赖，但第二个配方覆盖编译配方。make 只打印 ready，不生成程序。保留第二条依赖而删掉其配方后，重新编译和调用程序，输出 checked。 | 0 分。已有其他普通规则与伪目标使用说明，未讲重复规则合并语义。 |
| 读到 ready 以后才执行获取栅栏，有什么区别 | 并发 | 发布栅栏后 relaxed 写 ready，消费者 relaxed 读到该写，再执行获取栅栏，连接非原子 summary 的读写，原例输出 19。把获取栅栏移动到原子读前不形成这一同步，构成数据竞争。坏路径只检查语法。 | 0 分。有读写内存序与释放序列，没有栅栏同步关系。 |
| 把两次等待连成一条表达式，何时才会关闭检查器 | 协程 | 分两句时第一条等待结尾销毁 Check，随后另一条等待暂停，顺序 close、pause、end。合为内建逗号时，左侧已就绪但完整表达式要等右侧恢复后才结束，顺序 pause、close、end。 | 1 分。[逗号怎样保证先加一、再计算？](index.html#ch06-11) · [在 await_suspend 内恢复后，等待器还活着吗？](index.html#ch37-17) · [co_await 表达式怎么得到一个值？](index.html#ch37-12) |
| 视图仍然只看两项，换一种计数实参后固定长度会变吗 | C++26 | 普通计数推导 dynamic_extent，输出 true 2 7。改为整型常量类型计数对象后，C++26 按它的 value 推导固定 extent=2，输出 false 2 7，仍借用同样两项。 | 0 分。已有 span 编译期切片与运行期切片对照，没有新的构造推导指引。 |
| 仓储要为 129 项准备二的幂次容量，类型该在哪一步加宽 | 标准库 | 129 向上到二的幂为 256。先转 unsigned，结果可表示。直接用 uint8_t 时结果超出 255。该调用不可用于核心常量表达式，必须在调用前加宽。 | 0 分。已有可表示条件，无标准库对 constexpr 的精确限制。[位工具：70 附近的二次幂、循环移位与字节交换](index.html#ch30-17) |
| 只显式调用一次 operator->，就能访问原报表字段吗 | 语言基础 | slot->total 会递归应用 operator->，直到取得原生指针并读到 7。改成显式调用只返回 Borrow，点号在 Borrow 查找 total，编译拒绝。 | 0 分。已有对象指针的箭头和普通运算符重载，无 operator-> 的特殊递归规则。 |

本轮替换 0 道题；原题与替换原因保留。

### 第 86 轮 · 4/10

| 题目 | 主考域 | 独立解答 | 冻结课件依据及缺口 |
|---|---|---|---|
| 端口已声明返回 int，为什么默认值分支仍有歧义 | 语言基础 | 处理 Port 与 int 分支时两方向都能隐式转换，条件操作数尚未形成就因歧义失败，函数返回类型不能先替它指定分支类型。显式让 Port 分支转换为 int，输出 9000 8080。 | 0 分。现有条件运算课只有相同左值和 const 合并，无双向类转换冲突。 |
| 工厂能创建私有票据，为什么默认独占清理仍编译失败 | 对象与资源 | 工厂可调用私有构造。回到调用者释放时，delete 表达式在 default_delete<Ticket> 内不能访问私有析构。对这份特化授友元访问后，调用者作用域结束时只输出一次 closed。 | 0 分。现有友元和默认所有权课没有明确默认删除器、访问检查及其可友元的特化。 |
| 用派生类型写了成员名，为什么泛型更新仍推导出两个类型 | 模板与泛型 | &Derived::used 的类型仍是 int Base::*。用同一个模板参数接收 Derived& 与 Base 成员指针会推导冲突。把对象和成员所属类分别推导，再以 .* 在公开无歧义的派生对象上更新，结果为 3。 | 0 分。有成员指针投影及模板推导冲突，未讲继承成员的类身份和 .* 的左侧许可。 |
| 加了 locale 后，转小写为什么开始找 unsigned char 的分类表 | 标准库 | 两实参入口按当前字符类型查 ctype facet。传 unsigned char 后需要 ctype<unsigned char>，题设本机缺该实例。按已有带 locale 路径传 char 便使用 ctype<char>，实际输出 a。 | 1 分。[字符分类：unsigned char 前提与 locale](index.html#ch23-08) |
| 旧配置头和源里的 include 都删了，为什么 Make 还拒绝重建 | 工程实践 | make 读到旧 main.d 中缺失的 legacy.hpp，即使源码已移除 include，规则仍在图中。删除旧 .d 可重新生成。预先启用 -MP 会给头文件空规则，旧记录下删除头文件也能重新构建，得到 443。 | 0 分。已有 -MD/-MMD 对比及默认规则，不教清理已删除头的生成依赖。 |
| 两个工作线程共用 once_flag，为什么仍读取了两次配置 | 并发 | 捕获初始化在进入 call_once 前发生，两个调用均执行 fetch，最终只有一个会发布，所以输出 2 42。把 fetch 置于可调用对象的函数体内，只有成功的一次进入，输出 1 42。 | 1 分。[packaged_task::reset：换结果状态，还是重置闭包？](index.html#ch35-11) · [call_once：成功一次，异常后可重试](index.html#ch35-22) |
| 普通返回能直接写两个花括号字段，为什么 co_return 推导失败 | 协程 | co_return 的列表交给 promise.return_value。普通模板参数无法从裸列表推导；改用显式的 pair{12,3} 先形成有类型值，交付后输出 12 3。 | 1 分。[co_return 42 怎样把完成结果交给调用者？](index.html#ch37-18) · [转发的前提：花括号列表为什么推导不出 T？](index.html#ch19-22) |
| 只标注一个旧配置字段，属性在结构化绑定的哪个位置 | C++26 | 属性写在目标绑定名之后，标注 old_port。写在 auto 前标注整条声明。Clang 以 C++26 模式执行输出 8080，严格 C++23 报此语法属于 C++26 扩展。 | 0 分。已有结构化绑定语言增量但未教绑定名属性。 |
| 最后一行已读到内容，为什么设置异常掩码时立即抛错 | 标准库 | getline 已取得 READY，随后遇到 EOF 时保留内容，只设 eofbit。设置 exceptions 时立即用新掩码检查现有状态，引发异常。只选 badbit 后 EOF 不抛，输出 READY。 | 1 分。[getline 与 >>：明确分隔符消费](index.html#ch23-09) · [流异常掩码：读取失败何时会抛异常？](index.html#ch23-23) · [遇到 EOF 仍可能读成功：eof、fail 与 bool](index.html#ch22-11) |
| 把一段计算放进局部类后，为什么只认得固定偏移量 | 语言基础 | 局部类不能对外围函数局部实体进行 odr-use。固定 constexpr 整数在取值时满足无 odr-use 的条件，运行时 current 不符合。增加成员，从外层用 current 初始化，输出 9。 | 0 分。已有作用域及 constexpr，但未教局部类与 odr-use 的特例。 |

本轮替换 0 道题；原题与替换原因保留。

### 第 87 轮 · 2/10

| 题目 | 主考域 | 独立解答 | 冻结课件依据及缺口 |
|---|---|---|---|
| 只读配置能给读取统计加一吗 | 语言基础 | 两次读取仍得 4，mutable 允许修改读计数，输出 4 4 2。删除后，在 const 成员函数中递增普通数据成员违反类型限定。 | 1 分。[this、const 与 mutable：只读接口也要维护约束](index.html#ch15-03) |
| 批量构造第二张票失败后，调用者要析构几个槽位 | 对象与资源 | 成功批次构造两个对象、活跃数为 3，随后由调用者清理两个槽。失败时算法撤销已构造对象，活跃数回到 1，调用者只归还存储；已构造对象的销毁顺序在该算法中未指定。 | 0 分。有数组 new、单对象 construct_at 和一般异常清理，但没有这一批量算法的失败合同。 |
| 给泛型调用里的函数名加括号后，供应方重载还会被找到吗 | 模板与泛型 | 未限定的函数名可经调用实参的关联命名空间执行 ADL，供应方普通重载同等匹配时优先，输出 1 2。给函数名加括号后不再使用 ADL，两个调用均落回模板，输出 1 1。 | 0 分。现有 ADL 课讲限定名与 using，未讲括号改变被调表达式的语法形式。[friend 与 ADL：非成员接口也能靠实参被找到](index.html#ch15-06) · [普通重载与函数模板同时匹配时，谁优先？](index.html#ch21-08) |
| 把一段待发编号搬到新链表，结束位置上的一项会一起搬吗 | 标准库 | 源范围是 first 与 last 间的开区间，不含 last。以 20 为 last，只移 10，得到 10 99 与 20 30。以 30 为 last，则 10 和 20 依序插到 sent 开头，源余 30。 | 0 分。已有链表前驱操作原则，未教 splice_after 的区间和插入合同。 |
| 把 CMake 构建配置换成 Audit，为什么检查版静态库没有链接进去 | 工程实践 | Debug 默认选择 debug 标记后面的 checked；Audit 归入非 Debug 选 fast。顶层在首次 target_link_libraries 前把全局 DEBUG_CONFIGURATIONS 设为 Debug Audit 后，Audit 也链接 checked。 | 0 分。已有单配置与多配置用法，未讲这三项链接配置规则。 |
| 屏障汇总只做整数加法，去掉 noexcept 为什么构建失败 | 并发 | 完成闭包不抛异常时，标准 trait 为 true，汇总得到 11。删掉 noexcept 后闭包潜在抛异常，题面断言失败；屏障要求它以不抛方式可调用，实际没抛不改变声明。 | 1 分。[barrier 完成函数：汇总阶段结果与退出参与者](index.html#ch35-21) · [noexcept：接口上的不抛出承诺](index.html#ch13-09) |
| 队列只存 void 指针，可以把保存的协程地址换成 promise 地址吗 | 协程 | 保存 h.address 得到可由无类型句柄 from_address 恢复的值。promise 对象的地址不是此 API 规定的句柄地址来源。若队列知道准确 promise 类型，应以还原到该对象的指针调用相应 from_promise。两条合法路径各输出 7。 | 0 分。冻结课有有类型句柄的来源约束，未说明无类型接口对其原始地址的准确前提。[函数体跑完以后，帧还能留下吗？](index.html#ch37-04) |
| 从字符串视图创建输出流后，第一个字符写到哪 | C++26 | C++26 的 ostringstream 从 view 指定的三个字符复制 ABC。外部缓冲改为 AXC 不影响流。默认输出位置在缓冲开头所以写成 !BC，ate 定位末尾所以成为 ABC!。 | 0 分。已有输入输出流位置以及 ate 文件例，未教新构造和字符串缓冲区初始化。 |
| 计算资源的相对路径时，点和空路径分别表示什么 | 标准库 | 两端都是 src/images 时，没有需要向上或向下的组件，函数特意返回点。绝对路径和相对路径的输入不匹配，则返回空路径表示不能形成结果。 | 0 分。有路径拼接与规范化，未教这一接口的边界。 |
| 库在源码树里有公开别名，为什么安装后找不到同名目标 | 工程实践 | 本地 ALIAS 允许源码构建树用 renderer，安装时导出的是底层目标，默认基名 render_impl，前缀 Format::。设置对象自有 EXPORT_NAME 后，安装消费端可以用 Format::renderer 链接，实际输出 42。 | 0 分。有目标可见性及依赖传播，未教安装导出名。 |

本轮替换 0 道题；原题与替换原因保留。

### 第 88 轮 · 3/10

| 题目 | 主考域 | 独立解答 | 冻结课件依据及缺口 |
|---|---|---|---|
| 把线上的数字操作码直接放进花括号，为什么不能发出 | 语言基础 | 裸花括号实参是复制列表初始化，不能用这条枚举转换。显式写 Opcode{37} 使用直接列表初始化，固定底层 uint8_t 可表示常量 37，输出 37。 | 0 分。现有列出直接初始化且不能复制赋值，没有说明参数位置的列表分类。[enum 与 enum class：名字在哪里，值怎样转换？](index.html#ch11-07) |
| 会话默认移动赋值后，为什么新票据也被关闭 | 对象与资源 | 默认移动赋值是否对共用虚基赋值多次由标准留为未指定。若两个分支都执行移动，第二次从空源转移可能清空刚接管的所有者。手写 Session 只移动虚基票据一次，再更新读写计数，输出 ticket=37 read=2 write=3。 | 0 分。有虚基初始化与默认成员赋值，未教赋值时的独立规则。[unique_ptr 移动赋值时，谁清理目标原有资源？](index.html#ch17-06) |
| 已显式给出 string_view，为什么第二个字段仍是指针 | 模板与泛型 | 显式指定 string_view 只是包的首项，推导仍从剩下的参数扩展。按值参数把第二个字面量数组调整为 const char*。若要求全部元素为 string_view，用独立的 Element 参数和另一个推导包，并逐项构造 Element。 | 0 分。现有讲全推导与显式给定，但未教部分显式包和后续扩展的组合。 |
| 每个发货号都查到回执，为什么仍少了一份 | 标准库 | 原判为真，因为存在测试可以重复命中同一回执。题目未限定算法。先比较两边大小，再对每个发货编号分别用 count_if 求两边的出现次数。大小相同且这些次数全部相同即通过。实跑输出 1 0 1，两数组均未重排。 | 1 分。[只想知道有多少个偶数，还是全部都是偶数？](index.html#ch26-08) |
| 静态库和程序都构建成功，为什么没有链接映射 | 工程实践 | 静态库只归档，不在该步骤使用链接器。PRIVATE 链接选项不进入消费者的接口。把 LINKER:-map 配到可执行文件后，本地链接命令使用对应平台参数，产生记录归档成员的映射文件，原例与修复均输出 2。 | 0 分。有静态库归档扶持及依赖传播，未教最终链接选项与转发入口。 |
| 停止回调刷盘失败，为什么请求方的 catch 接不到 | 并发 | 首次成功请求停止在发起线程同步执行已登记回调。回调异常逃出会触发 terminate，外层 catch 接不到。回调体内处理异常并保存状态，返回后读取 7。 | 1 分。[stop_callback：停止已申请，注册时会发生什么？](index.html#ch35-02) |
| 销毁挂起的发送任务时，为什么没有写出放弃日志 | 协程 | 销毁一个暂停的帧不会恢复后续语句，也不是等待点抛异常。挂起前建立守卫，正常发送后标记完成。未完成销毁时守卫随作用域析构打印 abandoned，完成路径不打印。 | 1 分。[停在 co_await 时销毁，局部对象会怎样？](index.html#ch37-11) · [回滚守卫：正常返回 false 也能撤销修改吗？](index.html#ch17-23) |
| 第一字段已经是 uint16_t，包索引为什么仍推不出字段表 | C++26 | 包索引只取已经明确的包的第 0 项，不能从这个投影反推出整份类型包。显式指定 uint16_t、uint32_t 后第一个形成形参类型，输出 37。 | 0 分。已有索引规则和一般推导限制，但未讲这一形式是非推导上下文。 |
| 试运行配额的特化已经声明，为什么链接时仍找不到 | 模板与泛型 | 静态成员的显式特化无初始化器只有声明。这个已有特化不回退到主模板定义，ODR 使用时链接缺符号。用 {} 给出值初始化定义后输出 live=4 preview=0。 | 0 分。已有普通静态成员、显式函数模板特化和实例化，但无该形式的专门定义条件。 |
| 八路标志往左循环一格，为什么换了旋转函数仍丢一路 | 标准库 | 两种旧写法都是 02。先加宽再 rotl 是按 unsigned 的宽度轮转，高位本应回卷到第 0 位却还留在第 8 位，缩回八位后丢失。直接 rotl(uint8_t,1) 得 03，再 rotl(result,-1) 得 81。 | 0 分。课件讲循环保留最高位，未说明加宽改变回卷边界和负数步进的合同。 |

本轮替换 1 道题；原题与替换原因保留。

### 第 89 轮 · 1/10

| 题目 | 主考域 | 独立解答 | 冻结课件依据及缺口 |
|---|---|---|---|
| 只读配额的两层指针，为什么中间那层也要加 const | 语言基础 | const int *const* 可以从 int** 初始化并读出 6。改为 const int** 会缺少中间指针层的 const，编译拒绝。若允许这种转换，可经它把一个指向只读 int 的地址存入原 int*，破坏限定。 | 0 分。有单级 const 及二维数组指针路径，无多级限定转换规则。 |
| 移除销毁式 delete 后，谁先执行票据析构 | 对象与资源 | 有适用 destroying delete 时排除普通释放重载，由销毁式函数先打印、再调用对象析构。删掉后 delete 表达式先析构 close，再调用 ordinary delete。 | 0 分。提及销毁式删除是基类删除的例外，未教具体选择与析构责任。 |
| 给整数页显式实例化后，没调用的 size 为什么报错 | 模板与泛型 | 普通使用 Page<int> 只需声明和实际用到的成员定义，仍输出 6。显式实例化类定义会实例化符合条件的直接非模板成员，尚未调用的 size 也会因 int 没有成员而编译失败。 | 0 分。已有函数模板显式实例化和类成员按需实例化，未讲这条组合规则。 |
| 两路定时器的公约数改成公倍数，零间隔怎样算 | 标准库 | gcd(12,18)=6，gcd(12,0)=12。lcm 两组依次为 36、0。 | 0 分。现有课只明确双方都为零。[gcd 与 lcm：能求出公约数，就一定能求公倍数吗？](index.html#ch30-01) |
| 把 report.cpp 改成接口源码后，谁为它编译配额 | 工程实践 | PRIVATE source 归静态库编译，实际编译命令含 POLICY_LIMIT=4。INTERFACE 源由消费方编译，使用它自己的 POLICY_LIMIT=9，输出也变成 9。 | 0 分。有目标包含目录、公共编译特性与对象库，未讲接口源文件的接收。 |
| 两份令牌都收到停止请求，可以按相等去重吗 | 并发 | 复制 stop_source 时两个令牌关联同一停止状态，比较真且二者都收到请求。替换成独立创建的源，各自都停止但身份不同，结果由 1 1 1 变 0 1 1。 | 0 分。已有按令牌观察状态和 jthread 交换，但未讲等值语义与源复制。 |
| 两份挂起的计数任务，局部计数变成 static 后如何交错 | 协程 | 两次协程的自动局部各自保留，从 1 开始交错到 2，顺序为 1 1 2 2。改 static 后同一声明只维护一份对象，顺序为 1 2 3 4。 | 1 分。[停在 co_await 时销毁，局部对象会怎样？](index.html#ch37-11) · [名字只在函数内可见，值能留到下一次调用吗？](index.html#ch07-02) |
| 把拆包移进 if 条件后，先校验还是先取字段 | C++26 | 初始化语句先执行 get 分解，再检查 bool，日志 bind、check、reject。直接把分解写作条件后，先转换隐藏对象，即便 false 也随后初始化绑定，日志 check、bind、reject。 | 0 分。已有课程说明判断的是隐藏对象，未教条件声明下绑定的先后。 |
| 报文字段中间有零位，表示编号仍需要几位 | 标准库 | bit pattern 中只有两位为 1，因此 popcount 为 2。最高置位在第六位，bit_width 为 6。输入 0 时两者为 0。 | 0 分。已教非零值的最高置位规则，没有零输入的专门结果。[bit 工具：1010 的两个 1，与四位宽度怎样区分？](index.html#ch30-14) |
| 旧日志宏总是补逗号，为什么默认参数救不了空尾项 | 语言基础 | 空可变实参时 VA_OPT 不展开出逗号，可使用默认计数。带 3 时逗号存在。写死逗号会留下 audit("scan", )，语法不成立，默认实参不能替语法修复。 | 0 分。已有函数宏和普通默认参数，没有可变宏的条件展开机制。 |

本轮替换 0 道题；原题与替换原因保留。

### 第 90 轮 · 4/10

| 题目 | 主考域 | 独立解答 | 冻结课件依据及缺口 |
|---|---|---|---|
| 跳过无效编号后，扫描为什么一直读不进下一项 | 语言基础 | 原循环在负数处 continue，跳过去读下一项的语句，id 仍然是 -3。把 next 移入 for 的迭代表达式后，continue 也会推进，读三次并提交 7。 | 1 分。[continue 与 while 的推进位置](index.html#ch05-14) |
| 移动交接有数据的队列，为什么空接收端仍申请内存 | 对象与资源 | 目标容器资源与源不同，移动赋值不能接管其存储。null_memory_resource 拒绝新分配。普通移动构造从源取得分配器，接管原缓存而得到 4、8。 | 0 分。冻版只教 PMR 的移动赋值和普通容器惯用写法，未说明普通移动构造的资源选择。[pmr：vector 怎样使用一块现成缓冲区？](index.html#ch25-24) |
| 无参分类函数怎样保留显式模板实参并识别普通指针 | 模板与泛型 | 函数模板没有偏特化，可在原模板按类型分支。普通指针可直接写 is_pointer 检查；也可先 remove_cv，再经已教的类模板 T* 偏特化进行分类。int* const 得 P，int Row::* 不符合 T* 模式得 V。 | 1 分。[全特化、偏特化与函数重载：按不同机制定制](index.html#ch21-03) · [copy_constructible<T&> 为真，能证明对象可复制吗？](index.html#ch21-24) · [运算符重载：保留操作原有含义](index.html#ch15-05) |
| 日志路径的名字不同，一定要读取两次吗 | 标准库 | 词法正规化不会查询文件实体，不同路径名称可指向同一个硬链接文件。用 fs::equivalent 加错误码分出 same、different 和 error，缺路径先报告错误。 | 1 分。[文件系统操作：exists 成功后，还要检查 create 吗？](index.html#ch29-09) · [path 组件：/ 与 += 为什么得到不同路径？](index.html#ch29-08) |
| 库和头文件都已安装，独立消费者为何找不到头文件 | 工程实践 | 头文件已经被安装，但 BUILD_INTERFACE 在安装导出时不提供路径。增加相对 include 的 INSTALL_INTERFACE 公开用法，独立消费者使用迁移后的安装前缀仍能找到头、链接并输出 7。 | 0 分。已有构建树公开 include 和安装导出名字，没有这两类生成器表达式的路径规则。 |
| 已登记到达的线程为什么让屏障提前完成 | 并发 | arrive 已减一，再执行 arrive_and_wait 会继续减一。工作线程尚未到达时计数也可能归零。保留第一次返回的令牌，改 phase.wait(std::move(ticket)) 只等该次登记。 | 1 分。[latch 与 barrier：一次完成和重复阶段](index.html#ch35-19) · [barrier 完成函数：汇总阶段结果与退出参与者](index.html#ch35-21) |
| 把等待放进算术 lambda 后，为什么外层 Task 的 promise 没有作用 | 协程 | co_await 的直接所在函数体是 lambda，它自己需要 promise，不能使用 refresh 的 Task。把 co_await 放到 refresh 的函数体，用等待的结果调用普通 lambda 后，最终输出 42 1。 | 0 分。课件分别讲 lambda 协程与自由协程 traits，未说明嵌套函数体的归属边界。 |
| 旧回调类型里的省略号要补逗号，为什么参数包不用改 | C++26 | 非空参数列表后无逗号而直接写变参省略号，C++26 已弃用。补逗号保持原函数类型，调用输出 30。独立省略号及模板包展开不属该变化。 | 0 分。已有 C 风格变参与参数包差别，未讲这一 C++26 警告。 |
| 第一次 readsome 返回 0，为什么下一次仍能读到三个字节 | 标准库 | readsome 返回 0 只说明当前缓冲没有报告立即可取值，stream 仍 good。用 read 请求四字节，收到三个后达 EOF，读取 gcount 后交付 abc；eof 与 fail 都为真。 | 0 分。有短读和 eofbit，但无此接口与默认 showmanyc。[read 与 gcount：短读失败，已读字节还能用吗？](index.html#ch23-22) |
| 给类型检查补了括号，为什么 Release 仍接受错误类型 | 工程实践 | 额外圆括号保护模板参数逗号，阻止把它分成宏的两个实参。可编译后 Release 仍因 NDEBUG 关闭运行期检查。写 static_assert，即使定义 NDEBUG，类型不匹配仍编译失败。 | 0 分。已有宏参数括号用于展开分组，未讲切分宏调用实参的规则。[assert：调试断言与 NDEBUG](index.html#ch32-20) · [static_assert：让不成立的事实无法编译](index.html#ch20-03) |

本轮替换 1 道题；原题与替换原因保留。

### 第 91 轮 · 3/10

| 题目 | 主考域 | 独立解答 | 冻结课件依据及缺口 |
|---|---|---|---|
| 给未选中的三元运算分支加一元加号，修改还会写回草稿吗 | 语言基础 | 原条件两边为 int 左值，target 绑定草稿，赋 7 后读 7 8 7。加一元加号后即使右侧未求值，条件式结果也成纯右值，绑定到延寿的临时值，草稿保持 4，打印 4 8 7。 | 0 分。冻版讲同型左值、const 合并和类转换，未讲此值类别混合。[条件运算符：只求值一个候选表达式](index.html#ch19-07) |
| 单调内存资源归还一块后，原缓冲区能再分配吗 | 对象与资源 | 单调资源对单块 deallocate 无效果，第二次同大小分配向空上游请求，抛异常，打印 full。release 恢复资源的初始缓冲和增长状态，第二次能重新分配，打印 allocated。 | 0 分。已有批量归还和对象清理区别，未讲释放后的分配游标重置。[pmr：vector 怎样使用一块现成缓冲区？](index.html#ch25-24) |
| 源数据仍然只读，去掉末尾 const 为什么换了偏特化 | 模板与泛型 | const int* const 的未括号变量 decltype 保留顶层 const，符合 const T，因此为 const-object。去掉末尾 const 后仍指向 const int，但外层是普通指针，只匹配 T*，输出 pointer。 | 1 分。[decltype 的成员名特例：const 对象的成员为何能推导出 int？](index.html#ch19-20) · [指针类型别名加 const，会限制哪一层？](index.html#ch09-10) · [全特化、偏特化与函数重载：按不同机制定制](index.html#ch21-03) |
| 文件已定位到开头，换成追加模式会把 X 写在哪里 | 标准库 | ate 仅打开后定位到末尾，后续 seekp(0) 使 X 覆盖 A，输出 XBC。app 在每次写入前强制定位末尾，输出 ABCX。 | 1 分。[文件打开模式：截断、app 与 ate 分别改变什么？](index.html#ch23-24) |
| 配额工具已被默认构建，为什么父级安装目录里没有它 | 工程实践 | 父级默认目标 suite 依赖 quota，覆盖子目录对默认构建的排除，因此两版都得到 quota=7。父级安装仍忽略被排除子目录的安装规则，移除目录选项后才安装。 | 0 分。已有单目标排除和安装路径，未讲目录级的安装行为。 |
| 发放线程已退出，尝试领取失败能证明名额耗尽吗 | 并发 | release 已提供一个名额。try_acquire 可能真也可能虚假失败，false 只表示本次没扣掉。用 acquire 在成功扣减后才返回，随后打印 got。 | 0 分。有阻塞 acquire、release 及超时，但未讲非阻塞尝试的假失败。[counting_semaphore：许可计数与发布](index.html#ch35-17) |
| 给生成器补上第二个 int 后，为什么行内修改不再写回源值 | 协程 | 默认 generator<int> 的 reference 为 int&&，绑定后修改的是当前产出源值，得到 9 9。显式 generator<int,int> 的 reference 为 int，解引用产生值，修改副本后得到 7 9。 | 0 分。已有按引用或可移动值产出，未讲明确定义第二个模板参数时的特例。 |
| 去掉 template 之后，为什么两种字段不能再共用一对花括号 | C++26 | 枚举式展开对花括号的每项分别展开，int 路径输出 count=7，string_view 路径输出 tag=5。普通范围 for 需要从异构花括号推导同一种列表元素类型，因此失败。 | 0 分。有元组方式的展开课，没有这一语法和推导差异。 |
| 归档已去掉 .gz，再换扩展名会保留 .tar 吗 | 标准库 | stem 去掉 .gz 后得到 week.tar。此时 replace_extension 又将新的末扩展 .tar 移除，再加 .bak。用 += 保留 .tar，仅拼接 .bak。 | 1 分。[path 组件：/ 与 += 为什么得到不同路径？](index.html#ch29-08) |
| 对象已存在，取地址这一行为什么让写入被跳过 | 语言基础 | 类的重载 operator& 在这里返回空指针，条件阻止写入，因此仍是 7。用 std::addressof 则取得真正对象地址，写入并输出 9。 | 0 分。例子使用过 addressof，无针对重载地址运算符的语义说明。 |

本轮替换 2 道题；原题与替换原因保留。

### 第 92 轮 · 2/10

| 题目 | 主考域 | 独立解答 | 冻结课件依据及缺口 |
|---|---|---|---|
| 状态接口改收无符号整数后，为什么离线分支编译失败 | 语言基础 | switch 条件调整后为 unsigned int，case -1 必须成为该类型的转换常量表达式。此转换窄化而拒绝。保留有符号状态后输出 offline 与 ok。 | 0 分。已有 case 字面量、同值标签和通用窄化规则，未讲 case 的转换常量表达式和该边界。 |
| 回调换掉活动任务后，之前取到的任务指针还能读吗 | 对象与资源 | current 是活动句柄的引用，get 得到的裸指针不延长寿命。回调重绑活动句柄时原对象被销毁。先按值复制一份 shared_ptr，回调后这份强拥有者仍指向旧任务并输出 7。 | 1 分。[shared_ptr：多个所有者共享生命周期](index.html#ch13-05) |
| 友元和函数模板都已写好，为什么链接仍缺少 units | 模板与泛型 | 普通声明 friend int units(const Batch&) 产生一个非模板候选。ADL 能发现它，且同等匹配时它先于函数模板。找不到这份非模板定义时链接失败。写 units<> 绑定已声明的函数模板特化，成功输出 4。 | 0 分。有普通 friend 与 ADL，未教 friend 名称加空模板实参列表的含义。[friend 与 ADL：非成员接口也能靠实参被找到](index.html#ch15-06) · [普通重载与函数模板同时匹配时，谁优先？](index.html#ch21-08) |
| 待交接清单较短，怎样交换共同前缀并找出未交接项 | 标准库 | 三参 swap_ranges 没有第二段末尾可供检查，不能在这个较短的输入上执行。双范围 ranges 版交换共同前缀 1、2 与 9、8，返回 online 的值 3 和 staging.end。 | 0 分。现有范围返回类型与交换课未讲两个接口的具体合同。 |
| 库已安装，独立消费者为什么找不到 Threads::Threads | 工程实践 | Pulse 目标的公开链接接口引用 Threads::Threads。独立消费者只有 Pulse 的配置时，这个依赖目标未建立。安装配置先 include CMakeFindDependencyMacro 并 find_dependency(Threads)，再导入 Pulse 目标，独立程序输出 7。 | 0 分。已有目标链接传播和安装导出名，未教配置文件的传递查找。 |
| 给含字符串的进度快照套上 atomic，为什么实例化失败 | 并发 | std::atomic<T> 主模板对类型有平凡可复制等要求，含 string 的快照不能直接实例化。用同一 mutex 保护整体写入和按值读取，读锁内复制得到同一份业务状态。 | 0 分。现有 int、bool 和 atomic_ref 的教学不能推出泛型 atomic 对含 string 的检查。[unique_lock：为什么锁内取任务，锁外做计算？](index.html#ch35-13) |
| 显式 co_await 跳过暂停，为什么进度上报还会挂起 | 协程 | 显式 co_await 经过 await_transform 立即通过。本次 co_yield 直接等待 yield_value 的结果，故第一次恢复打印 open、prepared 后暂停，外面再报 progress 25。改 yield_value 的返回类型为 suspend_never 后，在报进度前完成 done。 | 1 分。[co_yield：一次调用，逐个交出多个值](index.html#ch37-21) · [await_transform：没有等待器成员的 Token 怎样被 co_await？](index.html#ch37-14) · [补齐 promise_type，让第一个协程跑起来](index.html#ch37-02) |
| 已经能写包索引，为什么命令行列号仍不能选字段 | C++26 | values...[col] 需要编译期的有效索引，运行时形参不能用。用 array{values...}.at(col) 保留运行期查找及越界异常，实跑 20 和 out of range。 | 0 分。课件演示常量模板下标但未说明该表达式限制，array 的运行时 at 合同也未展开。 |
| 泛型 lambda 已声明模板参数，为什么对象名后写 <double> 编译失败 | 模板与泛型 | 泛型 lambda 是有调用成员模板的对象，adjust<double> 不是合法模板名。用 adjust.operator()<double>(7) 明确指定调用运算符的参数，输出 8.5。外部 const double 接收结果不能从入参反推缺失的模板类型。 | 0 分。已有根据函数实参推导和泛型 lambda，不含显式呼叫成员模板的实际语法。 |
| 零长度缓冲要跳过写入，可以用 data 是否为空来判断吗 | 标准库 | 零长度 array 的 data 返回值由该接口留为未指定，不能用非空指针假定可写。用 !bytes.empty()，空和非空依次输出 false、true。旧写法有时观察相同，不构成保证。 | 0 分。已有 array 的长度与 data 借用，但无此零长度特化的边界。 |

本轮替换 2 道题；原题与替换原因保留。

### 第 93 轮 · 1/10

| 题目 | 主考域 | 独立解答 | 冻结课件依据及缺口 |
|---|---|---|---|
| 分支判断正确，为什么日志里只剩 0 和 1 | 语言基础 | == 先比较 code 与 0，再把 bool 结果转换成 int 赋给 status。分别打印 ok 1 和 error 0。先独立赋 status=code，再比较 status==0，打印 ok 0 与 error 7。 | 0 分。现有课讲比较与赋值差别，以及整数转布尔，未讲这个混合表达式的先后和反向转换。 |
| 记录已析构，为什么审计句柄仍依赖内存池 | 对象与资源 | 返回前弱引用未过期，最后强引用离开 report 时析构对象。audit 之后报告过期，输出 0 destroy 1。池须活过强所有者与相关弱引用；在函数内部新建局部池再返回 audit 会失去控制存储。 | 0 分。已有容器和内存池寿命，未把外部资源用于共享组且由弱引用延续的要求讲清。[shared_ptr：多个所有者共享生命周期](index.html#ch13-05) · [weak_ptr：观察共享对象，但不延长生命](index.html#ch13-06) |
| 元组前两列类型相同，怎样按位置生成快照 | 模板与泛型 | 对 tuple 使用按索引的 get。make_index_sequence<N> 得到从 0 到 N-1 的包，展开构造独立前缀。2 得 17 29，0 得空元组，4 在约束阶段拒绝。 | 0 分。讲过按位置读 tuple、参数包及简单约束，未教整数序列如何驱动这一展开。 |
| 每两条读数分一组，为什么漏掉中间那对告警 | 标准库 | slide(2) 得四个连续完整窗口，跨组的 71 82 告警一次。chunk(2) 按不重叠成组，告警零次。单项时前者没有完整窗，后者留一个短组。任一视图的宽度必须大于零。 | 0 分。冻结版窗口例只使用合法常量，未教零宽的前置条件。[C++23 窗口与折叠：分块、滑动、累积有何区别？](index.html#ch27-23) |
| 负向自检允许配置拒绝，为什么退出 42 也通过 | 工程实践 | WILL_FAIL 反转正常退出判断，2 和 42 都通过，0 失败，中止仍算进程错误。题面未指定包装实现。用已教的 CTest 显式 Shell 入口，以 Bash 执行子程序后立即比较 PIPESTATUS[0]，仅等于 2 时通过。四种输入均重跑。 | 1 分。[CTest 判定通过：退出码、输出匹配与空筛选](index.html#ch32-26) · [CTest 运行哪份程序，重定向由谁处理？](index.html#ch32-25) · [分辨诊断阶段：编译、链接、运行与逻辑](index.html#ch32-12) |
| 线程已 join，返回的结果引用还能修改吗 | 并发 | shared_future<int&> 返回外部 int 的引用，外部对象还活着，修改后两处读 10。将该引用指向工作函数局部对象时，join 后已销毁，不能修改。promise<int> 可交付独立值 7。 | 0 分。冻结课讲按值保存和 shared_future<int>::get 返回 const 引用，不能替代引用结果特化。 |
| 生成器声明为 const 后不能遍历，怎样只限制元素写入 | 协程 | 非 const 生成器的 begin 恢复协程；给拥有者加 const 不能启用遍历。直接适配不可复制的 view 左值也失败。先用 ref_view 借用可恢复对象，再给访问的元素加只读限定。实跑 7 9，修改元素被拒绝。 | 0 分。已有单遍恢复、借用和 const 视图概念，未教这一生成器适配链。 |
| 按坐标匹配记录，替换值为什么必须是一整条记录 | C++26 | C++26 replace 把旧值按投影后的 Key 类型推导，而写入要求的是元素 Entry。第一遍替换整个第一和第三条，配额 99 20 99，之后旧键不存在。Key 不能给 Entry 赋值。 | 0 分。有 ranges::find 与花括号值及一般投影，没有 replace 的独立写入约定。 |
| 用首项作初值时，只有一项还会调用折叠函数吗 | 标准库 | fold_left_first 以首项形成累计类型，从第二项起折叠。三项得到值 0.75、调用 2 次。单项值 3、零调用，空范围为空且零调用。返回均为 optional<double>。 | 0 分。已教带初值的 fold_left，未教此变体。 |
| 保留旧接口的弃用告警，怎样让其他警告继续卡构建 | 工程实践 | 保留 -Werror，并用 -Wno-error=deprecated-declarations 只降低弃用组。能看到告警但构建成功，输出 7。加未使用变量时其他告警仍升级为错误。 | 0 分。已有全局 Werror 与选择性启用、升级，没有单组降级组合。 |

本轮替换 2 道题；原题与替换原因保留。

### 第 94 轮 · 0/10

| 题目 | 主考域 | 独立解答 | 冻结课件依据及缺口 |
|---|---|---|---|
| 容量常量允许写半个 KiB 后，原来的后缀为什么不匹配 | 语言基础 | 2_kib 用 unsigned long long 数值重载，1.5_kib 用 long double。为两个字面量类别各提供对应重载，双版本均编译；只保留一种时另一种不先转换来匹配。 | 0 分。已有用户定义字符串字面量与单位示例，未讲两类数值入口的精确签名。 |
| 只构造三张票据时，回收缓冲区该传几个槽位 | 对象与资源 | allocate_at_least(8) 得未构造存储，按实际构造的三项 destroy_n。deallocate 仍需原地址，计数范围允许从请求 8 到实际 capacity，传 used=3 不满足。 | 0 分。冻结课讲普通 allocate 匹配同数量和已构造对象清理，无这项 C++23 分配合同。[分配与构造：管理两层生命周期](index.html#ch17-17) |
| 泛型表格访问器转发了表格，为什么只读入口仍能改行 | 模板与泛型 | 转发 const Table& 只限定其中保存的指针对象，仍指向可写 vector，front 仍是 string&。forward_like<Self> 把表格接口的 const 和引用形式应用到该值，从而呈现四种对应类别。 | 0 分。已有 forward 和转发引用，未讲此接口的跨对象传播语义。 |
| 启用重叠匹配后，正则扫描为什么一直记录位置 0 | 标准库 | 纯先行断言匹配长度为零，next cursor 若设成 matched end 会重复命中索引 0。regex_iterator 遇空匹配用自己的推进协议，从原始区间取得 0、2。 | 0 分。已有正则整串、搜索和捕获组，但无迭代器的零宽进展规则。 |
| CMake 安装成功后，为什么配额程序仍打印旧值 | 工程实践 | cmake --install 不负责生成目标，干净目录缺可执行文件时失败；有旧产物则安装该产物并输出 4。先 cmake --build，再成功安装，输出变成 9。 | 0 分。现有安装路径与 CTest 产物时点课，未给 install 的执行范围。 |
| 会话已经过期，原子弱指针的等待为什么还没结束 | 并发 | 强拥有者释放后弱指针变为过期，原子保存的弱指针仍有相同的关联。仅 notify 不能使比较条件改变。换成默认空弱指针再通知才可让 wait 看到变化。 | 0 分。已有原子等待一般行为及普通弱指针过期，无这项特化等价契约。 |
| 配额读取排队以后，怎样把提交时的对象快照放进帧 | 协程 | 普通成员协程在恢复时仍访问 q，读 9。改成 C++23 按值显式对象参数 this Quota snapshot，把副本作为实际协程形参存入帧，q 离开后仍可读 4。 | 0 分。有 C++23 只读引用显式对象形参，没有按值形式用于协程的示例。[跨暂停的对象寿命：下次恢复时还能读到谁？](index.html#ch37-24) |
| 尾段只剩两项，SIMD 的另外两路会变成有效采样吗 | C++26 | 输入只有两项，unchecked_load<Four> 要求至少四项，原路径不可执行。partial_load 将未读路值初始化，读到 0 9 0 0。发送数量以输入长度为准，真正发送 0 9。 | 0 分。已有 SIMD 通道、标量运算、归约和掩码，没有尾段加载合同。 |
| 报文字段换成内存拷贝后，两种机器还会写出同样的四字节吗 | 标准库 | memcpy 从对象的表示直接复制，所以小端和大端机器的顺序各随本机。用 endian 判断，在小端先 byteswap，再 memcpy，才能交付四字节大端协议。 | 0 分。有位工具和手工字节序列，未明确 memcpy 读取整数对象表示这一途径。[位工具：70 附近的二次幂、循环移位与字节交换](index.html#ch30-17) |
| 等完下一轮之后，上一轮屏障的令牌还能用吗 | 并发 | wait 的令牌只能指向同一屏障的本阶段或紧邻上一阶段。完成第二轮再把第一轮令牌交给第三轮违反前置条件。将等待提前到开始第二轮到达前，已完阶段就立即返回。 | 0 分。已有到达令牌与阶段等待，但未讲令牌可用的阶段窗口。 |

本轮替换 2 道题；原题与替换原因保留。

### 第 95 轮 · 3/10

| 题目 | 主考域 | 独立解答 | 冻结课件依据及缺口 |
|---|---|---|---|
| 省掉空审计函数后，为什么不能给三元表达式填 0 | 语言基础 | 两个 void 调用原来可编译；换成整数 0 不能和 void 匹配。直接用 if，或以 static_cast<void>(0) 保留条件表达式。 | 0 分。条件运算课讲类型统一和只求值一支，未讲 void 候选的类型规则。 |
| 给票据的深拷贝加 explicit 后，怎样保存一张独立备份 | 对象与资源 | 加 explicit 后备份的复制初始化找不到可用构造。改成 Ticket backup{active} 能调用该构造，修改副本后输出 7 8。 | 1 分。[explicit：阻止不经意的隐式转换](index.html#ch12-03) · [Rule of Five：深复制与安全移动维护唯一所有权](index.html#ch17-02) |
| 固定阈值表去掉模板实参后，为什么不再接受整数 0 | 模板与泛型 | 混用 long 和 int 的 std::array CTAD 失败。用 100L、0L、200L 提供三个同类型实参，得到 std::array<long,3>。 | 1 分。[泛型 lambda：让参数类型自动推导](index.html#ch18-06) · [包索引：直接取参数包中的一项](index.html#ch38-01) · [inplace_vector 批量追加超容量，旧内容会变吗？](index.html#ch41-03) |
| 发布链接改成相对路径后，为什么找不到同一份配额文件 | 标准库 | read_symlink 返回 catalog/quota.txt，而 publish/current 的相对目标会从 publish 解析，目标不存在。改成 ../catalog/quota.txt 后存在，绝对目标也能找到。 | 0 分。文件系统课区分词法、实体和悬挂状态，未讲创建相对符号链接的基点和读取。[文件系统操作：exists 成功后，还要检查 create 吗？](index.html#ch29-09) |
| 安装资源目录时删掉尾部斜杠，程序要从哪里读配额 | 工程实践 | 阶段前缀下 assets/ 安装内容到 share/quota.txt，启动输出 27。assets 安装包含目录自身的一层，原路径返回 1，改传 share/assets/quota.txt 后输出 27。 | 0 分。冻结安装课讲前缀和目标，没有此目录规则。[头文件使用 span，客户目标也需要 C++20 吗？](index.html#ch32-05) |
| 两个工作线程各记一位，改用 exchange 会丢哪一位 | 并发 | 两次 fetch_or 任意顺序都留下两位，结果 3。改用 exchange 后，a 先则 b 覆盖为 2，b 先则 a 追加为 3。两次 join 后读取。 | 0 分。冻结课有普通按位或和原子 fetch_add，没有 fetch_or 的精确操作。[RMW：fetch_add 的旧值与修改顺序](index.html#ch36-05) · [用 exchange 取走旧状态并写入新状态](index.html#ch36-02) · [thread 与 jthread：等待、析构与合作停止](index.html#ch35-01) |
| 缓存总是就绪，为什么仍然不能删除 await_suspend | 协程 | 原版就绪后跳过 await_suspend、领取 8。把成员声明为 deleted 之后等待表达式无法形成，编译失败。始终就绪仍须提供合法的空成员。 | 1 分。[co_await 表达式怎么得到一个值？](index.html#ch37-12) · [函数体跑完以后，帧还能留下吗？](index.html#ch37-04) · [= delete：明确禁止不合适的操作](index.html#ch14-04) |
| 拼接两段报表时把后段换成 list，还能用下标和 size 吗 | C++26 | 两组都是 vector 时 size 为 4，下标为 30。第二组改 list 后 size 仍为 4，下标拒编。用带末尾边界的 next 从起点走两步取得 30。 | 0 分。冻结课讲 concat 借用、引用统一和不连续，没有 size 和随机访问的约束。 |
| 把配额输出流换成读写流后，为什么 7 变成了 75 | 标准库 | 原 ofstream 截断旧文件，写出 quota=7，缺文件也新建。改 fstream 只覆盖开头，留下 quota=75，缺文件打不开。 | 0 分。冻结文件读写课示范打开、状态和清理，未说明这两种确切默认模式及行为。 |
| 接收队列换成 swap 后，两个内存池的队列还能交接吗 | 对象与资源 | 移动赋值把 3 和 5 带到 active，仍用 active_pool。分配器不等时直接交换违反前置条件；双方都用 active_pool 后能交换两组内容。 | 0 分。已有移动赋值和移动构造分配器的说明，未讲交换的分配器相等前置条件。[pmr：vector 怎样使用一块现成缓冲区？](index.html#ch25-24) |

本轮替换 0 道题；原题与替换原因保留。

### 第 96 轮 · 6/10

| 题目 | 主考域 | 独立解答 | 冻结课件依据及缺口 |
|---|---|---|---|
| 报文超长时，只比较尾指针为什么也不安全 | 语言基础 | 超过尾后位置的指针在加法时就不合法，无需等到读取。比较 length <= sizeof packet，长度 0、4、5 分别得 1、1、0。 | 1 分。[末尾之后的指针，为什么能减却不能读？](index.html#ch10-07) |
| 联合体能借失败记录读出标志，为什么不能顺手读取序号 | 对象与资源 | 共同前缀只包含同型同位置的 kind，读取它得到 1。第二项类型不同终止前缀，同样拼写和类型的后续 sequence 不再属于前缀，应读活动的 ok.sequence，得到 42。 | 0 分。冻结课有标准布局与成员偏移，但无联合体活动成员及共同初始序列例外。 |
| 偶数宽度写在偏特化里，为什么编译器算不出一半 | 模板与泛型 | 2 * Half 不能反向给偏特化推导 Half。让 Layout<Width,1> 直接推导 Width，再用 requires 压缩到偶数宽。输出 130 127 128。 | 0 分。冻结课有非推导类型形式和指针偏特化，未教非类型实参表达式的推导边界。 |
| 只收到两条耗时，为什么前四名里还留着旧数据 | 标准库 | 算法已排序写入前两项 7 和 12，输出后两项未覆盖，仍为 92、93。用 result.out 做循环终点。 | 0 分。已有全排序和复制算法的实际输出末尾，没有该算法的长度和返回值契约。 |
| 报表私有链接配额库，自己的弃用告警为什么也挡住构建 | 工程实践 | quota 的 PUBLIC 编译要求传给直接链接的 report，PRIVATE 链接仍消费 quota 的公开要求。只把 quota 的选项设为 PRIVATE，库仍用 -Werror，报表警告保留且可运行输出 7。 | 1 分。[头文件使用 span，客户目标也需要 C++20 吗？](index.html#ch32-05) · [assert、输入校验与检测工具各有职责](index.html#ch32-21) |
| 后台已经开始刷盘，为什么主线程注销停止回调卡住了 | 并发 | 主线程持 state_mutex 进入 reset，等待后台回调退出。回调需要同一把锁，无法推进。先退出 guard 作用域，再 reset 与 join，最终 flushed=1。 | 1 分。[stop_callback：停止已申请，注册时会发生什么？](index.html#ch35-02) · [异步捕获：值、拥有者与等待边界](index.html#ch35-04) · [thread 与 jthread：等待、析构与合作停止](index.html#ch35-01) |
| 加上按键等待后，为什么现成的等待器也不能直接用了 | 协程 | 普通显式等待不因已有 token 自身可等待就跳过 promise 转换。加一个接收 suspend_never 并原样返回的重载，两个等待点都直接继续，输出 7。 | 1 分。[await_transform：没有等待器成员的 Token 怎样被 co_await？](index.html#ch37-14) · [怎样在函数体的两行之间暂停？](index.html#ch37-10) |
| 迁移空回调后，为什么报表仍进入调用分支 | C++26 | 复制旧包装器本身作为新包装器的目标，外层为 true；调用时内层空 std::function 抛 bad_function_call。bridge 先查旧目标，空时返回空外层，正常目标保持。 | 0 分。已有两种包装器空状态对照，但未说明跨包装器构造时会保留空旧包装器为外层目标。[copyable_function：拥有并复制回调状态](index.html#ch41-24) |
| 协议约定双冒号分隔，为什么字段在单冒号处断开了 | 标准库 | find_first_of 把双冒号当字符集合，先在第一个冒号处命中。使用 raw.find(sep) 查整段分隔符，得到 edge:blue 和 quota；只有单冒号就查不到，进入 missing。 | 1 分。[string：查找、截取与替换](index.html#ch23-01) · [string_view：只读借用文本](index.html#ch22-02) |
| 给按值返回的快照赋值，为什么活动配额没变 | 语言基础 | snapshot 按值产生拥有独立数据的临时 Limits，给它赋值后临时销毁，活动值仍为 3。给 operator= 加 & 阻止在临时量上调用，具名草稿仍可赋值，apply 后活动值为 8。 | 1 分。[RAII：用对象生命周期管理资源](index.html#ch13-01) · [string_view：只读借用文本](index.html#ch22-02) · [成员函数的 & 与 &&：调用对象也有值类别](index.html#ch19-25) |

本轮替换 1 道题；原题与替换原因保留。

### 第 97 轮 · 3/10

| 题目 | 主考域 | 独立解答 | 冻结课件依据及缺口 |
|---|---|---|---|
| 协议编号改写成十六进制后，分类日志会变吗 | 语言基础 | 在给定 int 范围下，十进制 2147483648 走带符号的 long 或 long long，十六进制同值先匹配 unsigned int；给十六进制量加 LL 后选 long long。 | 0 分。已有进制写法和非十进制有符号、无符号混合候选，缺少能确定具体重载的候选次序与 LL 规则。 |
| 把外层向量换成 PMR 后，新字符串会从哪个池分配 | 对象与资源 | 普通外层向量原地构造字符串时不为内层选择 arena；PMR 外层向量使用其分配器参与内层构造，所以两个检查输出 false true。普通外层需显式向新的 PMR 字符串构造传 &arena。 | 0 分。已有独立 PMR 容器、资源释放和显式复制的分配器规则，未讲嵌套元素由外层传资源。 |
| 发布数值换成 float 后，编码重载会转去 double 吗 | 模板与泛型 | publish(7,&encode) 推导 T=int，再选 encode(int)。两个重载产生不同推导时指针参数成为非推导位置；float 版本目标为 void(float)，无匹配。显式写 publish<double> 后选 encode(double)。 | 0 分。课件分别讲纯重载集缺少目标类型和显式非推导包装，未覆盖冲突重载结果本身触发非推导。 |
| 目的表按十位分组后，合并会留下哪些原始编号 | 标准库 | 默认目的表得到 11 12 19 22，来源空。按十位分组时 12 和 19 对目的表已有 11 等价，留在来源；目标只增加 22，11 的值仍是 previous。 | 1 分。[排序以后，同组记录还能保留原来先后吗？](index.html#ch26-17) · [map::merge：合并后，冲突的记录留在哪里？](index.html#ch25-14) |
| 配额生成程序已经重编，为什么报告文件还是旧值 | 工程实践 | TARGET_FILE 使 quota 先重编，但没有让输出依赖其文件更新。新生成器单跑写 9，原报告还是 7。加入 DEPENDS quota 后，重编产物触发报告重新生成。 | 0 分。已有生成头的输入文件依赖及 DEPFILE，尚无可执行生成器重链接触发契约。 |
| 两路日志共用一个缓冲区，要各自包装同步流吗 | 并发 | 两个同步流包装的是同一个 streambuf，两条 A:12 和 B:34 各自完整，顺序不固定。改为直写 right 后不再与同步流的提交按其协议同步，有数据竞争风险。 | 1 分。[osyncstream 的 flush 与 emit 分别做什么？](index.html#ch35-10) |
| 查找直接接收临时生成器后，还能读取命中的记录吗 | 协程 | 具名生成器先产出 4、9，读出 hit 9，打印 after find 后才清理 close。临时版产出 4、9 后在该语句结尾清理 close，之后打印 after find。命中结果为 dangling，不能解引用。 | 1 分。[co_yield：一次调用，逐个交出多个值](index.html#ch37-21) · [从生成器当前位置创建子范围：谁持有游标？](index.html#ch37-22) · [view 离开作用域后，保存的迭代器还能使用吗？](index.html#ch27-14) · [string_view：只读借用文本](index.html#ch22-02) |
| 换成饱和除法后，零分母能一起交给它处理吗 | C++26 | 最小 int 除以负一饱和到最大 int，负七除二得到 -3。零分母不满足前置条件，应在调用前单独处理。 | 0 分。饱和课目前讲加法，未教除法的两类边界。 |
| 把编号复制进定长字段后，可以直接按 C 字符串打印吗 | 标准库 | copy 返回 2，五字节原区间变为 12???，未追加终止零。五字节版可在 copied 对应的位置补零；两字节版应按长度读取或扩大容量。 | 0 分。冻结课讲字符串截取及 C 字符串存储，没有该 copy 接口的数量和终止符契约。[char 与字符串：一个代码单元和一组代码单元](index.html#ch02-02) |
| 通道改为位域后，同一写入入口还能接收非 const 引用吗 | 语言基础 | 原程序先记 updated 4，最后为 3 4。替换成 write(header.channel) 时先选 unsigned&，随后禁止绑定位域而编译失败，不改选 const 版本。用普通值变量调用后再赋回。 | 0 分。位域课仅举单个 unsigned& 接口，没讲存在可绑定 const 重载时仍先选非 const 的规则。[结构化绑定得到位域时，const 引用会跟着改吗？](index.html#ch11-04) |

本轮替换 0 道题；原题与替换原因保留。

### 第 98 轮 · 1/10

| 题目 | 主考域 | 独立解答 | 冻结课件依据及缺口 |
|---|---|---|---|
| 两份权限标记都写着 read，为什么检查返回 0 | 语言基础 | 原式在 string_view 的内容比较中得到 true；改用两个 const char* 的内建比较时，首地址属于不同的存活数组，结果 false。恢复原行保持无分配并区分大小写。 | 0 分。已有指针身份、字符串比较和视图借用，未明确 C 字符串指针与 string_view 等值比较的接口对照。 |
| 析构已记录关闭失败，删掉 return 后为什么停止下一次导出 | 对象与资源 | 成员销毁异常可由析构函数级 try 捕获。catch 显式 return 会继续下一次导出，走到末尾会重新抛出，用户侧捕获。把 try 挪进函数体后不能捕获函数体结束之后的成员析构。 | 0 分。冻结版讲构造函数级处理器、析构时机和异常传播，未讲析构处理器的两个退出分支。 |
| 写入函数开始返回回执后，批处理为什么多出 combine 日志 | 模板与泛型 | 右折叠把内层 2 和 3 先合并，外层再合并 1 和内层返回的 3，打印 combine 2 3、combine 1 3。用 (static_cast<void>(work()), ...) 避免调用用户定义逗号。 | 0 分。折叠课有一元折叠顺序和逗号空包，未说明显式避开返回类的逗号重载。[参数包与折叠表达式](index.html#ch18-08) |
| 拼接日志改用左值引用后，为什么 accumulate 找不到回调 | 标准库 | C++20 起 accumulate 把累计值转成右值再交给回调。非常量左值引用绑定失败，改回按值接收和返回即可，输出 依次由 run、east、done 组成的竖线分隔文本。 | 0 分。冻结课讲 accumulate 的初值与顺序，未讲 C++20 传递累积器的值类别。[通过引用赋值，会修改原来的整数吗？](index.html#ch09-01) |
| 参数已经用了引号，生成器为什么拿到两段标签 | 工程实践 | CMake 引号本来把 north;night 交给命令为一个参数。COMMAND_EXPAND_LISTS 在生成阶段拆成两个参数，VERBATIM 照常传递这两个参数。去掉列表展开后输出 north;night。 | 0 分。冻结课讲生成头的输入依赖，未讲自定义命令参数列表展开。 |
| 后备停止源改成移动构造后，为什么主入口请求不到停止 | 并发 | 复制停止源时两源仍关联同一停止状态，owner 请求返回 true 并让令牌报告已请求。移后 owner 无关联，打印 0 0，接管状态的 fallback 仍能稍后请求。 | 0 分。有停止状态身份和令牌迁移条件，未讲停止源移动后的请求结果。[stop_callback：停止已申请，注册时会发生什么？](index.html#ch35-02) |
| 等候任务改成按值收票据，为什么还没创建 promise 就提交失败 | 协程 | 从调用者左值复制按值参数后，以原参数的右值构造帧中的副本，移动抛出在 promise 构造前，调用者 catch 处理。按值传入 int 后可独立恢复，看到 promise、read 12。 | 0 分。帧寿命课讲按值保存，异常课讲边界，但未讲这两个构造阶段的顺序和值类别。[跨暂停的对象寿命：下次恢复时还能读到谁？](index.html#ch37-24) · [协程体抛出的异常，调用者怎样收到？](index.html#ch37-20) |
| 主额度和备用额度都是整数，为什么 or_else 拒收备用值 | C++26 | 回退必须明确返回 optional<int&>，直接返回 int 或 reference_wrapper 都不符合。同型结果借用其目标。非空直接保留原绑定时不调用回退，空时回退绑定备用整数。 | 0 分。冻结课说明值特化的 or_else 及引用特化的观察和赋值，没有引用特化回退契约。[optional<T&>：可空的引用借用](index.html#ch41-15) |
| 递归清理缓存时，目录里的链接会带走正式文件吗 | 标准库 | 非空 cache 目录单独 remove 失败。remove_all 删除 temp.txt、page、符号链接 current 和 cache，共 4 项，正式目标保留。先看错误码，再看计数。 | 0 分。课上只讲 remove 链接和避免传错目录，没有返回计数及错误约定。[文件系统操作：exists 成功后，还要检查 create 吗？](index.html#ch29-09) |
| 数组已标成 64 字节对齐，为什么按类型查询后停用了快路径 | 语言基础 | alignof 查询数组类型的对齐，变量声明的 alignas 仍有效。把 64 放在 Frame 类声明上让它成为类型的一部分，用内部数组 size 得 16，不读类尾随填充。 | 1 分。[atomic_ref：对齐与同一对象访问协议](index.html#ch36-13) · [假共享：选择对齐与观察布局](index.html#ch36-15) · [修改所有元素，会改变 std::array 的数量吗？](index.html#ch10-01) · [标准布局与对齐：对象大小不等于成员大小之和](index.html#ch16-01) |

本轮替换 1 道题；原题与替换原因保留。

### 第 99 轮 · 1/10

| 题目 | 主考域 | 独立解答 | 冻结课件依据及缺口 |
|---|---|---|---|
| 两处配置都写了 status，换成旧接口的类型后怎样判断相等 | 语言基础 | 两份 string_view 按字符相等，输出 1。换成两个字面量指针时，字面量对象是否共用存储不固定，所以允许 0 或 1。恢复一侧为 string_view 后按文字比较。 | 0 分。已有独立数组与字符视图的对比，未讲相同字面量的身份不固定。[string_view：只读借用文本](index.html#ch22-02) |
| 清理日志加上通道编号后，活动票据还能用候选票据替换吗 | 对象与资源 | 原版先关闭 3，读取活动 5，最后关闭 5。加捕获后闭包不可赋值，阻止 unique_ptr 的移动赋值，仍可移动构造有同型删除器的新所有者。用普通有数据成员的可赋值函数对象。 | 0 分。冻结课分别讲捕获与独占移动赋值，没有闭包赋值资格的具体约定。[unique_ptr 移动赋值时，谁清理目标原有资源？](index.html#ch17-06) |
| 编码器选择换成 `_v` 后，两套配置会登记哪个编号 | 模板与泛型 | disjunction 继承第一个值转成 bool 为真的类型，所以 value 仍为编码器整数，输出 2 3 0。disjunction_v 把该值转换成 bool，输出 1 1 0。保留 value 以使用原编号。 | 0 分。冻结课有约束逻辑与 trait，但没有 disjunction 继承候选和布尔简写的契约。 |
| 把最后一次标记的扫描换成算法后，待回放数量会是多少 | 标准库 | 原循环按三种标记依次得到 2、0、0；find_last 返回含最后命中项的尾段，直接用长度得 3、0、1。把起点用带 end 边界的 next 推进一次后再计数。 | 0 分。已有前向查找和返回范围边界，未讲 find_last 返回子范围的精确规则。 |
| 安装精简版成功后，配额程序启动会读到什么 | 工程实践 | 全量安装带应用和配置，启动输出 7。只装 Runtime 时应用有而配置无，实际启动报 invalid quota 并返回 2。把配置的 install 规则也归入 Runtime。 | 0 分。已讲安装位置及旧产物，但没有组件名称和筛选行为。 |
| 把刷盘和关闭拆成两份停止回调，日志顺序会改变吗 | 并发 | 单回调先 F 再 C。拆成两份后可能 FC 或 CF，不能靠注册次序排序；把两步并入同一回调并按语句书写。 | 0 分。冻结课讲晚注册、重复请求、注销和等待，但未讲多个回调的次序。 |
| 给带补偿的传感器读数加上括号，报表会写出多少 | 协程 | 无括号时先等待 Reading 得到 int 后再加，输出 23。有括号时先计算 Reading 与 int 的重载加法，再等待该结果，输出 26。 | 0 分。冻结课讲等待协议及结果类型，未讲与二元表达式的组合优先级。 |
| 把优先派单表移到编译期，首条普通任务前有哪些编号 | C++26 | C++23 能运行分组，但不能把此经典 stable_partition 调用用于常量初始化。N5050 的 C++26 路径通过，按 2 3 5 8 排列，假组首项位置为 2。 | 0 分。冻结版 C++26 编译期稳定排序课没有这一分组接口。[partition：把偶数放前面，是否已经完成排序？](index.html#ch26-20) |
| 接收端多返回一条记录，迁移比较接口后对账会接受吗 | 标准库 | actual 更长时三迭代器只比较 4、7，输出 1；完整范围长度不同，输出 0。actual 只有一项时三迭代器缺有效第二范围，不能调用；完整范围版本仍安全返回 false。 | 1 分。[equal：只比前缀，还是比较两份完整清单？](index.html#ch26-09) |
| 扫描日志合到范围循环里以后，什么时候记录 close | 语言基础 | 具名 Trace 属于循环作用域，两版本都是 open、4、7、close。逗号表达式中的临时 Trace 在 C++20 初始化表达式结束时关闭，在 C++23 延长到循环结束。跨版本保持初始化语句。 | 0 分。冻结课程讲循环取元素及常见临时借用，没有这条 C++20 与 C++23 的明确规则。 |

本轮替换 1 道题；原题与替换原因保留。

### 第 100 轮 · 3/10

| 题目 | 主考域 | 独立解答 | 冻结课件依据及缺口 |
|---|---|---|---|
| 帧状态已能转成枚举，分派入口能直接用吗 | 语言基础 | switch 条件不会使用显式转换到枚举。先 static_cast<Mode>(event)，再进入枚举分派，示例结果为 pause。 | 0 分。已有 switch 枚举和显式 bool 的实例，未教类条件的转换约束。 |
| 租约没有可读地址，最后一次 reset 会留下什么 | 对象与资源 | 空地址的新共享组仍有强所有者。初始备份后输出 0 2 0，第一次 reset 后为 0 0，最后 reset 才调用删除器一次并产生 1 1。 | 0 分。现有空地址的示例来自别名构造，没有直接传空与自定义清理的契约。[shared_ptr 的访问地址为空，为什么还保活对象？](index.html#ch17-14) |
| 直接提交只要一个实参，通用回调入口也能接吗 | 模板与泛型 | 直接调用的默认实参补入后得到 10。把函数交给 invoke 的泛型入口，不从函数类型得到默认实参，invocable 约束失败。用 lambda 在正文直接调用 publish，仍返回 10。 | 1 分。[把函数地址当参数，怎样安全调用？](index.html#ch09-11) · [默认实参从 2 改成 5，为什么要重编所有依赖公共头的文件？](index.html#ch32-17) · [标准 concepts 的语义边界：表达式成立不等于符合规律](index.html#ch21-18) |
| 只清理空日志，空目录会通过现有筛选吗 | 标准库 | is_empty 会选空文件和空目录；先用 is_regular_file 过滤，再检查 is_empty，只留下 empty.log。 | 0 分。已有文件大小及删除规则，未讲 is_empty 的两类对象判定。 |
| 单项验收退出 0，程序的启动检查执行了吗 | 工程实践 | 正则 quota_check 不匹配 quota_smoke，普通命令虽返回 0 实际没有启动测试。改用 ctest --test-dir build -R '^quota_smoke$' --no-tests=error。 | 1 分。[CTest 判定通过：退出码、输出匹配与空筛选](index.html#ch32-26) |
| 交换两个结果发布端后，原领取者各收到什么 | 并发 | 两个发布者交换状态后，原领取端分别得到 30 和 10。再次调用 morning.get_future 仍失败，已领取标记随共享状态转移。 | 0 分。冻结课讲共享状态及领取限制，未说明发布端的 swap 合同。[promise、future 与 shared_future：交付和观察](index.html#ch35-08) |
| 等待确认后，原来的回执变量还能保留吗 | 协程 | verify_a 试图用 auto 保存 void，编译失败。verify_b 独立执行确认，把计数加到 1，随后 co_return 确认结果交给 promise，调用端取得 1。 | 1 分。[await_transform：没有等待器成员的 Token 怎样被 co_await？](index.html#ch37-14) · [co_await 表达式怎么得到一个值？](index.html#ch37-12) · [co_return 42 怎样把完成结果交给调用者？](index.html#ch37-18) |
| 两份待发清单等长，能沿用交换不抛异常的约定吗 | C++26 | array 的交换只需要元素交换满足不抛；非零容量 inplace_vector 还取决于元素移动构造，题设后者可抛，所以两个 noexcept 分别为 true、false。运行交换仍成功，输出 9 7。 | 0 分。已有固定容量的构造和插入约定，但未讲该交换规格。 |
| 收到的编号多了一条，比对器会记录哪几次比较 | 标准库 | 两段为 sized_range 且长度不同，比较返回 false。这个重载在此情形不会调用谓词或投影，所以 comparisons 为 0。 | 0 分。冻结课只有整体等值结果，没讲这条复杂度保证。[equal：只比前缀，还是比较两份完整清单？](index.html#ch26-09) |
| 常量视图的两个字段，哪一个还能自增 | 语言基础 | A 通过 int& 修改外部 total 为 4。B 对 const 对象的普通成员自增，不能编译。将 live 设为 const int&，可持续观察外部值但不能通过该成员修改。 | 0 分。已有通过 const 包装器的指针访问和引用成员的绑定规则，没有这个直接成员访问对照。 |

本轮替换 0 道题；原题与替换原因保留。

### 第 101 轮 · 5/10

| 题目 | 主考域 | 独立解答 | 冻结课件依据及缺口 |
|---|---|---|---|
| 队列等级校验合成一行后，哪些请求会被接受 | 语言基础 | 关系式先算 0 <= level，结果只为 0 或 1，再与 upper 比较，所以题中三次都为真。用两次比较和 && 后依次为假、真、假。 | 1 分。[范围比较：为什么不能把两个小于号连写？](index.html#ch04-15) |
| 给空策略成员加属性后，地址还能区分两种审计吗 | 对象与资源 | 不同空策略类型的标注成员可能共用地址，不能当作稳定的不同键。同型标注成员必须有不同地址。需要逻辑身份时用两个不同的枚举值。 | 0 分。标准布局课有成员偏移与填充，没有此属性或零大小子对象地址约束。 |
| 文本交给通用渲染回调时会登记哪种编号 | 模板与泛型 | 可写 entry 给访问器传 string&，模板可精确匹配左值，code 为 0。把调用处写成 visit(Render{}, as_const(entry)) 后两条候选匹配同等，普通文本重载优先，输出 1。 | 0 分。冻结课讲全备选检查和返回类型，未讲 visit 传给重载的引用类别。[普通重载与函数模板同时匹配时，谁优先？](index.html#ch21-08) |
| 流式视图停止导出后，下一阶段会先读到哪一项 | 标准库 | 输出 10、20。推进输入迭代器时已把 -1 提取到视图内部；take_while 因 -1 停止迭代，随后从原流读取会得到 30。若要保留分隔符，持有同一个底层迭代器，检查当前位置并读取 -1。 | 0 分。冻结课讲流视图单遍，没有 take_while 的终点契约。[istream_view：range 一定能重复遍历吗？](index.html#ch27-19) |
| 命令行工具换了文件名以后，CI 该对哪个名字发起构建 | 工程实践 | quota 是可构建的目标，quota-cli 是 OUTPUT_NAME 设置的文件名。先构建 quota，再按规则安装并启动 stage/bin/quota-cli，打印 quota ready。 | 0 分。冻结课讲导出目标名和安装产物，未讲 OUTPUT_NAME 与 --target。 |
| 把后台锁改成原子等待后，两名工作者都能进临界区吗 | 并发 | 两线程都可能看到 clear 后离开 wait。首次 test_and_set 返回 false 才取得占用权，另一线程返回 true 仍进入原临界区。把 test_and_set 放在循环条件，只在失败时等待，再次尝试；退出 clear release 后通知。 | 1 分。[atomic_flag：test_and_set 返回旧状态还是成功状态？](index.html#ch36-06) · [atomic wait/notify：变化等待与安全发布](index.html#ch36-11) |
| 生成器移交后，原变量还能按空范围处理吗 | 协程 | queued 单独遍历得到 3、5。移动已把帧交给 queued，pending 无可在初始暂停点恢复的协程，范围 for 调用 begin 时已经违反前置条件。重新赋入 batch() 再遍历。 | 1 分。[co_yield：一次调用，逐个交出多个值](index.html#ch37-21) |
| 配额视图改用 at 后，写入和越界各会怎样执行 | C++26 | const span<int> 仍可经 at 写入 int。位置 1 将 8 改为 7，位置 2 抛出 out_of_range。借用只读元素时用 span<const int>。 | 1 分。[span::at：在借用范围之外读取时抛出异常](index.html#ch41-33) · [first<2> 与 first(2)：前缀长度怎样进入类型？](index.html#ch10-11) |
| 只需要知道编码是否存在，换成二分查找为什么编译失败 | 标准库 | 旧 lower_bound 只按元素到键的方向，合法。binary_search 也要在命中位置判断反方向，原比较器不匹配。可先用 transform(&Item::code) 获得有序编号视图，再 ranges::binary_search，仅比较整数，实跑 1 0。 | 1 分。[lower_bound 指向 7，为什么仍没找到 4？](index.html#ch26-24) · [用 lower_bound 按记录的字段找边界](index.html#ch27-06) · [惰性 view：建立管道时有没有保存结果？](index.html#ch27-10) |
| 配额表换成二维数组后，旧下标还能取到同一格吗 | 语言基础 | C++23 重载双实参的 table[1,0] 得 14。内建数组不能用双实参下标，写 raw[1][0]。C++20 的 raw[1,0] 把逗号式的 0 当唯一索引，选中第 0 行，此写法已弃用。 | 0 分。现有内建二维数组和 mdspan 示例未教旧逗号表达式语义。 |

本轮替换 2 道题；原题与替换原因保留。

### 第 102 轮 · 5/10

| 题目 | 主考域 | 独立解答 | 冻结课件依据及缺口 |
|---|---|---|---|
| 同一个读取入口怎样接通写回能力 | 语言基础 | 对实现 Reader 与 Writer 的同一最派生对象，可从 Reader* 转到唯一公开 Writer 子对象，成功执行写入。只读对象没有对应子对象，转换失败得到空指针。 | 0 分。冻结课讲安全向下转型及失败，未教跨同一最派生对象的基类转换条件。 |
| 在原地址重新构造端口后，已登记的指针读到哪里 | 对象与资源 | 指针地址相同。对象是非 const 的完整 Endpoint，在原存储构造同类型完整对象；原指针和引用自动观察新对象。端口 443，经原指针累加后重试数 3。 | 1 分。[常量求值中也能在原地址构造对象](index.html#ch38-13) |
| 泛型选择器两次选中同一字段，后续读数会一起变吗 | 模板与泛型 | 同型可写及只读左值取得 const int&，改变底层整数后仍读到 8。int 和 long 左值的共同结果按算术条件表达式退回 long，局部 const 引用保留那个独立临时值 7。 | 0 分。课上有同一类的公共引用示例，未讲这个算术类型回退。[共同类型与共同引用：选中的配置要复制吗？](index.html#ch19-23) · [直接绑定临时字符串，为什么还能继续读？](index.html#ch09-03) |
| 配置槽能原地接收独占句柄吗 | 标准库 | shared_ptr 可复制，两个 any 保存的共享句柄仍关联同一资源，打印 8。改用 unique_ptr 后 emplace 目标类型不可拷贝，重载不满足，编译失败。 | 0 分。冻结课在取值和复制中讲用途，未明示此原位构造入口的要求。[shared_ptr：多个所有者共享生命周期](index.html#ch13-05) |
| 切换 SDK 目录后，重建的配额工具会读哪个库 | 工程实践 | find_library 在同一构建目录直接复用成功路径，只改 SDK_ROOT 仍链接旧库，前两次都输出 10。用 -U QUOTA_LIB 清理该缓存，再配置并链接，输出 20。 | 0 分。冻结课教构建探针白名单缓存，未讲该库查找入口的缓存和 -U。 |
| 一次性关闭回调能在执行中注销自己吗 | 并发 | 首次申请先打印 begin close。回调在本线程注销时立即完成，随后输出 end close。首个请求返回真，登记已空，第二次不执行回调且返回假。 | 1 分。[stop_callback：停止已申请，注册时会发生什么？](index.html#ch35-02) |
| 看到 ready 日志后就能确认这次发布吗 | 协程 | 正常路径先 ready 7，再审计成功。失败路径先 ready 7，局部对象正常清理时抛异常，promise 的处理器打印 failed；两次调用都正常返回。 | 1 分。[函数体跑完以后，帧还能留下吗？](index.html#ch37-04) · [显式完成与析构：失败要报告，资源仍要释放](index.html#ch17-22) · [协程体抛出的异常，调用者怎样收到？](index.html#ch37-20) |
| 用只读文本视图更新计数时，会写出几项 | C++26 | 命中 east 更新为 5，west 新插值初始化为 0 后递增到 1，size 为 2。非透明比较器或 C++23 不提供所需异构下标，string_view 也不能隐式转换为 string。 | 1 分。[C++26 的 map::at：用带长度的视图查键](index.html#ch41-37) · [透明比较器：map 能直接接收 string_view 查询吗？](index.html#ch25-11) |
| 两种方法命中同一档规则，百万条时该选哪个 | 标准库 | 此例两条二分路径都读到 50。map 迭代器非随机访问，通用算法虽省比较，但可能线性移动。调用 rules.lower_bound(7) 使用容器的搜索结构。 | 1 分。[lower_bound 指向 7，为什么仍没找到 4？](index.html#ch26-24) |
| 同一种票据能否分别放到堆上和预留槽位 | 对象与资源 | 先输出 heap、4、close 4，再在预留槽位构造并输出 9、close 9。::new 直接调用全局定位分配，去掉 :: 后落入 Ticket 的成员分配名字查找，槽位实参找不到可用重载。 | 0 分。已有两层寿命、定位释放及对齐规则，缺整个类分配查找及显式全局入口说明。 |

本轮替换 2 道题；原题与替换原因保留。

### 第 103 轮 · 3/10

| 题目 | 主考域 | 独立解答 | 冻结课件依据及缺口 |
|---|---|---|---|
| 缩短读取报文字段数的表达式 | 语言基础 | sizeof 的操作数不求值，不需要捕获 payload，原输出 4。std::size(payload) 是求值中的函数调用，需使用数组对象，空捕获不够。写 [&payload] 并在其寿命结束前调用，仍得到 4。 | 0 分。课件分别教未求值语境与 lambda 捕获，没有用 ODR 使用区分这两种写法。[sizeof、CHAR_BIT 与 numeric_limits 各回答什么](index.html#ch02-03) · [using std::size：标准后备与 ADL 怎样一起查长度？](index.html#ch21-11) |
| 旧会话的检查点改用只读入口 | 对象与资源 | 原版用修改来源的 LegacyLease(LegacyLease&) 复制，保存 7，原件 copies 加一。包含它的隐式复制构造也要求非 const 来源，改为 const LeaseRecord& 后返回时无法复制。保留 LeaseRecord&。 | 0 分。冻结课讲成员复制和 const 右值回退，没有这条推导签名的规则。[Rule of Zero：让资源成员管理自己](index.html#ch14-03) |
| 让关闭适配器使用标准概念 | 模板与泛型 | std::destructible 要求对象能不抛异常地销毁，显式 noexcept(false) 的 Ticket 不满足。若行为确实可保证不外抛，令析构为 noexcept 后再调用，输出 closed。 | 0 分。冻结课讲概念、析构失败和 noexcept，未讲该标准概念的精确条件。 |
| 状态查询未命中时构造标签 | 标准库 | raw 的静态类型是字符指针，静态匹配有指针重载，但空地址不满足 C 字符串区间条件，不能执行。nullptr 字面量有删除的重载，会拒编。先判断 raw，再用字符串视图或空视图。 | 0 分。有 string_view 借用、空视图与 C 字符串比较，未讲不同空指针入口。 |
| 调整配额程序的两处输出重定向 | 工程实践 | 从左到右设重定向。先改 stdout 再复制给 stderr，两行都进文件；先复制原 stdout 给 stderr 后只改 stdout，warning 留在原去向。要都存日志保留 >report.log 2>&1。 | 0 分。已有 Bash 管道状态和 CTest 启动是否经 shell，未教多个重定向的应用顺序。 |
| 两个工作线程领取进度后各加一 | 并发 | 两个领取端引用同一个 completed，join 只等待完成，不能替两个并发自增排序。对原地自增加共享互斥量和 lock_guard，join 后得到 2。 | 1 分。[promise、future 与 shared_future：交付和观察](index.html#ch35-08) · [数据竞争与逻辑竞争：原子步骤不等于事务](index.html#ch36-03) · [异步捕获：值、拥有者与等待边界](index.html#ch35-04) · [thread 与 jthread：等待、析构与合作停止](index.html#ch35-01) |
| 等待前先记下本次查询编号 | 协程 | 具名 query 是左值，用不上仅 && 的 operator co_await，本身也没有等待协议。先记录 7，再 co_await std::move(query)，由右值转换得到 Awaiter 后输出 70。 | 1 分。[两次 co_await 使用同一个等待器吗？](index.html#ch37-15) · [成员函数的 & 与 &&：调用对象也有值类别](index.html#ch19-25) · [co_await 表达式怎么得到一个值？](index.html#ch37-12) |
| 登记一份承诺不抛的可复制回调 | C++26 | 普通 copyable_function 包装无 noexcept 的 lambda 可以。把签名改为 noexcept 后构造失败。将确实不抛的目标写成 noexcept，复制后仍能输出 8 8。 | 0 分。冻结课讲 copyable_function 的 const 和目标复制及 move_only_function 的 noexcept，没有该可复制包装器的保证。 |
| 只更新窗口里的小时数据 | 语言基础 | 整体赋值复制全部数组元素与版本，输出 7 5。单独给内建数组字段赋值会被拒绝。把字段改为 array 后使用原字段级赋值，保留版本 4，输出 7 4。 | 0 分。冻结课讲类的成员赋值顺序，未讲内建数组成员如何参加默认赋值。[原生数组的长度，也属于对象类型吗？](index.html#ch10-02) |
| 同一行里写出金额和采样比例 | 标准库 | 默认格式按两位有效数字产生 1.3 和 0.0012。fixed 使两次都按小数点后两位输出 1.26、0.00。金额后插入 defaultfloat 会让同一精度重新按有效数字解释，得到 1.26、0.0012。 | 1 分。[流格式状态：精度、fixed 与恢复](index.html#ch23-16) · [float、double、long double 的精度](index.html#ch02-08) |

本轮替换 0 道题；原题与替换原因保留。

### 第 104 轮 · 3/10

| 题目 | 主考域 | 独立解答 | 冻结课件依据及缺口 |
|---|---|---|---|
| 移动端改用统一客户端下载后，为什么取了 100 条 | 语言基础 | mobile 静态类型选择 20，client 静态类型选择 100。两次虚分派都执行 Mobile::fetch，分别返回传入的数。可显式传 20。 | 1 分。[虚函数默认实参：参数按静态类型选，函数按动态类型选](index.html#ch16-03) |
| 排座测试里的两份临时座位各占用多久 | 对象与资源 | std::move 调用中的临时 Seat 在该语句结束时销毁，used 为 0。第二句直接绑定使新 Seat 活到块末，随后 used 为 1、离开块为 0。需要第一份保活时直接绑定临时或声明具名对象。 | 1 分。[直接绑定和传回引用：临时对象何时销毁？](index.html#ch09-14) |
| 票据通过快照模板的约束，为什么还是复制失败 | 模板与泛型 | 类还拥有合格的平凡移动操作和析构，故可满足 trivially_copyable；复制构造已经删除，生成快照时从 const T& 构造失败。约束应直接检查复制构造。 | 0 分。冻结课讲 trait 的完整类型要求与复制操作个别限制，未说明两种检查的关系。 |
| 归档脚本为什么把前一天最后一秒放进元旦分区 | 标准库 | 时间点比 UTC 纪元早一秒。time_point_cast<days> 向零截断得到第 0 天，为 1970 年 1 月 1 日。floor<days> 取不晚于该时点的整日，得到 1969 年 12 月 31 日。 | 1 分。[time_point：两个时间点相减，为什么得到时长？](index.html#ch29-03) · [月末规则：二月最后一天为何不是固定日期？](index.html#ch29-06) |
| 导入程序已经构建，为什么 CI 一项冒烟测试都没跑 | 工程实践 | 仅子目录开启使子构建目录能发现测试，根目录缺测试入口。把 enable_testing 放到根并重新配置，保留子目录的注册；CI 可要求至少一项实际测试。 | 0 分。冻结课教测试命令和空筛选，未讲目录级注册入口。 |
| 看到导入完成标记后，进度读数一定是 42 吗 | 并发 | signal fence 只约束同一线程与信号处理，不建立两线程间同步。用 ready 的 release 发布和 acquire 接收，读到对应 true 才读 relaxed progress，保证 42。 | 0 分。已有线程间原子屏障和内存序，未讲信号屏障。[release/acquire：发布普通数据的条件](index.html#ch36-08) |
| 恢复队列没有待处理任务时，为什么仍在循环 | 协程 | noop 转换成普通无类型句柄后仍为非空且 done 为 false，resume 无效果，原 while 不会结束。用默认构造的空句柄表达无待办，next 为 false 后短路。 | 0 分。冻结课对照空句柄和恢复目标，但未给 noop 的 done 合同。[await_suspend 返回句柄：恢复的是哪个协程？](index.html#ch37-13) |
| 备用巡检能用来创建回调槽，为什么替换现有槽会失败 | C++26 | 符合签名的备用闭包可构造 function_ref，但直接赋值会匹配删除的模板成员。先显式构造同型 function_ref，然后赋值，之后调用得到 7。闭包应继续存活。 | 0 分。已有构造、调用与寿命，未讲赋值约束。[function_ref 构造：接受目标，不代表延长它的寿命](index.html#ch41-19) |
| 两个朝向只差十度，为什么转向指令却要求转 350 度 | 标准库 | fmod 用向零截断的商，原输出 350、-350。remainder 选最近整数商，将转角化到半圈范围，得到 -10、10。恰好中点时选偶数商，两方向都满足题设。 | 0 分。冻结课讲整数除法和时长舍入，没有两个浮点余数函数的合同。 |
| 读取方法还能按原方式调用，为什么回调表拒绝它的地址 | 语言基础 | 显式对象形参参与普通函数指针签名，类型为 int (*)(const Header&, int)。用这个类型登记后调用 reader(header, 4)，得到 11。 | 0 分。冻结课解释点号如何提供显式对象形参，但未教地址类型和调用方式。 |

本轮替换 4 道题；原题与替换原因保留。

### 第 105 轮 · 4/10

| 题目 | 主考域 | 独立解答 | 冻结课件依据及缺口 |
|---|---|---|---|
| 两种写法读取同一个重试上限 | 语言基础 | 通过类名读取 4，本身不创建对象。第二个对象表达式先执行 acquire 并计数，然后读取同一个静态字段。输出 4 4 1。 | 0 分。冻结课讲静态数据共享和类名访问，但未讲经对象访问时的求值。 |
| 批次关闭失败后的三条日志 | 对象与资源 | 非空 delete 开始析构，输出 close 后抛异常。即使析构异常，选中的普通释放函数仍被调用，输出 release，然后进入外层 catch。 | 0 分。冻结课的普通 delete 只展示了正常遇到释放函数的路径。[显式完成与析构：失败要报告，资源仍要释放](index.html#ch17-22) |
| 两条库存记录和一次泛型检查 | 模板与泛型 | 范围 for 只要求 ++cursor，对这段游标编译合法，输出 7 9 false。ranges::range 的 begin 结果要满足迭代器要求，当前缺少可用游标的后置递增。补返回 void 的 operator++(int) 后得到 true。 | 0 分。冻结课解释 begin/end 发现与单遍游标的例子，没有该概念条件。 |
| 三次读取报文里的浮点字段 | 标准库 | fixed 对 12.5e1 只消费前缀 12.5，得到 1 0 12.5。scientific 允许指数且要求至少有指数，含指数得 1 1 125，不含指数不匹配，保留 -1。整体解析须同时检查错误码和位置。 | 0 分。冻结文本解析课没有这两种 chars_format 的差别。[from_chars：完整消费、范围错误与提交](index.html#ch23-13) |
| 两种拼法为同一个工具指定配额 | 工程实践 | 普通赋值下默认配额 3、环境变量仍 3、命令行变量为 9。换 ?= 后环境先定义变量，不使用 3，所以三次是 3、9、9。 | 0 分。冻结课已讲实际 Make 构建和参数传递，没有这三种值的优先级。 |
| 同一个包装器运行两次状态检查 | 并发 | packaged_task 直接调用时在主线程执行，并发布 7。移动进 thread 后目标由新线程执行，发布 9。两次工作结果通过 future 交付。 | 1 分。[packaged_task：拿到 future 时任务执行了吗？](index.html#ch34-12) · [thread 与 jthread：等待、析构与合作停止](index.html#ch35-01) |
| 首选配额被拒后会出现哪些日志 | 协程 | 编译通过。co_return 9 先尝试交付，return_value 抛出时仍处于用户的 try 范围，打印 retry 9。处理器 co_return 3 正常交付并最后挂起，打印 saved 3。 | 1 分。[函数体跑完以后，帧还能留下吗？](index.html#ch37-04) · [co_return 42 怎样把完成结果交给调用者？](index.html#ch37-18) · [协程体抛出的异常，调用者怎样收到？](index.html#ch37-20) · [重抛异常：保留原来的动态类型](index.html#ch17-16) |
| 查找返回后还能改写哪份配额 | C++26 | C++26 临时引用可选的迭代器借用维持存活的原整数，写后为 8。值特化拥有元素，临时值传给查找时返回 dangling。类型检查为 true。 | 1 分。[optional<T&>：可空的引用借用](index.html#ch41-15) · [optional 作为范围：零个或一个元素](index.html#ch41-05) · [view 离开作用域后，保存的迭代器还能使用吗？](index.html#ch27-14) |
| 发出前两张单后，怎样核对剩余清单 | 标准库 | shift_left 移动元素后给出有效前缀的新末尾，size 还是 4。擦掉剩余区间后 size 为 2，前缀为 30、40。 | 0 分。冻结课讲 rotate、remove 等算法的返回边界，未讲 shift_left。 |
| 配额宏在两条诊断日志里显示什么 | 语言基础 | 直接传给字符串化宏时，输出宏名 QUOTA_LEVEL。经外层宏先展开，再交给内层字符串化，所以第二行输出初始 3，改定义后输出 5。 | 1 分。[字符串化宏名，为什么不是它的数值？](index.html#ch08-08) |

本轮替换 0 道题；原题与替换原因保留。

### 第 106 轮 · 2/10

| 题目 | 主考域 | 独立解答 | 冻结课件依据及缺口 |
|---|---|---|---|
| 两种读数入口会调用同一份实现吗 | 语言基础 | 以公开的基类接口调用时先通过访问检查，虚分派仍执行派生类的私有覆写，返回 7。以派生类型直接调用时私有声明使访问失败。 | 0 分。课程有继承访问与虚派发规则，没有派发与覆写访问级别的组合。 |
| 两份待处理计数都能作为编译期默认值吗 | 对象与资源 | 首次声明即 default 的 InlineStats 值初始化会先清零，再调用默认构造。类外才 default 的 SplitStats 已属于用户提供构造，pending 缺初值导致常量对象构建失败。两个类都可写 int pending = 0。 | 0 分。冻结课比较首次声明 default 与手写空函数体，未讲类外 default 的边界。[聚合的版本差异：= default 也算声明构造函数](index.html#ch16-16) |
| 旧设备状态能进入新报文编码器吗 | 模板与泛型 | is_enum_v 允许两种枚举，得到 7 和 9。改成 C++23 的 is_scoped_enum_v 后，只接受有作用域枚举。固定底层类型本身不能证明有作用域。 | 0 分。已有静态枚举分类和底层类型规则，但无这个泛型 trait。 |
| 分隔符改成双冒号后，两种读入方式还能沿用吗 | 标准库 | 单遍字符输入与双字符模式不符合 lazy_split 的约束。用有前向遍历能力的具名文本可以切出 A、B；单字符模式允许单遍输入，但连续分隔符会产生空项。 | 0 分。已讲单遍流视图及已取得文本的拆分，没有 lazy_split 的组合约束。 |
| 单跑报表检查时会准备输入文件吗 | 工程实践 | DEPENDS 控制被选中项之间的顺序，不把准备项带到选中的测试里，检查缺 quota.txt。用 FIXTURES_SETUP、REQUIRED、CLEANUP 连接三个阶段后，同一筛选会运行准备、检查和清理。 | 0 分。冻结课讲目录、进程启动及筛选，未讲 fixture 的选中集行为。 |
| 备用模块再次发布就绪，等待方能消费几份信号 | 并发 | max 为 1 时，在第一次许可未消费前再次 release 超过前置条件。上限至少为 2 的实现会保有两个许可。若只需一次性就绪位，用 atomic<bool> 各发布 true 并通知，等待值不再为 false。 | 1 分。[counting_semaphore：许可计数与发布](index.html#ch35-17) · [atomic wait/notify：变化等待与安全发布](index.html#ch36-11) |
| 提前结束报表遍历时，内外两层会如何收尾 | 协程 | A 得到 4 后停止，父帧销毁时释放等待对象拥有的子帧，所以先 close child 再 close parent。B 消费完成后，子帧先清理，父继续并报告 parent continued，产出 9 后自行关闭。 | 1 分。[委托子生成器：先产出 1 再抛异常，外层还能补发 9 吗？](index.html#ch37-26) · [co_yield：一次调用，逐个交出多个值](index.html#ch37-21) · [停在 co_await 时销毁，局部对象会怎样？](index.html#ch37-11) |
| 用编码名称是否为空能判断探测状态吗 | C++26 | 依次输出 empty、empty、set、set。检查 mib 区分默认未知、未登记和已登记；直接构造 other 的名字为空，字符串未登记时仍保留原名。 | 0 分。已有同一登记编码的多个标签，没有 unknown 和 other 的构造区别。 |
| 跳过归档目录之后，清单还会记录哪些路径 | 标准库 | 停止递归时仍停在 archive，因此它仍进入结果。下次递增跳过 archive 的子项。需要连目录本身也排除时，在该 if 分支中 continue，使本轮不记录但仍执行循环递增。 | 0 分。冻结课有路径操作与递归删除，未讲递归迭代器的本轮标记。 |
| 三条限额初始化各会保存什么 | 语言基础 | A 使用非显式构造，保存 3。B 是显式构造的直接列表初始化，保存 4。C 的拷贝初始化不考虑显式构造，改用花括号直接初始化可保存 5。 | 0 分。课程教普通 explicit，未提供这种条件语法的合同。[explicit：阻止不经意的隐式转换](index.html#ch12-03) |

本轮替换 0 道题；原题与替换原因保留。

### 第 107 轮 · 2/10

| 题目 | 主考域 | 独立解答 | 冻结课件依据及缺口 |
|---|---|---|---|
| 审计槽的两项对齐要求 | 语言基础 | 三个对齐说明中最大非零要求是 64，初始输出 64。把 64 改成 0 后，两个零不生效，剩余要求 16。 | 0 分。已有类和变量对齐及查询，没有同一实体多个说明的规则。 |
| 交换票据后的三条审计记录 | 对象与资源 | 引用式删除器的两个值交换发生在外部对象上，先显示 2 1。对应资源交换后按 2:20、1:10 释放。按值删除器版本内部交换，外部仍显示 1 2，释放日志相同。 | 1 分。[unique_ptr::swap：交换后 reset 释放哪份资源？](index.html#ch17-08) · [自定义删除器：把C资源接入RAII](index.html#ch17-05) · [通过引用赋值，会修改原来的整数吗？](index.html#ch09-01) |
| 通用路由器会登记哪条规则 | 模板与泛型 | 包展开 using 将各基类调用运算符纳入重载集。普通转换优于省略号，所以先匹配 number、text。删除 using 后派生类中的同名兜底遮蔽基类，两次均走 default。 | 0 分。冻结课有普通 using 和重载排名规则，未讲继承包的 using 展开作用。 |
| 批量补记后的两条待办数 | 标准库 | 成员指针投影返回条目中的整数左值，泛型参数引用可写原数据，得到 3 6。返回 auto 值的投影给的是整数副本，仍可修改临时值，原数据保持 2 5。 | 0 分。有 for_each 函数对象和其他投影算法，未讲此接口组合调用。[view 元素：返回引用还是新值，由谁决定？](index.html#ch27-11) |
| 两套审计工具的安装输出 | 工程实践 | 父目录先创建子目录后才加宏时，父工具编译得到 1，子工具得到 0。把宏放到 add_subdirectory 前，两个实际安装程序都显示 1。 | 0 分。已有目标级宏和使用要求传播，未讲目录级属性的继承时点。 |
| 同一个审计缓冲区里的票据号 | 并发 | 每个同步流起初采用自己的十进制格式，输出 ticket=31 和 ticket=47。对它们各自 copyfmt 后采用源流十六进制，输出 ticket=1f、ticket=2f。两版均整行且不规定先后。 | 0 分。冻结课未讲从另一个流构造同步流时的格式初始化。[流格式状态：精度、fixed 与恢复](index.html#ch23-16) · [osyncstream 的 flush 与 emit 分别做什么？](index.html#ch35-10) |
| 两个队列入口恢复哪一份报表 | 协程 | 原来两个句柄指同一帧。先打印 1 start，随后另一句柄继续该帧并打印 1 end，两帧状态为 1 0。改成分别指向两帧后只打印 1 start、2 start，两帧都还没结束。 | 1 分。[移动 Task：空句柄与帧的独占销毁契约](index.html#ch37-09) · [怎样在函数体的两行之间暂停？](index.html#ch37-10) · [函数体跑完以后，帧还能留下吗？](index.html#ch37-04) |
| 告警文字拼接后的内存池 | C++26 | 左值拼接通过复制字符串再追加视图，PMR 复制选择默认资源，输出 warn:low 0。右值拼接在所持资源上追加后移动返回，输出 warn:low 1。 | 0 分。冻结课讲拼接结果拥有内容和 PMR 容器复制，但没有这两个加法重载的构造方式。[C++26 字符串拼接：哪一端需要拥有字符？](index.html#ch41-38) |
| 间隔抽取两个样本后写入 | 标准库 | slice 选下标 1、4，给代理赋 99 会写回这两个源值，得到 10 99 30 40 99 60。显式构造 valarray 得到副本，源仍是 10 20 30 40 50 60。 | 0 分。有跨度、视图和 mdspan 的切片，未讲该 valarray 接口。 |
| 通用回调登记中的三种来源 | 模板与泛型 | remove_cvref_t 后分别得到函数、函数指针和值类型。改 decay_t 后函数类型被转换为对应的函数指针，已有指针和闭包分类保持。因此输出由 function、pointer、object 改为 pointer、pointer、object。 | 0 分。冻结课讲过裸函数名向函数指针转换和移除 cvref，未讲两种类型别名的区别。 |

本轮替换 0 道题；原题与替换原因保留。

### 第 108 轮 · 3/10

| 题目 | 主考域 | 独立解答 | 冻结课件依据及缺口 |
|---|---|---|---|
| 三字节报文操作码怎样写进定长字段 | 语言基础 | GET 字面量还包含末尾零，char[3] 无法容纳这四项。用三个显式字符可声明并写出三字节；不写界限并用字面量时得到四项，发送会包含终止零。 | 1 分。[char 与字符串：一个代码单元和一组代码单元](index.html#ch02-02) · [转义字符与字符串中的内嵌零](index.html#ch04-05) · [原生数组的长度，也属于对象类型吗？](index.html#ch10-02) |
| 空白计数槽刚构造好就能显示吗 | 对象与资源 | 第一格已写 7；第二格仅默认构造 int，未写有效值，读它会产生未定义行为。对存储值构造，或读取前显式写零，才得到 7 0。按两项结束生命周期并归还分配。 | 0 分。冻结课讲过原始存储上的其他构造算法，没有这对接口的保证。[分配与构造：管理两层生命周期](index.html#ch17-17) |
| 审计接口会接收返回状态的回调吗 | 模板与泛型 | 要求 is_invocable_r_v<void> 时两条调用都通过，第二条的 bool 被忽略。若要返回类型确实为 void，使用复合 requires 和 same_as<void>。 | 0 分。已有 invocable、类型查询和复合约束，没有期望返回 void 的特例。[requires 表达式：四类要求分别检查什么](index.html#ch21-13) |
| 缓冲区刚好放满时下一次从哪里读 | 标准库 | 第一轮在正好存三字符后先检测到换行并提取，gcount 为 4，无失败，下项 Z。第二轮先遇容量边界而未提取 D，gcount 为 3，fail 为真，清状态后读取 D。 | 0 分。已有非成员字符串版 getline 和 read 的短读行为，无此成员重载规则。[read 与 gcount：短读失败，已读字节还能用吗？](index.html#ch23-22) |
| 配置脚本能在首次构建前封存生成的配额头吗 | 工程实践 | file(GENERATE) 排到生成阶段才写，当前配置代码读文件失败，尚未编译。file(CONFIGURE) 立即在配置阶段写出头，后续读文件、构建和启动均通过，输出 17。 | 0 分。冻结课讲配置与增量生成及 configure_file 的模板替换，未讲这组命令时点。 |
| 后台任务已登记，计算函数跑过了吗 | 并发 | worker 调用已执行一次计算并登记结果，所以第一行是 1 1 0。登记同步让主线程可确认此前调用，结果 future 仍未就绪。放行并退出后读取 31。 | 0 分。冻结课讲 promise 的退出发布及打包任务直接执行，没有这种组合接口。[packaged_task：拿到 future 时任务执行了吗？](index.html#ch34-12) |
| 尚未调用写入回调，登记日志会出现吗 | 协程 | 打印 start 后首次恢复打印 before、queued。第二次先由调用者打印 resume，再在 prepare 恢复求值，打印 issued、prepared，闭包未被调用。 | 1 分。[lambda 初始化捕获与 mutable：闭包也有自己的状态](index.html#ch19-17) · [调用者收到的对象从哪里来？](index.html#ch37-03) · [co_await 表达式怎么得到一个值？](index.html#ch37-12) |
| 配额类有虚基类，还能生成编译期默认值吗 | C++26 | C++26 在虚基构造也满足常量要求时支持 constexpr 派生构造，原程输出 17。去掉虚基构造函数的 constexpr 后，常量初始化不能调用该构造。 | 1 分。[C++26 常量求值：能构造带虚基类的对象吗？](index.html#ch38-15) |
| 扫描到文本末尾后还会命中吗 | 标准库 | pos=2 等于当前长度，空模式满足边界所以两次都是 2，且加零后仍为 2。pos=3 导致无合法起点，两次 npos。扫描业务可在调用前拒绝空模式。 | 0 分。已有 npos 和整段分隔符查询，缺空模式及起始位置规则。 |
| 前置声明后还来得及更换报文字段宽度吗 | 语言基础 | enum class Channel; 默认用 int，已能做 sizeof。后续定义用 unsigned char 会因底层类型不一致报错。需要小底层类型时从前置声明开始就写清楚，并改断言。 | 0 分。冻结课举了显式固定底层类型的前置声明，未讲省略时和补定义的约定。[enum 与 enum class：名字在哪里，值怎样转换？](index.html#ch11-07) |

本轮替换 0 道题；原题与替换原因保留。

### 第 109 轮 · 3/10

| 题目 | 主考域 | 独立解答 | 冻结课件依据及缺口 |
|---|---|---|---|
| 新增配额接口后，默认调用该走哪个版本 | 语言基础 | 两个 v1、v2 都是内联命名空间，api::quota() 纳入两份同等候选而报歧义。单独使用 api::v1::quota() 仍是 10。只保留 v2 的 inline 后默认 20、旧限定名 10。 | 0 分。冻结课讲命名空间限定和别名，未讲内联命名空间参与外层查找。 |
| 预留槽位归还时的两条关闭日志 | 对象与资源 | active->Base::~Base() 明确调用 Base 析构，原日志只写 base。去掉类限定直接调用析构可虚分派，或使用 destroy_at(active)，正确关闭日志为 ticket、base。预留存储继续由票池管理。 | 0 分。已有 virtual 删除和 destroy_at 单独示例，未讲显式析构调用的限定效果。[分配与构造：管理两层生命周期](index.html#ch17-17) |
| 给字段包装器收紧视图的传入方式 | 模板与泛型 | 让单一构造模板写 explicit(!std::convertible_to<U&&, T>)。字面量仍可隐式构造 a，视图只能直接构造 c，b 的复制初始化失败。主会话实际验证 west east 和三项类型断言。 | 1 分。[explicit：阻止不经意的隐式转换](index.html#ch12-03) · [copy_constructible<T&> 为真，能证明对象可复制吗？](index.html#ch21-24) · [concept：直接约束模板参数](index.html#ch20-01) · [透明比较器：map 能直接接收 string_view 查询吗？](index.html#ch25-11) |
| 读入标签后去掉行尾空白 | 标准库 | 旧式取到最后保留字符后，用其下标作长度漏掉它，得到 O。只含空白时直接使用 npos 尺寸会返回原空白，空输入仍空。先判断 npos，再取 substr(0,last+1)。 | 0 分。已有找整段或找任一字符和截取，未讲反向排除搜索。[string_view：只读借用文本](index.html#ch22-02) |
| 两份同名配额头文件，报表读到哪一份 | 工程实践 | SYSTEM BEFORE 仍把 current 当系统目录，普通目录优先，程序输出 10。去掉 SYSTEM 后两组同为普通目录，BEFORE 生效，得到 20。 | 0 分。冻结课讲头文件路径传播，没有系统目录排序规则。 |
| 后台导入失败后怎样清理暂存区 | 并发 | 谓词初次或唤醒后都由当前线程持锁调用。谓词在这个阶段抛出时，进入 catch 仍持有 mu，owns_lock 为 true，可在此清理。 | 1 分。[条件变量：等待状态满足](index.html#ch34-04) · [异步捕获：值、拥有者与等待边界](index.html#ch35-04) |
| 报表协程两次交出同一行 | 协程 | 首次将 row 左值交给 yield_value，等待对象为产出保存副本，改它不改原 row，因此 first=7。第二次交出 row 的右值类别，等待对象保留其地址，写回后 second=12。 | 0 分。冻结课讲生成器引用和值两种配置，未讲该隐式产出复制路径。[co_yield：一次调用，逐个交出多个值](index.html#ch37-21) |
| 加载配额前后创建的两个引用槽 | C++26 | 加载前构造 empty 引用槽会保持空。加载后构造绑定 owner 中的整数，改到 12。owner.reset 后整数寿命结束，但 after.has_value 只看内存地址，仍为真，不能继续读。需主动清空后再绑定。 | 0 分。冻结版教直接绑定整数和判空，不含此转换构造合同。[optional<T&>：可空的引用借用](index.html#ch41-15) · [optional 作为范围：零个或一个元素](index.html#ch41-05) |
| 发货回执乱序后怎样做对账 | 标准库 | equal 按对应位置比较，因此第一份乱序回执为假。is_permutation 保留输入，要求每个编号次数一致，第一份真、第二份假。 | 1 分。[equal：只比前缀，还是比较两份完整清单？](index.html#ch26-09) · [算法返回位置：何时才能解引用？](index.html#ch26-11) |
| 报表退出时两条审计回调的次序 | 对象与资源 | 先构造时打印 open，main 写 done。late 登记在构造之后，先于 close；early 登记在初始化之前，后于 close。依次 open、done、late、close、early。 | 0 分。冻结课只讲在现有静态对象初始化完成后登记的正向示例。[从 main 返回与直接 exit，清理顺序有何不同？](index.html#ch32-15) |

本轮替换 0 道题；原题与替换原因保留。

### 第 110 轮 · 3/10

| 题目 | 主考域 | 独立解答 | 冻结课件依据及缺口 |
|---|---|---|---|
| 报文入口改传字面量 | 语言基础 | 已有 Reply 只需到 Frame 的一次用户定义转换。字面量先到 Reply 再到 Frame 会需要两次，不能作为单个隐式转换序列。显式写 Frame 构造时，把到 Reply 的转换放进其构造实参。 | 0 分。已讲转换构造与重载选择，但未讲串接两个转换时的限制。 |
| 空批次与拒绝批次的分配结果 | 对象与资源 | 长度 0 合法，仍尝试分配且不构造元素，成功时输出 ready。负长度在 nonthrow 数组 new 中不调用分配函数并返回空，输出 null。长度 1 输出 open、ready、close。业务拒绝非正数时先判断 n <= 0。 | 0 分。已有零长度与解除非抛分配失败的例子，没有这条非法数组界限规则。[动态数组：数组所有者使用正确删除形式](index.html#ch17-03) |
| 审计记录的模板实参能否省掉 | 模板与泛型 | Alias 的名字不会附在匹配的真实特化类型中，原 show 无法反推别名模板。直接写 template<class T> void show(const AuditEntry<T>& item)，经别名展开后的模板形状可推得字段类型，输出 7。 | 0 分。已有别名类型身份和不能偏特化的约束，未教模板模板实参的反推边界。 |
| 按清单核对入库标签 | 标准库 | 独立的存在性查询两次都为真，忽略一份入库项只能匹配一个期望项的问题。ranges::includes 对同排序规则下的投影逐个覆盖，第一份因重复数量不足为假，第二份为真。 | 0 分。已有二分存在性和无序多重集合相等，未讲这个有序包含接口。 |
| 第二次更新归档后的配额程序 | 工程实践 | 第二次归档更新按成员 basename 找到原 config.o 并替换，链接留待 parse_limit 的符号未定义。分别生成 parse_config.o 和 export_config.o，重新从空归档打包，启动输出 4 7。 | 0 分。冻结课教静态库保留旧成员与链接顺序，没有用不同路径但同名的实际归档结果。 |
| 截止后的复核仍返回就绪 | 并发 | 复核开始时三种记录都已存在，现有谓词首次检查即为真。改成同时检查 ready && *ready <= deadline，才按发布时刻筛出真、真、假。 | 1 分。[条件变量：等待状态满足](index.html#ch34-04) |
| 把取样生成器接回批量复制入口 | 协程 | 经典 copy 要求首尾同型，生成器的迭代器与哨兵不同型。它的迭代器又不可复制，不能通过 common_view 把它直接适配成经典区间。改用 ranges::copy 的范围重载，输出 4、7。 | 0 分。冻结课讲生成器单遍、迭代器和子范围，没有 views::common 的条件。 |
| 合并配置更新后读取哪两个值 | C++26 | 当前模板展开为两个迭代分支，各自用 auto 值初始化局部对象，normalize 的引用形参只修改局部量，打印 80 edge。写 auto& 后两个分支分别绑定原配置，打印 81 edge-prod。 | 1 分。[展开语句：逐项生成适合各类型的代码](index.html#ch38-05) · [范围 for：逐个访问元素](index.html#ch05-10) |
| 多段发布编号的先后顺序 | 标准库 | 仅按长度依次 true、true、false、false。按给定词典序要求应为 false、true、true、false。使用 std::ranges::lexicographical_compare(a,b)。 | 0 分。冻结课教字符串 compare 和排序中的字典序，未给此范围算法。 |
| 大量待发节点的清理顺序 | 对象与资源 | reset 即刻开始首节点析构，先打印 1 再析构 next，因此常规日志 1、2、3。每轮先把 head 移入 node，再把 node->next 移回 head。node 离开作用域只销毁当前节点，循环有限递归深度地清空。 | 1 分。[构造顺序：先基类，再按声明顺序构造成员](index.html#ch15-11) · [unique_ptr 移动赋值时，谁清理目标原有资源？](index.html#ch17-06) |

本轮替换 1 道题；原题与替换原因保留。

### 第 111 轮 · 2/10

| 题目 | 主考域 | 独立解答 | 冻结课件依据及缺口 |
|---|---|---|---|
| 两种抛出写法各会留下哪条故障记录 | 语言基础 | grouped 两次打印 failed，因为整个条件式产生 Failure 值。separate 分别创建 Retry 和 Failure 异常，打印 retry、failed。 | 0 分。课件讲了条件式尝试转换和普通按值切片，未讲不同类值在这个条件下如何确定结果类型。[重抛异常：保留原来的动态类型](index.html#ch17-16) |
| 给空的资源槽加上带编号的清理记录 | 对象与资源 | 无捕获删除器可默认构造，空槽输出 0，安装整数后输出 7。带捕获闭包不能默认构造，给空槽同时传 nullptr 与 erase，末尾还会记录 drop 4。 | 0 分。已有闭包赋值和函数指针删除器示例，未讲按值闭包删除器的默认构造条件。 |
| 把审计缓冲区的两个默认值分到两处声明 | 模板与泛型 | 原声明的默认容量可被后来的定义合并，AuditBuffer<> 解析为 int 与 4，输出 4 12。交换后首次声明尚未给第二参数默认值，已经不合式。 | 0 分。只讲可合并及不可重复定义，未讲首次声明所在位置的尾部限制。[默认模板实参与非类型参数：默认值也成为类型身份](index.html#ch21-02) |
| 只留下第一张票，两种清理写法分别有何结果 | 标准库 | resize(1) 即使运行时会缩小，也需要对应的默认插入和移动插入条件，本机编译失败。erase 尾段可运行，输出 1 7。 | 0 分。有 resize 正常增减和 inplace_vector 容量边界，没有单参数 vector::resize 的类型条件。 |
| 配置阶段把两条命令合到一起后，工具会打印几 | 工程实践 | 合并在同一次 execute_process 的两个进程构成管道，第二段消费第一段的输出 4；拆开后第二次重新读入原文件值 2。 | 0 分。冻结课程没有这项 CMake 约定。 |
| 发布新记录后，旧记录的清理计数什么时候变 | 并发 | store 后旧值没有保留者，打印 2 1 和 1。exchange 将旧值交给 prior，先打印 2 0，随后 prior.reset 才打印 1。 | 1 分。[用 exchange 取走旧状态并写入新状态](index.html#ch36-02) · [shared_ptr 的三个并发层次](index.html#ch36-14) · [shared_ptr：多个所有者共享生命周期](index.html#ch13-05) |
| 生成报表时，先检查有没有首条记录 | 协程 | generator 没有 empty 或 size 可用，又不是前向范围，ranges::empty 无法选择首尾比较回退。只调用一次 begin 并比较哨兵，继续用该游标取值，依次打印 empty、produce、7、9。 | 0 分。单遍生成器课没有这个定制点的条件。[co_yield：一次调用，逐个交出多个值](index.html#ch37-21) |
| 会话销毁后核对留下的弱引用 | C++26 | 最后强所有者退出后，两个弱观察者都不能取得对象，原控制组仍存在。初次输出 1 1、1 0，reset 旧观察者后它与默认空观察者同为空，输出 0 1。 | 0 分。能找到已过期与空身份的区别，缺弱引用重置和双空比较的完整规则。[weak_ptr：观察共享对象，但不延长生命](index.html#ch13-06) · [owner_hash 与 owner_equal：别名指针按哪一组去重？](index.html#ch41-17) |
| 同一编号的两份查找条件 | 标准库 | 7,2 的两种查询都命中，7,3 的集合键查找命中而整对象查找未命中，输出 1 1、1 0。 | 1 分。[set 的等价键：11 与 19 为什么不能都插入？](index.html#ch25-09) · [set：重复插入一个键，会增加数量吗？](index.html#ch25-08) · [C++26 ranges::find：花括号查找值从哪里得到类型？](index.html#ch41-46) |
| 页码字面量只改后缀时的两次调用 | 语言基础 | 7L 精确匹配公开重载，打印 17；7 精确匹配私有 int 重载，随后访问检查失败。 | 0 分。已有转换排序和访问规则的独立讲解，未讲私有函数仍参与选优以及后续检查。 |

本轮替换 2 道题；原题与替换原因保留。

### 第 112 轮 · 2/10

| 题目 | 主考域 | 独立解答 | 冻结课件依据及缺口 |
|---|---|---|---|
| 加上离线分支后，补录计数无法编译 | 语言基础 | 写 online ? total : throw ... 后，在线分支仍是 total 的左值，离线时抛出并由外层接收。两次组合输出 offline、5。普通 void 调用无法用同一规则。 | 0 分。讲义提到 throw 有不同的规则，但没有可用于预测 auto& 绑定的具体规则。 |
| 交换前两张票后，备用票上记了哪个站点 | 对象与资源 | 两组引用式删除器交换外部 east 和 west 的值。第三张票仍借用 east，所以原版输出 W2、E1、W3；改存独立值后前两张仍正确，第三张变回 E3。 | 1 分。[unique_ptr::swap：交换后 reset 释放哪份资源？](index.html#ch17-08) · [自定义删除器：把C资源接入RAII](index.html#ch17-05) · [通过引用赋值，会修改原来的整数吗？](index.html#ch09-01) |
| 同样是三项采样，哪种数组能推导出长度 | 模板与泛型 | 原生数组界限能从 int N 推为 3。std::array 的第二实参是 std::size_t，模板写 int N 导致不匹配。改第二个重载的参数类型后两次输出 3。 | 0 分。数组引用课有固定长度，未解释这里为何不受 std::array 对应参数类型的同一约束。[默认模板实参与非类型参数：默认值也成为类型身份](index.html#ch21-02) |
| 脱敏后，报表里的用户和重试字段去哪了 | 标准库 | format_no_copy 只输出两个匹配项的替换，得到 token=***token=***。去掉此标志，保留未匹配字段且继续替换两处。 | 0 分。已有搜索和替换用途，缺这一格式选项的确切行为。 |
| 配额库为何在第二次构建时换了产物 | 工程实践 | 首次创建 quota 时缓存中未定义 BUILD_SHARED_LIBS，得到静态；第二次从缓存读 ON，得到共享库。把 option 移到创建前，明确 ON/OFF 用新目录验证。 | 0 分。冻结课程没有这个构建配置条件。 |
| 后台审计已经结束，原计数为什么还是零 | 并发 | 线程原本持有 audit 的值副本，并以右值调用，选择 archive-only。使用 std::ref(audit) 后，通过引用包装调用原左值，join 后可读到 1。 | 0 分。课程讲了普通入口实参以右值传入，但未明确调用器本身的调用类别。[thread 参数：按值、std::ref 与移动所有权分别传了什么？](index.html#ch35-03) · [thread 与 jthread：等待、析构与合作停止](index.html#ch35-01) |
| 报告能发布一条活动码，为什么接不上整批 | 协程 | 父生成器 yield 需要 int&&，子生成器暴露 int&，不满足生成器委托重载也不满足普通范围要求。逐个读取到独立 int 再 yield，输出 0、4、8。 | 0 分。展示了相配类型的委托，未讲这两个不同入口的元素类型约束。 |
| 接上备用清单后，为什么查找结果不能解引用 | C++26 | 单个 span 使用 views::all，查找仍得到可用迭代器；两个范围生成 concat_view，临时视图销毁后算法仅返回 dangling。保存 both 后从活着的左值取迭代器，检查 end。 | 0 分。主线介绍了借用和 concat 对底层数据的访问，未讲单段和双段接口在 borrowed_range 上的不同。[view 离开作用域后，保存的迭代器还能使用吗？](index.html#ch27-14) |
| 报文缓冲区已换新，为什么仍读不到布尔值 | 标准库 | 原报告耗尽后保留错误状态，str 与 copyfmt 均未清除。格式已设为 boolalpha，只要 input.clear() 再提取就打印 true。 | 1 分。[str 已换成 34，为什么下一次读取还留下 7？](index.html#ch23-12) · [流格式状态：精度、fixed 与恢复](index.html#ch23-16) |
| 两个重试码都等于 3，为什么进了不同的审计入口 | 语言基础 | 普通无固定底层类型的枚举提升为 int，输出 metric；固定 unsigned char 的枚举在这两个可行提升间优先匹配其固定底层类型，输出 byte。显式转 int 后两次 metric。 | 0 分。有作用域、底层类型与普通整数转换的说明，没有固定底层的这个专门排序。 |

本轮替换 0 道题；原题与替换原因保留。

### 第 113 轮 · 4/10

| 题目 | 主考域 | 独立解答 | 冻结课件依据及缺口 |
|---|---|---|---|
| JSON 日志改写后，行尾检查会打印什么 | 语言基础 | 原例的内容含末尾换行，得到 12 1。改用原始字面量后，末尾为反斜杠和 n，得到 13 0。把原始片段后拼接普通的换行字面量，恢复 12 1。 | 1 分。[原始字符串保留反斜杠和换行](index.html#ch04-06) · [相邻字符串在翻译阶段拼接](index.html#ch04-07) |
| 交接票据后，两个关闭动作会记录哪个通道 | 对象与资源 | reset 交接打印 1:10、local=1、1:20。移动赋值先用原 local 清理 10，再把 remote 的值赋给 local，绑定仍是 local。打印 1:10、local=2、2:20。修改 remote 不会影响 local。 | 1 分。[unique_ptr 移动赋值时，谁清理目标原有资源？](index.html#ch17-06) · [自定义删除器：把C资源接入RAII](index.html#ch17-05) · [通过引用赋值，会修改原来的整数吗？](index.html#ch09-01) |
| 给审计入口补一个指针模板后，数组会走哪一版 | 模板与泛型 | 原版数组引用能推导 N 为 3。加入指针模板后，数组转换成指针的匹配与引用绑定不能据此排出先后，且模板偏序也没有更优者，因而歧义。 | 0 分。已有精确匹配、数组退化和其他偏序歧义示例，未讲转换子序列比较排除左值变换，也未说明这两个模板的比较。[数组形参写了方括号，会保留长度吗？](index.html#ch10-05) · [默认模板实参与非类型参数：默认值也成为类型身份](index.html#ch21-02) |
| 小组转换改写后，展平结果还能交给审计吗 | 标准库 | 引用返回时展平视图可向前遍历，打印四个元素和 4。去掉引用返回后会产生临时小组，仍能单遍读取 2、4、6、8，但 audit 的前向范围约束不成立。 | 0 分。已有管道与 join_with 分隔示例，没有 join 的引用、临时缓存和遍历级别契约。[练习：为函数选择返回值或引用](index.html#ch19-08) · [值类别：具名的右值引用表达式仍是左值](index.html#ch19-01) |
| 关掉复制消除后，两种报表工厂各会移动几次 | 工程实践 | Clang 20 默认具名返回只打印 open，关闭可选消除后再打印 move。直接返回 Report{} 的两个版本都只打印 open。具名返回的消除是可选行为，后者是 C++17 起的规则。 | 1 分。[返回值：C++17 必选消除与可选 NRVO](index.html#ch16-12) |
| 工作线程去掉一次 move 后，主线程会收到什么 | 并发 | 原版右值移动成功，主线程打印 ok。改为左值复制时 set_value 抛出 copy，交付状态仍未就绪。捕获后可 set_exception，get 重抛，打印 copy。 | 0 分。已有通过 set_exception 交付错误及重复交付的说明，没有结果构造失败如何影响就绪状态。[promise、future 与 shared_future：交付和观察](index.html#ch35-08) |
| 审计票据多经过一层包装后，报表还能打印吗 | 协程 | 原版外层转换返回 Ready，直接调用其等待协议并打印 7。改后外层返回 Ticket，协议在 Ticket 上查找而不再转换，缺少 await_ready，编译失败。 | 1 分。[两次 co_await 使用同一个等待器吗？](index.html#ch37-15) · [co_await 表达式怎么得到一个值？](index.html#ch37-12) |
| 缓存键改传 string_view 后，两次登记能否照常执行 | C++26 | C++23 没有异构 try_emplace，视图不能隐式转为 string。C++26 透明比较器直接传视图时打印 build 7、1 0，重复键不构造映射值。默认比较器无法使用异构重载。 | 0 分。冻结版讲了异构查找与 at，未讲 try_emplace 的 C++26 异构重载。[透明比较器：map 能直接接收 string_view 查询吗？](index.html#ch25-11) · [map：同一个键写入两次，旧值会被覆盖吗？](index.html#ch25-10) |
| 两种指令缓冲写法各会保存几项 | 标准库 | 按值 CTAD 让原版保存一个 const char*。to_array 保存三个 char，含终止零，可改首字符，得到 n、o、终止零。 | 0 分。讲了原生数组和 std::array，但没有 to_array 的保留长度和元素类型规则。 |
| 统一报表字段后，汇总对象还可以复用读取入口吗 | 语言基础 | 改动和调用都通过编译。经显式转换的成员指针仍指 Export::pages，应用到 report 得 8。应用到只有 Base 部分的 summary 没有所指成员，行为未定义，未执行。 | 0 分。已讲对继承来的基类成员取地址，未讲逆向显式转换或转换后的使用前提。 |

本轮替换 0 道题；原题与替换原因保留。

### 第 114 轮 · 1/10

| 题目 | 主考域 | 独立解答 | 冻结课件依据及缺口 |
|---|---|---|---|
| 调整缓冲区下标的写法后，审计会先记哪一项 | 语言基础 | 原版先调用 read_slot 再调用 read_buffer，输出 slot、buffer、28。交换下标两侧后仍读取偏移 1，各调用按 buffer、slot 排序。 | 0 分。冻结课件展示正常读下标及多实参语法差异，没有换边的操作规则和求值顺序。 |
| 导出两块数据时，许可究竟何时归还 | 对象与资源 | 原版为 open 1、chunk 1、close 1、open 2、chunk 2、close 2、export。先声明一个具名 permit，再用它构造两个元素，输出 open 1、chunk 1、chunk 1、export、close 1。 | 0 分。冻结课件给出一般函数实参临时量的寿命，没有数组元素构造的专门规则。[直接绑定和传回引用：临时对象何时销毁？](index.html#ch09-14) · [通过引用赋值，会修改原来的整数吗？](index.html#ch09-01) |
| 两种票据进入同一程序后，怎样提供编号读取入口 | 模板与泛型 | 第二个 Badge 特化产生同一个 read_code(int) 定义，编译报重定义。以 const Badge& 作形参后，两个特化提供不同的普通友元，由 ADL 找到，返回 40 和 7。 | 0 分。现有示例中的友元参数总含特化类型，未说明不依赖参数的定义会在类特化实例化时重复。[friend 与 ADL：非成员接口也能靠实参被找到](index.html#ch15-06) |
| 用旧报文的起始编号生成四个发布号 | 标准库 | 以 uint8_t 为值类型，本地种子从 254 写出四项 254、255、0、1。用 unsigned 的 254u 作种子后，得到 254、255、256、257。 | 0 分。已讲按值推导和无符号回绕，但冻结课件的 iota 是生成视图，未讲 std::iota 的种子和输出契约。 |
| 额度检查构建成功后，为什么缺失值仍被接收 | 工程实践 | 两个目标均可链接并启动。检查实现按有限值前提编译时观察为 1 1。保留 -O2，去掉实现的 -ffinite-math-only，重编实现并用原调用目标重新链接，观察为 0 1。 | 0 分。课件说明 NaN 分类，未讲有限值编译选项可改写该检查。[浮点边界：min 为什么是正数，NaN 又该怎样识别？](index.html#ch30-05) |
| 导入线程已经结束，等待检查为什么仍报告未就绪 | 并发 | 工作结束后共享 ready 为真，但原谓词读取旧副本，打印 1 0。按引用捕获后持同一把锁检查共享对象，打印 1 1。实际等待可用持锁的谓词 wait。 | 0 分。冻结课件讲了谓词 wait 和到达截止时间的 wait_until，未说明这个 wait_for 重载的结果和零时长规则。[lambda 初始化捕获与 mutable：闭包也有自己的状态](index.html#ch19-17) · [条件变量：等待状态满足](index.html#ch34-04) |
| 恢复后的报表混进了下一批的采样值 | 协程 | 原形参等效于指针，帧保存指针副本。暂停前已复制首项 12，恢复后读到新第二项 91 和原第三项 51。改入口与调用端同为 std::array 按值传递，恢复后输出 12 27 51。 | 1 分。[数组形参写了方括号，会保留长度吗？](index.html#ch10-05) · [跨暂停的对象寿命：下次恢复时还能读到谁？](index.html#ch37-24) · [原生数组的长度，也属于对象类型吗？](index.html#ch10-02) · [函数体跑完以后，帧还能留下吗？](index.html#ch37-04) · [co_await 表达式怎么得到一个值？](index.html#ch37-12) |
| 停用告警通道后，批次为什么仍过不了复制检查 | C++26 | 首条断言失败。改为查询 std::is_trivially_copyable_v<Batch> 后，零容量批次为真，有非平凡析构元素的非零容量批次为假，输出 1 0。 | 0 分。已有零容量 swap 和非零容量元素移动的讲解，没有零容量特化的可平凡复制规则。 |
| 任务已经有共享所有者，观察凭证为什么仍为空 | 对象与资源 | 省略 class 基类访问说明导致私有继承。成员能调用 weak_from_this，但共享指针的创建方未建立关联，lock 为空，输出 0。显式 public 继承后输出 1。 | 0 分。课文写出 struct 默认为 public，class 私有示例显式写了 private，没有讲省略后的继承权限。[继承访问：public 替代关系与 private 实现复用](index.html#ch15-10) · [weak_from_this：构造时取得的副本为何一直为空？](index.html#ch17-10) |
| 审计回调保存了重试次数，每次额度按哪个值算 | 语言基础 | 两个初始化器读取外层 retries。闭包保存 2 和 10，外部仍为 1。先算 saved 再分别初始化捕获得到 2、20、1。 | 0 分。现有同名初始化捕获例解释自己的初始化器，未讲其他捕获初始化器的名字查找范围。 |

本轮替换 1 道题；原题与替换原因保留。

### 第 115 轮 · 5/10

| 题目 | 主考域 | 独立解答 | 冻结课件依据及缺口 |
|---|---|---|---|
| 只有读权限的账号会走哪条导出分支 | 语言基础 | read 与 required 的交集还留着 read 位，非零转 bool 为 true，打印 export。若要求齐备两位，应比较 (granted & required) == required。 | 1 分。[位掩码与合法移位](index.html#ch04-13) · [bool 转换看零值，不看正负](index.html#ch02-01) |
| 复制预览草稿后修改了哪份配额 | 对象与资源 | 隐式复制用 saved 对应子对象逐项初始化。quota 得独立值 4，editable 保留 saved.quota 的绑定。通过它写入后输出 7 4。 | 1 分。[Rule of Zero：让资源成员管理自己](index.html#ch14-03) · [Rule of Zero 练习：组合成员的拷贝和移动](index.html#ch16-09) · [通过引用赋值，会修改原来的整数吗？](index.html#ch09-01) |
| 把临时批次回调传进运行入口 | 模板与泛型 | 从 Batch{} 推导 F=Batch，约束用右值检查调用，但 Batch 只有左值限定的调用运算符。invocable 不成立，run 无可用匹配，不进入函数体。 | 0 分。已有调用概念作用和带引用的 is_invocable_v 示例，仍缺无引用的 F 按右值检测的规则。[转发引用与普通右值引用：检查 T 是否在当前调用推导](index.html#ch19-10) · [成员函数的 & 与 &&：调用对象也有值类别](index.html#ch19-25) |
| 查不到配送区号时边界指向哪里 | 标准库 | 3 位于键 2 与 4 之间，lower_bound 和 upper_bound 都指向 4，空区间在这里打印 4 1。 | 0 分。已经教通用查找算法的双边界，也教 multimap 的命中范围，尚未把这一确切契约连到有序多键容器成员接口。 |
| 审计记录加入之后构建会停在哪一行 | 工程实践 | constinit 只约束静态初始化。该对象仍需执行用户定义析构，Clang 对 session 声明触发退出期析构警告，-Werror 令构建失败。普通构建实跑打印 session 7、closed。 | 0 分。冻结课件讲静态退出顺序与 constinit，没有这一编译诊断的可观察条件。[constinit：初始化必须静态完成，之后仍可修改](index.html#ch20-12) · [从 main 返回与直接 exit，清理顺序有何不同？](index.html#ch32-15) |
| 后台计数完成后，查询能拿到结果吗 | 并发 | auto 从 completed 推导出按值的 atomic<int>，不自动读取其中 int。这个返回需要复制已存在的原子对象，复制构造被删除，编译失败。 | 0 分。课件教过 atomic<T> 对载荷类型的约束和原子读取，未指出 atomic 包装器自身不能复制。[auto、auto&、const auto&：复制、借用与只读访问](index.html#ch19-02) · [练习：为函数选择返回值或引用](index.html#ch19-08) |
| 加入兼容声明后还能读取本地命中吗 | 协程 | 独立的已删除 operator co_await 是可行且最佳的重载。选中后报使用已删除函数，不能回退使用 LocalReply 的直接等待协议。去掉该声明的版本输出 7。 | 1 分。[两次 co_await 使用同一个等待器吗？](index.html#ch37-15) · [删除 move 与没有 move：为什么复制回退不同？](index.html#ch16-17) |
| 可选优先级能否交给通用日志格式化 | C++26 | 有值 optional 遍历一次打印 8，但其范围格式类别被禁用，std::formattable 为 false。 | 0 分。课程分别说明遍历和格式化，未讲该类型的范围格式化禁用。[optional 作为范围：零个或一个元素](index.html#ch41-05) |
| 顺次记录两张新票据的编号 | 语言基础 | 流插入从左到右逐层调用，先取得并写入 41，再取得 42。因为使用重载运算符语法，C++17 起左操作数先求值，顺序有保证。 | 1 分。[参数之间的逗号也保证从左到右吗？](index.html#ch06-12) |
| 点号开头的配置文件会得到什么备份名 | 标准库 | .env 的扩展名为空。只替换扩展名的操作保留 .env 作为原有部分，再添上已有点的 .bak，输出 .env.bak。 | 1 分。[path 组件：/ 与 += 为什么得到不同路径？](index.html#ch29-08) |

本轮替换 0 道题；原题与替换原因保留。

### 第 116 轮 · 1/10

| 题目 | 主考域 | 独立解答 | 冻结课件依据及缺口 |
|---|---|---|---|
| 借用通道编号的路由键能直接比较吗 | 语言基础 | 引用数据成员使默认化的 operator== 被定义为删除，引用版调用被拒。把它改成 int 后按成员值比较 8 和 8，输出 1。 | 0 分。现有默认比较课教成员比较和三路生成，没有引用成员的特殊删除条件。 |
| 把标签移到可见清单后还能用原地址读取吗 | 对象与资源 | 提取前保存的地址在句柄持有期间不能用于访问，成功插入后可读取，输出 preview。通过 alias.value() 取得的新指针在成功插入时失效，不能解引用验证。 | 0 分。已有节点转移、插入返回值和所有权，未讲成功插入对这两类地址的不同影响。 |
| 加了显式推导指引后，两处回执初始化还能编译吗 | 模板与泛型 | 原样的 saved 直接使用已明确的 Receipt<int>，初始化成功。latest 触发 CTAD，选中用户显式指引后因复制列表初始化被拒。去掉 explicit 后两处都合法，输出 3 7。 | 0 分。用户指引和显式构造函数已有示例，没有显式推导指引在复制列表初始化中的规则。[CTAD 与推导指南：从构造实参确定类模板类型](index.html#ch19-15) |
| 合并按编号排序的规则时会保留哪几条 | 标准库 | 以编号为投影。并集保留左侧 7A、7B，追加右侧该组剩下的 7F，再写 8G、9C。merge 则保留所有项，7D、7E、7F 都进入结果。 | 0 分。冻结课件讲交差与 merge 的保留行为，未讲并集相同键记录的明确来源。 |
| 报表循环在 Clang 严格构建中会通过吗 | 工程实践 | map 元素实际是带 const 键的 pair。循环用不同 pair 类型的 const 引用作变量，因此先构造临时 pair 再绑定。Clang 按所给严格选项拒绝原版；改用 const auto& 后直接借用并输出 uploads: 3。 | 0 分。已有键只读和结构化绑定例，未讲这种循环变量的精确类型匹配和转换拷贝诊断。 |
| 接收线程和校验线程可以分别写这两个标志吗 | 并发 | 零宽位域分开两个内存位置，各线程写一处，join 后可读，输出 1 1。删掉以后两字段属于同一内存位置，两个非原子写无先行发生关系，数据竞争且行为未定义，未执行。 | 0 分。现有课件讲普通对象和容器代理的冲突，未讲位域的标准内存位置规则。[数据竞争与逻辑竞争：原子步骤不等于事务](index.html#ch36-03) · [thread 与 jthread：等待、析构与合作停止](index.html#ch35-01) |
| 任务队列清空时会留下哪些清理日志 | 协程 | 两个版本都引用同一个停在 co_await 的帧。destroy 不会续跑到 commit，先析构活动暂存对象，再销毁 promise，两条清理日志一致。 | 1 分。[移动 Task：空句柄与帧的独占销毁契约](index.html#ch37-09) · [停在 co_await 时销毁，局部对象会怎样？](index.html#ch37-11) · [函数体跑完以后，帧还能留下吗？](index.html#ch37-04) · [跨暂停的对象寿命：下次恢复时还能读到谁？](index.html#ch37-24) |
| 可选端口接入遍历助手后，修改会保存到哪 | C++26 | 该值型 optional 在 C++26 是 view。views::all 复制左值 view，增量写副本，原端口仍是 8000。直接遍历原 optional 建立对其中元素的可写引用，输出 8001。 | 0 分。冻结课件教 optional 的迭代与生命周期、views::all 的 ref_view 和 owning_view 路径，未讲此处已有视图的分支。 |
| 累加传感器读数时，这个回调能交给 reduce 吗 | 标准库 | accumulate 仅需用 long 累加值和一条 Reading 调用，输出 950。reduce 还要求其余三种组合可调用，不满足编译期接口要求。GCC 报错，已记录 libc++ 未诊断的观察。 | 0 分。课件已介绍 reduce 分组与 accumulate 初值，未讲异构回调的四组 Mandates。 |
| 旧报表模块把基类指针转换改写后还能构建吗 | 语言基础 | 原式用 C 风格的上行转换例外取得不可访问但无歧义的基类子对象，输出 42。static_cast 应用通常的基类访问检查，编译失败。 | 0 分。已讲访问规则与命名转换，未讲 C 风格转型的基类访问例外。[继承访问：public 替代关系与 private 实现复用](index.html#ch15-10) |

本轮替换 1 道题；原题与替换原因保留。

### 第 117 轮 · 4/10

| 题目 | 主考域 | 独立解答 | 冻结课件依据及缺口 |
|---|---|---|---|
| 两条操作码日志会打印什么 | 语言基础 | 在题设字符集下，原 unsigned char 流插入走字符重载，第一行 A。显式转换到 unsigned int 后走数字重载，第二行 65。 | 1 分。[plain、signed、unsigned char 是三个类型](index.html#ch02-04) · [char 与字符串：一个代码单元和一组代码单元](index.html#ch02-02) · [显式转换：把转换意图写出来](index.html#ch03-03) |
| 两种设备检查各会留下怎样的租约日志 | 对象与资源 | 第一条 if 的临时所有者在条件求值完成后销毁租约，随后才 read。第二条把所有者放进 if 的初始化语句，租约在分支结束后销毁。日志为 open close read open read close。 | 0 分。课件讲临时对象清理和选择语句局部变量，但没有讲条件自身的完整表达式边界。[if 与 switch 的初始化语句](index.html#ch05-07) |
| 旧格式读数能走备用入口吗 | 模板与泛型 | Current{} 能选模板并得到 7。Legacy{} 的精确匹配仍好于省略号候选，选中模板后才需要实例化异常说明，缺 observed 导致编译失败。 | 0 分。已有立即上下文与函数体的对照，未讲异常说明的独立实例化规则。 |
| 采样流能直接校验首段和末段吗 | 标准库 | starts_with 可以从单遍流读取首标记，输出 true。换成 ends_with 时没有前向多遍能力也没有大小，约束失败。 | 0 分。冻结课件讲单遍输入和普通字符串后缀，未讲两个范围算法的类别约束。 |
| 报表类放进公共头后，严格构建停在哪一步 | 工程实践 | 第一份源文件编译时，严格选项把 Report 的弱虚表诊断当作错误，链接尚未开始。去掉旗标，两份目标可链接并运行，得到 4 4。 | 0 分。现有课件谈虚分派以及虚表布局的实现边界，未教这个 Clang 诊断及对应定义位置。[inline 不等于强制展开调用](index.html#ch32-19) |
| 两名工作线程怎样记录各自的汇总数 | 并发 | 普通 vector 的两个已有 int 能分槽写，两个 join 后输出 4 7。reserve 只留空间，没有建立元素；之后两个 push_back 会并发修改同一容器结构，可能数据竞争。 | 1 分。[vector<bool>：为什么 auto 取出的“副本”还能改原位？](index.html#ch25-21) · [thread 与 jthread：等待、析构与合作停止](index.html#ch35-01) · [vector：预留一百项容量，为什么 size 还是零？](index.html#ch25-01) · [vector：连续存储与动态大小](index.html#ch24-01) · [数据竞争与逻辑竞争：原子步骤不等于事务](index.html#ch36-03) |
| 用只读票据查询时会取哪份读数 | 协程 | 非 const 票据可匹配隐藏友元，得到值 9。const 票据查到友元声明但实参无法绑定可写引用，没有可行函数，直接以操作数为等待器，读取其继承的值 4。 | 1 分。[friend 与 ADL：非成员接口也能靠实参被找到](index.html#ch15-06) · [auto、auto&、const auto&：复制、借用与只读访问](index.html#ch19-02) · [两次 co_await 使用同一个等待器吗？](index.html#ch37-15) |
| 两组采样缓冲区能否沿用旧登记声明 | C++26 | C++26 将 Field...[1] 解析为类型包索引，取第二个类型 double。调用提供两个数组实参，而声明只有一个 double 形参，编译失败。 | 1 分。[包索引：直接取参数包中的一项](index.html#ch38-01) |
| 按当前趋势预报会得到多少读数 | 标准库 | 对 12、20 的八点差值作计算，系数 0.25 得 14，系数 1.25 外推得 22，超过 20。 | 0 分。冻结课件讲精度及数值接口，没有 lerp 的计算和外推保证。 |
| 只读预览时会多出一份共享所有权吗 | 对象与资源 | 从非 const 特化的左值为 const 特化的引用形参构造一个短期共享所有者，打印 1 2 1。同特化直接绑定，不构造新共享指针，打印 1 1 1。 | 0 分。已经分别教同类型复制和不同基类特化的转换示例，未给左值跨 cv 特化的共享计数规则。[函数参数三种写法：副本、可写引用、只读引用](index.html#ch06-15) · [直接绑定和传回引用：临时对象何时销毁？](index.html#ch09-14) |

本轮替换 0 道题；原题与替换原因保留。

### 第 118 轮 · 3/10

| 题目 | 主考域 | 独立解答 | 冻结课件依据及缺口 |
|---|---|---|---|
| 读不到本地限额时的备用分支 | 语言基础 | A 在 else 分支最外层重新声明 limit，与 if 初始化语句的声明发生冲突，编译失败，不能用另一个普通嵌套块的遮蔽规则解释。 | 0 分。冻结课件讲两个分支可见性，没有讲最外层重名声明为何非法。[if 与 switch 的初始化语句](index.html#ch05-07) |
| 为请求对象保存默认头字段 | 对象与资源 | A 在构造函数成员初始化列表把 text_ 绑定到临时 string，这使程序不合法。view 读取函数还未执行。 | 1 分。[聚合体的引用成员：花括号与圆括号寿命不同](index.html#ch09-05) |
| 统计临时缓冲区与已有缓冲区的字节数 | 模板与泛型 | A 推导 Buffer 为 vector<byte>，有 value_type，输出 3。B 推导为 vector<byte>&，此引用类型不能在这里提供 Buffer::value_type，类型要求给出 false，候选被排除。 | 0 分。课件按引用类别推导和查嵌套类型都有例子，缺引用类型用于限定查找的这个组合及对应转换说明。[转发引用与普通右值引用：检查 T 是否在当前调用推导](index.html#ch19-10) · [requires 表达式：四类要求分别检查什么](index.html#ch21-13) |
| 从两个预分配缓冲区取出待重试和已完成记录 | 标准库 | 扫描五项，需要重试的两个条目写到 out1 段，其他三项写到 out2 段。这两个返回迭代器离各自起点的距离为 2 3。 | 0 分。已有 partition 与单输出结果，未教这个双输出接口的字段。 |
| 接入备用日志路径后的报表构建 | 工程实践 | 引用头文件引入 using 指令。全局的 retry_limit 和 fallback::retry_limit 都参加未限定调用且匹配相同，没有唯一最优者。Clang 在 A 处报告二义，链接未发生。 | 1 分。[写了 #include，声明在哪一步进入程序？](index.html#ch08-01) · [缩短命名空间名字，会复制里面的变量吗？](index.html#ch07-04) · [两个函数都叫 twice，怎样指明要调用谁？](index.html#ch07-03) · [没有精确匹配时，重载还能选出来吗？](index.html#ch06-07) |
| 启动后台导入后才领取结果凭证 | 并发 | 两调用执行顺序不影响安全。标准特别允许同一 promise 的单次 get_future 与 set_value 并发，future 取得同一共享状态，输出 42。 | 0 分。冻结课件有创建 future 后再发布以及发布接口，未说明成员调用可并发。 |
| 生成可修改的端口清单 | 协程 | 即使输入都非零，普通 else 分支仍要通过语义检查。generator<int&> 的该 yield_value 需要可绑定的 int&，加法结果是纯右值，A 不合法。使用仍存活的左值产出对照才可修改原值。 | 0 分。冻结课件演示具名整数的引用产出和直接修改，未说明以 yielded 为形参的重载及纯右值限制。 |
| 构建时合并两批已有序的任务编号 | C++26 | 输入拆成 [1,4,7] 与 [2,5]。C++23 的此合并调用不能参与常量求值。C++26 无执行策略的原地合并可在常量求值中执行，输出 1、2、4、5、7。 | 0 分。已有各自有序的范围合并与编译期计算主课，未讲此重载的 C++26 变化。 |
| 通过编码器接口读取格式版本 | 语言基础 | A 以 Encoder 的公开声明进行访问检查，再虚分派到 JsonEncoder 私有覆写，输出 2。打开 B 时使用 JsonEncoder 的静态类型访问私有成员，编译失败。 | 1 分。[虚函数默认实参：参数按静态类型选，函数按动态类型选](index.html#ch16-03) |
| 核对两份保留重复编号的回执 | 标准库 | 编号 2 两边分别三次、一次，抵消后剩两个；编号 5 剩一个；只有一边出现的 8、9 均保留。按顺序输出 2、2、5、8、9。 | 0 分。已有交、并、差的算法，尚未讲对称差的双向分组累计。 |

本轮替换 0 道题；原题与替换原因保留。

### 第 119 轮 · 5/10

| 题目 | 主考域 | 独立解答 | 冻结课件依据及缺口 |
|---|---|---|---|
| 通道编号会进入哪一种整数审计入口 | 语言基础 | unsigned char 的整个取值范围在 int 中，一元加提升成 int，选 signed。显式转换成 unsigned int 后精确匹配 unsigned。 | 1 分。[plain、signed、unsigned char 是三个类型](index.html#ch02-04) · [整数提升发生在小整数运算之前](index.html#ch04-08) · [没有精确匹配时，重载还能选出来吗？](index.html#ch06-07) |
| 给端口预览登记一份弱引用 | 对象与资源 | 存储地址仍指向由 config 拥有的 8080，bool 为真，但没有强所有权，use_count 为 0，weak_ptr 锁定为空。输出 8080 1 0 0。 | 1 分。[shared_ptr 的访问地址为空，为什么还保活对象？](index.html#ch17-14) |
| 清空通用数据源时怎样调用登记接口 | 模板与泛型 | 指向 int 的实参推出 T=int。nullptr 的类型无法匹配 T* 来推导 T。显式给定 int 后可转换到 int* 的空值，打印 connected、cleared。 | 1 分。[先推导 T，再判断指针实参能否转换](index.html#ch21-09) |
| 从空闲位图挑出下一个槽位 | 标准库 | 0b1000u 最低的三个值位为零，得 3。全部值位为零时给位宽 32；只有低于位宽才去索引。 | 0 分。已有 count、bit_width 和移位合法性，但未讲 countr_zero 的具体接口。 |
| 报表接口能链接，严格构建会在哪里停下 | 工程实践 | 普通分离构建通过，链接运行得到 3。严格选项诊断 depth.cpp 中定义前没有可见声明。实现包含公共头后严格版也输出 3。 | 0 分。已有声明与链接，未讲该实际编译选项的条件。[多文件程序：从源文件编译到目标文件链接](index.html#ch32-01) |
| 两路巡检同时记录命中数 | 并发 | 普通共享读打印 7 7。改动后两线程仍并行持有本锁的共享模式，对 hits 的普通读改写彼此冲突，数据竞争且行为未定义。 | 1 分。[shared_mutex：共享读取与独占修改](index.html#ch35-16) · [数据竞争与逻辑竞争：原子步骤不等于事务](index.html#ch36-03) |
| 刷新任务在什么时候给回调记下端口 | 协程 | 第一次恢复开始构造 publish，等待表达式挂起，main 打印 queued。第二次恢复先得到 8080 再完成闭包初始化，然后调用回调，打印 published 8080。 | 1 分。[lambda 初始化捕获与 mutable：闭包也有自己的状态](index.html#ch19-17) · [packaged_task::reset：换结果状态，还是重置闭包？](index.html#ch35-11) · [co_await 表达式怎么得到一个值？](index.html#ch37-12) |
| 给三段缓存名称拼接加括号 | C++26 | C++26 原版先得到 string 结果，再和最后一个视图拼接，输出 cache/paint/draft。括号使两个 view 先相加，缺重载。C++23 缺第一个新重载。 | 0 分。已讲不同优先级及显式括号，未讲同级的一串加法按左结合分组。[C++26 字符串拼接：哪一端需要拥有字符？](index.html#ch41-38) |
| 校验只有成功状态时怎样生成审计编号 | 标准库 | 成功会运行无参回调，输出 audit 和 200。失败跳过回调并保留 17。改成必须接收 int 时约束不成立。 | 0 分。现有课节讲成功无值，没有对应的 transform 回调契约。 |
| 两项只读默认值能否通过构建校验 | 语言基础 | 常量初始化的 const int 可用于第一个 static_assert。const double 仅只读，不满足第二处常量求值读取条件；改 constexpr double 后通过。 | 0 分。有类内静态整型常量的具体用法，未给题目需要的通用类型比较和常量资格。[const 与 constexpr：不可改与可常量求值](index.html#ch03-05) · [头文件里能定义一个共享的 inline 变量吗？](index.html#ch07-08) |

本轮替换 0 道题；原题与替换原因保留。

### 第 120 轮 · 1/10

| 题目 | 主考域 | 独立解答 | 冻结课件依据及缺口 |
|---|---|---|---|
| 导入记录时的零号校准项 | 语言基础 | 读到 12 时条件为真，输出 12。第二次读到 0 时条件为假，循环结束，输出 accepted=1。没有读取 -1。 | 0 分。冻结课件演示每轮检查流提取的真假，未教条件声明的初始化与测试。[bool 转换看零值，不看正负](index.html#ch02-01) |
| 只发布任务编号后的关闭时点 | 对象与资源 | 右值别名构造移交唯一共享组给 published。owner 为空，打印 0 42。published.reset 释放最后一份强所有权并输出 close，随后 next。 | 0 分。已有左值别名和 shared_ptr 移动的一般课节，未讲此重载的转换与来源保证。[shared_ptr 别名构造：管理对象与访问对象不同](index.html#ch17-11) · [shared_ptr：多个所有者共享生命周期](index.html#ch13-05) |
| 同一份上限检查登记为旧回调 | 模板与泛型 | 无捕获泛型闭包可对参数 int 生成返回 bool 的函数指针，打印 1。换成返回 int 的目标指针，与对应特化的实际返回类型不符，无法初始化。 | 0 分。冻结课件仅以非泛型 lambda 说明转换，尚未讲泛型闭包的目标函数指针类型规则。 |
| 替换坏读数后显示缓冲区写到哪里 | 标准库 | 对每项产生恰好一项输出，负值用 0，其余原样保留。因此 out 偏移 4，缓冲区为 0 18 0 15 42 43。 | 0 分。已有 single-output 的 copy 和返回位置，未讲此接口如何使用谓词选择替换。 |
| 公有汇总头接入严格构建 | 工程实践 | 普通编译可解析唯一的 daily_limit，链接运行输出 24。严格选项在 report.hpp 的全局 using 指令产生错误。删除指令并写限定调用后，严格版也输出 24。 | 0 分。有避免头内 using 的原则，未讲这个具体构建诊断条件。[缩短命名空间名字，会复制里面的变量吗？](index.html#ch07-04) · [两个函数都叫 twice，怎样指明要调用谁？](index.html#ch07-03) |
| 两个接收线程对上限计数各加一 | 并发 | 原子加法两次使值由 int 最大值经最小值到最小值加一。此有符号整数原子的读改写有定义。各 join 后主线程读取完成的结果。 | 0 分。已教线程 join 和原子增量，未讲有符号整数特化的表示边界。 |
| 两条端口生成器向哪个内存池申请帧 | 协程 | 实测打印 11 22 和 1 1。为 earlier 分配帧时，签名能匹配生成器的带标签重载，使用 chosen。later 的标签靠后，匹配失败则只传帧大小，使用默认分配器的 fallback。 | 0 分。已有通用分配钩子与 PMR 容器，未讲标准 generator 的契约。[协程帧用了带参数分配，销毁时会传回参数吗？](index.html#ch37-08) |
| 登记表两次收到无效端口 | C++26 | 首次还有空位，Port(0) 抛出，记录 invalid，没有建出新元素。443 成功原地构造，记录 added。下一次已满，直接返回空 optional，记录 empty，不运行构造。最后 1 443。 | 1 分。[inplace_vector::try_push_back：满容量时资源留在哪里？](index.html#ch41-02) · [分配与构造：管理两层生命周期](index.html#ch17-17) · [inplace_vector：大小可变，容量固定](index.html#ch41-01) |
| 相邻逗号和末尾逗号会留下几个字段 | 标准库 | 负一号子匹配索引表示输出匹配前的未匹配片段，相邻的逗号间给出空片段。尾后的空后缀不产出。结果为三行 A、空、B，各带方括号。 | 0 分。冻结版介绍正则查找替换和视图分割，未讲该迭代器的后缀规则。 |
| 正常收尾时接收刷盘错误码 | 对象与资源 | 正常退出块时先进入 Export 的析构函数体打印 finish。然后 Flush 析构抛出 17，因为外层隐式异常规格允许抛出，catch 得到 17。因此输出 commit、finish、error=17。 | 0 分。已讲显式 noexcept(false) 析构的传播，尚未写出外层隐式规格受成员影响。[捕获旧成员的析构异常后，怎样继续执行？](index.html#ch17-24) |

本轮替换 3 道题；原题与替换原因保留。

### 第 121 轮 · 3/10

| 题目 | 主考域 | 独立解答 | 冻结课件依据及缺口 |
|---|---|---|---|
| 四字符探测标签需要几个数组元素 | 语言基础 | 省略长度按四个字符加终止零初始化，数组是五项，打印 5 1。长度四不能容纳全部初始化项，编译失败。 | 1 分。[char 与字符串：一个代码单元和一组代码单元](index.html#ch02-02) · [相邻字符串在翻译阶段拼接](index.html#ch04-07) |
| 会话关闭后会登记哪一种释放记录 | 对象与资源 | 普通 delete 总先销毁 Session。两个同类作用域重载都可用时选无大小版本，输出 close、plain；只有带大小版本时输出 close、sized。 | 0 分。已有销毁式 delete 和帧专属释放的示例，未讲普通对象删除的这两个匹配。[销毁式 delete：谁负责调用析构？](index.html#ch17-18) |
| 已有的读数器会通过哪一种泛型检查 | 模板与泛型 | 局部形参 candidate 描述一个 T，不要求默认构造，可检查 read()，输出 A 7。T{} 刻画另一条表达式，缺默认构造使第二要求为 false，输出 B skip。 | 0 分。现有规则说明不执行被探测的成员，但未讲局部形参为何不需实际构造。 |
| 退避时间能否直接换成另一种单位 | 标准库 | 2 秒能精确表示为 2000 毫秒，可隐式构造。反向周期比例非整数，1500 毫秒不能直接隐式变成整数秒。duration_cast 向零舍去余量，得到 1。 | 0 分。已有显式转换和舍入接口，未讲隐式构造的这个周期条件。[时长舍入：-1500 毫秒为何既可能是 -1 秒又可能是 -2 秒？](index.html#ch29-02) |
| 健康检查会读到哪一份待发数 | 工程实践 | 非 const pending 隐藏基类函数，未覆盖。普通构建带警告仍运行，打印 0。严格选项在派生声明诊断，改为 pending() const override 后严格构建输出 8。 | 0 分。已有覆盖和限定语义，未讲这个诊断条件。[虚函数：通过基类接口调用实际实现](index.html#ch15-12) |
| 工作线程会读取哪一版限额 | 并发 | 第一次在创建线程前写 9，并因构造完成与工作函数开始同步而必须读到 9。第二次主线程写 9 与工作线程读没有这条先后约束，允许 5 或 9。join 只保证主线程看到工作者写入的 observed。 | 0 分。冻结课件讲 join、发布以及 relaxed 自身的规则，没有线程创建的同步条款。 |
| 新增私有构造后计量任务还能启动吗 | 协程 | 没有带参可行构造时用默认构造，打印 promise、remaining 3。加入可匹配的私有 int& 构造后先选它，再因访问受限而被拒，不能回退。 | 1 分。[promise 怎样使用协程参数来构造？](index.html#ch37-19) · [没有精确匹配时，重载还能选出来吗？](index.html#ch06-07) |
| 三批温控采样怎样报告首个超限通道 | C++26 | 第一批最低为真下标 1，全真为 0。全假时不满足前置条件，先 any_of 判断，再按两条路输出位置或 none。 | 0 分。已有 SIMD 选择与数值归约，未讲这条掩码索引接口。 |
| 待发帧改用双端队列后还能交给发送入口吗 | 标准库 | vector<int> 的连续存储可隐式构造对应的动态只读 span，逐行输出 17、25。deque 不能保证为连续范围，send 调用编译失败。 | 1 分。[只读 span 形参怎样确定元素类型？](index.html#ch21-07) · [span 写入元素，会改到原数组吗？](index.html#ch10-03) · [deque：两端增长后，原元素和下标怎样变化？](index.html#ch25-04) |
| 两路配置查询能否改用下标 | 并发 | find 查询可并发，各记录 3 与 -1。使用下标会插入缺失键，无相应并发保证。单线程执行下标读取 0，同时大小由 1 变 2。 | 0 分。已有读写状态和下标修改例，未对这些成员在容器并发规则中作区分。[map：按键组织有序数据](index.html#ch24-06) |

本轮替换 0 道题；原题与替换原因保留。

### 第 122 轮 · 4/10

| 题目 | 主考域 | 独立解答 | 冻结课件依据及缺口 |
|---|---|---|---|
| 报表回调把同一个上限传给两个接口 | 语言基础 | 原版按值读取可用于常量表达式的局部 const int，不构成 ODR 使用，打印 scan。改成引用参数时必须绑定该对象，空捕获无法这样使用外部实体，编译失败。 | 1 分。[const 与 constexpr：不可改与可常量求值](index.html#ch03-05) · [内层声明同名变量，会改变外层的值吗？](index.html#ch07-01) · [头文件里能定义一个共享的 inline 变量吗？](index.html#ch07-08) · [泛型 lambda：让参数类型自动推导](index.html#ch18-06) |
| 堆上预留三个槽位的两种工厂调用 | 对象与资源 | 未知界限的工厂建立三项，使用编号 2，正常退出逆序输出 release 3、2、1。已知界限数组的重载被删除。 | 0 分。已有工厂构造和数组相关删除示例，未明确比较这两种工厂重载的可用性。 |
| 把两个固定的指针传给扫描模板 | 模板与泛型 | 按值推导分别得到 int* 和 const int*，两份形参均可改指。只有前者能把 spare 写成 21。输出 21、21、10 10 21。改为 Ptr& 则保留指针自身的 const，两个赋值均编译失败。 | 1 分。[auto、auto&、const auto&：复制、借用与只读访问](index.html#ch19-02) · [const 限制指针地址，还是所指整数？](index.html#ch09-09) |
| 从记录最新一条开始每隔三条取样 | 标准库 | 先 stride 取下标 0、3、6，再反向，得到 70 40 10。先 reverse 后 stride 从原下标 7、4、1 开始，得到 80 50 20。只有 b 符合要求。 | 0 分。冻结课件有管道顺序和 reverse，未讲 stride 的步长及起点规则。 |
| 审计常量通过断言后报表会打印哪条日志 | 工程实践 | A 的预处理把未定义名当 0，保留正常分支，输出 normal。B 开启严格诊断后失败。C 定义同名宏，选审计分支，但声明被替换成 constexpr bool 1，不能编译。用 C++ if constexpr 可读取原常量，严格模式输出 audit。 | 0 分。已有宏条件和替换，未讲这次判定不能读 constexpr 的精确零前提与诊断。[宏和 constexpr 都输出 9，机制也相同吗？](index.html#ch08-02) |
| 两个接收线程在同一个数组里各填两项 | 并发 | 两次原子操作各领取步长为两项的批头，一次下标 0、一次下标 2。两组结果互不重叠，join 后输出 1 -1 3 -3 和 4，与哪个线程先拿到批头无关。 | 1 分。[RMW：fetch_add 的旧值与修改顺序](index.html#ch36-05) · [latch 与 barrier：一次完成和重复阶段](index.html#ch35-19) · [thread 与 jthread：等待、析构与合作停止](index.html#ch35-01) |
| 恢复后还能借用回执等待器里的编号吗 | 协程 | 暂停后 main 打印 resume。恢复获得成员引用并复制出值 7，完整表达式随后销毁 Reply，打印 release reply，最后 value 7。接收为引用时绑定到经函数返出的左值，不延长等待器寿命，下一语句读取未定义。 | 1 分。[co_await 表达式怎么得到一个值？](index.html#ch37-12) · [在 await_suspend 内恢复后，等待器还活着吗？](index.html#ch37-17) · [直接绑定和传回引用：临时对象何时销毁？](index.html#ch09-14) |
| 逐个登记固件支持的帧宽 | C++26 | 原版对具有成员 begin/end 的 constexpr 数组迭代展开，每轮局部 width 是可用于相应常量模板实参的 constexpr 值，依次输出 width 2、4、8。删掉循环声明的 constexpr 后，调用模板不成立。 | 0 分。课件有分解展开与枚举展开、常量模板实参基础，没有这里的迭代展开分类和变量规则。 |
| 报文头校验后读取记录条数 | 标准库 | 成功分支无参调用一次并得到值 4，失败传播错误不调用，分别输出 4 1 和 bad header 0。A 返回裸 int 不合要求，B 需要不存在的 int 实参，也不能编译。 | 0 分。已有 void 的 transform 和一般 expected 的组合，未给该无值重载的完整契约。 |
| 两种整数转换接上同一个状态分派 | 语言基础 | 显式转 int 选中返回 int 的转换，输出 stop。直接用类对象时，short 与 int 都是允许的条件类型，不能先选得唯一类型，编译失败。 | 0 分。已有类须能隐式转整数或枚举的规则，未讲多目标独立于后续提升的歧义。 |

本轮替换 0 道题；原题与替换原因保留。

### 第 123 轮 · 6/10

| 题目 | 主考域 | 独立解答 | 冻结课件依据及缺口 |
|---|---|---|---|
| 零号设备状态会进入哪两条分支 | 语言基础 | 输出 valid、idle。if 选择显式布尔转换，零状态仍满足 code >= 0；switch 选择非显式 int 转换，匹配 case 0。 | 1 分。[explicit：限制隐式转换，保留条件判断](index.html#ch15-04) · [switch 与 break：离开分支](index.html#ch05-05) |
| 待发清单交接后，预览修改会保存在哪一批 | 对象与资源 | 输出 15。已有 span 继续借用同一批原元素；普通 vector 移动构造后这些元素属于 batch。 | 0 分。原课讲容器后续扩容失效和移动后对象有效状态，缺少普通移动后的原借用保证。[取一个 span 子范围，空范围还能读 front 吗？](index.html#ch10-04) |
| 两个输入各走哪个编码入口 | 模板与泛型 | int 调用精确匹配可用入口，输出 binary。bool 调用精确匹配已删除入口，依赖的简单要求得到 false，输出 text。 | 1 分。[删除原因：让接口错误说明更清楚](index.html#ch38-07) · [requires 检查失败：模板里得到 false，具体表达式为什么会报错？](index.html#ch21-14) |
| 一条范围算法能清空重试位图吗 | 标准库 | 同一本机工具链中 C++20 因输出范围约束拒绝，C++23 改用可对 const 代理赋值的版本，输出 000。 | 0 分。课件解释代理与普通引用的差异，未说明 ranges::fill 的输出迭代器检查。 已有按位写入和范围循环，缺少代理变更的版本差异。 |
| 读报文头的工具在严格构建中停在哪里 | 工程实践 | 普通编译发出 pragma-pack 警告，产物打印 1。严格编译在 include 与未闭合的 push 处报告错误，未生成可链接的目标。补对应 pop 后严格构建输出 4。 | 0 分。原课介绍标准布局和对齐，未说明这个受实现控制的源文件状态。[assert、输入校验与检测工具各有职责](index.html#ch32-21) |
| 转发线程发出第二次通知后，主线程会读到几 | 并发 | 无数据竞争，输出 42。两次 wait 分别取得对应的 release；把两条同步边和线程内顺序接起来即可。 | 1 分。[atomic wait/notify：变化等待与安全发布](index.html#ch36-11) · [release/acquire：发布普通数据的条件](index.html#ch36-08) |
| 省略重试参数时，协程会写哪条启动日志 | 协程 | 输出 default、check 7 2。省略的 attempts 仍接收默认值，两份参数副本一起参与 promise 的构造匹配，一参候选不可行，于是尝试无参。 | 1 分。[省略第二个实参，函数从哪里取值？](index.html#ch06-05) · [promise 怎样使用协程参数来构造？](index.html#ch37-19) · [函数体跑完以后，帧还能留下吗？](index.html#ch37-04) |
| 带行填充的采样表最少需要多少个槽 | C++26 | C++26 输出 8 20 21，C++23 无该标准布局。列步长为 1，行步长向上取四的倍数 8，最后元素 2×8+4 的偏移为 20。 | 1 分。[带填充的 mdspan：三列记录为什么跨四个元素？](index.html#ch41-36) |
| 两列六字符调整量会把负号放在哪 | 标准库 | 输出 [000-42] [-00042]。显式右对齐把填充字符加在整个有符号表示之前，数值 0 选项把补零插入负号之后。 | 0 分。原课演示正整数和指针补零，未讲两种字段在负数下的边界。 |
| 审计开关会留下哪些导出收尾日志 | 模板与泛型 | 两个特化都能实例化。先输出 publish 17 21，销毁普通槽无日志，销毁受审计槽时输出 close 17。 | 1 分。[约束析构：一个类怎样选出析构函数？](index.html#ch16-20) |

本轮替换 0 道题；原题与替换原因保留。

### 第 124 轮 · 3/10

| 题目 | 主考域 | 独立解答 | 冻结课件依据及缺口 |
|---|---|---|---|
| 升级编译标准后初始化导入选项 | 语言基础 | C++17 是聚合体，花括号给成员初始化为 64。C++20 排除用户声明构造，单个整数也无法匹配默认构造等候选。 | 1 分。[聚合的版本差异：= default 也算声明构造函数](index.html#ch16-16) · [初始化形式与 most vexing parse：声明先按语法解释](index.html#ch16-05) |
| 工作器接收工厂打开的独占租约 | 对象与资源 | 直接用工厂的同类型纯右值初始化普通成员，打印 8080。加 std::move 成为将亡值，初始化需要已经删除的移动构造。 | 1 分。[返回值：C++17 必选消除与可选 NRVO](index.html#ch16-12) · [dynamic_format：怎样使用运行中取得的格式字符串？](index.html#ch41-21) · [删除 move 与没有 move：为什么复制回退不同？](index.html#ch16-17) |
| 两处批次上限读取的是哪种配置 | 模板与泛型 | 直接 BatchPolicy<> 取 long 默认值，输出 64；经 Policy<> 用工作器的 int 默认值，输出 16。去掉内层 = int 后 Policy<> 缺实参。 | 0 分。已有模板模板形参的使用，没有内层默认实参的作用域和选择规则。 |
| 抽取样本清单中的传感器记录 | 标准库 | 依次输出 A 11、B 20、A 13。先投影到 sensor，连续等价组只复制首条，最后 A 跟前一个组的键不同。 | 0 分。课件讲原地 unique 和 ranges 投影，未讲这个有独立输出迭代器的标准接口。 |
| 把两家供应商的配额实现编进一个程序 | 工程实践 | 三份分别编译成功，链接报告 duplicate symbol '_quota'。两个限定 C++ 名字对应同一个 C 语言链接函数，普通非 inline 定义撞在一起。 | 0 分。课件介绍 C 语言链接、限定位置和实际符号，但未讲跨命名空间的同名声明。[多文件程序：从源文件编译到目标文件链接](index.html#ch32-01) |
| 两处巡检都没看到对方登记 | 并发 | release/acquire 版可输出 0 0，两次仅观察各自对面的初值都不建立同步。seq_cst 版两次皆读零会要求单一全序同时满足互相矛盾的次序。 | 1 分。[seq_cst：全序保证的范围](index.html#ch36-12) · [release/acquire：发布普通数据的条件](index.html#ch36-08) |
| 恢复队列收到三条同编号的检查记录 | 协程 | 输出 2 2。重复登记第一帧没有新增集合元素；第二次协程调用产生另一个活帧，恢复分别执行两个函数体。 | 0 分。课件讲句柄复制与 address 能保留身份，但未讲标准相等运算及 hash 特化。[函数体跑完以后，帧还能留下吗？](index.html#ch37-04) · [跨暂停的对象寿命：下次恢复时还能读到谁？](index.html#ch37-24) |
| 读取两个已经登记的端口 | C++26 | 输出 8001 8081；左值有值包装器借其元素，装引用的临时包装器借外部 port。装值的临时包装器触发被删除的转换构造。 | 0 分。已有可选引用从普通对象构造，未讲从值型 optional 转换的可用性与效果。 已有普通临时对象构造会删除的说明，没有 optional 转换重载的引用和值区别。 |
| 从同一条诊断标签截取字段 | 标准库 | 输出 [51]、[]、invalid。长度为 10 时钳制为剩余的 2，尾后位置恰好合法且返回空，超过长度时抛异常。 | 0 分。课件有正常截取与空视图说明，缺少请求过长和起点越界的精确契约。[string_view：只读借用文本](index.html#ch22-02) |
| 构建时关闭的旧上报入口 | 语言基础 | 合法调用写在普通函数的被丢弃语句内，该 ODR 使用不要求函数定义，程序打印 current。类型不匹配仍在编译阶段被拒绝。 | 0 分。课件给出依赖分支跳过实例化与一般语法检查，未明确区分非模板中仍做类型检查的用法。 冻结课涵盖可跳过的实例化和返回类型推导，缺少丢弃语句的 ODR 定义豁免。 |

本轮替换 0 道题；原题与替换原因保留。

### 第 125 轮 · 6/10

| 题目 | 主考域 | 独立解答 | 冻结课件依据及缺口 |
|---|---|---|---|
| 用通道号生成 64 位权限掩码 | 语言基础 | 位 31 产生 2147483648；位 32 达到提升后左操作数的位宽，执行具有未定义行为。用 uint64_t{1} 左移后位 32 和位 63 均合法。 | 1 分。[位掩码与合法移位](index.html#ch04-13) |
| 写入失败时审计读到的槽位状态 | 对象与资源 | 守卫在 try 块内时先析构再进入 catch，打印 free。守卫在 try 前时 catch 仍在其作用域内，打印 held，函数退出才归还。 | 1 分。[异常展开：已构造的所有者仍会释放](index.html#ch13-08) · [内层声明同名变量，会改变外层的值吗？](index.html#ch07-01) |
| 组合编号和文本两种消息处理器 | 模板与泛型 | 不加 using 时两个互不支配的基类分别提供不同 operator()，名字查找有歧义，还未按实参做重载决议。加 using Fs::operator()... 后分别打印 code=7 和 label=ready。 | 0 分。课件解释派生声明隐藏和选择候选的顺序，没有这条多基类名字集合合并的规则。[参数包与折叠表达式](index.html#ch18-08) |
| 核对同一零件在库存中的可用份数 | 标准库 | includes 返回 0，两件 27 只能配到一件；逐项 binary_search 则对每个 27 都查到同一元素，all_of 返回 1。前者符合数量覆盖要求。 | 1 分。[lower_bound 指向 7，为什么仍没找到 4？](index.html#ch26-24) |
| 让日志包装器也参加格式参数检查 | 工程实践 | 原命令完成编译链接，未调用产物。应在调用方可见的公共声明加 format(printf, 1, 2)，严格编译在 main 处指出失配。改用 %zu 后实跑输出 bytes=24。 | 0 分。课程有严格警告和跨文件声明，缺少该属性如何把检查带过包装器。 课件解释零终止和格式化，但未提供 size_t 对应的 C 格式约定。 |
| 轮询同一个原子进度会不会读到倒退 | 并发 | 不允许 2 1。如果首次读到 2，后一次必须读到同一写入或其后写入；本题没有后续写入。 | 0 分。已有单次原子性和修改顺序，未讲顺序两次加载对观察结果的限制。[relaxed：独立计数与完成边界](index.html#ch36-04) |
| 把生成器的第一个端口名留给后续处理 | 协程 | 暂停在第一个 co_yield 时临时 string 尚活着，A 输出 port-7。先以 std::string first(*it) 按值复制文本后，推进到下条仍可打印第一条。 | 1 分。[co_yield：一次调用，逐个交出多个值](index.html#ch37-21) · [从生成器当前位置创建子范围：谁持有游标？](index.html#ch37-22) · [在 await_suspend 内恢复后，等待器还活着吗？](index.html#ch37-17) · [string_view：只读借用文本](index.html#ch22-02) |
| 登记活动端口和导入端口的可选值 | C++26 | int 左值可直接绑定；short 左值转成 int 临时量，选中的可选引用构造已删除。将后者改成 optional<int> 可保留 7100，借用项反映 7200。 | 1 分。[直接绑定和传回引用：临时对象何时销毁？](index.html#ch09-14) · [optional<T&>：可空的引用借用](index.html#ch41-15) · [optional：有值的 0，为什么条件仍为真？](index.html#ch28-02) |
| 读取带 Windows 换行的状态行 | 标准库 | 原输出 6 0。getline 消耗 LF，CR 留在字符串末尾。在每次读行成功后只去一个末尾 CR，调整后输出 5 1，中间字符保留。 | 1 分。[逐行读取：空行与没有末尾换行的最后一行](index.html#ch22-12) |
| 为有两种实现的报表头登记字段偏移 | 语言基础 | 严格构建在对 HeaderReader 使用 offsetof 的语句报错。虚函数使它不再是标准布局；将字段保留在独立标准布局 HeaderFields，用该子对象作为偏移基准。 | 0 分。课件说明不具备通用保证，但未讲标准分类和题中诊断的具体条件。[标准布局与对齐：对象大小不等于成员大小之和](index.html#ch16-01) |

本轮替换 2 道题；原题与替换原因保留。

### 第 126 轮 · 4/10

| 题目 | 主考域 | 独立解答 | 冻结课件依据及缺口 |
|---|---|---|---|
| 两种状态分派分别写入哪条审计日志 | 语言基础 | 输出 A unknown 257、B retry 257、reads 2。第一段条件是声明，读取变量的值分派；第二段由分号分开初始化和掩码条件。 | 0 分。课件说明表达式条件和 C++17 初始化语句，没有直接讲条件声明使用变量值的对应语法。[if 与 switch 的初始化语句](index.html#ch05-07) |
| 把会话端口交给写入口后的三条日志 | 对象与资源 | 两种求值次序均安全。std::move 产生绑定右值引用的表达式，取端口地址仍先于构造中的转移。打印 0 2、91、close 91。 | 1 分。[移动：允许接管资源，别猜原值](index.html#ch14-02) · [map：同一个键写入两次，旧值会被覆盖吗？](index.html#ch25-10) · [shared_ptr 别名构造：管理对象与访问对象不同](index.html#ch17-11) |
| 两种审计回调分别能否接收整数记录 | 模板与泛型 | 重载集中的两个可选签名给出不同 T，因此该形参先不推导。前参确定为 int 后选中整数版本。只给单个 double 函数时，两处推导结果冲突。 | 1 分。[先推导 T，再判断指针实参能否转换](index.html#ch21-09) · [泛型 lambda 的两个形参如何共享一个类型？](index.html#ch18-07) |
| 三次查找报文分隔标记的位置 | 标准库 | 输出 2、0、2。视图和指针加长度维护两个字节的查找模式，只传指针时按首个零计算长度，空模式从位置零匹配。 | 0 分。课件有 C 字符串及视图的读取对照，但未覆盖 find 如何从这三个入口取得查找模式。[string_view：只读借用文本](index.html#ch22-02) |
| 精简构建能保留哪条会话地址诊断 | 工程实践 | 关闭 RTTI 后转为 void* 可编译链接，输出 1。启用具体派生类型的转换时在编译阶段出现 requires -frtti。 | 0 分。冻结课说明两种转换行为，未明确这一编译选项下的差别。[dynamic_cast 与 typeid：运行期类型要有多态前提](index.html#ch15-17) |
| 两处诊断先后领取同一次后台故障 | 并发 | 三次都输出 offline 1。两份 shared_future 持有同一状态，get 等待并重复重抛该状态中的异常。 | 0 分。课件分别讲成功的共享读取与普通 future 抛出后消费，没有明确讲解共享版异常路径保持关联。[promise、future 与 shared_future：交付和观察](index.html#ch35-08) |
| 分批发送会经历多少次恢复 | 协程 | 依次打印 resume 1、scan 1、send 1、resume 2、scan 2、resume 3、scan 3、done。每次恢复先完成等候和逗号右侧递增，continue 到迭代表达式而 break 退出循环。 | 1 分。[co_await 表达式怎么得到一个值？](index.html#ch37-12) · [逗号怎样保证先加一、再计算？](index.html#ch06-11) · [continue 与 while 的推进位置](index.html#ch05-14) · [break：只退出最内层目标](index.html#ch05-13) · [函数体跑完以后，帧还能留下吗？](index.html#ch37-04) |
| 处理停止字段时末尾字段要通过发布检查吗 | C++26 | 普通版打印 publish 42、stop。带 bool 的版本第三项展开的发布调用仍须通过检查，会选中已删除重载。 | 0 分。已有逐项检查说明，缺少展开语句的 break 行为及执行和实例化的区分。[展开语句：逐项生成适合各类型的代码](index.html#ch38-05) · [删除原因：让接口错误说明更清楚](index.html#ch38-07) |
| 处理完的编号该删到哪个位置 | 标准库 | 两次先输出 3。用返回区间的 begin 擦到分界，余下 10 11 12；用 end 则擦完整个向量。 | 0 分。冻结课只给普通 ranges::partition 的子范围和经典 stable_partition 的边界迭代器，没有这条固定范围接口的契约。[partition：把偶数放前面，是否已经完成排序？](index.html#ch26-20) |
| 上报路径检查会提前占用一个编号吗 | 语言基础 | 打印 0 1 0、101 1。issue 未标注不抛，因此第一个整体调用有潜在异常。两次查询不求值，真正发号只在最后调用一次。 | 1 分。[noexcept：检测、条件声明与失败封闭](index.html#ch32-30) |

本轮替换 1 道题；原题与替换原因保留。

### 第 127 轮 · 4/10

| 题目 | 主考域 | 独立解答 | 冻结课件依据及缺口 |
|---|---|---|---|
| 缺失的监控读数会被归入哪一档 | 语言基础 | 前三项 below、equal、above，NaN 的无序结果使两个大小条件都不进入，最后误报 equal。可直接比较 partial_ordering::unordered。 | 0 分。课件用自定义记录引入部分排序，也有 NaN 的独立分类，未连接浮点三路比较与 unordered。 课件明确 is_eq 为 false，未交代三路比较结果和 0 比较的其余条件及直接检查写法。 |
| 导入缓存从一页改成三页后的退出清理 | 对象与资源 | 原对象指针指向数组首项，单对象所有者默认用 delete，导致未定义行为。使用 make_unique<Page[]>(3) 后，数组所有者用 delete[]，按顺序关闭 3、2、1。 | 1 分。[动态数组：数组所有者使用正确删除形式](index.html#ch17-03) · [unique_ptr 转换：标量可转移，数组为何不协变？](index.html#ch17-04) |
| 配额记录改成类模板后如何保留打印入口 | 模板与泛型 | 变量从构造参数推导为 Limit<int>。普通函数参数位置不能写孤立的 Limit，明确写 Limit<int> 后输出 12。 | 1 分。[CTAD 与推导指南：从构造实参确定类模板类型](index.html#ch19-15) |
| 把三条预热样本再追加一遍 | 标准库 | 区间 insert 的两个源迭代器来自同一个 vector，违反前置条件。reserve 后也一样。复制源后再插入输出 10 20 30 10 20 30。 | 0 分。只有插入、容量和失效规则，没有这组范围重载的来源前提。[vector：预留一百项容量，为什么 size 还是零？](index.html#ch25-01) |
| 渲染器只创建实例时的链接失败 | 工程实践 | 两份分别编译成功，在链接时报构造函数引用的 vtable 未定义。补 Renderer::version 的定义后重编实现并链接，输出 renderer ready。 | 0 分。课件讲覆盖和弱虚表，但未解释一定需要非纯虚函数定义的规则。[inline 不等于强制展开调用](index.html#ch32-19) |
| 常规导入和重试共用一个完成总数 | 并发 | 两个 mutex 分别被持有时不能组成同一临界区，普通计数更新会竞争。换同一锁并在两线程结束后读取，输出 2000。 | 1 分。[mutex 与 lock_guard：保护共享修改](index.html#ch34-03) · [thread 与 jthread：等待、析构与合作停止](index.html#ch35-01) |
| 让重试调度器接收一段延迟读取的状态流 | 协程 | 两式都可编译。A 的结果只保存对局部生成器的借用，工厂退出即失效。B 把拥有帧的生成器移到视图，从返回的范围读到 503、502。 | 0 分。有单独的生成器移动和 views::all 部分规则，冻结版未将生成器的 view 地位和 filter 的保存方式连接起来。[view 离开作用域后，保存的迭代器还能使用吗？](index.html#ch27-14) · [co_yield：一次调用，逐个交出多个值](index.html#ch37-21) |
| 新批次有四个位置，第一条读数稍后到达 | C++26 | inplace_vector 空构造可用，打印 0/4 与 1/4 42；数组的四个 Reading 元素在空列表初始化时各需要能从空初始化列表构造，不能编译。 | 0 分。现有课讲 array 的固定数量和 inplace_vector 的零大小，未给出 array 聚合中省略元素初始值时的合同。[inplace_vector：大小可变，容量固定](index.html#ch41-01) |
| 发送前先从待发队列移除消息 | 标准库 | pop 销毁被引用的队首，原读取悬垂。先复制或移动到独立局部对象，之后出队再输出 health-check。 | 1 分。[queue：把同样的任务改成先来先处理，怎么取出？](index.html#ch25-18) |
| 报文头里的三位通道号能保存到几 | 语言基础 | 三位有符号字段只能保证原样存储给出的 3，4 和 7 的结果由实现定义。改为三位 unsigned 后三项均可表示。 | 0 分。课件有位域不可取地址、绑定和物理布局，缺少数值超范围的标准分类。 |

本轮替换 0 道题；原题与替换原因保留。

### 第 128 轮 · 4/10

| 题目 | 主考域 | 独立解答 | 冻结课件依据及缺口 |
|---|---|---|---|
| 跳过没有待办的设备后，轮询还会处理哪几台 | 语言基础 | 输出 3 7，跳过空项的 continue 仍会求值尾部的 ++ 条件，循环继续到后一个设备。 | 1 分。[do-while：循环体至少执行一次](index.html#ch05-12) |
| 更换候选票后，暂存的旧票何时关闭 | 对象与资源 | 赋值右侧临时后备数组在语句结束时关闭 2。原数组仍读到 saved 1，输出 end 后原数组才关闭 1。此后经 current 访问已失效。 | 1 分。[auto 与花括号：单元素直接列表和复制列表不同](index.html#ch19-03) · [直接绑定和传回引用：临时对象何时销毁？](index.html#ch09-14) |
| 给编码器加指针入口后，默认值调用还能推导吗 | 模板与泛型 | 不加函数模板时只剩普通 int 版本成功推导，输出 14。加入函数模板后整个函数指针形参不提供推导；显式给 int 后仍选中原版本。 | 0 分。课件讲成功候选给出多个不同结果，未讲含函数模板的独立规则。[先推导 T，再判断指针实参能否转换](index.html#ch21-09) |
| 限额等于下限时，返回值保留哪条记录 | 标准库 | 输出 2 request 和 4 floor。触界时按严格比较选原记录；低于下界时借用下界记录。 | 0 分。有经典 clamp 的引用说明和范围投影的一般用法，但未讲 ranges::clamp 的带投影重载契约。 |
| 32 位协议字段打开严格诊断后会怎样 | 工程实践 | 普通构建因无符号目的类型的模转换输出 3。严格编译诊断隐式窄化；明确 static_cast 后通过且仍输出 3。 | 0 分。有语言级转换和警告提升，缺少该诊断的触发和确定前提。[混合符号比较与 std::cmp_less](index.html#ch04-09) · [有符号范围与无符号模运算](index.html#ch02-06) |
| 由收尾线程接管工作线程后，主线程能读汇总数吗 | 并发 | 正常输出 42。工作线程结束同步到收尾线程的 join，后者结束再同步到主线程的 join。替换为 detach 时第一段同步消失。 | 1 分。[thread 与 jthread：等待、析构与合作停止](index.html#ch35-01) · [promise 就绪：怎样发布此前对普通对象的写入？](index.html#ch35-09) · [release/acquire：发布普通数据的条件](index.html#ch36-08) |
| 发送任务挂起时，下一张编号已经领取了吗 | 协程 | 若 ++count 先执行，初次输出 1，否则停在第二实参期间先输出 0。两种恢复路径都打印 1 8 和 1。将领号拆成独立语句放到等待前。 | 1 分。[参数之间的逗号也保证从左到右吗？](index.html#ch06-12) · [函数体跑完以后，帧还能留下吗？](index.html#ch37-04) · [co_await 表达式怎么得到一个值？](index.html#ch37-12) |
| 给编号函数增加结果校验后，现有定义还能构建吗 | C++26 | 原程序不合法。下一处可以不重写 post，仍需把被其读取的非引用参数声明为 const，修正后输出 7。 | 0 分。冻结版有所有声明的类型限制，但是未明确已有首声明时定义可省略 post。[后置条件：返回结果需要满足什么](index.html#ch40-02) |
| 把日志逐字符读入字符串时，原来的空白还在吗 | 标准库 | 格式化字符迭代器跳过空白，长度 3 且与原文本不同；流缓冲迭代器保留字符，长度 5 且一致。 | 0 分。有格式化提取的空白规则和输入迭代器类别，未讲这两个接口的对照。 |
| 先选短报文或长报文，再统一遍历字段 | 语言基础 | 不同长度的内置数组在该条件运算中退化为 int*，不能直接用于范围 for。改用两侧类型相同的动态 span，保留实际长度，输出 9 24。 | 0 分。已有旧数组退化和条件运算值类别，未讲两个数组分支的共同类型。[数组形参写了方括号，会保留长度吗？](index.html#ch10-05) · [取一个 span 子范围，空范围还能读 front 吗？](index.html#ch10-04) |

本轮替换 0 道题；原题与替换原因保留。

### 第 129 轮 · 5/10

| 题目 | 主考域 | 独立解答 | 冻结课件依据及缺口 |
|---|---|---|---|
| 读取到结束标记前累计有效读数 | 语言基础 | 原程序在尾条件中用不到 sample，编译失败。把声明放到 do 之前并在体内赋值后输出 8 3。 | 1 分。[do-while：循环体至少执行一次](index.html#ch05-12) · [内层声明同名变量，会改变外层的值吗？](index.html#ch07-01) |
| 两个空设备槽关闭时会留下几次记录 | 对象与资源 | 输出 0 1、0、1。空独占源得到默认构造的共享指针；直接用 nullptr 和删除器构造的共享指针拥有控制块，最后释放时调用删除器。 | 0 分。课程只说明非空独占源的移交及空 unique_ptr 的析构，没有跨类型构造的空源契约。[shared_ptr 的访问地址为空，为什么还保活对象？](index.html#ch17-14) |
| 用坐标字面量计算两点的水平距离 | 模板与泛型 | 有具名 Pixel 时推导 T 为 Pixel，凭已定类型构造第二项并输出 7。若两边都只有花括号则没有推导来源。可给一边补类型或显式指定 T。 | 1 分。[转发的前提：花括号列表为什么推导不出 T？](index.html#ch19-22) · [先推导 T，再判断指针实参能否转换](index.html#ch21-09) |
| 从单向链表里删掉开头的预热记录 | 标准库 | 原调用留下 -3、8、-2。前端点和末端点都保留，改用 before_begin 作为开区间前界后只留下 8、-2。 | 0 分。有单项 erase_after 和 splice_after 的区间说明，未给区间 erase_after 的两个端点规则。[forward_list：为什么插入、删除要给前一个位置？](index.html#ch25-06) |
| 关闭 RTTI 后还能转换到事件基类吗 | 工程实践 | 关闭 RTTI 时只保留 A 可以构建并输出 base，原版在 B 的运行时向下转换被拒绝。开启 RTTI 后输出 base、sample。 | 0 分。课件给出方向的基础知识，也验证了 void* 的特殊路径，未给该选项下普通上行 dynamic_cast 的规则。[dynamic_cast 与 typeid：运行期类型要有多态前提](index.html#ch15-17) |
| 仪表盘和健康检查共用一份加载结果 | 并发 | 多份 shared_future 仍得到同一个结果。mutable 允许经 const 引用递增，也仍须同步；给两个修改用同一互斥量后，join 后输出 2。 | 1 分。[promise、future 与 shared_future：交付和观察](index.html#ch35-08) · [this、const 与 mutable：只读接口也要维护约束](index.html#ch15-03) · [mutex 与 lock_guard：保护共享修改](index.html#ch34-03) · [thread 与 jthread：等待、析构与合作停止](index.html#ch35-01) |
| 一条上报语句分两次等待读数 | 协程 | 输出 queue 1、tick 1、queue 2、tick 2、report 10 20。花括号要求先完成第一项等待再计算第二项。 | 1 分。[四种初始化写法：什么时候开始算赋值？](index.html#ch03-07) · [co_await 表达式怎么得到一个值？](index.html#ch37-12) · [函数体跑完以后，帧还能留下吗？](index.html#ch37-04) |
| 两个只需留到当前作用域末尾的清理守卫 | C++26 | 自动变量都构造，输出 copy、close output、close input。把后一个 _ 设为 static 后，这次重声明不具名独立资格，编译失败。 | 1 分。[重复的 _ 绑定：忽略名字，仍要区分引用和副本](index.html#ch38-03) · [异常展开：已构造的所有者仍会释放](index.html#ch13-08) |
| 同一设备族的两份配置是否一致 | 标准库 | find 按比较器等价命中 1201，而两个 map 比较要看保存的键值对本身，得到 different。 | 0 分。课件有比较器与查找和 value_type，但未讲 map 相等运算的结果规则。[lower_bound 指向 7，为什么仍没找到 4？](index.html#ch26-24) · [map：按键组织有序数据](index.html#ch24-06) |
| 旧解析器跳回重试入口时能否关闭租约 | 对象与资源 | longjmp 跨过必须执行非平凡析构的自动对象，行为未定义。改用异常进行重试，析构之后才进入处理器，输出 close lease、retry。 | 0 分。课件已有资源栈展开和退出方式，尚无 longjmp 的 C++ 附加限制。[异常展开：已构造的所有者仍会释放](index.html#ch13-08) |

本轮替换 0 道题；原题与替换原因保留。

### 第 130 轮 · 4/10

| 题目 | 主考域 | 独立解答 | 冻结课件依据及缺口 |
|---|---|---|---|
| 批处理轮询会关闭哪些任务 | 语言基础 | 构造三张票。先后输出 run 2、close 2、run 1、close 1、close 0。第三个条件对象也完成构造，条件为假后离开作用域。 | 1 分。[while：每轮先检查条件](index.html#ch05-11) · [异常展开：已构造的所有者仍会释放](index.html#ch13-08) · [explicit：限制隐式转换，保留条件判断](index.html#ch15-04) |
| 许可证移交后用哪个通道登记关闭 | 对象与资源 | 共享对象仍借用外部关闭策略。策略的编号更新后，释放时打印 9:42，移交后的源句柄输出 false。 | 0 分。课程讲独占指针自己的引用删除器和共享接管，但未说明控制块保存引用的专门规则。[Base 析构非虚，shared_ptr<Base> 为什么仍销毁 Derived？](index.html#ch17-12) |
| 用统一入口保存四路采样 | 模板与泛型 | 四项可推导出 SampleBatch<int,4>，输出 4 11。三项给别名时长度 4 无法匹配，直接给主模板才推导出长度 3，输出 3 11。 | 0 分。有普通类模板推导与别名代换，缺别名模板自己的推导规则。 |
| 批量调整积分时能改哪些字段 | 标准库 | values 返回原映射值的引用，两项原地变成 6、9。keys 借用 pair 的 const 键，++ 被拒绝。 | 0 分。已有投影及通过视图改写源的规则，未讲这两种元素视图。[map：按键组织有序数据](index.html#ch24-06) |
| 仅重编客户端后，配额程序能链接吗 | 工程实践 | 两个源单独编译通过，链接时客户端引用 quota::v2::limit 而旧库只定义 v1。重新编译实现后输出 32。 | 0 分。原课有不同版本的限定调用和一般缺定义链接，但没核对内联命名空间的目标符号如何区别。[内联命名空间：默认 API 版本怎样选择？](index.html#ch07-10) |
| 收到完成通知后会打印哪个总数 | 并发 | 先通知后写入仍在同一临界段内。等待者只有取得锁后才能继续读谓词，取到锁时已完成写入。输出 42。 | 1 分。[条件变量：等待状态满足](index.html#ch34-04) · [mutex 与 lock_guard：保护共享修改](index.html#ch34-03) |
| 撤回待发任务时还能写下票据编号吗 | 协程 | 依次输出 cancel、audit 42、release 42。取消时协程仍在初始暂停，promise 的析构发生在参数副本的销毁之前，可读取其中的编号。 | 1 分。[跨暂停的对象寿命：下次恢复时还能读到谁？](index.html#ch37-24) · [promise 怎样使用协程参数来构造？](index.html#ch37-19) · [函数体跑完以后，帧还能留下吗？](index.html#ch37-04) |
| 使用同一个内存池，两个移动构造都承诺不抛吗 | C++26 | 第一行 true false true，第二行 13。普通移动总为 noexcept，显式分配器重载的静态规格取决于分配器类型；本次对象相等不改变静态规格。 | 0 分。有 indirect 的普通移动、值和资源讲解，没有两份移动签名的条件区别。 |
| 日志截取用最后一个双字符标记 | 标准库 | 输出 4 done 和 true true。第一次选中末次重叠匹配的完整范围，第二次未命中且两个端点都是原范围的结尾。 | 0 分。课件有 ranges::search、substring 和空范围接口，未给 find_end 的位置保证。 |
| 导入器构造拒绝后，两处处理器各会记录什么 | 对象与资源 | 输出 release 8、failed 8、caller。进入构造处理器前资源已销毁，可保存或读取调用参数，不能读该对象已经清理的子对象。处理器结束自动重抛。 | 1 分。[构造函数捕获了异常，对象会继续创建吗？](index.html#ch16-15) |

本轮替换 2 道题；原题与替换原因保留。

### 第 131 轮 · 6/10

| 题目 | 主考域 | 独立解答 | 冻结课件依据及缺口 |
|---|---|---|---|
| 逐行处理固定宽度的报文头 | 语言基础 | 两轮分别输出 8 8 和 4 4。二维数组的每项都是四个 char 的行。按值推导得到 char*，按引用推导得到 char (&)[4]。 | 1 分。[范围 for：逐个访问元素](index.html#ch05-10) · [二维数组退化后，指针指向一个整数还是一行？](index.html#ch10-08) · [按值 auto：哪层 const 保留，数组和函数变成什么？](index.html#ch19-19) · [原生数组的长度，也属于对象类型吗？](index.html#ch10-02) |
| 从临时报文借用两个标签 | 对象与资源 | 先输出 drop idle，再输出 checkpoint ready，最后 drop ready。ready 延长了整个 Packet 的寿命，idle 在初始化语句结束后悬空。 | 0 分。课件给出了直接绑定到完整对象和返回引用的时间对照，但没有该成员访问规则。[直接绑定和传回引用：临时对象何时销毁？](index.html#ch09-14) |
| 上报行的首列按小数编码 | 模板与泛型 | 能编译，依次输出 double 7、int 8。显式确定首项类型后，7 转成 double，剩余项从 8 推导为 int。 | 1 分。[参数包与折叠表达式](index.html#ch18-08) · [模板推导与显式指定](index.html#ch18-02) |
| 核对两份扫码清单的商品数量 | 标准库 | 第一批顺序虽不同但数量相同，输出 true。第二批 21 与 80 的重复次数不同，输出 false。 | 1 分。[算法返回位置：何时才能解引用？](index.html#ch26-11) |
| 兼容头接入后的两次旧接口调用 | 工程实践 | A 的兼容头关闭弃用诊断后未恢复，main 的旧调用也被抑制，构建并输出 1 1。B 在头内恢复原设置，之后 main 的 load_old() 被诊断。 | 0 分。课件有头文件展开与弃用诊断，未给 Clang diagnostic 的状态作用边界。 已有命令行警告与打包状态，缺这组诊断指令行为。 |
| 读端持共享锁等配置发布 | 并发 | 原版等待时释放共享锁，写线程得独占并发布 42，重拿读锁后输出 42。普通 condition_variable 不接受该读锁类型，编译失败。 | 1 分。[条件变量：等待状态满足](index.html#ch34-04) · [shared_mutex：共享读取与独占修改](index.html#ch35-16) |
| 上传任务的两条挂起日志 | 协程 | 依次输出 waiting、tick、sent、finished。await_suspend 两次都在已暂停状态中被调用，done 分别为 false、true。 | 1 分。[await_suspend 返回句柄：恢复的是哪个协程？](index.html#ch37-13) · [函数体跑完以后，帧还能留下吗？](index.html#ch37-04) |
| 缓存测量值后检查相邻重复 | C++26 | 关闭 TRY_ADJACENT 后编译运行输出 2。打开后 adjacent_find 要求前向范围，只有输入能力的 cached 不满足约束。 | 0 分。课件分别介绍迭代器能力和 adjacent_find 的结果，未给这两个具名重载的最低约束。[cache_latest：筛选和读取怎样共用一次转换结果？](index.html#ch41-12) |
| 合并声明后调整并发配额 | 语言基础 | 第一组声明中的 auto 均推导为 int，星号让 limit 变成 int*，输出 9。第二组为 auto 推导出 int 和 double，编译失败。 | 1 分。[auto 推导类型，不是动态类型](index.html#ch03-04) · [二维数组退化后，指针指向一个整数还是一行？](index.html#ch10-08) |
| 从同一个成绩流领取三项读数 | 标准库 | 输出 12 17 和 23。前两项在两个迭代器分别用同一个流构造时取走，由迭代器各自保存；最后一次显式流读取取到 23。 | 0 分。课件说明流迭代器共享单遍数据源及格式化提取，没有交代构造与解引用时的消费和保存时点。 |

本轮替换 0 道题；原题与替换原因保留。

### 第 132 轮 · 6/10

| 题目 | 主考域 | 独立解答 | 冻结课件依据及缺口 |
|---|---|---|---|
| 预留四个序号后，发号位置移到哪里 | 语言基础 | 前置增量把 sequence 加到 6，再通过引用改成 10。后置增量只提供旧值的纯右值，不能绑定参数，程序编译失败。 | 0 分。课件解释前后增量的数值与修改时点，未明确两个结果的值类别。[函数能扣减原库存，同时保证失败不改吗？](index.html#ch09-06) |
| 归档编号和转交票据后，登记地址各指向哪里 | 对象与资源 | 第一次移走票据内的编号，票据本身仍在原地址，输出 1 0 7。第二次接管外层票据，源句柄为空，输出 0 1。 | 1 分。[析构声明会抑制隐式 move，trait 却可能仍为 true](index.html#ch16-10) · [移动：允许接管资源，别猜原值](index.html#ch14-02) · [unique_ptr：一个明确的所有者](index.html#ch13-03) · [转移 unique_ptr 的所有权](index.html#ch13-04) |
| 给现有计数器加一层读取接口 | 模板与泛型 | snapshot(source) 被选中后，实例化异常说明时 T{} 不成立。改用 noexcept(noexcept(source.read())) 后查询实际调用且不运行它，输出 7。 | 1 分。[SFINAE：立即上下文失败移除候选，函数体错误仍是硬错](index.html#ch21-12) · [noexcept：接口上的不抛出承诺](index.html#ch13-09) |
| 最低版本要求如何比较缺省末位 | 标准库 | 依次输出 upgrade、accept、accept。相同前缀下少一个字段是严格小于，首处不等时字段优先。应用要把缺省末位当零，应先按约定补齐。 | 1 分。[排序以后，同组记录还能保留原来先后吗？](index.html#ch26-17) |
| 读取每线程待办数的工具能否链接 | 工程实践 | 两个对象文件都可生成。给定工具链链接找不到普通数据符号 _pending。声明加 extern thread_local 后链接并输出 7。 | 0 分。课件解释线程局部对象和外部声明，未说明同一变量所有声明的 thread_local 一致性。 |
| 结束一直等候任务的工作线程 | 并发 | 直接 join 只等结束，工作线程谓词一直为 false 且没有停止请求，无法到达输出。先 request_stop 或析构 jthread 都会唤醒可取消等待并输出 false。 | 1 分。[thread 与 jthread：等待、析构与合作停止](index.html#ch35-01) · [stop_token：停止是协作请求](index.html#ch34-02) · [可停止条件等待：谓词与 stop_token](index.html#ch35-23) |
| 把审批等待结果用于发布判断 | 协程 | 输出 checking、queued、publish。恢复后表达式结果是 Decision，if 会调用显式 bool 转换，bool 的拷贝初始化则不接受。 | 1 分。[co_await 表达式怎么得到一个值？](index.html#ch37-12) · [explicit：限制隐式转换，保留条件判断](index.html#ch15-04) |
| 按通道校准传感器整数读数 | C++26 | 先选择除数时用 1 替换禁用通道中的零，结果为 12 6 24 10。把向量除法塞进 select 实参时，调用前已经对零除数求值，不能保证结果。 | 0 分。课件给出掩码归约和筛选，未讲 select 以及除法各通道前置条件。 |
| 把加载错误码改成日志编号 | 标准库 | result 左值上的调用不能拷贝成功分支的 unique_ptr。std::move(result).transform_error 允许把成功值移到新对象，运行输出 42。 | 0 分。课件介绍 transform_error 变换错误，未给它对成功分支构造和重载值类别的要求。[unique_ptr：一个明确的所有者](index.html#ch13-03) · [转移 unique_ptr 的所有权](index.html#ch13-04) |
| 两张操作编号怎样进入批次 | 语言基础 | 花括号必为 1 2；圆括号的两次取号各自执行完全但没有固定先后，允许 1 2 或 2 1。 | 1 分。[四种初始化写法：什么时候开始算赋值？](index.html#ch03-07) · [参数之间的逗号也保证从左到右吗？](index.html#ch06-12) |

本轮替换 3 道题；原题与替换原因保留。

### 第 133 轮 · 1/10

| 题目 | 主考域 | 独立解答 | 冻结课件依据及缺口 |
|---|---|---|---|
| 两个解析入口各交出哪种缺值信号 | 语言基础 | throw 0 匹配 int，输出 code 0。throw nullptr 匹配 const char* 并初始化为空，输出 tag true。 | 0 分。已有异常按类型匹配和普通空指针常量的对照，缺少异常匹配对 nullptr_t 的专门条件。[重抛异常：保留原来的动态类型](index.html#ch17-16) |
| 采样数组交给归档器后由谁持有 | 对象与资源 | 只读同型数组版输出 true 42，接管原数组。替换成基类数组版无法构造。 | 0 分。冻结版有数组指针转换的一般要求，但没讲元素 const 的数组限定转换及其与数组所有权转换的配合。[unique_ptr 转换：标量可转移，数组为何不协变？](index.html#ch17-04) |
| 能单独赋值的读数会走哪条刷新入口 | 模板与泛型 | 输出 fallback、8。返回 void 的普通赋值表达式成立，仍不满足同型对象的 assignable_from 约束。 | 0 分。课程未讲具名约束对赋值返回类型的要求。 |
| 复制审计格式后，本行还能追加数字吗 | 标准库 | failbit 仍然置位，数值写入被跳过，最终输出 true audit=。 | 0 分。已有格式复制保留状态以及输入状态检查，未解释格式化输出检查失败时不会写入。[流格式状态：精度、fixed 与恢复](index.html#ch23-16) |
| 同一标记字节在两种构建里进入哪组 | 工程实践 | 有符号构建输出 legacy -31，无符号构建输出 normal 225。这是八位平台把 225 转为普通 char 后的两个结果。 | 0 分。冻结版提醒编译选项可能改变符号性，未说明对应开关与 C++20 后带符号目标的模转换。[plain、signed、unsigned char 是三个类型](index.html#ch02-04) |
| 仪表盘一次读取两项计数时能调用查询助手吗 | 并发 | 当前线程已经持有读锁，助手重复获取同一共享互斥量违反前置条件。保持一次 shared_lock 后直接读两项，输出 3 7。 | 1 分。[shared_mutex：共享读取与独占修改](index.html#ch35-16) |
| 刷新协程能把首次查询写进静态局部变量吗 | 协程 | 普通版本输出 queued、returned、read、publish 8080；静态版按 C++23 不合法，本次实测两个编译器接受，未运行该变体。 | 0 分。课件列出要求等待位置可求值和默认实参限制，未讲静态和线程存储期变量初始化。[co_await 表达式怎么得到一个值？](index.html#ch37-12) |
| 原地清单加一项再删一项后还能读哪个槽 | C++26 | 尾插后读到 10 30，擦除第二项后首项仍有效，原第三项引用失效。vector 还要看增长是否重新分配。 | 0 分。有固定存储与元素删除的讨论，但未明确两个重载的失效边界。[vector：连续存储与动态大小](index.html#ch24-01) |
| 从设备标签截取两字节后定宽字段留下什么 | 标准库 | 输出 2 X7___。返回实际写入的字符数，不自动补终止零，不能直接交给依赖终止零的接口。 | 0 分。冻结课件说明 string_view 的 substr 及 std::string 的 copy，但没讲视图自己的 copy。 |
| 用递增游标选择入口时，两次发送各拿到几号 | 语言基础 | 输出 primary 1、retry 2，游标为 2。每次先依据旧游标选函数并递增，再以新游标求实参。 | 0 分。课件讲实参之间以及下标表达式内部的先后，未讲被调用者先于实参的顺序。[前置与后置增量的结果](index.html#ch04-12) |

本轮替换 0 道题；原题与替换原因保留。

### 第 134 轮 · 4/10

| 题目 | 主考域 | 独立解答 | 冻结课件依据及缺口 |
|---|---|---|---|
| 接收两种报文时，公共审计会记录几次 | 语言基础 | 原版输出 read 2、accept、read 9、unknown。提前把读取和审计放到 switch 外能让两次都审计。 | 1 分。[if 与 switch 的初始化语句](index.html#ch05-07) · [switch 与 break：离开分支](index.html#ch05-05) |
| 两种会话清理各留下哪些记录 | 对象与资源 | first.reset 析构并调用类专属释放，second.reset 析构后直接调用全局释放，依次输出 close 31、class free、close 42。 | 0 分。讲了类分配函数的 ::new 和普通 delete 的析构顺序，未比较 ::delete 的查找规则。[unique_ptr：一个明确的所有者](index.html#ch13-03) · [销毁式 delete：谁负责调用析构？](index.html#ch17-18) |
| 整数开关接入发送接口后会选哪个重载 | 模板与泛型 | if constexpr 可以将整数开关按上下文转换。原子约束必须为常量 bool，两次原调用错误。补与零比较后输出 configured、fast、standard。 | 0 分。已有 constexpr 分流和候选约束排序，缺原子约束的精确类型限制。[约束重载与 subsumption：复用同一个原子约束](index.html#ch21-17) |
| 筛掉无效采样后如何保留原位置 | 标准库 | A 输出 0:12、1:18。B 输出 1:12、3:18。只有 B 的序号来自原数组。 | 0 分。冻结课件介绍 filter 和多种索引方式，未给 views::enumerate 的编号及元素契约。 |
| 配额函数已经写在库里，哪个编译步骤会停下 | 工程实践 | 库编译成功，客户端在编译期报 inline 定义不可见。去掉 inline 并在库提供定义，或把 inline 定义移入头后重建，两版均输出 7。 | 1 分。[inline 不等于强制展开调用](index.html#ch32-19) · [多文件程序：从源文件编译到目标文件链接](index.html#ch32-01) · [assert、输入校验与检测工具各有职责](index.html#ch32-21) |
| 两把设备锁中有一把拒绝后，常用设备还能锁吗 | 并发 | 输出 backup offline、current held=0、current acquired。std::lock 未规定先尝试哪一把，若某次加锁抛出则先释放自己已获得的锁。 | 0 分。明确讲了 try_lock 的回滚，未给 std::lock 自己的异常规则。[scoped_lock：同时保护复合事务](index.html#ch35-12) |
| 旧读取事件能直接交给 co_await 吗 | 协程 | 考察对象 ReadEvent 本身没有等待协议成员，不能自动转换成等待器。用显式转换得到 AwaitReading 后输出 queued、caller、read 14。 | 1 分。[await_transform：没有等待器成员的 Token 怎样被 co_await？](index.html#ch37-14) · [co_await 表达式怎么得到一个值？](index.html#ch37-12) · [函数体跑完以后，帧还能留下吗？](index.html#ch37-04) |
| 合并两路读数后，循环还能写回本地数组吗 | C++26 | 两次分别输出 11 12 40 50 与 1 2 30 40，源数组仍为 local 1 2。int& 不能绑定解引用所产生的值。 | 0 分。冻结版有两个引用类型的共同引用，以及异类型左值共同类型的值示例，未给同型借用和值混合的解析。[views::concat：把多个范围接在一起](index.html#ch41-07) |
| 报文前缀和编号共用流时，哪一段会填充 | 标准库 | 输出 ID...27&#124;8。write 按指定大小写头部，仍保留宽度。第一个整数插入使用并归零该宽度。 | 0 分。课件有 write/write 状态或 setw 用法，未区分此非格式化操作对字段宽度的影响。[流格式状态：精度、fixed 与恢复](index.html#ch23-16) |
| 延迟诊断从哪份对象读取报错文字 | 对象与资源 | 通过 exception_ptr 保存并重抛，输出 14 offline。只把 what 的地址留到处理器退出之后，不能让对象继续存活。 | 1 分。[throw 与 catch：异常如何越过调用边界](index.html#ch13-07) · [重抛异常：保留原来的动态类型](index.html#ch17-16) · [线程异常：exception_ptr 交付给等待者](index.html#ch35-06) |

本轮替换 0 道题；原题与替换原因保留。

### 第 135 轮 · 2/10

| 题目 | 主考域 | 独立解答 | 冻结课件依据及缺口 |
|---|---|---|---|
| 状态文本的两个字面量能拼成一条 UTF-8 消息吗 | 语言基础 | 原式是 const char8_t (&)[5]，输出 5。混合 u8 和 L 的版本编译失败。 | 0 分。普通拼接与 UTF-8 数组分别讲过，缺少混用编码前缀的两种结果。[char8_t 与 UTF-8 代码单元](index.html#ch23-05) · [相邻字符串在翻译阶段拼接](index.html#ch04-07) · [sizeof、CHAR_BIT 与 numeric_limits 各回答什么](index.html#ch02-03) |
| 票据增加移动构造后还能存入旧归档槽吗 | 对象与资源 | 原程序的赋值选中已删除的隐式复制赋值。显式默认化 const Ticket& 复制赋值后输出 27 27。 | 1 分。[补回 move 后，为什么还要声明 copy assignment？](index.html#ch16-11) · [六个特殊成员：构造新对象与修改旧对象](index.html#ch16-06) |
| 同一对采样指针能推导出哪两种向量 | 模板与泛型 | 两者都合法。圆括号得到 vector<int>，列表得到 vector<int*>，打印 3 2。 | 0 分。已讲 CTAD 和自定义指引，未给 vector 对迭代器对的取类型契约。[initializer_list 优先：vector 花括号与圆括号是两种任务](index.html#ch24-02) · [CTAD 与推导指南：从构造实参确定类模板类型](index.html#ch19-15) |
| 比较同站点的两条状态时四次检查各返回什么 | 标准库 | 打印 0 0 1 1。同键在映射比较器中双向均不在前，pair 本身还比较状态文本。 | 0 分。已有 map 的键排序，没有值比较函数对象的调用契约。 已有 pair 分解和 std::tie 比较，但未给 pair 自身的字典序规则。 |
| 同一份报表源码在两种 Clang 构建下有什么结果 | 工程实践 | Clang 常规构建在构造初始化列表发出警告，仍链接运行并打印 header、body。指定 -Werror=reorder-ctor 后编译停止。 | 0 分。课堂只给 -Wreorder 和可能产生警告，未给 Clang 20 本题用的诊断类别与常规构建条件。[构造顺序：先基类，再按声明顺序构造成员](index.html#ch15-11) |
| 归档线程已回收，外部还能用原停止源触发回调吗 | 并发 | 打印 0、0 0、1 1 1。请求从主线程发出，回调在此线程同步执行。 | 0 分。课程解释 stop_source 的复制共享状态，尚未讲 jthread 该访问接口与取得方式。[thread 与 jthread：等待、析构与合作停止](index.html#ch35-01) · [stop_callback：停止已申请，注册时会发生什么？](index.html#ch35-02) |
| 撤销挂起巡检时，promise 还能读票号吗 | 协程 | cancel 与 returned 之间依次是 local、promise 17、ticket 17。形参副本此时仍有效。 | 1 分。[promise 怎样使用协程参数来构造？](index.html#ch37-19) · [跨暂停的对象寿命：下次恢复时还能读到谁？](index.html#ch37-24) · [函数体跑完以后，帧还能留下吗？](index.html#ch37-04) |
| 两次成员 visit 以后报表里保存了多少 | C++26 | 左值进入 Record&，右值进入 Record&&，打印 5 105 5；C++23 缺少成员 visit。 | 0 分。已讲成员接口和显式返回类型，未讲接收者 cv 和引用类别的转发。 已有访问重载与一般 std::move 语义，缺少活动备选的引用类别与 variant 接收者的对应关系。 |
| 缺失的站点能查到有记录的哈希桶吗 | 标准库 | 打印 0 2 1。键 99 不存在，但其理应查找的桶有两条同哈希记录。 | 0 分。课内已有桶数与哈希冲突，未讲这两个查询接口的结果及两种计数的差异。[unordered_map：换了桶，旧元素指针还能用吗？](index.html#ch25-15) |
| 租约从成员改成基类后还可由工厂构造吗 | 对象与资源 | Clang 20.1.8 构建普通成员版，输出 ready、close 7。基类版使用已删除的移动构造，不能编译。 | 0 分。课件讲过潜在重叠子对象，但没有说明这个编译器的构造诊断或 CWG 2403 的措辞状态。[返回值：C++17 必选消除与可选 NRVO](index.html#ch16-12) · [构造函数：创建时建立不变量](index.html#ch12-02) |

本轮替换 0 道题；原题与替换原因保留。

### 第 136 轮 · 5/10

| 题目 | 主考域 | 独立解答 | 冻结课件依据及缺口 |
|---|---|---|---|
| 库存快照会留下哪两类日志 | 语言基础 | 依次输出 show stock 和 request refresh。两个条件分别调用不同函数。 | 1 分。[explicit：限制隐式转换，保留条件判断](index.html#ch15-04) · [运算符重载：保留操作原有含义](index.html#ch15-05) · [没有精确匹配时，重载还能选出来吗？](index.html#ch06-07) |
| 旧版换机接口两次调用后会关闭哪些设备 | 对象与资源 | 依次打印 active 7、close 7、active 9、close 9。失败保留原 7，成功替换为 9，最终销毁 9。 | 0 分。课件有 C 资源包装和独占所有权，未讲这个 C++23 适配器。 没有已有适配器的转移规则，不能套用直接调用 reset 的效果。[unique_ptr：一个明确的所有者](index.html#ch13-03) |
| 同一个编码器模板怎样选择整数实现 | 模板与泛型 | 合法，先打印 integer，再打印 decimal。 | 0 分。已示范指针匹配偏特化、含额外模式的偏特化和受约束函数排序，未讲同模式按约束成立。[全特化、偏特化与函数重载：按不同机制定制](index.html#ch21-03) · [别名模板：简化类型名字，不创建新的类型](index.html#ch21-05) · [条件选类型：为什么未选中的类型实参也必须合法？](index.html#ch21-15) |
| 收到两条读数后，三处采集记录各保留什么 | 标准库 | 运行两轮，输出 17 24 90。 | 1 分。[范围组合：先取五项再去掉一项，会留下什么？](index.html#ch27-20) · [结构化绑定：加一个 &，会改动哪一份数据？](index.html#ch31-04) |
| 配额函数已编成目标文件时，报表还能完成链接吗 | 工程实践 | 两份源文件分别成功，链接报缺少 legacy::quota()；整理包含位置及限定名后的对照输出 12。 | 1 分。[同一头文件展开两次，怎样只留一份定义？](index.html#ch08-05) · [多文件程序：从源文件编译到目标文件链接](index.html#ch32-01) · [两个函数都叫 twice，怎样指明要调用谁？](index.html#ch07-03) |
| 同一工作线程收到新限额时会读到多少 | 并发 | 输出 12 12 5。两线程分别建立自己的对象，第一次调用传入的值作为本线程的初值。 | 0 分。课件讲过线程存储期和块静态首次初始化，未明确将本规则用到运行期初始化的块作用域 thread_local。[四种存储期：自动、静态、动态与线程](index.html#ch35-05) |
| 两次加载失败由谁登记 | 协程 | load(false) 输出 body、function catch；load(true) 只输出 promise catch。 | 1 分。[省略第二个实参，函数从哪里取值？](index.html#ch06-05) · [补齐 promise_type，让第一个协程跑起来](index.html#ch37-02) · [能先拿到任务，稍后才执行函数体吗？](index.html#ch37-05) · [协程体抛出的异常，调用者怎样收到？](index.html#ch37-20) |
| 库存 0 应用调整量 -1 后怎样记录结果 | C++26 | 检查加法成功并写入 -1，普通加法回绕为 unsigned 最大值，输出 0 -1 1。 | 1 分。[整数加法越界时，报告失败还是取上限？](index.html#ch41-49) · [混合符号比较与 std::cmp_less](index.html#ch04-09) |
| 释放机柜入口句柄后，仪表会写下哪些读数日志 | 对象与资源 | 输出 reading 14、no shared handle、direct 14。别名能访问保活的成员，但成员没有与自身关联的内部弱指针。 | 0 分。课件解释访问与管理地址的差异，没有明确别名构造不初始化子对象的内部弱引用。[weak_from_this：构造时取得的副本为何一直为空？](index.html#ch17-10) |
| 待发任务清单中哪条记录先破坏优先级堆 | 标准库 | 返回下标 3，即编号 84 的任务，第一个超出父节点优先级的孩子，输出 3 84。 | 0 分。已有堆顶与复杂度，缺少线性存储中的父子位置和比较关系。 已有其他 ranges 算法的投影例子，未教该堆接口的边界契约。 |

本轮替换 0 道题；原题与替换原因保留。

### 第 137 轮 · 6/10

| 题目 | 主考域 | 独立解答 | 冻结课件依据及缺口 |
|---|---|---|---|
| 给未选中的写入槽记一条日志 | 语言基础 | 依次打印 slot 和 empty。条件式得到 int*，单写 nullptr 则按 std::nullptr_t 选重载。 | 0 分。课件讲条件式同类型和值类别，也讲 nullptr 的指针转换，未说明这对候选本身形成的结果类型。[重载中传 0 和 nullptr，分别选谁？](index.html#ch06-08) · [没有精确匹配时，重载还能选出来吗？](index.html#ch06-07) |
| 关闭会话后端口驱动何时销毁 | 对象与资源 | 顺序是 close 14、session reset、backend destroyed、done。 | 1 分。[unique_ptr::swap：交换后 reset 释放哪份资源？](index.html#ch17-08) · [自定义删除器：把C资源接入RAII](index.html#ch17-05) · [Rule of Zero 练习：组合成员的拷贝和移动](index.html#ch16-09) · [shared_ptr：多个所有者共享生命周期](index.html#ch13-05) |
| 配置字段交给三种入口后怎样记录 | 模板与泛型 | 依次输出 short 7、field、int 7。 | 0 分。课件已有普通转换函数和目标函数指针的模板重载，未讲一般转换函数模板该步推导。[函数模板：同一操作用于不同类型](index.html#ch18-01) · [explicit：阻止不经意的隐式转换](index.html#ch12-03) |
| 把三批任务插在保留项之前 | 标准库 | 迭代器保持在 42，之后的链顺序为 41、42、43、44、90。 | 0 分。单项插入已举例，未给区间重载的两个返回分支。[forward_list：为什么插入、删除要给前一个位置？](index.html#ch25-06) |
| 四项汇总接口接入哪个实现后能链接 | 工程实践 | 调用文件和两个实现分别编译成功。A 链接输出 18，B 缺少 total(int const*)。 | 1 分。[数组形参写了方括号，会保留长度吗？](index.html#ch10-05) · [怎样让函数在编译时检查数组长度？](index.html#ch10-06) · [多文件程序：从源文件编译到目标文件链接](index.html#ch32-01) |
| 读线程尚未结束时能复制快照吗 | 并发 | 主线程可以复制，然后发信号，输出 1 1 17。 | 1 分。[scoped_lock：同时保护复合事务](index.html#ch35-12) · [shared_mutex：共享读取与独占修改](index.html#ch35-16) |
| 清空待恢复列表后还有哪些上传日志 | 协程 | 依次打印 start 17、start 23、ready cleared、send 17、close 17、close 23、jobs cleared。 | 1 分。[移动 Task：空句柄与帧的独占销毁契约](index.html#ch37-09) · [函数体跑完以后，帧还能留下吗？](index.html#ch37-04) · [停在 co_await 时销毁，局部对象会怎样？](index.html#ch37-11) |
| 把可缺失的读数接入一趟校准 | C++26 | C++26 编译运行得 2 13 0 15；C++23 在 join 的范围约束处失败。 | 1 分。[optional 作为范围：零个或一个元素](index.html#ch41-05) · [view 离开作用域后，保存的迭代器还能使用吗？](index.html#ch27-14) · [contains：只问是否存在，能用临时容器吗？](index.html#ch27-15) · [展平多个范围：复制内组会改变遍历能力吗？](index.html#ch27-29) · [view 元素：返回引用还是新值，由谁决定？](index.html#ch27-11) |
| 日志正文从哪一个字符开始 | 标准库 | 分别得到 [OK]、skip、[K O]。 | 0 分。已有逆向的 find_last_not_of、普通 find 及 npos 处理规则，未讲此正向成员的约定。 |
| 复制编辑器后两份额度怎样变化 | 对象与资源 | 打印 16 12 16 12。复制构造保留绑定，手写赋值只把 12 写到 backup。 | 1 分。[Rule of Zero 练习：组合成员的拷贝和移动](index.html#ch16-09) · [通过引用赋值，会修改原来的整数吗？](index.html#ch09-01) |

本轮替换 0 道题；原题与替换原因保留。

### 第 138 轮 · 4/10

| 题目 | 主考域 | 独立解答 | 冻结课件依据及缺口 |
|---|---|---|---|
| 在轮询中把本次读数清零后还会取下一条吗 | 语言基础 | 处理 99 后继续，打印 4 15。每次检查都新读一个元素，最后读到 0 才退出。 | 1 分。[while：每轮先检查条件](index.html#ch05-11) · [continue 与 while 的推进位置](index.html#ch05-14) |
| 移交记录时两个标记各走哪种构造 | 对象与资源 | 先 copy route，再 move payload。 | 1 分。[Rule of Zero 练习：组合成员的拷贝和移动](index.html#ch16-09) · [构造顺序：先基类，再按声明顺序构造成员](index.html#ch15-11) · [没有精确匹配时，重载还能选出来吗？](index.html#ch06-07) · [lambda 初始化捕获与 mutable：闭包也有自己的状态](index.html#ch19-17) |
| 端口适配器会调用哪个读取入口 | 模板与泛型 | 原程序打印 -1。改为检查 reader.read(3) 后打印 13。 | 1 分。[把函数地址当参数，怎样安全调用？](index.html#ch09-11) · [运算符重载：保留操作原有含义](index.html#ch15-05) · [requires 表达式：四类要求分别检查什么](index.html#ch21-13) · [requires 检查失败：模板里得到 false，具体表达式为什么会报错？](index.html#ch21-14) |
| 两次拆分站点名会得到哪些段 | 标准库 | 先 [east::west]，再 [east][west]。 | 1 分。[views::split：相邻和末尾分隔符会留下空字段吗？](index.html#ch27-17) · [相邻字符串在翻译阶段拼接](index.html#ch04-07) |
| 两种 Clang 构建会怎样处理同一个读取器 | 工程实践 | 普通构建警告未标的 FileReader::retry_limit，成功运行得 8080 3；严格版为编译错误。 | 0 分。已有隐藏虚函数的另一条 Clang 诊断及通用升级规则，未讲这一诊断的触发条件。[虚函数：通过基类接口调用实际实现](index.html#ch15-12) |
| 替换发布端后两张领取凭证各接到什么 | 并发 | 旧凭证读到 broken_promise，新凭证读到 24。 | 0 分。课件有 promise::swap 和移动 shared_future，未讲替换发布端时旧状态被放弃。[promise、future 与 shared_future：交付和观察](index.html#ch35-08) |
| 登记读取任务时能否更改句柄形参 | 协程 | 原例打印 dispatch、value 7。Clang 20 对非 const 左值引用变体报绑定错误。 | 0 分。课件只讲当前句柄的模板参数类型和向无类型句柄的转换，未讲调用的绑定性质。[co_await 表达式怎么得到一个值？](index.html#ch37-12) |
| 两种路由键会进入哪条登记路径 | C++26 | 输出 fixed、runtime。以含 mutable 字段的类值作为模板实参编译失败。 | 0 分。类类型值模板课有结构条件，未讲这个 C++26 类型查询。[类类型值参数：一次传入一个 Point](index.html#ch18-12) |
| 抽出发货回调后还会记下几次审计 | 语言基础 | 原程序输出 1 2；将回调里的 return 换成 continue 无法编译。 | 0 分。已有普通继续目标和 lambda 是独立调用的说明，未讲这个跳转语句的函数体约束。[lambda 保存的是原变量，还是当时的值？](index.html#ch06-10) · [函数只做输出，为什么返回 void？](index.html#ch06-02) · [函数结束后，返回的字符串还能修改吗？](index.html#ch06-04) |
| 只读取备用值的面板能否增加异常检查 | 模板与泛型 | 原程序输出 2。增加 noexcept 检查会请求实例化依赖异常说明，因缺 read_is_nothrow 而失败。 | 0 分。课件讲类模板未使用的成员定义可延迟，未说明依赖异常说明的触发条件。[函数指针上的 noexcept 会改变调用查询吗？](index.html#ch09-12) |

本轮替换 0 道题；原题与替换原因保留。

### 第 139 轮 · 5/10

| 题目 | 主考域 | 独立解答 | 冻结课件依据及缺口 |
|---|---|---|---|
| 读取超时后会写下哪两条巡检日志 | 语言基础 | 输出 offline、next sensor。内层基类处理器先匹配，然后继续内层 try 之后的代码。 | 1 分。[重抛异常：保留原来的动态类型](index.html#ch17-16) · [显式完成与析构：失败要报告，资源仍要释放](index.html#ch17-22) |
| 导入预留任务时分配器会执行几次 | 对象与资源 | 依次打印 3、allocate、7。显式成员初始化项跳过默认初始化器。 | 1 分。[构造函数：创建时建立不变量](index.html#ch12-02) |
| 登记待处理报文的位置能提前声明吗 | 模板与泛型 | 单独登记指针可构建，稍后构造对象输出 21。若提前增加 cache，实例化时按值成员仍不完整，编译器拒绝。 | 0 分。已有普通前置声明和类模板成员实例化，未讲类模板特化本身的完整性触发点。[前置声明：什么时候指针够用，什么时候必须完整类型？](index.html#ch32-10) · [前置声明与不完整类型](index.html#ch12-06) |
| 收到本批页码后缓存里还剩哪些记录 | 标准库 | 输出 2、19、23。旧向量整批被替换，只保存新输入的两项。 | 0 分。课件讲了范围插入及其他成员接口，没有 assign_range 的替换规则。 |
| 补额工具在两种 Clang 构建下会怎样 | 工程实践 | 普通构建输出 7 1，严格构建在 refill 的形参声明处报遮蔽成员。 | 0 分。已有块局部变量的同组诊断，未讲形参遮蔽类字段的触发边界。[内层声明同名变量，会改变外层的值吗？](index.html#ch07-01) · [函数里加一，原变量为什么没变？](index.html#ch06-03) |
| 归档线程算出的件数怎样交给主线程 | 并发 | 原版试图把 void 结果给 auto 而编译失败。在线程函数中用引用捕获写普通整数，join 后读取为 6。 | 0 分。课件讲 join 同步与异常条件，未明确入口返回值及 join 返回类型。[jthread：自动等待线程结束](index.html#ch34-01) · [thread 与 jthread：等待、析构与合作停止](index.html#ch35-01) |
| 等待发送期间撤回批准后会写哪些日志 | 协程 | 依次输出 queued、revoked、sent。撤回发生在分支已选定后，恢复从原挂起处继续。 | 1 分。[补齐 promise_type，让第一个协程跑起来](index.html#ch37-02) · [停在 co_await 时销毁，局部对象会怎样？](index.html#ch37-11) · [能先拿到任务，稍后才执行函数体吗？](index.html#ch37-05) · [co_await 表达式怎么得到一个值？](index.html#ch37-12) |
| 出队后的可复制回调怎样执行 | C++26 | 直接 flush() 编译失败，改用 std::move(flush)() 后两次各打印 flushed。 | 1 分。[copyable_function 的 const 签名：外部对象也只读吗？](index.html#ch41-25) |
| 用条件检查探针时会写哪条更新日志 | 语言基础 | 原版只打印 update，改为调用条件只打印 checked。 | 1 分。[按值 auto：哪层 const 保留，数组和函数变成什么？](index.html#ch19-19) · [逻辑或 &#124;&#124; 的短路求值](index.html#ch05-03) · [把函数地址当参数，怎样安全调用？](index.html#ch09-11) |
| 从第三站出发时报告会怎样排列站点 | 标准库 | 新列表按 30、40、10、20 排列，原列表首项仍是 10。 | 0 分。已讲原地 rotate 及输出迭代器，但没有讲 rotate_copy 的接口约定。 |

本轮替换 1 道题；原题与替换原因保留。

### 第 140 轮 · 4/10

| 题目 | 主考域 | 独立解答 | 冻结课件依据及缺口 |
|---|---|---|---|
| 库存扣减会进入哪条调整分支 | 语言基础 | 打印 credit、1 5。-3u 是无符号最大值减 2，先通过正数分支，随后和 8u 相加回绕到 5。 | 1 分。[U、LL、F 后缀决定字面量类型](index.html#ch04-02) · [有符号范围与无符号模运算](index.html#ch02-06) |
| 撤下当前端口后预览还可以读吗 | 对象与资源 | 打印 close port、panel 1。panel 仍存活，optional 已销毁 Port。读取旧端口的成员是未定义行为。 | 1 分。[shared_ptr 别名构造：管理对象与访问对象不同](index.html#ch17-11) · [移动 optional：外层有值，内层指针为什么为空？](index.html#ch28-05) · [optional 作为范围：零个或一个元素](index.html#ch41-05) |
| 两份临时输入能交给首项读取模板吗 | 模板与泛型 | 两种类型都满足 range。转发临时 vector 后 begin 被拒绝，借用 span 可取得首项 11。 | 0 分。课件讲不同 ranges 概念和 begin 的右值借用限制，未解释这个概念用左值检查的方式。[forward 保留实参类别，move 转成 xvalue](index.html#ch19-11) · [view 离开作用域后，保存的迭代器还能使用吗？](index.html#ch27-14) |
| 补插一条同等级任务后怎样出队 | 标准库 | 按 urgent、old-a、old-b、normal 输出。同键带提示插入放到组首，普通插入放到组尾。 | 0 分。课程讲等价范围、已有同组项的相对顺序，未讲带提示插入的目标位置。[map：同一个键写入两次，旧值会被覆盖吗？](index.html#ch25-10) |
| 配额计数器能通过严格构建吗 | 工程实践 | 普通构建输出 1 2。严格构建在编译 quota.cpp 时发现 attempts 没有先前的 extern 声明，改为内部链接后仍输出 1 2。 | 0 分。课件未给出该诊断的触发规则。[extern 声明和变量定义各负责什么？](index.html#ch07-06) · [同名辅助实体，怎样限制在本文件内？](index.html#ch07-07) |
| 检查入口收到已经持有的锁 | 并发 | 输出两行 1。已持锁的包装器以 resource_deadlock_would_occur 报错，仍持锁。 | 0 分。虽有裸 mutex 和空包装器的对照，缺这个错误条件与检查所在的层。 依赖包装器在碰到底层前失败的规则。 |
| 扫描任务改成可空排队以后还能构建吗 | 协程 | 外层用 co_return 无法构建。仅把 enqueue 改为普通函数后输出 0、scan。 | 1 分。[补齐 promise_type，让第一个协程跑起来](index.html#ch37-02) · [调用者收到的对象从哪里来？](index.html#ch37-03) · [函数结束后，返回的字符串还能修改吗？](index.html#ch06-04) |
| 最低采样值和整批有效状态能共用更新接口吗 | C++26 | 浮点原子输出 6.25，atomic<bool> 的 fetch_min 不可用。 | 0 分。原课的 fetch_min 演示只给整数特化，未教浮点支持范围。 未明确给出该操作可用的特化类别。 |
| 传感器的关闭责任能交给控制台吗 | 对象与资源 | 原版拒绝转换。把源句柄的删除器从一开始就保存为 void (*)(Device*)，经 Device 的虚函数清理后可移交。 | 0 分。标量转换课仅说默认删除器也满足条件，未解释自定义值删除器的规则。[把函数地址当参数，怎样安全调用？](index.html#ch09-11) · [泛型 lambda：让参数类型自动推导](index.html#ch18-06) |
| 结果还不能领取时能再次交付吗 | 并发 | 先输出 1 0，退出放行后输出 17。已存结果尚未可取，但不能再提交。 | 1 分。[值已登记，为什么 future 仍未就绪？](index.html#ch35-20) · [promise、future 与 shared_future：交付和观察](index.html#ch35-08) |

本轮替换 0 道题；原题与替换原因保留。

### 第 141 轮 · 5/10

| 题目 | 主考域 | 独立解答 | 冻结课件依据及缺口 |
|---|---|---|---|
| 命令改成文本后能否保留原分派入口 | 语言基础 | `switch (command)` 拒绝编译。文本可以用 if 比较后分支，或者显式映射到整数或枚举再分派。 | 1 分。[switch 与 break：离开分支](index.html#ch05-05) · [switch 的 case：为什么必须写编译时已知的值？](index.html#ch05-17) · [string_view：只读借用文本](index.html#ch22-02) |
| 只读会话离开作用域时会记录什么 | 对象与资源 | 打印 read 5020、close 5020。 | 0 分。课程有默认删除和 const 访问，未具体说明所指类型加 const 时的删除与析构规则。[unique_ptr：一个明确的所有者](index.html#ch13-03) |
| 定长采样记录能否让编译器推导宽度 | 模板与泛型 | 原调用推导失败，显式 record<4>(row) 输出 4。 | 1 分。[默认模板实参与非类型参数：默认值也成为类型身份](index.html#ch21-02) |
| 在同一待发链表里移动连续的任务 | 标准库 | 原例输出 10 20 30 40。改成区间内落点违反前置条件，不存在可依赖的输出。 | 0 分。课件已有同容器区间拼接的复杂度，没有明确落点约束和 last 边界。 |
| 同一报表工具的两种 Clang 构建 | 工程实践 | 普通 Clang 构建警告但能链接，严格构建在 return &summary 停止。改按值返回后严格构建通过，输出 12。 | 1 分。[返回临时结果：引用为什么悬垂，值为什么安全？](index.html#ch09-04) · [RAII：用对象生命周期管理资源](index.html#ch13-01) · [assert、输入校验与检测工具各有职责](index.html#ch32-21) |
| 一次读取进度时能否混入上一轮的提交数 | 并发 | 读到 10 20 或 30 40。30 20 不会出现，是否无锁不改变该结论。 | 1 分。[用 exchange 取走旧状态并写入新状态](index.html#ch36-02) · [relaxed：独立计数与完成边界](index.html#ch36-04) · [atomic_ref：对齐与同一对象访问协议](index.html#ch36-13) |
| 恢复后还能用保存的句柄查询任务状态吗 | 协程 | 第一次恢复在等待钩子后挂起。第二次恢复到 await_resume 时协程正在运行，查询自身 done 违反其前置条件。 | 1 分。[co_await 表达式怎么得到一个值？](index.html#ch37-12) · [函数体跑完以后，帧还能留下吗？](index.html#ch37-04) · [移动 Task：空句柄与帧的独占销毁契约](index.html#ch37-09) |
| 用成员函数登记一项读数修正 | C++26 | 左值绑定输出 12。把对象替换为 Shift{10} 会因构造约束不能满足而拒绝。 | 0 分。已有普通回调借用和编译期 bind_front，没有这个 function_ref 构造的契约。 未覆盖带 constant_wrapper 的 function_ref 构造及其限定。 |
| 匹配记录中的多个连续读数 | 标准库 | 打印 3 11 33。整个匹配加两个捕获位置，逗号后的数字捕获最后一次为 33。 | 0 分。课件说明捕获参与与否及 str()，未讲默认文法中的重复捕获。 |
| 遍历报文窗口时调整它的末尾 | 语言基础 | 第一次打印 5 0 9 8，第二次只输出 5。 | 0 分。已有范围 for 的查找和操作展开，但未说起止位置仅在进入时取得。 |

本轮替换 0 道题；原题与替换原因保留。

### 第 142 轮 · 4/10

| 题目 | 主考域 | 独立解答 | 冻结课件依据及缺口 |
|---|---|---|---|
| 补齐一个库存槽后游标停在哪里 | 语言基础 | 普通 += 输出 15 20 1。展开式先读取 stock[0]，再用第二次 next 选择目标 stock[1]，输出 10 15 2。 | 0 分。课件讲复合赋值和结果转换，未讲左操作数求值次数。[参数之间的逗号也保证从左到右吗？](index.html#ch06-12) |
| 报表和面板分别更新了哪个计数器 | 对象与资源 | 输出 5 11 11。返回保留局部 source 的引用包装后调用会访问已结束寿命的对象。 | 1 分。[function_ref 构造：接受目标，不代表延长它的寿命](index.html#ch41-19) · [reference_wrapper：复制一个包装，为什么仍改到同一个 int？](index.html#ch31-01) |
| 发号器能通过可重复调用的检查吗 | 模板与泛型 | 能构建并输出 1 7 8，概念值不证明调用可重复。 | 1 分。[标准 concepts 的语义边界：表达式成立不等于符合规律](index.html#ch21-18) |
| 校准表少一项时批量变换处理到哪里 | 标准库 | 校准值为 23、34。结果 in1 指向第三个读数 40，in2 已到末尾，打印 0 1。 | 0 分。课件有单输入变换、zip 和两输入比较，但未讲此双输入重载。 缺少双输入 transform 返回对象的字段约定。 |
| 报表工厂在常规和严格构建下能否运行 | 工程实践 | 普通构建诊断后运行输出 move、2；严格构建停止。改成 return result 后当前 Clang 输出 2。 | 0 分。已有禁止显式 move 的原因，没有该诊断组对应的构建结果。[返回值：C++17 必选消除与可选 NRVO](index.html#ch16-12) |
| 仪表盘和报表首次读取时会加载几次规则 | 并发 | 输出 7 7 1。改为两个线程共同递增同一普通元素会造成数据竞争。 | 1 分。[名字只在函数内可见，值能留到下一次调用吗？](index.html#ch07-02) · [数据竞争与逻辑竞争：原子步骤不等于事务](index.html#ch36-03) |
| 任务改名后两个已暂停的生成器各显示什么 | 协程 | 打印 queued sent。第一次读取已保存的副本，第二次读取原对象现在的值。 | 1 分。[generator 的第二个类型参数怎样改变解引用？](index.html#ch37-23) · [通过引用赋值，会修改原来的整数吗？](index.html#ch09-01) |
| 过滤后的白名单能在编译期保存吗 | C++26 | 固定容量版输出 2 2 4，动态向量版的 constexpr 初始化因分配仍存活而失败。 | 0 分。已有大小容量、存放元素与失效规则，未给把结果保存成 constexpr 对象的行为。[constexpr map：把局部统计移到编译期](index.html#ch41-51) |
| 选定配置后备用所有者手里还剩什么 | 对象与资源 | 有值输出 7 1 0 1；无值输出 9 0 0 0。 | 0 分。课件有整数的 value_or 结果和备用表达式求值，未讲右值重载具体消耗哪一份对象。[移动 optional：外层有值，内层指针为什么为空？](index.html#ch28-05) · [移动：允许接管资源，别猜原值](index.html#ch14-02) |
| 生成报表标识时三个文件名分别会变成什么 | 标准库 | 原例依次 receipt、receipt、receipt.csv。用 ends_with 判断后依次 receipt、receipt.log、receipt.csv.bak。 | 0 分。课件讲 substr 与 remove_prefix，没有 remove_suffix 的精确位置和前置条件。[string：查找、截取与替换](index.html#ch23-01) |

本轮替换 0 道题；原题与替换原因保留。

### 第 143 轮 · 2/10

| 题目 | 主考域 | 独立解答 | 冻结课件依据及缺口 |
|---|---|---|---|
| UTF-8 标签能写成一个字符字面量吗 | 语言基础 | A 编译失败，B 存码元 E9，C 存 C3 A9 00。 | 0 分。课件已有 UTF-8 字符串和码元含义，没有比较同一字符在单字符字面量的这两条规则。[char8_t 与 UTF-8 代码单元](index.html#ch23-05) |
| 哪一种配置能登记为只读预览 | 对象与资源 | 原版输出 8，直接将临时 Config 传给 cref 会编译失败。 | 0 分。课件有按值复制引用包装器和直接拒绝右值，但未说明 cref 接受临时包装器的重载。[reference_wrapper：复制一个包装，为什么仍改到同一个 int？](index.html#ch31-01) |
| 泛型默认值探测会接纳哪两份配置 | 模板与泛型 | 两个类型均满足 HasLimit，只有 Defaults 满足 HasStaticLimit。 | 0 分。已有简单要求不执行和依赖检查，没有给不提供对象时仍可命名数据成员的规则。[运算符重载：保留操作原有含义](index.html#ch15-05) |
| 把字节计数累计到整数报表 | 标准库 | 写出的三项是 250、4、11。换用以 int 为值类型的输入后得到 250、260、267。 | 0 分。课文有 inclusive_scan 和 fold_left，未说明 partial_sum 的累计类型。[有符号范围与无符号模运算](index.html#ch02-06) · [混合符号比较与 std::cmp_less](index.html#ch04-09) |
| 给封存命令增加严格构建检查 | 工程实践 | 普通构建输出 seal、flush。严格构建拒绝未声明贯穿的 case，标注 fallthrough 后仍输出同样两行。 | 0 分。课内有普通分支贯穿和通用警告升格规则，未给这项诊断及能清除它的标准标注。[switch 与 break：离开分支](index.html#ch05-05) |
| 给单条校验加上执行策略后会怎样 | 并发 | 无策略调用输出 caught 并正常退出；标准 seq 重载的回调异常触发 terminate，由处理器输出 terminate、退出 42。 | 0 分。课件提到执行策略，但未说明标准策略的异常契约。[重抛异常：保留原来的动态类型](index.html#ch17-16) |
| 修改请求以后两份暂停任务分别读到哪一版 | 协程 | 快照打印 8，仍借用调用对象的任务打印 12。 | 1 分。[跨暂停的对象寿命：下次恢复时还能读到谁？](index.html#ch37-24) |
| 报表反射查询会计入哪些字段 | C++26 | 输出 2 1 1。first 集合只有 waiting 与 sent，基类的 version 不计入。 | 0 分。课内已讲非静态字段和基类，但未讲静态字段查询的接口。[查询成员：访问上下文决定可见结果](index.html#ch39-05) |
| 导入候选文件时哪一次会覆盖当前版本 | 标准库 | 旧与同一时间均为 false、active，来源较新时 true、candidate。 | 0 分。虽然已有复制跳过与返回布尔值，未说明该选项的比较条件。[文件系统操作：exists 成功后，还要检查 create 吗？](index.html#ch29-09) |
| 紧急退出会留下哪些收尾记录 | 对象与资源 | 从 main 返回依次输出 local、atexit、static。quick_exit 版本只输出 quick。 | 1 分。[从 main 返回与直接 exit，清理顺序有何不同？](index.html#ch32-15) |

本轮替换 0 道题；原题与替换原因保留。

### 第 144 轮 · 4/10

| 题目 | 主考域 | 独立解答 | 冻结课件依据及缺口 |
|---|---|---|---|
| 批次发布时调用哪一个成员入口 | 语言基础 | 原版输出 preview 与 submit，内部使用 move 后两次均为 submit。 | 1 分。[成员函数的 & 与 &&：调用对象也有值类别](index.html#ch19-25) |
| 发布文件前再次打开写入流 | 对象与资源 | 直接再开时输出 1 1，两条文本留在 staging.txt。先关后开时输出 1 0，publish 写入 live.txt。 | 0 分。课件已有打开状态与错误标志区别，未讲保持关联时再 open 的契约。[fstream：真实文件读写与 RAII 清理](index.html#ch23-18) · [流失败恢复：fail/eof、clear 与 ignore](index.html#ch23-11) |
| 同一个交换模板能否支持布尔标记 | 模板与泛型 | int 两位置可交换，vector<bool> 在 auto& 处拒绝临时代理。改为 ranges::iter_swap 后依次输出 7 3、1 0。 | 0 分。已有代理引用和原位填充，未讲泛型间接交换入口。[vector<bool>：为什么 auto 取出的“副本”还能改原位？](index.html#ch25-21) |
| 让格式化输出保留对象的花括号 | 标准库 | 原格式串检查拒绝，将输出所需的字面花括号写成双括号。保留一个参数替换字段，输出 {"id":7}。 | 1 分。[format：把数值放入格式字符串](index.html#ch22-06) |
| 构建由两个源文件组成的额度工具 | 工程实践 | Clang 在驱动层拒绝多个编译输出共用一个 -o。逐一生成 main.o 和 quota.o，再链接运行得到 12。 | 0 分。有逐文件示例，未讲多输入和单一输出导致的驱动诊断。[多文件程序：从源文件编译到目标文件链接](index.html#ch32-01) |
| 等待更新失败时哪一层仍持锁 | 并发 | 原版 catch 输出 1 1。若原守卫写在 try 内，栈展开先解锁，catch 可以创建新守卫重新取得锁。 | 0 分。现有课有持锁检查和等待内解锁再获锁，未讲谓词异常从这个重载传播。[mutex 与 lock_guard：保护共享修改](index.html#ch34-03) · [unique_lock：为什么锁内取任务，锁外做计算？](index.html#ch35-13) |
| 排队期间哪份租约仍被持有 | 协程 | 不保留租约依次 paused 0、resume 0、after 0。保留租约时依次为 paused 1、resume 1、after 0。 | 1 分。[RAII：用对象生命周期管理资源](index.html#ch13-01) · [在 await_suspend 内恢复后，等待器还活着吗？](index.html#ch37-17) · [co_await 表达式怎么得到一个值？](index.html#ch37-12) |
| 编译期校准使用哪个残差 | C++26 | separate 为 0，fused 为 -0x1p-56。题设独立乘积先舍入为 1，融合精确乘加后再一次舍入。 | 0 分。课件讲部分 cmath 接口的 C++26 切分，未讲 fma 的版本。 未找到融合乘加的约定。 |
| 两个发号回调会把编号发到几 | 语言基础 | 原版输出 1、2、1、3。工厂改为 mutable 初始化捕获后输出 1、1、1、2。 | 1 分。[lambda 保存的是原变量，还是当时的值？](index.html#ch06-10) · [名字只在函数内可见，值能留到下一次调用吗？](index.html#ch07-02) · [泛型 lambda：让参数类型自动推导](index.html#ch18-06) · [lambda 初始化捕获与 mutable：闭包也有自己的状态](index.html#ch19-17) |
| 从配置读取一字节设备级别 | 标准库 | 原例读取字符 2 后按整数读取 40，输出 1 40。应先用 int 提取，检查格式与 0 至 255 后转为 unsigned char。 | 0 分。课程讲 char 输入和 unsigned char 字节，但未指明 unsigned char 也是字符提取重载。[流失败恢复：fail/eof、clear 与 ignore](index.html#ch23-11) · [分配元素前，怎样判断输入数量能否使用？](index.html#ch25-22) |

本轮替换 2 道题；原题与替换原因保留。

### 第 145 轮 · 4/10

| 题目 | 主考域 | 独立解答 | 冻结课件依据及缺口 |
|---|---|---|---|
| 空缓冲区能用首尾指针算长度吗 | 语言基础 | 依次输出 1 0 和 0 2。对空指针加非零长度会在计算尾端地址时产生未定义行为。 | 0 分。冻结课件讲同一数组的指针差和尾后位置，没有说明空指针加零及相减的特例。[末尾之后的指针，为什么能减却不能读？](index.html#ch10-07) |
| 接收槽是否已经持有同类票据 | 对象与资源 | 同索引输出 close 10、assign、0 20、close 20。改为目标持有整数时输出 construct、0 20、close 20。两种路径来源备选仍是 Ticket，编号已经被移动操作置零。 | 0 分。冻结例子讲目标的索引和异常状态，也讲 std::move 本身是转换，但未说明这一变体操作后来源活动索引仍保留。[variant 原地构造失败后，怎样重新建立可读值？](index.html#ch28-16) |
| 传入二维表时能推导出几维长度 | 模板与泛型 | 输出 2 3 和 4 3。DEDUCE_ROWS 构建无法推导指针形参中已经丢失的 Rows。 | 1 分。[值模板参数：从数组类型推导长度](index.html#ch18-04) · [二维数组退化后，指针指向一个整数还是一行？](index.html#ch10-08) · [数组形参写了方括号，会保留长度吗？](index.html#ch10-05) |
| 筛掉零号后有效输出到哪个位置 | 标准库 | 第一组为 1 2、7 9 -1 -1、7 0 9 0。第二组为 1 0、-1 -1 -1 -1、0 0 0 0。 | 0 分。有原地删除与其他复制算法，但未讲 remove_copy_if 的保留条件及无输入写入行为。 冻结示例有其他算法的输入和输出游标，未说明这一接口的两个结果及零写入。 |
| 计算费用的包装器意外调用自己 | 工程实践 | 关闭诊断时可构建，严格构建报 all paths through this function will call itself。修正为零参包装器调用 tariff(3) 后，严格构建通过并输出 6。未运行原递归。 | 0 分。已有诊断分组的用法，未说明该组识别无条件递归及本例在编译阶段失败。[同名函数，编译器怎样选中一个？](index.html#ch06-06) |
| 第一次占槽失败能证明有人占过吗 | 并发 | 第一、二、四行是 1 0 1、0 7 7、0 7 7。第三行可以是 1 0 1 或 0 0 0，本机为前者。 | 1 分。[compare_exchange：失败更新 expected 与循环](index.html#ch36-07) |
| 关闭上报时还会登记等待吗 | 协程 | 日志依次为 off、skip、on、ready、register、resume、publish。关闭时不会执行等待器协议。 | 1 分。[短路：先检查，再使用](index.html#ch05-02) · [await_suspend 抛出异常，为什么没有 await_resume 日志？](index.html#ch37-16) |
| 校验里能顺便增加记录数吗 | C++26 | 默认构建输出 5。启用 UPDATE_IN_CHECK 时编译拒绝递增 count，即使指定 ignore 也一样。 | 0 分。冻结课件提醒把副作用移出谓词，没有讲该局部变量的 const 类型规则。 已有 ignore 的运行结果，缺少选择该语义仍须形成合法谓词的对照。 |
| 同一段带空格输入的三次字符提取 | 标准库 | 默认流得到 [A][ ][B]，设置 noskipws 的流得到 [ ][A][ ]。 | 1 分。[读一个字符：>> 与 get 会不会跳过空格？](index.html#ch22-10) |
| 扩容返回空指针后缓冲区归谁 | 对象与资源 | 先输出 0 A，随后可输出 1 A 或 0 A。直接 reset(realloc(get(), size)) 会在成功时试图再释放失效的旧分配，在失败时释放本来可保留的旧块。 | 0 分。冻结课件讲 C 内存分配与 std::free 配对，但没有 realloc 的成功与失败约定。[get、release 与 reset：借用、交付和替换](index.html#ch17-07) |

本轮替换 0 道题；原题与替换原因保留。

### 第 146 轮 · 4/10

| 题目 | 主考域 | 独立解答 | 冻结课件依据及缺口 |
|---|---|---|---|
| 报表接口保留旧版本后，默认调用选哪一版 | 语言基础 | 输出 v2 integer、decimal、v1 integer。去掉 inline 后，第一行改为 decimal。 | 1 分。[内联命名空间：默认 API 版本怎样选择？](index.html#ch07-10) · [同名函数，编译器怎样选中一个？](index.html#ch06-06) · [普通重载与函数模板同时匹配时，谁优先？](index.html#ch21-08) |
| 重试计数的别名可以读取，弱缓存还能锁住它吗 | 对象与资源 | 第一行 true 0 3，第二行 true false。saved 无法延长 retries 的寿命。 | 1 分。[shared_ptr 的访问地址为空，为什么还保活对象？](index.html#ch17-14) |
| 跨类型读数赋值加了日志，同类型备份会写日志吗 | 模板与泛型 | 输出 42、convert、19。第二次赋值实例化成员模板。 | 0 分。已讲普通重载优先与类的隐式赋值，没有指定赋值模板不起替代作用的规则。[函数模板：同一操作用于不同类型](index.html#ch18-01) · [显式转换：把转换意图写出来](index.html#ch03-03) |
| 按尾号合并设备时，旧草稿游标能在哪张表删除记录 | 标准库 | 输出 12 draft fresh、1 1。新表按末位把 2 视为键 12 的等价项，3 的旧迭代器可交给 live.erase。 | 0 分。原例说明被转移元素的引用和归属，没有保证旧迭代器仍有效并能传给目标的 erase。[set 的等价键：11 与 19 为什么不能都插入？](index.html#ch25-09) · [map::merge：合并后，冲突的记录留在哪里？](index.html#ch25-14) |
| 报表启动缺构造日志，哪条 Clang 构建选项能拦住 | 工程实践 | 常规构建只打印 ready。Clang 的严格构建在 Report report(); 拒绝，改成 Report report{}; 后输出 report built、ready。 | 0 分。解析课已有同形源码，但没有该诊断开关和失败时点。[初始化形式与 most vexing parse：声明先按语法解释](index.html#ch16-05) |
| 后台先交付再更新，两张结果凭证各看到哪个版本 | 并发 | 输出 10 12。值在 set_value 时保存，引用在 get 返回后访问更新后的变量。 | 1 分。[promise、future 与 shared_future：交付和观察](index.html#ch35-08) · [thread 与 jthread：等待、析构与合作停止](index.html#ch35-01) |
| 批次编号没过 yield_value 校验，第一次恢复在哪里停下 | 协程 | 输出 check -1、fallback、check 7、caller、end。第一次恢复停在 co_yield 7。 | 1 分。[co_yield：一次调用，逐个交出多个值](index.html#ch37-21) · [await_transform：没有等待器成员的 Token 怎样被 co_await？](index.html#ch37-14) · [委托子生成器：先产出 1 再抛异常，外层还能补发 9 吗？](index.html#ch37-26) · [重抛异常：保留原来的动态类型](index.html#ch17-16) |
| 图像尺寸乘积超出报文字段时，检查乘法写下什么 | C++26 | 三行是 false 4294967296、true 0、false 0。比较的是数学乘积与目标范围，操作数单独超范围也不影响乘零。 | 0 分。已有 ckd_add 的出参规则但未讲 ckd_mul 及乘零边界。[有符号范围与无符号模运算](index.html#ch02-06) · [混合符号比较与 std::cmp_less](index.html#ch04-09) |
| 只读解析流退回已读字符时，能顺便换成另一个吗 | 标准库 | 用 A 回退，第二次读取 A。用 X 回退，只读字符串缓冲拒绝替换，设置 badbit。 | 0 分。课件未讲 putback 操作及其缓冲规则。 |
| 倒数第二项的距离存成 unsigned 后，下标写法还能沿用吗 | 语言基础 | 两个原声明分别打印 26。把第二项改成 end[-back] 会在一元负号之后以巨大无符号偏移形成数组外指针。 | 0 分。冻结课件展示内建下标的操作数和正数步长，未讲下标等同指针加法以及反向偏移的适用条件。[末尾之后的指针，为什么能减却不能读？](index.html#ch10-07) · [U、LL、F 后缀决定字面量类型](index.html#ch04-02) |

本轮替换 0 道题；原题与替换原因保留。

### 第 147 轮 · 7/10

| 题目 | 主考域 | 独立解答 | 冻结课件依据及缺口 |
|---|---|---|---|
| 同一条声明给两张票各取了几号 | 语言基础 | 输出 31 32 32。先完整初始化 first，再初始化 second。 | 0 分。已讲同一声明使用 auto 的类型一致性和聚合的成员初始化顺序，但没有讲多个声明符的初始化先后。 |
| 预览取到的文字能留到下一句吗 | 对象与资源 | 原例输出 review，闭包对象活到 main 作用域结束。改写后临时闭包在初始化 preview 的语句结束时销毁，下一句不能读取视图。 | 1 分。[lambda 保存的是原变量，还是当时的值？](index.html#ch06-10) · [string_view：只读借用文本](index.html#ch22-02) |
| 只读原始读数能交给归一化副本吗 | 模板与泛型 | T 为 Reading，copy.normalize() 合法，打印 -3 0。 | 0 分。已有具体模板模式、按值 auto 和只读引用，但缺少从 const 对象匹配 const T& 时 T 本身不带 const 的讲解。[auto、auto&、const auto&：复制、借用与只读访问](index.html#ch19-02) · [成员拷贝：对象拥有自己的数据](index.html#ch14-01) |
| 补到四项时默认读数会填进哪些位置 | 标准库 | 输出 4 和 [7][8][9][9]。 | 1 分。[vector：预留一百项容量，为什么 size 还是零？](index.html#ch25-01) |
| 把入口放进 cli 命名空间后哪一步失败 | 工程实践 | 两次 -c 成功，链接报缺 _main。把入口放到全局并调用 cli::print_total()，运行输出 total=8。 | 1 分。[多文件程序：从源文件编译到目标文件链接](index.html#ch32-01) · [缩短命名空间名字，会复制里面的变量吗？](index.html#ch07-04) |
| 等待直接返回时会读到哪一版配置 | 并发 | 原例打印 5，不会在读取前解锁。改为 false 后先放锁等发布，重新持锁后打印 9。 | 1 分。[条件变量：等待状态满足](index.html#ch34-04) |
| 不能复制和移动的等待器能直接交给 co_await 吗 | 协程 | 编译并输出 make、ready、result、level=8。返回的纯右值直接形成等待器，ready 为真跳过 suspend。 | 1 分。[返回值：C++17 必选消除与可选 NRVO](index.html#ch16-12) · [co_await 表达式怎么得到一个值？](index.html#ch37-12) |
| 采样表套上 as_input 后还能原地排序吗 | C++26 | 原例输出 123。as_input 版本在 sort 的随机访问约束处被拒绝。 | 1 分。[as_input：降低迭代能力后，还能修改底层元素吗？](index.html#ch41-09) · [能遍历不等于能排序：sort 还要求什么？](index.html#ch27-13) · [list：在节点前插入，原位置为什么没有移走？](index.html#ch25-05) |
| 只设一次 boolalpha 能读完两个开关吗 | 标准库 | 第二次提取成功，输出 true false。boolalpha 对同一个输入流持续生效。 | 0 分。已有布尔单词的输出格式和其他流状态设置，缺少 boolalpha 对两次格式化输入的行为。 |
| 把标签声明改成 auto 后还能原地改首字母吗 | 语言基础 | 原例输出 oK，label 为 char[3]。auto 得 const char*，不能传给要求 char* 的修改接口。 | 1 分。[char 与字符串：一个代码单元和一组代码单元](index.html#ch02-02) · [数组形参写了方括号，会保留长度吗？](index.html#ch10-05) · [按值 auto：哪层 const 保留，数组和函数变成什么？](index.html#ch19-19) · [先推导 T，再判断指针实参能否转换](index.html#ch21-09) |

本轮替换 0 道题；原题与替换原因保留。

### 第 148 轮 · 7/10

| 题目 | 主考域 | 独立解答 | 冻结课件依据及缺口 |
|---|---|---|---|
| 给告警接口传字符串字面量时会走哪个入口 | 语言基础 | 输出 enabled=1、channel=ops。第一次指针到 bool 的标准转换优先，第二次 string_view 精确匹配。 | 1 分。[逻辑或 &#124;&#124; 的短路求值](index.html#ch05-03) · [没有精确匹配时，重载还能选出来吗？](index.html#ch06-07) · [string_view：只读借用文本](index.html#ch22-02) |
| 只存档报送头时源对象还持有哪些资源 | 对象与资源 | 原例输出 0 1 7。只移动基类编号，来源派生部分的行数仍在。改动后输出 0 0 7，两个成员都移交。 | 1 分。[对象切片：基类值参数只保存基类部分](index.html#ch15-16) · [析构声明会抑制隐式 move，trait 却可能仍为 true](index.html#ch16-10) · [形参表达所有权：借用对象，还是交付所有者？](index.html#ch17-19) |
| 怎样让批量编码入口只接收连续存放的记录 | 模板与泛型 | 输出 block、each。vector 的连续迭代器满足受约束候选，deque 不满足而使用普通候选。 | 1 分。[把迭代器交给算法前，先确认它能做什么？](index.html#ch26-02) · [deque：两端增长后，原元素和下标怎样变化？](index.html#ch25-04) · [requires-clause 组合：限制候选并按顺序短路](index.html#ch21-16) · [C++26 折叠约束：空批次应选择哪个重载？](index.html#ch38-17) |
| 合并多批编号后会物化哪三项 | 标准库 | 输出 17、19、26。跳过空组，take 取展平后的前三项，随后存入结果向量。 | 1 分。[展平多个范围：复制内组会改变遍历能力吗？](index.html#ch27-29) · [join_with 拼接分组：空组旁边还有分隔符吗？](index.html#ch27-18) · [管道顺序：先筛选再取两项，与先取两项相同吗？](index.html#ch27-21) · [单遍输入：复制流迭代器等于复制输入吗？](index.html#ch26-03) |
| 旧端口接口和新增重载能否共用 C 语言链接 | 工程实践 | 两个翻译单元都在公共头报 conflicting types 失效。第二条声明用默认 C++ 语言链接后，通过分离构建并输出 8000 8002。 | 0 分。已讲 C 语言链接与跨文件同名冲突，没有讲同一可见作用域的 C 链接重载规则。[调用 C 实现：普通 extern 为什么不能替代 extern "C"？](index.html#ch32-09) |
| 提前 join 后离开作用域还会请求停止吗 | 并发 | 保留 join 输出 0。删掉后析构仍看到可联结的对象，发出停止请求并等待，输出 1。 | 1 分。[thread 与 jthread：等待、析构与合作停止](index.html#ch35-01) |
| 用通用句柄撤销两种任务时会关闭哪些票据 | 协程 | 输出 close 17、close 42。无类型句柄仍指向原暂停帧，可以销毁，但没有 promise()。 | 1 分。[移动 Task：空句柄与帧的独占销毁契约](index.html#ch37-09) · [跨暂停的对象寿命：下次恢复时还能读到谁？](index.html#ch37-24) |
| 逐项登记异型元组时能否省掉 template | C++26 | 输出 port 8000、poll mode。普通范围 for 对该 tuple 无可用的 begin 和 end。C++23 用 apply 和逗号折叠逐项调用。 | 0 分。现有讲解解释普通范围 for 的查找及元组按位置访问，未指出该元组没有可供范围 for 使用的 begin 和 end。[展开语句：逐项生成适合各类型的代码](index.html#ch38-05) · [tuple 与 apply：怎样把一条记录展开成函数参数？](index.html#ch31-03) · [参数包与折叠表达式](index.html#ch18-08) |
| 失败编码也是零时会命中成功值比较吗 | 标准库 | 输出 1 0。和普通值比较只在 expected 处于成功状态且内部值相等时为真，错误码为零也不能命中。 | 0 分。冻结课件讲 has_value 和 error 访问约束，未讲与普通值的相等重载。 |
| 任务选择槽重绑后预览回调会观察哪一项 | 对象与资源 | 按值捕获输出 unavailable，按引用捕获输出 42。 | 1 分。[lambda 保存的是原变量，还是当时的值？](index.html#ch06-10) · [shared_ptr 别名构造：管理对象与访问对象不同](index.html#ch17-11) · [shared_ptr 的访问地址为空，为什么还保活对象？](index.html#ch17-14) |

本轮替换 0 道题；原题与替换原因保留。

### 第 149 轮 · 8/10

| 题目 | 主考域 | 独立解答 | 冻结课件依据及缺口 |
|---|---|---|---|
| 扫描循环为什么只登记了一次 | 语言基础 | 输出 next 1、next 2、next 3、accepted。分号就是循环的空语句，后面的块在循环结束后执行一次。 | 1 分。[一条 if 链：两个条件都成立会输出几次？](index.html#ch05-15) · [while：每轮先检查条件](index.html#ch05-11) · [do-while：循环体至少执行一次](index.html#ch05-12) |
| 删除器不能移动时，独占端口还能移交吗 | 对象与资源 | 输出 accepted、close、empty。接收参数取得资源并清理。删除按值删除器的移动构造后，Clang 拒绝构造接收参数。 | 1 分。[形参表达所有权：借用对象，还是交付所有者？](index.html#ch17-19) · [unique_ptr 移动赋值时，谁清理目标原有资源？](index.html#ch17-06) · [删除 move 与没有 move：为什么复制回退不同？](index.html#ch16-17) |
| 上传包装器会选择重复提交还是一次提交 | 模板与泛型 | 输出 reuse、once。包装函数通过 forward 将来参的类别用于成员重载选择。 | 1 分。[forward 保留实参类别，move 转成 xvalue](index.html#ch19-11) · [成员函数的 & 与 &&：调用对象也有值类别](index.html#ch19-25) |
| 倒序写入缓冲区后，有效记录到哪里 | 标准库 | 目标变成 -1 8 5 3 -1，结果 out 为 4，有效写入区间为 [1, 4)。 | 0 分。已有一般复制和旋转复制的输出位置，没有讲 reverse_copy 的读取方向与输出方向。 |
| 账单模块已有目标文件，为什么导入仍缺文件 | 工程实践 | 客户端编译 import rates 时缺 units.pcm，不生成 main.o。提供同一构建的依赖 BMI 并显式映射后，链接三份目标文件，输出 36。 | 0 分。已有模块重导出决定可见名称、分区和主接口的编译顺序，但冻结课件未解释交付后导入传递 BMI 仍需原依赖产物。[模块分区：partition_math:add 是独立公共模块吗？](index.html#ch33-05) |
| 后台把异常指针交给 promise 时，get 会返回还是抛出 | 并发 | 原例输出 received pointer。改用 set_exception，get 重抛存入的异常，输出 caught read failed。 | 1 分。[promise、future 与 shared_future：交付和观察](index.html#ch35-08) · [从 exception_ptr 观察错误后怎样保留重试参数？](index.html#ch41-16) |
| 第二次推进生成器时会扫描几条读数 | 协程 | 输出 scan 3、read 3、scan 0、scan 0、scan 5、read 5。第二次推进在下一项实际产出前扫描三次。 | 1 分。[co_yield：一次调用，逐个交出多个值](index.html#ch37-21) |
| 前置条件能只加在已有声明的函数定义上吗 | C++26 | 原程序输出 6。首次声明没有前置条件而定义补写时不合法。 | 1 分。[前置条件：调用方需要满足什么](index.html#ch40-01) |
| 同编号任务插入失败后，返回游标会读到哪个标签 | 标准库 | 输出 0 live 1。等价键拒绝插入，返回位置是已存在的 live。 | 1 分。[set 的等价键：11 与 19 为什么不能都插入？](index.html#ch25-09) |
| 等签名的非捕获 lambda 能为函数指针形参推导类型吗 | 模板与泛型 | 函数指针实参推导 T=int，输出 30。直接传闭包不能匹配，显式 + 先转指针后可成功。 | 1 分。[函数模板：同一操作用于不同类型](index.html#ch18-01) · [只读 span 形参怎样确定元素类型？](index.html#ch21-07) · [泛型 lambda：让参数类型自动推导](index.html#ch18-06) |

本轮替换 0 道题；原题与替换原因保留。

### 第 150 轮 · 8/10

| 题目 | 主考域 | 独立解答 | 冻结课件依据及缺口 |
|---|---|---|---|
| 件数乘单件重量会得到什么类型 | 语言基础 | weight 的类型是 float，输出 3.75。整数操作数转换为浮点操作数的类型后做乘法。 | 0 分。已有 int 和 double 的除法、float 字面量及窄化示例，没有解释只有一个浮点操作数时会沿用它的类型。 |
| 重试上限设为只读后应该在哪一步写入 | 对象与资源 | 原版输出 7。只加 const 时，成员未初始化且函数体内不能赋值。写成员初始化列表后输出 7。 | 1 分。[构造顺序：先基类，再按声明顺序构造成员](index.html#ch15-11) · [六个特殊成员：构造新对象与修改旧对象](index.html#ch16-06) · [const 成员：能拷贝构造，为何不能赋值？](index.html#ch16-07) |
| 可选读数能推导出哪一种检查点 | 模板与泛型 | point 为 Checkpoint<int>，输出 6。 | 1 分。[CTAD 与推导指南：从构造实参确定类模板类型](index.html#ch19-15) · [函数模板：同一操作用于不同类型](index.html#ch18-01) · [explicit：阻止不经意的隐式转换](index.html#ch12-03) |
| 取四字节和取两字节比较的结果各是什么 | 标准库 | 输出 false true。宽四的视图保留零和后续字符，宽二的视图才与 OK 全长相等。 | 1 分。[string_view：只读借用文本](index.html#ch22-02) |
| 只换共享库后，旧额度程序打印多少 | 工程实践 | 旧 app 两次输出 7、9，SHA-256 一致，otool -L 仍指向 @loader_path/libquota.dylib。第二次执行时加载的是替换后的库。 | 0 分。有 @rpath 和 @executable_path 的可运行布局，未解释本题实际用到的 @loader_path。[macOS 动态库：链接成功后，启动时到哪里找库？](index.html#ch32-03) |
| 信号量预留一个许可后还能保证读到结果吗 | 并发 | 初值零时输出 42。初值一不能保证获取与发布同步，读写普通报告可能构成数据竞争，因此不执行该变体。 | 1 分。[任务抛异常后，如何自动归还信号量许可？](index.html#ch35-18) · [counting_semaphore：许可计数与发布](index.html#ch35-17) · [thread 与 jthread：等待、析构与合作停止](index.html#ch35-01) |
| 设备离线会进入协程 promise 的哪个入口 | 协程 | 调用 return_value 并输出 offline。这是携带错误的正常返回值，当前流程没有抛出异常。 | 1 分。[co_return 42 怎样把完成结果交给调用者？](index.html#ch37-18) · [补齐 promise_type，让第一个协程跑起来](index.html#ch37-02) · [and_then：前一步失败时，倍增函数真的没调用吗？](index.html#ch28-11) |
| 两个枚举项同值时名字查询返回哪个 | C++26 | 原版输出 Retired，改成同值后输出 Offline。反射仍保留两个枚举声明，循环遇到较早的等值项就返回。 | 1 分。[枚举反射：名字与值自动对应](index.html#ch39-07) |
| 按费用排序后，下标和费用各是什么顺序 | 标准库 | 输出 1 2 0 和 40 10 30。排序按费用表提供的键比较下标，重排的是输入下标。 | 1 分。[投影：把按年龄排序改成按名字，需要改哪一项？](index.html#ch27-05) |
| 把整数换成可转成整数的对象后还能初始化吗 | 语言基础 | 原例输出 7。改用拷贝初始化 Count{} 需连用两次用户定义转换，编译失败。直接列表 Capacity{Count{}} 后输出 7。 | 1 分。[explicit：阻止不经意的隐式转换](index.html#ch12-03) |

本轮替换 0 道题；原题与替换原因保留。

### 第 151 轮 · 6/10

| 题目 | 主考域 | 独立解答 | 冻结课件依据及缺口 |
|---|---|---|---|
| 块内的 extern 声明会读到哪个配额 | 语言基础 | 输出 7、2。内层块用新的 extern 声明访问全局对象，退出后名称查找回到外层局部变量。 | 1 分。[局部 static 和块内 extern：作用域、存储期、链接怎样区分？](index.html#ch07-09) · [内层声明同名变量，会改变外层的值吗？](index.html#ch07-01) |
| 观察用的基类指针能负责关闭驱动吗 | 对象与资源 | 输出 serial ready、serial closed、driver closed。改用基类指针删除时，外部代码不能访问受保护析构，编译失败。 | 1 分。[对象切片：基类值参数只保存基类部分](index.html#ch15-16) · [虚函数默认实参：参数按静态类型选，函数按动态类型选](index.html#ch16-03) · [protected：派生类能通过哪些对象访问？](index.html#ch15-19) · [构造顺序：先基类，再按声明顺序构造成员](index.html#ch15-11) |
| 同一份配额策略会读到更新后的值吗 | 模板与泛型 | 输出 4、7。这个模板实参确定被引用的对象，模板体读到其当前值。 | 0 分。已有指针或整数常量模板实参，以及普通函数引用别名，未讲引用本身可作为常量模板参数。 |
| 单链表能用通用 reverse 原地翻转吗 | 标准库 | 单链表成员 reverse 输出 3、2、1。通用 ranges::reverse 在双向范围约束处拒绝 forward_list。 | 0 分。课程解释前向列表的插删和通用反向范围，未说明该成员反转接口。[把迭代器交给算法前，先确认它能做什么？](index.html#ch26-02) · [范围组合：先取五项再去掉一项，会留下什么？](index.html#ch27-20) |
| 在加法里同时递增和读取游标会收到什么诊断 | 工程实践 | 普通警告构建生成目标文件，严格构建报 unsequenced modification and access。用两条完整表达式修复后输出 11。危险版本未执行。 | 0 分。已有未定序的语言规则及其他警告组选项，没有该诊断组对应的实际严格构建。[函数收到自增实参，会把它再执行一次吗？](index.html#ch08-07) · [auto 推导类型，不是动态类型](index.html#ch03-04) |
| 原子锁用 relaxed 清除时还能保护普通计数吗 | 并发 | 原例输出 2。仅放松 clear 时，标志仍排他但不发布普通计数，两次递增形成数据竞争。只执行原例。 | 1 分。[atomic_flag：test_and_set 返回旧状态还是成功状态？](index.html#ch36-06) · [thread 与 jthread：等待、析构与合作停止](index.html#ch35-01) |
| 返回当前协程句柄前，挂起钩子的局部对象何时销毁 | 协程 | 返回自身时依次输出 ready、suspend、hook done、result、after。钩子内直接恢复则为 ready、suspend、result、after、hook done。 | 1 分。[await_suspend 返回句柄：恢复的是哪个协程？](index.html#ch37-13) · [构造顺序：先基类，再按声明顺序构造成员](index.html#ch15-11) · [在 await_suspend 内恢复后，等待器还活着吗？](index.html#ch37-17) |
| 平方根的参数改成负数后还能常量初始化吗 | C++26 | 9.0 可在本题 C++26 模式常量初始化为 3，-1.0 无法作为常量表达式。GCC 16.2 的正反诊断已复核。 | 0 分。已有运行期负输入处理和其他 constexpr 数学函数，未讲 sqrt 的常量求值条件及域错误。 |
| 闰年跨过二月底时会算出几天 | 标准库 | 输出 2。从 2024-02-28 到 2024-03-01 跨过闰日，时间点之差为两天。 | 1 分。[time_point：两个时间点相减，为什么得到时长？](index.html#ch29-03) · [日历：构造了二月三十日，为什么还要检查 ok？](index.html#ch29-05) |
| 安装校验失败后，调用者还能重试同一设备吗 | 对象与资源 | 按值输出 closed、caught、empty。按右值引用输出 caught、available、closed。 | 1 分。[形参表达所有权：借用对象，还是交付所有者？](index.html#ch17-19) · [重抛异常：保留原来的动态类型](index.html#ch17-16) |

本轮替换 0 道题；原题与替换原因保留。

### 第 152 轮 · 7/10

| 题目 | 主考域 | 独立解答 | 冻结课件依据及缺口 |
|---|---|---|---|
| 四项校准值怎样作为一个数组传递 | 语言基础 | 传 &samples，输出 7、9、11、13。samples 和 &samples[0] 在对应调用中都是 int*。 | 1 分。[二维数组退化后，指针指向一个整数还是一行？](index.html#ch10-08) · [数组形参写了方括号，会保留长度吗？](index.html#ch10-05) · [指针改地址，和通过指针写值有什么不同？](index.html#ch09-07) · [范围 for：逐个访问元素](index.html#ch05-10) |
| 空的独占租约移交后是否登记关闭器 | 对象与资源 | 非空路径输出 owners=1 closer=42 和 close 42。空源输出 owners=0 closer=none。稿件限定 C++17 起，旧稿和勘误保留。 | 1 分。[Base 析构非虚，shared_ptr<Base> 为什么仍销毁 Derived？](index.html#ch17-12) · [shared_ptr：多个所有者共享生命周期](index.html#ch13-05) |
| 只读读数交给 T& 后 T 是什么 | 模板与泛型 | T 依次为 const int 和 int，输出 4 true 和 9 false。 | 1 分。[auto、auto&、const auto&：复制、借用与只读访问](index.html#ch19-02) · [函数模板：同一操作用于不同类型](index.html#ch18-01) |
| 同一读数用配置列宽和原宽各输出一次 | 标准库 | 输出 [   37]&#124;37。只把内层索引改成空字段时将手动与自动编号混用，检查字面量时被拒绝。 | 0 分。现有格式示例包括对齐、静态宽度和运行期格式串，没有嵌套宽度的参数编号规则。 |
| 报表与冒烟检查应链接成几个程序 | 工程实践 | 三个目标均编译成功，合在一条链接命令会报 duplicate symbol _main。分别链接一个入口和 quota.o，运行得到 quota=16 与 ok。 | 1 分。[多文件程序：从源文件编译到目标文件链接](index.html#ch32-01) · [调用 C 实现：普通 extern 为什么不能替代 extern "C"？](index.html#ch32-09) |
| 在同一把锁里先通知再发布值 | 并发 | 锁内提前通知再写入能打印 42。把通知挪到加锁前，等待线程可能在赋值前复查到 false 后继续睡眠，不能保证退出。只实跑正确版本。 | 1 分。[条件变量：等待状态满足](index.html#ch34-04) |
| 采样协程何时为结果领取写入槽 | 协程 | 顺序是 ready、suspend、after start 0、resume、take 1、20 70。先在协程中求出槽号可改成 take 0、ready、suspend、after start 1、resume、70 20。 | 1 分。[参数之间的逗号也保证从左到右吗？](index.html#ch06-12) · [co_await 表达式怎么得到一个值？](index.html#ch37-12) |
| 日期作为哈希键时谁检查闰日 | C++26 | 输出 true true 和 false true，要求有效的日历日期时应在容器插入前检查 ok()。 | 0 分。已有日历验证与哈希容器查询，未讲 C++26 日期哈希的输入契约。[日历：构造了二月三十日，为什么还要检查 ok？](index.html#ch29-05) |
| 拆开的日志字段怎样按字段倒序 | 标准库 | 收集字段后输出 close、hold、open。直接反转分段外层范围会因不满足双向范围而被拒绝。 | 0 分。现有课件讲分段视图与借用和 reverse 的要求，但没有 split_view 外层类别。 |
| 未知状态会不会跳过分派后的审计 | 语言基础 | 输出 read 1、apply、audit、read 9、audit。无匹配标签也没有 default 时控制直接来到 switch 后的代码。 | 1 分。[switch 与 break：离开分支](index.html#ch05-05) |

本轮替换 0 道题；原题与替换原因保留。

### 第 153 轮 · 7/10

| 题目 | 主考域 | 独立解答 | 冻结课件依据及缺口 |
|---|---|---|---|
| 沿用读取接口的类型会先读取一次配额吗 | 语言基础 | 输出 pending=0、current=17、reads=1。两者都使用 long。只提取类型用 decltype 加独立初始化。 | 1 分。[decltype 与 decltype(auto)：括号决定引用保留](index.html#ch19-04) · [auto 推导类型，不是动态类型](index.html#ch03-04) · [花括号初始化与窄化检查](index.html#ch03-02) |
| 给移动构造加日志后，两路资源怎样逐项交接 | 对象与资源 | 默认化输出 saved=7 9、source empty=1 1。手写整体移数组被拒绝，逐项传 std::move 后多一行 move record，源两项都为空。 | 0 分。冻结课件中生成的赋值可处理数组，生成的移动构造与手写数组初始化的对照缺失。[形参表达所有权：借用对象，还是交付所有者？](index.html#ch17-19) |
| 怎样只接收能给出筛选判断的回调 | 模板与泛型 | 可用 requires std::predicate<F&, const Row&>。本题也可用带 convertible_to<bool> 的复合要求，包住 f(r) 表达式。前者回调输出 0 1，void 版本因约束被拒绝。 | 1 分。[requires 表达式：检查可用操作](index.html#ch20-02) · [requires 表达式：四类要求分别检查什么](index.html#ch21-13) · [concept：直接约束模板参数](index.html#ch20-01) |
| 清单的最后一个插入位置能用来读取吗 | 标准库 | 输出 read rejected、position 4 rejected、inserted=7、bins 10 20 30 7。初始尾后位置可作为插入点，没有可读元素。 | 1 分。[at 与 []：边界处理要明确](index.html#ch24-03) · [末尾之后的指针，为什么能减却不能读？](index.html#ch10-07) · [vector：插入以后，先前保存的引用还能读吗？](index.html#ch25-02) |
| 把配额定义写成限定名后，错误会在哪一步暴露 | 工程实践 | 普通实现和客户端分别编译成功，链接缺 quota(int)。改成限定名的 quota(unsigned) 时，实现先在编译阶段失败。修正参数类型并保留限定名后输出 6。 | 0 分。已有的课件讲限定查找和分离编译，没有讲命名空间外的限定定义不能引入新重载。[多文件程序：从源文件编译到目标文件链接](index.html#ch32-01) · [同名函数，编译器怎样选中一个？](index.html#ch06-06) |
| 把外部令牌传给工作线程后，哪个停止请求能叫醒它 | 并发 | 两个版本调用内部请求均观察 internal=1 external=0。第一路 used_external=0，第二路为 1，第二路另调用外部请求后才结束。两路 worker_saw_stop 都为 1。 | 1 分。[thread 与 jthread：等待、析构与合作停止](index.html#ch35-01) · [stop_token：停止是协作请求](index.html#ch34-02) |
| 保存协程结果抛异常时，哪一层能交付默认读数 | 协程 | 输出 inside=0 和 outside error=negative result。局部 try 覆盖保存步骤时可以补交，否则由 promise 接收未处理异常。 | 1 分。[co_return 42 怎样把完成结果交给调用者？](index.html#ch37-18) · [重抛异常：保留原来的动态类型](index.html#ch17-16) · [补齐 promise_type，让第一个协程跑起来](index.html#ch37-02) · [协程体抛出的异常，调用者怎样收到？](index.html#ch37-20) |
| 离线时改为抛异常，还会触发返回值契约吗 | C++26 | 正常返回 -1 触发一次 post 诊断并返回结果。抛异常分支输出 caught=offline，不触发第二次。GCC 的 observe 退出为 0。 | 1 分。[后置条件：返回结果需要满足什么](index.html#ch40-02) · [违反处理器：observe 模式的报告](index.html#ch40-05) |
| 读数尚未执行时，默认构造的 expected 显示什么 | 标准库 | 选 unexpected(not_run)。输出 a before=0、b before=not run、b after=0。 | 0 分。有默认成功和错误构造，未明确用 b = 0 从错误状态切换到成功。[默认构造：optional、expected、variant 都是空吗？](index.html#ch28-18) · [and_then：前一步失败时，倍增函数真的没调用吗？](index.html#ch28-11) |
| 从临时元组借到的一行能留到下一句吗 | 对象与资源 | 输出 binding、north 2、destroy row、get、destroy row、after declaration。第一种读法可用，第二种只能记录销毁而不可解引用悬垂数据。 | 1 分。[结构化绑定：拆开多个值](index.html#ch11-03) · [直接绑定和传回引用：临时对象何时销毁？](index.html#ch09-14) · [tuple 与 apply：怎样把一条记录展开成函数参数？](index.html#ch31-03) |

本轮替换 0 道题；原题与替换原因保留。

### 第 154 轮 · 8/10

| 题目 | 主考域 | 独立解答 | 冻结课件依据及缺口 |
|---|---|---|---|
| 怎样让登记调用选中总量入口 | 语言基础 | 调用 report(3, 8L)，输出 total 3 8。直接使用两个 int 时两个候选各有一项更好，编译歧义。 | 1 分。[没有精确匹配时，重载还能选出来吗？](index.html#ch06-07) · [同名函数，编译器怎样选中一个？](index.html#ch06-06) |
| 私有覆写能通过公开基类接口调用吗 | 对象与资源 | 原例输出 active。使用 const Device& 后访问检查对私有覆写声明失败。 | 1 分。[虚函数默认实参：参数按静态类型选，函数按动态类型选](index.html#ch16-03) · [override、final 与隐藏：先查名字再选函数](index.html#ch15-15) |
| 两项整数阈值怎样建成定长数组 | 模板与泛型 | 直接推导失败。用 const std::array<unsigned, 2> thresholds{100, 200u};，输出 100 200。 | 1 分。[泛型 lambda：让参数类型自动推导](index.html#ch18-06) · [花括号初始化与窄化检查](index.html#ch03-02) · [原生数组的长度，也属于对象类型吗？](index.html#ch10-02) |
| 怎样更新查询时刻已经生效的费率 | 标准库 | 用 upper_bound 后先检查是否可以回退，再修改前驱的 second。输出 true、false、10 4、30 8、60 9。也可顺序扫描并保存最后一个满足条件的位置。 | 1 分。[map：同一个键写入两次，旧值会被覆盖吗？](index.html#ch25-10) · [lower_bound 指向 7，为什么仍没找到 4？](index.html#ch26-24) · [把迭代器交给算法前，先确认它能做什么？](index.html#ch26-02) |
| 类模板已经实例化，为什么编码器还链接失败 | 工程实践 | 两个源都编译成功，链接缺 Codec<int>::encode<long>(long) const。补上该成员模板特化的显式实例化，重编实现后运行输出 2 43。 | 1 分。[模板定义与实例化：声明可见不代表能生成实现](index.html#ch21-01) · [extern 声明和变量定义各负责什么？](index.html#ch07-06) |
| 就绪标志亮起时两项配置都已发布吗 | 并发 | 原例输出 80 3。把写 retry_limit 移到发布后，等待与发布不为这个写建立先行发生关系，危险变体只分析。 | 1 分。[发布与获取栅栏：隔着 relaxed 读写怎样同步？](index.html#ch36-09) · [atomic wait/notify：变化等待与安全发布](index.html#ch36-11) · [promise 就绪：怎样发布此前对普通对象的写入？](index.html#ch35-09) |
| 有效的零读数和生成器耗尽怎样区分 | 协程 | 输出 resume、0、resume、7、resume、end、end。有效零由外层 optional 的有值状态区分，最后一次询问完成不恢复句柄。 | 1 分。[co_yield：一次调用，逐个交出多个值](index.html#ch37-21) · [函数体跑完以后，帧还能留下吗？](index.html#ch37-04) · [默认构造：optional、expected、variant 都是空吗？](index.html#ch28-18) · [optional：有值的 0，为什么条件仍为真？](index.html#ch28-02) |
| 友元包里混入普通类型还能授予访问权限吗 | C++26 | 原例输出 7。替换后只含非类友元类型，类实例化可通过，但是 PortReader 不再有访问权限，读私有成员失败。 | 0 分。已有两个类的友元展开及权限不能继承，未说包内的非类类型会被忽略。[可变参数友元：两类操作怎样分别取得访问权限？](index.html#ch38-18) |
| 单遍读数流应放到查找算法的哪个位置 | 标准库 | find_first_of(readings, stop_codes) 输出 12。交换实参后，单遍 readings 不能满足第二范围的 forward_range。 | 0 分。课件讲单遍输入与一般查找，没有该双范围接口的类别要求。 |
| 计数改成只读后地址槽该用什么类型 | 语言基础 | 改成 const int 后原 void* 声明被拒绝。改用 const void*，两种来源均可登记。 | 1 分。[指针改地址，和通过指针写值有什么不同？](index.html#ch09-07) · [没有精确匹配时，重载还能选出来吗？](index.html#ch06-07) · [先推导 T，再判断指针实参能否转换](index.html#ch21-09) |

本轮替换 0 道题；原题与替换原因保留。

### 第 155 轮 · 5/10

| 题目 | 主考域 | 独立解答 | 冻结课件依据及缺口 |
|---|---|---|---|
| 用空花括号给只读重试次数做初始化 | 语言基础 | 合法，输出 0。空列表形成值初始化的临时 int，const 引用直接绑定并延长其寿命。 | 0 分。已讲空花括号初始化整数以及 const 引用直接绑定临时对象，未说明空列表可用于引用初始化并生成零值对象。 |
| 转交弱引用后旧面板还能锁住会话吗 | 对象与资源 | 复制时输出 true true，移动时输出 false true。强所有者一直有效，移动只是让旧弱句柄空掉。 | 0 分。已有弱引用复制与锁定规则，未讲 weak_ptr 移动构造后原句柄变空。[shared_ptr 的访问地址为空，为什么还保活对象？](index.html#ch17-14) |
| 转发一份只读稿件会走哪条提交入口 | 模板与泛型 | 输出 preview。forward 保留 const，普通 Draft&& 不可绑定到这个 const 右值。 | 1 分。[forward 保留实参类别，move 转成 xvalue](index.html#ch19-11) · [const 对象 move 后通常仍走复制](index.html#ch19-13) |
| 在待发清单中间补两张同号票据 | 标准库 | 输出 1、9、9、2、3，每项一行。 | 0 分。现有课件讲单元素插入位置和失效，未讲三参计数重载。 |
| 公开头声明了窗口查询，为什么目标文件仍然接不上 | 工程实践 | 编译出两个目标文件，链接缺少 routing::window()。移除头中 static 后重编并链接，运行输出 4。 | 0 分。已讲静态变量、匿名命名空间和内部链接实体，但未说明同一命名空间里的匹配函数定义可以继承已声明的内部链接。[extern 声明和变量定义各负责什么？](index.html#ch07-06) · [头文件里能定义一个共享的 inline 变量吗？](index.html#ch07-08) |
| 把设备锁换成递归锁后该用哪个条件变量 | 并发 | 原例输出 34。只换递归锁后 wait 无匹配重载，换 condition_variable_any 后输出仍为 34。 | 1 分。[条件变量：等待状态满足](index.html#ch34-04) |
| 读取报头时会顺便等待读取报文体吗 | 协程 | 只输出 header。该次 co_await 的值是 ReadBody，它被普通初始化保存，没有第二次等待。 | 1 分。[co_await 表达式怎么得到一个值？](index.html#ch37-12) · [await_transform：没有等待器成员的 Token 怎样被 co_await？](index.html#ch37-14) |
| 读数函数去掉 noexcept 后还能登记到原回调吗 | C++26 | 原版输出 42。目标去掉 noexcept 后，原不抛的 function_ref 初始化被拒绝。 | 1 分。[function_ref 构造：接受目标，不代表延长它的寿命](index.html#ch41-19) |
| 只排前两项后仪表盘会显示哪两个等待时长 | 标准库 | 输出 2 4。使用默认小于，前两项是最小的两项并已排成升序。 | 1 分。[只取最高 K 项，怎样避免对全量排序？](index.html#ch26-23) · [ranges::sort：能直接把整个容器交给算法吗？](index.html#ch27-01) |
| 同一个编号加上花括号会走哪条登记入口 | 语言基础 | note(7) 选择 single，note({7}) 选择 list。两个普通候选都可以处理单项列表时，列表初始化序列优先匹配 initializer_list。 | 0 分。已有容器的列表构造优先规则，没有普通函数重载的列表初始化序列排名。 |

本轮替换 0 道题；原题与替换原因保留。

### 第 156 轮 · 8/10

| 题目 | 主考域 | 独立解答 | 冻结课件依据及缺口 |
|---|---|---|---|
| 找到本组有效项后还能检查下一组吗 | 语言基础 | 原例输出 found 4、review 1、found 6、review 2、end scan。函数 return 版本只输出 found 4。 | 1 分。[break：只退出最内层目标](index.html#ch05-13) |
| 显式初始化标签后还会读默认配置吗 | 对象与资源 | 原例输出 open A、read default、close A、missing tag。显式初始化后输出 open A、open B、open C、close batch、close C、close B、close A。 | 1 分。[构造顺序：先基类，再按声明顺序构造成员](index.html#ch15-11) · [初始化形式与 most vexing parse：声明先按语法解释](index.html#ch16-05) · [默认与委托构造：让初始化规则集中一处](index.html#ch15-01) |
| 指针上的 const 会怎样参与模板推导 | 模板与泛型 | 输出 0 1。指针自身的顶层 const 不参与按值参数推导。所指 int 的 const 保留在 T 内。 | 1 分。[按值 auto：哪层 const 保留，数组和函数变成什么？](index.html#ch19-19) · [全特化、偏特化与函数重载：按不同机制定制](index.html#ch21-03) · [函数模板：同一操作用于不同类型](index.html#ch18-01) |
| 十六进制读入后报表会采用什么进制 | 标准库 | 输出 42。输入采用十六进制取得整数值，独立的报表流继续用默认十进制渲染。 | 1 分。[整数进制与数字分隔符](index.html#ch04-01) · [流格式状态：精度、fixed 与恢复](index.html#ch23-16) · [读一个字符：>> 与 get 会不会跳过空格？](index.html#ch22-10) |
| 报表程序接收两个参数时 argc 等于几 | 工程实践 | 传一个额外参数输出 2 并返回退出码 2。传两个参数输出 3 和 check live，退出码 0。 | 1 分。[main 的参数：启动时怎样拿到命令行实参？](index.html#ch01-06) · [分辨诊断阶段：编译、链接、运行与逻辑](index.html#ch32-12) |
| 改绑领取端后原发布者还能交付吗 | 并发 | 原程序输出 9，删去移动赋值后输出 7。两路均可调用 primary.set_value(7)。 | 0 分。已有 promise 的移动和交换、future 的消费和 share，未讲 future 移动赋值如何更换其状态。[promise、future 与 shared_future：交付和观察](index.html#ch35-08) |
| 从挂起任务的 promise 取回恢复句柄 | 协程 | 输出 poll 和 1。from_promise 得到指向相同帧的句柄，恢复不会改变现有所有者。 | 1 分。[函数体跑完以后，帧还能留下吗？](index.html#ch37-04) · [移动 Task：空句柄与帧的独占销毁契约](index.html#ch37-09) |
| 可写开关的空循环仍属于平凡无限循环吗 | C++26 | const 版本属于平凡无限循环。只改为普通 bool 后，条件不是常量表达式，该分类不适用。两版均只编译。 | 0 分。现有循环课讲结束条件和推进问题，没有 C++26 的这个前进保证条件。 |
| 改名时找不到旧键会得到什么节点 | 标准库 | extract 返回空节点句柄，跳过改名，输出 1。 | 1 分。[节点句柄改键：重新插入失败后，节点归谁？](index.html#ch25-13) |
| 重抛导入错误时诊断守卫何时清理 | 对象与资源 | 输出 record bad payload、close diagnostic、report bad payload。catch 内守卫先结束，外层接到重抛的同一异常。 | 1 分。[重抛异常：保留原来的动态类型](index.html#ch17-16) |

本轮替换 0 道题；原题与替换原因保留。

### 第 157 轮 · 8/10

| 题目 | 主考域 | 独立解答 | 冻结课件依据及缺口 |
|---|---|---|---|
| 计时先减半，再补四分之一小时 | 语言基础 | half 是 float 的 0.5，scheduled 是 double 的 0.75，scheduled_f 是 float 的 0.75。后缀改变第二次加法的类型。 | 0 分。冻结课件讲 float、double 字面量及整浮混算，未讲两个不同内建浮点类型的算术转换。[整数除法与浮点除法](index.html#ch04-10) · [auto 推导类型，不是动态类型](index.html#ch03-04) |
| 未调用发送回调时谁释放票据 | 对象与资源 | true 路径额外输出 send 7，两条路径都先看到 source empty true，并在 end block 与 after block 之间输出 close 7。 | 1 分。[lambda 保存的是原变量，还是当时的值？](index.html#ch06-10) · [形参表达所有权：借用对象，还是交付所有者？](index.html#ch17-19) · [协程 lambda 按值捕获：闭包销毁后，生成器还拥有数据吗？](index.html#ch37-28) · [shared_ptr：多个所有者共享生命周期](index.html#ch13-05) |
| 给写出编号的泛型函数加约束 | 模板与泛型 | 可用 std::output_iterator<Out,int>。题面所需检查也可写成 requires requires(Out out, int id) { *out++ = id; }。普通指针写入 7，插入迭代器追加 9，只读指针不进入候选。 | 1 分。[requires 表达式：检查可用操作](index.html#ch20-02) · [requires-clause 组合：限制候选并按顺序短路](index.html#ch21-16) · [copy：目标是空 vector，该把结果写到哪里？](index.html#ch26-04) · [先推导 T，再判断指针实参能否转换](index.html#ch21-09) |
| 状态字段里没有等号时会借用下一字段吗 | 标准库 | 原实现返回有值视图 7 和有值空视图。增加 eq >= end 后改为 nullopt 和有值空视图。 | 1 分。[string：查找、截取与替换](index.html#ch23-01) · [string_view：只读借用文本](index.html#ch22-02) · [有符号范围与无符号模运算](index.html#ch02-06) |
| 把共用计数定义留在头文件，程序能启动吗 | 工程实践 | 两个对象均能编译，普通头定义链接时重复 _active_count。加 inline 后成功运行并输出 9。 | 1 分。[多文件程序：从源文件编译到目标文件链接](index.html#ch32-01) · [调用 C 实现：普通 extern 为什么不能替代 extern "C"？](index.html#ch32-09) · [头文件里能定义一个共享的 inline 变量吗？](index.html#ch07-08) |
| 解锁后还能打印刚才的计数吗 | 并发 | 安全版输出 snapshot 7 和 current 8。改成引用后第一次读取在锁外，和写线程的普通写无同步。可继续用副本，或把借用读取移到解锁前。 | 1 分。[volatile 与 atomic：不同的访问语义](index.html#ch36-01) · [auto、auto&、const auto&：复制、借用与只读访问](index.html#ch19-02) · [条件变量：等待状态满足](index.html#ch34-04) · [thread 与 jthread：等待、析构与合作停止](index.html#ch35-01) |
| 临时任务交出的账单能留到下一句吗 | 协程 | 按值接收打印 total: 24。直接接收 const 引用会悬垂。先保存 Task，再借用其结果可用。 | 1 分。[co_return 42 怎样把完成结果交给调用者？](index.html#ch37-18) · [函数体跑完以后，帧还能留下吗？](index.html#ch37-04) · [直接绑定和传回引用：临时对象何时销毁？](index.html#ch09-14) · [auto、auto&、const auto&：复制、借用与只读访问](index.html#ch19-02) · [string_view：只读借用文本](index.html#ch22-02) |
| 只读的可选槽能改掉活动端口吗 | C++26 | 原例输出 81，改为 optional<const int&> 后赋值因只读引用被拒绝。 | 1 分。[optional<T&>：可空的引用借用](index.html#ch41-15) |
| 连续两批筛选写入后，共用缓冲区的尾端在哪 | 标准库 | 总范围从 buffer.begin 到 after_second，第二批范围从 after_first 到 after_second。原例两批合为 99、4、6、5，第二批为 5。无第二批命中时保留 99、4、6，后段为空。 | 0 分。已讲 ranges::copy_if 的 in/out，未讲 std::copy_if 的经典重载返回哪个迭代器。 |
| 行数写在形参里就能处理两行吗 | 语言基础 | 传入一行仍能编译，但第二次访问越界。用数组尚未退化处的 std::size 取行数，并把数量和行指针一起交给函数。 | 1 分。[数组形参写了方括号，会保留长度吗？](index.html#ch10-05) · [二维数组退化后，指针指向一个整数还是一行？](index.html#ch10-08) · [末尾之后的指针，为什么能减却不能读？](index.html#ch10-07) · [using std::size：标准后备与 ADL 怎样一起查长度？](index.html#ch21-11) |

本轮替换 0 道题；原题与替换原因保留。

### 第 158 轮 · 8/10

| 题目 | 主考域 | 独立解答 | 冻结课件依据及缺口 |
|---|---|---|---|
| 连续通过的最长一段有多少项 | 语言基础 | 输出 3 和 0。处理第三项后 current 归零，longest 保持为 2。 | 1 分。[范围 for：逐个访问元素](index.html#ch05-10) · [continue 与 while 的推进位置](index.html#ch05-14) · [声明变量：类型、名字和初值](index.html#ch03-01) |
| 通知开始后撤下订阅者，还会收到本轮通知吗 | 对象与资源 | 逐项 lock 的本轮只通知 A，先收集共享对象的模式会通知 A 和 B。 | 1 分。[shared_ptr 的访问地址为空，为什么还保活对象？](index.html#ch17-14) · [shared_ptr 别名构造：管理对象与访问对象不同](index.html#ch17-11) |
| 有现成编号和只有比较器时，怎样创建最小堆 | 模板与泛型 | ready 是 priority_queue<int, vector<int>, greater<int>>，两份队列的 top 都是 4。只给比较器不能推导出空队列的类型，应明确类型参数。 | 0 分。已有显式构造使用容器与比较器及一般 CTAD，但未讲 priority_queue 的推导指引如何取得元素和底层容器类型。[priority_queue：怎样让最小值先取出？](index.html#ch25-19) |
| 补录库存只更新已登记的站点 | 标准库 | 对每条补录先用 find，检查 end 后再改映射值。输出 east=5、west=8、unknown=1。 | 1 分。[map：按键组织有序数据](index.html#ch24-06) · [map：同一个键写入两次，旧值会被覆盖吗？](index.html#ch25-10) |
| 空报文判断怎样把非零字节数也清成了零 | 工程实践 | 普通构建生成程序并输出两行 bytes=0；严格构建在条件赋值停止。改为 == 后输出 empty 和 bytes=5。 | 0 分。已有条件赋值、括号规则与其他警告组选项，未讲这个编译阶段的诊断。[优先级决定分组，括号表达意图](index.html#ch04-11) · [显式转换：把转换意图写出来](index.html#ch03-03) |
| 两个读取者抢一次发布，在哪一步取得载荷 | 并发 | 安全版固定输出 -1 42。放松成功内存序后领取仍唯一，但观察到发布不再建立载荷的先行发生关系，危险分支只分析。 | 1 分。[compare_exchange：失败更新 expected 与循环](index.html#ch36-07) · [发布与获取栅栏：隔着 relaxed 读写怎样同步？](index.html#ch36-09) · [atomic_flag：test_and_set 返回旧状态还是成功状态？](index.html#ch36-06) |
| 沿生成器读一遍，怎样逐对输出相邻里程差 | 协程 | 输出 batch、3、5、0、single、empty、done。一次 begin 后连续推进，首值保存为基准。也可以用一次范围 for 和首项标志实现。 | 1 分。[co_yield：一次调用，逐个交出多个值](index.html#ch37-21) · [范围 for：逐个访问元素](index.html#ch05-10) · [auto、auto&、const auto&：复制、借用与只读访问](index.html#ch19-02) |
| 清零局部副本后，返回时的配额检查会怎样 | C++26 | 直接写回时输出 remaining=0。清副本时输出 local=0、remaining=4，stderr 记录一次 observe 的 post 违反，调用者继续执行。 | 1 分。[后置条件：返回结果需要满足什么](index.html#ch40-02) · [auto、auto&、const auto&：复制、借用与只读访问](index.html#ch19-02) · [违反处理器：observe 模式的报告](index.html#ch40-05) |
| 标签加载成功、暂不可用和格式错误分别怎样处理 | 标准库 | 用 expected<string,LoadError> 分别保存标签与错误。输出 send 7 main、reject 9、retry 8。 | 1 分。[expected：怎样分清除数为零与商超出范围？](index.html#ch28-08) · [and_then：前一步失败时，倍增函数真的没调用吗？](index.html#ch28-11) |
| 同一个余额传给两个形参，两次加法分别读到多少 | 语言基础 | 按值形参两次均读到 5，结果 15。const 引用与另一个形参访问同一余额，读量先为 5 后为 10，结果 20。 | 1 分。[auto、auto&、const auto&：复制、借用与只读访问](index.html#ch19-02) · [auto 推导类型，不是动态类型](index.html#ch03-04) |

本轮替换 0 道题；原题与替换原因保留。

第一批五轮的原题、原分数及当时缺口见 [首次完整复验](REACCEPTANCE.md)。本页记录后续修订，不追溯改写旧轮得分。
