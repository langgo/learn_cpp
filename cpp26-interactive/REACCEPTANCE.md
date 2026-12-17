# 2026-12-12 · C++26 完整课程复验（历史记录）

> 本文件记录 2026-12-12 第 1–5 轮的复验结果，结论为当时未通过。后续修订与最终验收见 [VERIFICATION.md](VERIFICATION.md)。

**当时结论：完整课程验收未通过。** 五轮覆盖分数依次为 **8/10、7/10、8/10、9/10、9/10**，连续满分为 **0/5**。全量示例执行达到预期，桌面遍历另复现了编辑器监听器诊断。

冻结范围为 `content/` 的 2,395 个文件，包括 41 章、526 节和 7 个阶段练习。冻结发生在东八区 16:10:17，课程内容 SHA-256 为 `0064ce1f29020b0aa7ea3ca208a8ad45ddd66976f528758cef7c818f6343b704`。五位出题 agent 从无会话继承的会话独立命题，逐轮均覆盖语言基础、对象与资源、模板与泛型、标准库、工程实践、并发、协程、C++26 八个主考领域。每题只有在答案所需规则均可由出题前的课件推出时计 1 分。换掉 7 道关键推理相同的重复题，保留所有有效失分题。

此前的第 51 至 55 轮按各轮专题出题。本轮按每轮覆盖八个领域的口径重新累计。

## 实跑与桌面检查

| 检查 | 本轮结果 |
|---|---|
| 网页默认的 Compiler Explorer GCC 16.1，C++26 | 全新执行 526 个原例。523 个教学输出匹配，3 个仅执行特性检测。 [执行回执](validation/execution.json) |
| 同一网页编译器的综合练习 | 44/44 组输入输出匹配。 [练习回执](validation/practice-execution.json) |
| 本机 Homebrew Clang 20.1.8，逐节最低标准 | 新执行 489 个示例，480 个教学输出匹配，9 个走兼容或检测路径。 [最低标准回执](validation/minimum-standards.json) |
| 生成物与自动测试 | 内容与生成物一致，先修及四条学习路线通过检查，91 项自动测试通过。 |
| 桌面 Chromium 的常规路径 | 前三节真实编译，动手定位、语法诊断、还原、答题重试及继续学习通过。 |
| 桌面 Chromium 的全课遍历 | 526 节、1,677 个步骤、4 条路线均可定位。两次在单页连续遍历时复现 `LanguageConfigurationService.onDidChange` 的 `potential listener LEAK detected`，复测结束时仍持有 526 个编辑器 model。 |
| 独立副本维护 | 从模板新增一节，以真实执行更新参考输出，远端复跑通过。将课节移到第 2 章并保留稳定 ID，重建后目录链接更新到第 10 节。 |

默认工具链的三条检测输出分别来自 `hive`、标准 sender/receiver 和 `constexpr map`。本轮全量运行的三个回执均无旧回执复用。

## 独立新手模拟试读

独立 agent 以无 C++ 基础的大一新生身份，从桌面 Chromium 的正式网页进入「基础起步」。先写预测，再实跑前三节原例、课内单点实验和各一题未直接给出结果的迁移题。另通过先修链接复核第 4 节的输出、退出码及标准错误。该项为独立模拟试读。

- 第 1 节能预测把换行移到字符串中间后的两行输出。读到第 7 步后执行「定位修改处」，光标定位第 5 行，同步提示仍显示第 3、6 行。试读者借助编辑器的查找替换完成改动。行末换行在输出区域不易辨认。
- 第 2 节能解释检查通过为何没有新的运行输出，并核对由乘法改成减法后的 `-1`。额外改成整数除法得到 `0`，取整方向需要 [整数除法课节](index.html#ch04-10) 的规则。
- 第 3 节能先预测报错位置，按诊断跳到第 6 行，使声明与使用都写成 `total` 后恢复输出 `3`。第一次见到 GCC 将 `std::count` 提作拼写建议时，需要回到自己的声明判断。
- 第 4 节核对了退出码变为 2 时程序仍能输出 `finished`。非零退出码显示为「运行失败」，与同屏的程序输出一起出现，试读者指出这个状态容易让新手误以为程序没启动。

## 覆盖缺口

| 题号 | 冻结课件还不足以回答的规则 | 相关课节 |
|---|---|---|
| 第 1 轮 Q04、第 4 轮 Q04 | 经典 `std::remove` 按值比较并稳定压缩，返回单个逻辑末尾迭代器。课件实讲了 `remove_if` 和返回尾段的 `ranges::remove`。 | [remove_if 与 erase](index.html#ch26-09) · [ranges::remove](index.html#ch27-07) |
| 第 1 轮 Q06 | `promise::set_value` 设置共享状态，与成功等待该结果的返回同步。在它之前对普通对象的写入可以据此发布。 | [promise、future 与 shared_future](index.html#ch35-07) |
| 第 2 轮 Q04 | 自定义比较器下 `upper_bound` 调用比较器的参数方向是 `comp(value, proj(element))`。升序示例不足以推出降序投影写法。 | [二分查询边界](index.html#ch26-15) · [投影查找](index.html#ch27-05) |
| 第 2 轮 Q08 | `std::as_const` 对此处具名左值返回同一对象的 const 左值引用。课件只讲了引用推导与转发。 | [转发调用包装器](index.html#ch19-20) |
| 第 2 轮 Q10 | `move_only_function` 签名的 cv 限定决定是否可通过 const 包装器调用。课件只有未限定签名。 | [可调用对象包装](index.html#ch31-10) |
| 第 3 轮 Q08 | `inplace_vector::try_push_back` 的结果及满容量不移动实参的保证。当前草案的返回类型为 `optional<reference>`，满时返回 `nullopt`。 | [inplace_vector](index.html#ch41-01) |
| 第 3 轮 Q09 | `optional::or_else` 只在无值时调用备用函数，并返回 optional。课件明确讲解的同名函数属于 `expected`。 | [optional](index.html#ch28-02) |
| 第 5 轮 Q08 | `std::ranges::contains` 返回 bool，能接受本题的临时 optional 范围。 | [optional 作为范围](index.html#ch41-03) |

使用 GCC 16.1 实测上述规则的合法对照。第 3 轮 Q08 的原稿用 `auto*` 接受 `try_push_back`，在同一工具链产生预期编译错误。出题者按现行接口修订题面，原稿保留，修订题仍按同一冻结课件计 0 分。 [C++ 工作草案](https://eel.is/c++draft/inplace.vector.modifiers) · [P3981R2](https://wg21.link/P3981R2)

Skill 校验器以 `--require-breadth --require-pass --release-source` 检查。题数、主题分布、逐规则引文和交付源摘要验证有效，命令以退出码 2 标记覆盖门槛未达到。以下逐题依据均来自冻结课件。分数衡量对这 50 题的解释覆盖。

## 逐题结果


### 第 1 轮 · 8/10

| 有效题 | 主考域 | 解答要点 | 判分和课节依据 |
|---|---|---|---|
| Q01 补货数量选定后再切换柜台 | 语言基础 | snapshot 为 int，current 为 int&。绑定时选择 front，后续切换布尔值不会改绑。输出 4 6 8。 | 1 分。 [ch19-06](index.html#ch19-06) · [ch19-04](index.html#ch19-04) · [ch19-07](index.html#ch19-07) · [ch09-07](index.html#ch09-07) |
| Q02 导出对象构造失败时的清理 | 对象与资源 | 原版依次 +file、+index、body、-index、-file、catch。去掉 throw 后为 +file、+index、body、-job、-index、-file。 | 1 分。 [ch15-11](index.html#ch15-11) · [ch16-13](index.html#ch16-13) · [ch16-14](index.html#ch16-14) |
| Q03 账户标签的兜底重载 | 模板与泛型 | Staff 选模板，字符串字面量也因转换序列更好选模板，函数体报错。给模板加 requires requires(const T& a) { { a.label() } -> std::convertible_to<std::string_view>; }，输出 staff guest。 | 1 分。 [ch21-07](index.html#ch21-07) · [ch21-12](index.html#ch21-12) · [ch21-19](index.html#ch21-19) · [ch21-11](index.html#ch21-11) |
| Q04 先移走缺货记录再缩短清单 | 标准库 | 输出 5 3 和 [4][7][2]。erase 前已确定三个前缀值，尾段有效，值未指定。 | 0 分。 课件具体演示 std::remove_if 和 std::ranges::remove。经典 std::remove 的接口、默认按值比较及返回类型仅有 remove 的泛称，没有可确认的讲解。 [ch26-09](index.html#ch26-09) |
| Q05 两个源文件共用一个计数器 | 工程实践 | inline 时一份函数局部静态，依次输出 1、2。static 时两份，各输出 1。两处普通外部链接函数定义违反 ODR，无受保证输出。 | 1 分。 [ch08-05](index.html#ch08-05) · [ch07-08](index.html#ch07-08) · [ch07-05](index.html#ch07-05) |
| Q06 拿到准备完成通知时能否读报表 | 并发 | 原来 set_value 之前的写入 happens-before get 返回后的读取，因此安全并输出 7。交换后丢失该边，可能数据竞争，随后的 join 无法保护更早的读取。 | 0 分。 sync-09 讲取值和共享状态，但没有说明 set_value 之前的其他普通写入能通过共享状态就绪同步发布给 get 返回之后的读取。 [ch36-03](index.html#ch36-03) · [ch35-01](index.html#ch35-01) |
| Q07 手动领取两张票后提前退出 | 协程 | ready、start、4、next、5、close。调用时初始暂停，begin 到第一个 yield，++ 到第二个 yield，析构会清理 session，不执行 finish。 | 1 分。 [ch37-12](index.html#ch37-12) · [ch37-08](index.html#ch37-08) |
| Q08 用包索引修改一条商品记录 | C++26 | 返回 double&。赋值后 stock=3，price=9.5。索引 2 越界，运行时变量 index 也不能作模板实参，两者均不良构。 | 1 分。 [ch38-01](index.html#ch38-01) · [ch19-04](index.html#ch19-04) · [ch09-07](index.html#ch09-07) |
| Q09 先保存清单还是只保存查找结果 | 标准库 | first 为 ranges::dangling，解引用不良构。second 为 vector<int>::const_iterator，输出 7。第一个临时容器在初始化语句结束销毁，第二个对象活到局部引用块结束。 | 1 分。 [ch09-14](index.html#ch09-14) · [ch27-11](index.html#ch27-11) · [ch24-08](index.html#ch24-08) |
| Q10 报表析构时线程是否已经结束 | 并发 | 先析构 worker 并等待线程退出，report 输出 6。交换声明后 report 析构读取缺少同步，可发生数据竞争。 | 1 分。 [ch13-07](index.html#ch13-07) · [ch34-01](index.html#ch34-01) · [ch35-01](index.html#ch35-01) · [ch36-03](index.html#ch36-03) |

### 第 2 轮 · 7/10

| 有效题 | 主考域 | 解答要点 | 判分和课节依据 |
|---|---|---|---|
| Q01 把变量换成计算结果后，赋值改了谁 | 语言基础 | 改动前 chosen 为 int&，结果 2、11、11。改动后它是绑定到临时量的 int&&，通过具名引用修改临时量，结果 2、8、11。 | 1 分。 [ch19-06](index.html#ch19-06) · [ch09-14](index.html#ch09-14) · [ch19-01](index.html#ch19-01) |
| Q02 被拒绝的任务会不会失去所有权 | 对象与资源 | 按值时进入函数已夺取所有权，拒绝后任务释放，调用方空。右值引用形参拒绝时未执行移动，调用方仍有任务。接受路径都转入队列。 | 1 分。 [ch17-13](index.html#ch17-13) · [ch19-09](index.html#ch19-09) |
| Q03 把 concept 展开后还能选出更具体的重载吗 | 模板与泛型 | 原选择 vector→2、Counter→1；展开后 vector 的约束不可比较而歧义，Counter 仍选可用的基础重载。 | 1 分。 [ch21-13](index.html#ch21-13) |
| Q04 按优先级降序时，两种查找各从哪里开始 | 标准库 | 降序按键投影，lower 取第一个不大于上限，依次 B、D、D。upper 取第一个严格小于，依次 D、D、末尾。 | 0 分。 只找到升序下首个严格大于目标的规则。课程没有明示自定义比较器的 upper_bound 参数顺序。 [ch27-05](index.html#ch27-05) · [ch26-16](index.html#ch26-16) |
| Q05R 把 PImpl 的析构定义移到头文件，客户端还能编译吗 | 工程实践 | 类外在完整 Impl 后定义析构可编译，原程序返回 0。移到头文件，在客户端销毁需要实例化默认删除路径时 Impl 不完整，编译失败。 | 1 分。 [ch32-02](index.html#ch32-02) |
| Q06 把发布标志的读取放宽，后面的 join 能补上同步吗 | 并发 | 读到 true 的 acquire 与 release 对接，原路径返回 7。relaxed 即使读到 true 也无法发布 answer，对它的读写数据竞争。后置 join 不能追溯同步。 | 1 分。 [ch36-07](index.html#ch36-07) · [ch35-01](index.html#ch35-01) · [ch36-03](index.html#ch36-03) |
| Q07 多推进一次迭代器，局部析构何时发生 | 协程 | 原来 value=7，snapshot=1，total=101。增加一次递增后，在正常结束时就清理 Mark，得到 7、111、111。 | 1 分。 [ch37-12](index.html#ch37-12) · [ch37-08](index.html#ch37-08) |
| Q08 用包索引取参数后怎样保留值类别 | C++26 | as_const 版本两次返回 const int&。转发包中选定的 T 后，左值调用返回 int&、右值调用返回 int&&。 | 0 分。 课程讲 const 引用及转发，但未解释 std::as_const 接口。不能靠函数名推测其返回类型。 [ch38-01](index.html#ch38-01) · [ch19-09](index.html#ch19-09) · [ch19-20](index.html#ch19-20) |
| Q09 用临时容器替代临时视图后，查找结果还能解引用吗 | 标准库 | span 是临时视图，底层 data 仍在，*found 得 5。vector 的临时范围返回 dangling，解引用不良构。 | 1 分。 [ch27-11](index.html#ch27-11) |
| Q10 把独占状态交给回调包装器 | 对象与资源 | function 无法持有含 unique_ptr 的不可复制闭包。换 move_only_function<int()> 后得到 5、6。const 引用能绑定包装器，不能通过它调用这个非 const 签名。 | 0 分。 deduce-12 只展示 int() 和空包装检查，未讲 move_only_function 的签名 cv 限定。 [ch31-10](index.html#ch31-10) |

`r02-q05r` 替换与 `r01-q05` 重复的原题。

### 第 3 轮 · 8/10

| 有效题 | 主考域 | 解答要点 | 判分和课节依据 |
|---|---|---|---|
| R01 闭包中的步长何时固定 | 语言基础 | 两行是 3 10、6 10。amount 借用原对象，step 在构造闭包时按值捕获了 2，mutable 允许把闭包副本增到 3，第二次沿用。 | 1 分。 [ch18-06](index.html#ch18-06) · [ch19-16](index.html#ch19-16) · [ch31-10](index.html#ch31-10) |
| Q02R 空指针还能持有对象吗 | 对象与资源 | 地址非空别名读 7，析构计数先为 0。空地址别名为 false 但保有唯一强所有权，打印 0 1 0。最后 reset 时销毁，计数 1。 | 1 分。 [ch17-09](index.html#ch17-09) |
| Q03 同一种容器为何选中两个重载 | 模板与泛型 | 可写对象走更强概念，const 对象只满足读取，输出 WR。改写概念后读写两要求的整体不复用原读原子，非 const 调用歧义。 | 1 分。 [ch19-02](index.html#ch19-02) · [ch21-10](index.html#ch21-10) · [ch21-13](index.html#ch21-13) |
| Q04 原容器增长后 span 看见什么 | 标准库 | reserve 提前预留，尾插不搬原数据。span 长度仍为 3，vector 成为 4，首行 3 4 7。通过 span 改底层值，第二行 11 10。 | 1 分。 [ch25-01](index.html#ch25-01) · [ch25-02](index.html#ch25-02) · [ch10-03](index.html#ch10-03) |
| R02 默认实参由哪个调用形式决定 | 工程实践 | 直接调用用头文件声明补默认值，指针依签名传两个值，输出 12 12。p(3) 不良构，函数指针类型没有默认实参。 | 1 分。 [ch09-11](index.html#ch09-11) |
| Q06 等待延迟任务时哪一行才执行函数 | 并发 | 定时等待状态 deferred，尚未执行。首次 wait 在当前线程执行一次。随后 wait 和 get 只观察结果，get 后失效。输出 0、1 0、1、1 1。 | 1 分。 [ch34-08](index.html#ch34-08) · [ch35-07](index.html#ch35-07) |
| Q07 一次 begin 和两次递增分别运行到哪 | 协程 | 输出 0、22 1、32 2、1 3。stamp 持有当时的 2，live 借用外部当前值。第一次产出后直接返回则 steps=1。 | 1 分。 [ch37-13](index.html#ch37-13) · [ch37-12](index.html#ch37-12) |
| Q08 固定容量用完时资源留在哪里 | C++26 | 原版第一次插入移动所有权，第二次 try 满容量不移动并返回 nullopt，输出 1 1 9 7 1。若换 push_back 则抛出 bad_alloc。 | 0 分。 课程讲固定容量基本示例，但未明示 try_push_back 的 optional<reference>、nullopt 与失败不移动保证。 [ch17-13](index.html#ch17-13) · [ch19-01](index.html#ch19-01) |
| Q09 回退函数运行了几次 | 标准库 | a=0，b=0，c=8，调用 fallback 两次，score 仍空。value_or 的实参先执行，or_else 只在空时调。 | 0 分。 只找到 expected 的 or_else。optional 的无值回调和结果语义未出现在冻结课件。 [ch28-02](index.html#ch28-02) |
| Q10R 比较交换失败后直接重试会保留谁 | 并发 | expected 初始 0。一次比较交换只有一条成功，失败方拿到胜者写入的值。保留失败后更新的 expected 再比较，另一个线程也可能覆盖成功。 | 1 分。 [ch36-06](index.html#ch36-06) |

`r03-r01` 替换与 `r02-q01` 重复的原题、`r03-q02r` 替换与 `r01-q02` 重复的原题、`r03-r02` 替换与 `r01-q05` 重复的原题、`r03-q10r` 替换与 `r01-q10` 重复的原题。

### 第 4 轮 · 9/10

| 有效题 | 主考域 | 解答要点 | 判分和课节依据 |
|---|---|---|---|
| Q01 负的调整量为什么跳过校验 | 语言基础 | 原版先把 -1 转成 unsigned 最大值，小于上限为假，右侧日志不执行，得到 0 0。cmp_less 按原值比较，走逗号右侧结果，得到 1 1。 | 1 分。 [ch04-09](index.html#ch04-09) · [ch05-02](index.html#ch05-02) · [ch06-11](index.html#ch06-11) |
| Q02 弱引用刚刚锁定，为什么还能失效 | 对象与资源 | 条件临时持有者在条件完整表达式结束销毁，进入块后两个 reset 使最后所有权释放。解引用新取得的空 shared_ptr 未定义。声明 pinned 时保持至 if 结束，输出 7、1。 | 1 分。 [ch17-09](index.html#ch17-09) · [ch09-14](index.html#ch09-14) · [ch17-07](index.html#ch17-07) · [ch05-07](index.html#ch05-07) |
| Q03 探测到了 size，为什么模板还报错 | 模板与泛型 | 原版 string 会实例化后面的 value.count() 而失败，Bag 只执行并推导 count 的 int。加 else 后按分支实例化，输出 3 2。 | 1 分。 [ch20-04](index.html#ch20-04) · [ch21-12](index.html#ch21-12) |
| Q04 删掉三个零后，为什么向量还剩五个元素 | 标准库 | erase(cut) 只删逻辑尾那一个元素，大小 5，已知前缀 4、5、6，余二值未指定。按区间擦除后大小 3，完整 4、5、6。 | 0 分。 经典 std::remove 的按值接口未明讲，与第一轮同缺口。本题额外考查 erase 的重载，题目本身有效。 [ch25-02](index.html#ch25-02) · [ch26-09](index.html#ch26-09) |
| Q05 同一个头文件里的计数器为何各数各的 | 工程实践 | static 变量逐翻译单元，结果 1 1。换成 C++17 inline 变量后可链接，同一对象连续递增得到 1 2。 | 1 分。 [ch07-08](index.html#ch07-08) · [ch07-06](index.html#ch07-06) · [ch08-05](index.html#ch08-05) |
| Q06 收到结果之后，线程对象还需要 join 吗 | 并发 | get 取得 42，但可 join 的 thread 在作用域末尾析构会 terminate。补 join 后解除关联并打印 42。 | 1 分。 [ch35-07](index.html#ch35-07) · [ch35-01](index.html#ch35-01) |
| Q07 已经执行到末尾的协程能再恢复一次吗 | 协程 | 首次恢复到协程体末，第二次恢复最终暂停的句柄违反前置条件。加 done 判断以后依次 A X B Y Z。 | 1 分。 [ch37-02](index.html#ch37-02) · [ch37-07](index.html#ch37-07) · [ch37-04](index.html#ch37-04) · [ch37-05](index.html#ch37-05) |
| Q08 结构化绑定包改到的是数组还是副本 | C++26 | auto 时操作隐藏的副本，两数组不变。auto& 时 a 的后两项变为 5、6，b 仍 7；b 的尾包为零项，逗号折叠合法。 | 1 分。 [ch38-02](index.html#ch38-02) · [ch31-04](index.html#ch31-04) · [ch18-08](index.html#ch18-08) |
| Q09 调用者写了 move，转发函数为何仍尝试拷贝 | 模板与泛型 | 原版 item 是具名左值，会尝试拷贝 unique_ptr，失败。forward 后才按右值移交，输出 0 9。若调用传 owner 左值，forward 保留左值又无法拷贝。 | 1 分。 [ch19-01](index.html#ch19-01) · [ch19-20](index.html#ch19-20) · [ch17-13](index.html#ch17-13) · [ch31-10](index.html#ch31-10) |
| Q10 已有配置时，备用加载器为什么仍然执行 | 标准库 | value_or 即使已有 0 仍执行 fallback，一共两次，结果 0 8 2。条件表达式只对空执行，结果 0 8 1。 | 1 分。 [ch28-02](index.html#ch28-02) |

### 第 5 轮 · 9/10

| 有效题 | 主考域 | 解答要点 | 判分和课节依据 |
|---|---|---|---|
| Q01 先选数值，还是先判断负数 | 语言基础 | chosen 是 unsigned int。use_gap 真时取最大值，两比较分别 false、true；假时取 3，两比较皆 false。需要缺失标记时用 optional<unsigned>。 | 1 分。 [ch19-06](index.html#ch19-06) · [ch04-09](index.html#ch04-09) · [ch28-01](index.html#ch28-01) |
| Q02 返回一个禁止复制和移动的局部资源 | 对象与资源 | C++17 A 直接构造，检查输出 1、0；B 不能靠可选 NRVO 绕过删除构造。C++14 A 也需有效复制或移动构造，失败。 | 1 分。 [ch16-12](index.html#ch16-12) |
| Q03R 由容器确定类型，还是让实参共同参与推导 | 模板与泛型 | 第一处同时推导 vector<string> 和字符串字面量冲突；第二处从 vector 固定 T 再转换为 string，第三处显式固定同样成功；第四处固定 T=int，转为 2。选非推导位置作为第二形参。 | 1 分。 [ch21-06](index.html#ch21-06) · [ch21-08](index.html#ch21-08) |
| Q04 键已存在时，插入接口会怎样处理候选对象 | 标准库 | 三种均未插入，旧值保持 7。try_emplace 传 std::move(p) 不消耗 p；emplace 可以先消耗；传 build() 总会先求值，built 为 1。想跳过构造要在未命中后才调用。 | 1 分。 [ch25-11](index.html#ch25-11) · [ch28-02](index.html#ch28-02) · [ch19-01](index.html#ch19-01) |
| Q05R 把实现类型藏在源文件时，析构函数在哪里定义 | 工程实践 | B 可用，A 在客户端实例化默认删除要求完整类型。声明析构抑制隐式移动，B 现有类型又不可复制；要显式声明移动操作，并在定义 State 后类外默认，移动赋值的旧资源须可清理。 | 1 分。 [ch32-02](index.html#ch32-02) · [ch16-10](index.html#ch16-10) · [ch17-05](index.html#ch17-05) |
| Q06 等待发布与等待线程完成 | 并发 | A 的 wait 以 acquire 观察到真，B 则靠读取之前的 join，同样保证 got=7。B 把 join 放到读取之后丢失同步，存在数据竞争。希望尽早读用 A。 | 1 分。 [ch36-09](index.html#ch36-09) · [ch36-07](index.html#ch36-07) · [ch36-04](index.html#ch36-04) · [ch35-01](index.html#ch35-01) |
| Q07 生成器初次恢复时读取哪个参数 | 协程 | 值形参复制 4，运行得到 8；引用形参读当时的 source=9，得到 18。by_ref(4) 的临时量已过完整表达式而销毁，稍后读取未定义。 | 1 分。 [ch37-13](index.html#ch37-13) · [ch37-12](index.html#ch37-12) · [ch09-14](index.html#ch09-14) |
| Q08 把 optional 用作范围时，查找能返回什么 | C++26 | C++26 A 得可写迭代器并改成 4；B 的类型 dangling，std::move(opt) 同样是右值非借用范围；C 为 true。C++23 optional 还不能作范围。 | 0 分。 冻结课件没有解释 std::ranges::contains。只讲其他搜索接口不足以回答 C。 [ch41-03](index.html#ch41-03) · [ch27-11](index.html#ch27-11) |
| Q09 共享所有权能否保护容器里的地址 | 对象与资源 | 扩容前用 alias 解引用或按索引都得 7；扩容后所有者仍在，两个 expired 都是 false，但旧元素地址失效。选择锁定 vector 后核对 size 并重新取索引。 | 1 分。 [ch17-09](index.html#ch17-09) · [ch25-02](index.html#ch25-02) · [ch25-01](index.html#ch25-01) |
| Q10 第二项解析失败时，配置还能否保持原样 | 工程实践 | 解析第二项失败时 A 留下 new、10，B 仍 old、10。全部成功都变成 new、20。B 的候选与提交分开；提交不得破坏强保证，例如应不抛异常。 | 1 分。 [ch17-10](index.html#ch17-10) |

`r05-q03r` 替换与 `r02-q03` 重复的原题、`r05-q05r` 替换与 `r01-q05` 重复的原题。
