# Rust 教程分批优化记录

## 当前15章重整

已完成943节、817主干／126补充的15章目录与教学内容重整，逐章取舍见 [RESTRUCTURING.md](RESTRUCTURING.md)。最终原例／实验、92测试、33份项目阶段实现、桌面／窄屏和真实导出结果见 [VERIFICATION.md](VERIFICATION.md)。下方保留旧版批次、数量、评分与当时未完成项，不作为当前目录或待办。

## 历史最后收尾（2026-12-19，823版）

用户在三套实际92／100、91／100、75／80结算后确认阶段通过，要求停止后续命题和扩大逐域重构。当前823节／732主干／91补充；建模74节为实际现态，不作为固定教学目标。原两套制条件、全部原题／盲答／快照与分数保留，不宣称未执行五阶段已自动通过，Skill不修改。

五项缺口补入library-006、resources-042/052、engineering-041、supplements-033：String末尾标量／空串、守卫与Result方法边界、零长切片安全前提、文件编码错误类别、State与逐字段Clone。独立审查发现State的outline旧概括，已同步准确范围并获追加confirm。没有新增API课。

独立AI试读发现基础英语诊断、标准通道先修及JSON根课跳步，定向补foundations-004、ownership-024、concurrency-021和supplements-025；四项具体修订获追加confirm，原预测和首次报告保留。AI试读不当真实人类效果，部分Web课机制密度与尚未继续整理的类别仍是限制，不因它们继续扩课。

修后同一版全823原例／实验、67测试、11项目正反实现、双屏九目标18项／项目8项／整体15项及823连续导航通过；ZIP导出精确运行说明通过。独立维护副本移动一课并重生成、三profile和动态服务回收通过；初始副本COVERAGE字节摘要越界如实保留，未改正式课源。最后又在library-047/058、supplements-026补引用整数算术、Option::cloned与JSON显示边界，三项独立确认、双屏6项及最后版全823／67测试通过。三套历史与当前发布源的独立复核已完成，四项旧评分异议单独保留，当前缺口关闭；最终交付范围与限制见[VERIFICATION.md](VERIFICATION.md)。

## 原验收条件调整（保留历史）

2026-12-18用户将本课程所有阶段套数从5改为2，暂不修改教程Skill。五阶段每套100/80/60/40/20题和总体比例严格大于0%/20%/40%/60%/80%保持；至少10套600题，末阶段两套40题需至少33分。第一套92/100和原快照、题面、盲答保持，计入第一阶段1/2套。未过只重试当前阶段2套；独立性、主干/分支深度和最终运行/项目/双屏/试读/维护/发布复验要求不变。旧批次记录中的5套是当时口径，不作为当前门槛。

## 第一批：所有权章节与打开性能（2026-12-18）

本批只审读所有权章节原有的 76 节。其他章节正文和源码不变，仅修复受影响的先修引用和轻量目录所需的既有元数据一致性。全课从 922 节调整为 890 节（799 主干、91 补充）。

### 取舍口径

- 主干：读者必须会判断值归谁、参数怎样传、引用权限及返回引用的来源。
- 关键分支：会影响常用代码编译、修改权限或资源有效期的失败路径。
- 专题细节：型变、常量提升、引用变量交换、任意下标数组等，不在入门所有权章节独立展开。
- 相同机制合并到现有课，保留最小原例、实验和出处；不以减少到某个固定数字为目标。

### 新目录

所有权章节 44 节，9 个类别各出现一次，课序按先修关系排列。

| 类别 | 节数 |
|---|---:|
| 移动与复制 | 3 |
| 参数与返回 | 2 |
| 作用域与释放 | 4 |
| 共享引用和可变引用 | 7 |
| 借用规则与结束 | 7 |
| 数组与切片 | 6 |
| String、str 与 UTF-8 | 7 |
| 字段与部分移动 | 1 |
| 生命周期 | 7 |

### 逐节处理清单

每项均已阅读原问题、规则、步骤、实验、测验、出处及源码；“删除独立课节”不表示跳过审读。目标链接用于旧书签导航，不表示删除专题的全部内容仍被保留。

| 原 ID | 原标题 | 处理 | 保留课节／旧链接去向 | 理由 |
|---|---|---|---|---|
| `ownership-001` | 把 String 移到新绑定 | 保留并修订 | [ownership-001](index.html#ownership-001) | 主干：区分移动、复制与独立克隆 |
| `ownership-002` | 移动后重新初始化原绑定 | 合并 | [ownership-001](index.html#ownership-001) | 重新初始化并回移动主例，不单独成节 |
| `ownership-003` | 整数按值赋值会复制 | 保留并修订 | [ownership-003](index.html#ownership-003) | 主干：区分移动、复制与独立克隆 |
| `ownership-004` | 元组的 Copy 取决于全部成员 | 合并 | [ownership-003](index.html#ownership-003) | 复合类型的 Copy 条件并回 Copy 规则 |
| `ownership-005` | 显式 clone 得到独立 String | 保留 | [ownership-005](index.html#ownership-005) | 主干：区分移动、复制与独立克隆 |
| `ownership-006` | 按值参数接走 String | 保留并修订 | [ownership-006](index.html#ownership-006) | 主干：按值参数和返回的所有权 |
| `ownership-007` | Copy 参数不取走调用者的值 | 合并 | [ownership-006](index.html#ownership-006) | Copy 参数与 String 按值参数在同一任务中对照 |
| `ownership-008` | 把接到的所有权返回给调用者 | 保留并修订 | [ownership-008](index.html#ownership-008) | 主干：按值参数和返回的所有权 |
| `ownership-009` | 在函数内部创建并返回 String | 合并 | [ownership-008](index.html#ownership-008) | 新建 String 返回与转交 String 返回使用同一规则 |
| `ownership-010` | 局部所有者随块作用域结束而释放 | 保留 | [ownership-010](index.html#ownership-010) | 主干及关键分支：释放时点与控制流移动 |
| `ownership-011` | 用块尾表达式把所有者移出作用域 | 合并 | [ownership-008](index.html#ownership-008) | 块尾表达式移动与函数返回合并说明 |
| `ownership-012` | 用 drop 提前释放 String | 保留 | [ownership-012](index.html#ownership-012) | 主干及关键分支：释放时点与控制流移动 |
| `ownership-013` | 分支可能移动也会影响后续使用 | 保留 | [ownership-013](index.html#ownership-013) | 主干及关键分支：释放时点与控制流移动 |
| `ownership-014` | 循环必须为下一轮保留可用所有者 | 保留并修订 | [ownership-014](index.html#ownership-014) | 主干及关键分支：释放时点与控制流移动 |
| `ownership-015` | 用共享引用让函数读取 String | 保留并修订 | [ownership-015](index.html#ownership-015) | 主干：引用权限、解引用及引用值的移动 |
| `ownership-016` | 解引用 Copy 值会得到副本 | 保留 | [ownership-016](index.html#ownership-016) | 主干：引用权限、解引用及引用值的移动 |
| `ownership-017` | 不能通过共享引用移出 String | 保留 | [ownership-017](index.html#ownership-017) | 主干：引用权限、解引用及引用值的移动 |
| `ownership-018` | 共享引用不能修改 String | 保留 | [ownership-018](index.html#ownership-018) | 主干：引用权限、解引用及引用值的移动 |
| `ownership-019` | 创建可变引用要求目标位置可变 | 保留 | [ownership-019](index.html#ownership-019) | 主干：引用权限、解引用及引用值的移动 |
| `ownership-020` | 绑定的 mut 与引用权限分开判断 | 保留并修订 | [ownership-020](index.html#ownership-020) | 主干：引用权限、解引用及引用值的移动 |
| `ownership-021` | 共享引用本身可以复制 | 合并 | [ownership-015](index.html#ownership-015) | 复制共享引用并回共享引用基础 |
| `ownership-022` | 可变引用赋值会移走引用值 | 保留并修订 | [ownership-022](index.html#ownership-022) | 主干：引用权限、解引用及引用值的移动 |
| `ownership-023` | 多个共享引用可以同时读取 | 保留并修订 | [ownership-023](index.html#ownership-023) | 主干及关键分支：冲突、最后使用、重借用与独立字段 |
| `ownership-024` | 共享引用仍在使用时不能创建可变引用 | 保留并修订 | [ownership-024](index.html#ownership-024) | 主干及关键分支：冲突、最后使用、重借用与独立字段 |
| `ownership-025` | 两个可变借用不能交叠使用 | 保留并修订 | [ownership-025](index.html#ownership-025) | 主干及关键分支：冲突、最后使用、重借用与独立字段 |
| `ownership-026` | 活跃的可变借用限制所有者直接访问 | 保留并修订 | [ownership-026](index.html#ownership-026) | 主干及关键分支：冲突、最后使用、重借用与独立字段 |
| `ownership-027` | 共享借用可在最后使用后结束 | 合并 | [ownership-024](index.html#ownership-024) | 最后使用结束与共享/可变冲突本是同一对照 |
| `ownership-028` | 可变借用可在最后使用后结束 | 合并 | [ownership-025](index.html#ownership-025) | 与两个可变借用顺序使用的原例和实验重复 |
| `ownership-029` | 用内层块明确结束借用范围 | 合并 | [ownership-026](index.html#ownership-026) | 内层块作为控制借用范围的方式简述，不另立课节 |
| `ownership-030` | 显式重借用暂时冻结父可变引用 | 保留并修订 | [ownership-030](index.html#ownership-030) | 主干及关键分支：冲突、最后使用、重借用与独立字段 |
| `ownership-031` | 函数重借用与方法的两阶段借用 | 保留并修订 | [ownership-031](index.html#ownership-031) | 主干及关键分支：冲突、最后使用、重借用与独立字段；移除两阶段借用、查找插入、元组临时值或冗余返回类型的展开 |
| `ownership-032` | 从可变引用重借出共享引用 | 合并 | [ownership-030](index.html#ownership-030) | 共享重借用与可变重借用并列解释 |
| `ownership-033` | 借用引用绑定会限制该绑定的重赋值 | 删除独立课节 | [ownership-020](index.html#ownership-020) | 引用的引用及绑定位置重赋值属于专题细节，删除 |
| `ownership-034` | 元组的不同字段可以分别可变借用 | 保留并修订 | [ownership-034](index.html#ownership-034) | 主干及关键分支：冲突、最后使用、重借用与独立字段 |
| `ownership-035` | 构造与移动非 Copy 数组 | 合并 | [ownership-036](index.html#ownership-036) | 数组移动/复制在一节对照，删除 const 重复操作数枝节 |
| `ownership-036` | Copy 数组由元素类型决定 | 保留并修订 | [ownership-036](index.html#ownership-036) | 主干及关键分支：元素所有权、视图、分离借用与类型 |
| `ownership-037` | 解构拥有的数组可以移出元素 | 合并 | [ownership-038](index.html#ownership-038) | 数组解构与索引移出限制在同一节对照 |
| `ownership-038` | 索引不能按值移出数组的 String 元素 | 保留并修订 | [ownership-038](index.html#ownership-038) | 主干及关键分支：元素所有权、视图、分离借用与类型 |
| `ownership-039` | 切片是半开区间的借用视图 | 保留并修订 | [ownership-039](index.html#ownership-039) | 主干及关键分支：元素所有权、视图、分离借用与类型 |
| `ownership-040` | 空切片允许端点等于容器长度 | 合并 | [ownership-039](index.html#ownership-039) | 空区间和省略端点并回切片基础 |
| `ownership-041` | 可变切片的修改作用于原数组 | 保留 | [ownership-041](index.html#ownership-041) | 主干及关键分支：元素所有权、视图、分离借用与类型 |
| `ownership-042` | 普通索引范围不能自动证明两片分离 | 合并 | [ownership-043](index.html#ownership-043) | 不能分别索引借两片与 split_at_mut 解决方案合并 |
| `ownership-043` | split_at_mut 返回可同时使用的两片 | 保留并修订 | [ownership-043](index.html#ownership-043) | 主干及关键分支：元素所有权、视图、分离借用与类型 |
| `ownership-044` | 从 String 取得 &str 共享引用 | 保留并修订 | [ownership-044](index.html#ownership-044) | 主干及关键分支：文本视图、编码边界与所有权 |
| `ownership-045` | 用 &str 参数接收两种字符串来源 | 保留并修订 | [ownership-045](index.html#ownership-045) | 主干及关键分支：文本视图、编码边界与所有权 |
| `ownership-046` | 字符串长度与字符数量是不同的量 | 保留 | [ownership-046](index.html#ownership-046) | 主干及关键分支：文本视图、编码边界与所有权 |
| `ownership-047` | 字符串切片端点必须落在 UTF-8 边界 | 保留并修订 | [ownership-047](index.html#ownership-047) | 主干及关键分支：文本视图、编码边界与所有权 |
| `ownership-048` | String 不支持单个整数索引 | 合并 | [ownership-047](index.html#ownership-047) | 整数索引限制并回 UTF-8 索引边界 |
| `ownership-049` | 保留字符串切片会延长源的共享借用 | 保留 | [ownership-049](index.html#ownership-049) | 主干及关键分支：文本视图、编码边界与所有权 |
| `ownership-050` | 把 str 转成独立拥有的 String | 保留并修订 | [ownership-050](index.html#ownership-050) | 主干及关键分支：文本视图、编码边界与所有权 |
| `ownership-051` | 字符串加法移动左侧而借读右侧 | 保留 | [ownership-051](index.html#ownership-051) | 主干及关键分支：文本视图、编码边界与所有权 |
| `ownership-052` | 移动一个字段后其余字段仍可用 | 保留并修订 | [ownership-052](index.html#ownership-052) | 关键分支：字段移动与整体可用性 |
| `ownership-053` | 读取 Copy 字段不会使元组部分移动 | 合并 | [ownership-052](index.html#ownership-052) | 字段类型的 Copy 判断并回部分移动 |
| `ownership-054` | 字段借用仍在使用时不能移走整个元组 | 合并 | [ownership-052](index.html#ownership-052) | 活跃字段借用限制整体移动并回部分移动 |
| `ownership-055` | 补回被移出的字段恢复完整值 | 合并 | [ownership-052](index.html#ownership-052) | 字段重新初始化作为部分移动的恢复方式，不另立课节 |
| `ownership-056` | 返回局部数据的引用会悬垂 | 保留并修订 | [ownership-056](index.html#ownership-056) | 主干及关键分支：返回来源、有效期与临时值排错 |
| `ownership-057` | 一个引用输入可省略输出生命周期 | 保留并修订 | [ownership-057](index.html#ownership-057) | 主干及关键分支：返回来源、有效期与临时值排错 |
| `ownership-058` | 多个引用输入不能随意省略返回关系 | 合并 | [ownership-059](index.html#ownership-059) | 多个引用输入的省略失败与显式关系合并 |
| `ownership-059` | 显式同一生命周期约束可返回任一输入 | 保留并修订 | [ownership-059](index.html#ownership-059) | 主干及关键分支：返回来源、有效期与临时值排错 |
| `ownership-060` | 分别命名生命周期可只约束选定输入 | 保留并修订 | [ownership-060](index.html#ownership-060) | 主干及关键分支：返回来源、有效期与临时值排错 |
| `ownership-061` | 标注生命周期不会延长所有者寿命 | 合并 | [ownership-059](index.html#ownership-059) | 标注不延长寿命并回显式生命周期的边界 |
| `ownership-062` | 字符串字面量可提供 'static 引用 | 保留并修订 | [ownership-062](index.html#ownership-062) | 主干及关键分支：返回来源、有效期与临时值排错 |
| `ownership-063` | 返回可变引用时，先查位置再借用 | 保留并修订 | [ownership-063](index.html#ownership-063) | 主干及关键分支：返回来源、有效期与临时值排错；移除两阶段借用、查找插入、元组临时值或冗余返回类型的展开 |
| `ownership-064` | 直接借用临时值可以延长其作用域 | 保留并修订 | [ownership-064](index.html#ownership-064) | 主干及关键分支：返回来源、有效期与临时值排错；移除两阶段借用、查找插入、元组临时值或冗余返回类型的展开 |
| `ownership-065` | 从可变引用转换为共享引用 | 合并 | [ownership-030](index.html#ownership-030) | 可变到共享重借用的写法并回重借用 |
| `ownership-066` | 目标类型决定引用强制转换的位置 | 保留并修订 | [ownership-066](index.html#ownership-066) | 主干及关键分支：元素所有权、视图、分离借用与类型；移除两阶段借用、查找插入、元组临时值或冗余返回类型的展开 |
| `ownership-067` | 可变引用在内部类型上是不变的 | 删除独立课节 | [ownership-062](index.html#ownership-062) | 引用的协变/不变专题从入门主线删除，保留 static 来源限制 |
| `ownership-068` | 字面量引用常量提升为 static，含析构或内部可变性不提升 | 删除独立课节 | [ownership-062](index.html#ownership-062) | 常量提升与 Cell/Drop 例外属于编译器专题，删除 |
| `ownership-069` | if 两个分支借用统一到较短寿命 | 删除独立课节 | [ownership-024](index.html#ownership-024) | 分支借用的合流细节由最后使用及生命周期主规则覆盖，删除 |
| `ownership-070` | 强制转换点与 trait 解析中的 &String 转 &str | 删除独立课节 | [ownership-045](index.html#ownership-045) | Into trait 解析不做 Deref 的专项组合移出入门所有权章节 |
| `ownership-071` | 通过 &mut 移出非 Copy 字段报 E0507 | 删除独立课节 | [ownership-017](index.html#ownership-017) | Box 字段移动与 mem::take 已属后续资源章节，删除此处跳步 |
| `ownership-072` | Rust 2024 闭包按字段精确捕获 | 删除独立课节 | [ownership-034](index.html#ownership-034) | 闭包字段捕获属于后续闭包内容，不在本章提前展开 |
| `ownership-073` | slice::get_disjoint_mut 同时借出多个下标 | 删除独立课节 | [ownership-043](index.html#ownership-043) | 任意下标数组及错误枚举是切片 API 细节，主线保留 split_at_mut |
| `ownership-074` | 可变引用重新赋值后指向新目标 | 合并 | [ownership-020](index.html#ownership-020) | 引用重赋值与绑定 mut 的区别在基础课说明 |
| `ownership-075` | mem::swap 收到引用参数时交换引用本身 | 删除独立课节 | [ownership-020](index.html#ownership-020) | 交换引用与交换目标的双重泛型推导属于叶子组合，删除 |
| `ownership-076` | if let 结束后借用立即结束，match 分支内借用持续到分支末尾 | 删除独立课节 | [ownership-025](index.html#ownership-025) | match 借用持续到分支末尾的通则错误；按最后使用判断，删除误导课节 |

### 技术修正

- `ownership-023` 的两个共享引用在第一处 println! 使用，不是源码的最后一行。
- 移除 `ownership-076` 把 match 分支借用必然延续到分支末尾的错误通则。合法对照与冲突对照已实编译，差异来自引用的后续使用。
- `ownership-031/063/064/066` 去掉两阶段借用、查找后插入、元组临时值和冗余返回转换展开，保留原来的主要规则。
- 补足保留课中的重新初始化、Copy 复合类型、索引与解构、空切片、部分移动等必要说明，片段单独补齐上下文验证。

### 打开性能

原页面每次读取全部源码，`/api/course` 返回约 3.28 MB。现在页面请求 `/api/course?summary=1`，只读取声明和十域大纲（约 0.53 MB），再请求一节源码。完整接口保留给既有验证器，不再是页面启动路径。

| 实测项 | 结果 |
|---|---|
| ownership-023 原版三次正文显示 | 2429.7 / 2830.4 / 1110.5 ms；中位数 2429.7 ms |
| ownership-023 修复后三次正文显示 | 71.4 / 62.0 / 76.5 ms；中位数 71.4 ms |
| foundations-002 新版三次正文显示 | 73.2 / 78.8 / 84.6 ms |
| foundations-002 自动检查 | 909.8–918.4 ms，包含 700 ms 编辑防抖 |
| foundations-002 点击运行 | Cargo 构建执行约 0.54–0.56 s |

测量使用本机 Chrome、新浏览器上下文、1440×1000。正文显示与自动检查／执行分别记录，以上是实测值，不是所有机器的耗时保证。当前脚本、页面和 API 使用 no-cache 重验证；服务代码更新必须重启，已有页面需要刷新。

### 验证范围

最终回归结果见 [VERIFICATION.md](VERIFICATION.md)。57 项单元/API/执行器测试通过；44 节所有权、24 节先修引用相关课节及 5 节元数据/入口课节的原例与实验通过；23 个并入正文的边界片段通过。890 节目录在 1440px 与 390px 连续切换通过，编辑器监听器保持不变；本批交互另核对编辑、实验、诊断、草稿、还原、导出、迟到响应、失败重试及 32 个旧链接。

本批不把局部实跑和目录验收写成全课独立教学验收通过。验证入口为 scripts/verify_course.py、scripts/browser_check.cjs、scripts/browser_ownership_check.cjs 和 tests/；正式维护不依赖临时验证副本。

### 旧链接与草稿

32 个旧 ID 通过 course.json 的 redirects 单步跳转到真实保留课节，页面提示去向。原 ID 的草稿仍留在本浏览器，不迁移到目标 ID，避免覆盖读者已有草稿。

### 下一批计划

下一会话只处理“起步、类型与表达式”（foundations，目前 100 节）：逐节审读，先归并重复类别，再按类型、初始化、基本表达式、常用数值边界判断合并与删除。特别核对位操作、单个数值方法和格式化细节是否应独立成节。先列取舍并检查外部先修引用，不直接套用本批 44 节的数量。

后续依次处理控制流、建模、trait、集合、资源、工程、并发和补充。局部批次按自身范围结束；完整优化目标按域分批接续，不能在局部通过时把全课目标标为完成。

## 第二批：起步、类型与表达式（局部完成）

本次用户要求完整优化，并按当前 Skill 核验全面性。先处理 foundations 原100节。开工时全课890节、账本0套；没有可沿用的五阶段成绩，不改写历史记录。范围为编程初学者需要的主干与关键分支，不为常用数值方法逐个独立成节。

已完成的局部修订：

| 课节 | 修订 | 实际验证 |
|---|---|---|
| foundations-016 | 保留浮点指数、后缀和方法接收者类型，去掉字节编码、数组map及次正规数构造 | 原例及E0689实验通过 |
| foundations-018 | bool入门不提前使用parse、for、match及Result | 原例及E0308实验通过 |
| foundations-019 | 保留Unicode标量、字形与类型大小，去掉char解析和循环 | 原例及多码点字符实验通过 |
| foundations-020 | 字符转义不提前构造Option | 原例及无效Unicode转义实验通过 |
| foundations-028 | 保留数组重复初始化，去掉未教块尾与复合赋值的计数副例 | 原例及长度不匹配实验通过 |
| foundations-017 | 浮点近似只展示同输入的舍入与比较，不混入乘加融合；提醒容差按任务确定 | 原例及数值变体通过 |
| foundations-035 | 保留取负与最小值边界文字，不提前使用checked_neg/Option | 原例及无符号取负实验通过 |
| foundations-039 | 保留算术分组及方法接收者括号，不混入完整优先级表与副作用块 | 原例及括号变体通过 |
| foundations-047 | 保留浮点转整数的截断、饱和和常用round，不展开中点偶数舍入专项 | 原例及负值饱和变体通过 |
| foundations-048/049 | 保留精度损失和范围边界，去掉u64排他上界、循环、位编码与最高指数段专项 | 两节原例及变体通过 |
| foundations-051 | 字符码点转换不提前使用for、From、Option与to_digit | 原例及u32到char错误实验通过 |
| foundations-064 | 保留最小宽度、浮点显示精度、零/空格填充，不提前调用format!/chars/迭代器 | 原例及宽度变体通过 |

公开资料研究已交付；固定范围、十域、每套题位和退出条件记入 [COVERAGE.md](COVERAGE.md)。原始研究报告明确未读课件、未实跑官方样例，也不产生覆盖成绩。13节修改后的实际浏览器验收在1440×1000和390×844各运行原例及实验，核对定位、预测折叠、切课/刷新草稿与还原，26项通过、无页面错误。当前100节原例/实验再次全部通过；890个目录叶子与API顺序一致。

开工的100节原例与实验全部通过，只证明执行，不证明教学顺序或范围合理。已删除完整结构检查中“至少500节”的任意门槛；声明计数、先修和定位仍检查，新增声明范围回归通过。退出说明统一为五阶段覆盖达标后进入交付复验，不在最后阶段通过时直接结束全课目标。

固定副本100节独立审读已交付。主会话核对后保留57节基础课、11个连续类别，并将foundations-033保留ID移到control的函数/条件之后；42节合并或删除，全课848节（757主干、91补充），control68节。没有按独立建议的37节裁剪；保留有独立学习价值的字面量、文本、数值转换与失败对照。

已纠正两条错误通则：`let _ = value`不移动已有命名值，不等价于drop；新临时值的语句末释放不能推广到已有所有者。元组字典序只在前字段相等时继续比较，到达NaN才会不可比较，含NaN不是无条件None。前者并入resources-024，后者并入traits-041，各有实际源码和运行证据。

合并后57节原例/实验、移域与引用/承接影响13节、13个补齐上下文的边界片段全部实跑通过。59项测试通过。真实浏览器在1440×1000和390×844各走全部57节及移域033的运行/实验/定位/草稿/刷新/还原，另核对42个旧链接与11个连续类别，共118项通过，无页面错误。旧草稿保留在原ID，不迁移到目标。全课结构与计数通过，正式目录已生成。848节全目录在双屏连续切换通过，编辑器保持6个监听器；原所有权交互、旧链接和真实ZIP导出后cargo运行再次通过。8770服务已重启，返回当前848节及正式前端，并保持缓存重验证。

本批独立检查首次指出004前移缺少输出捕获首用说明、033新类别切断条件分支。主会话补现有步骤、恢复同类别，定向实跑/双屏/回归后独立复核confirm，首次revise保留。基础批局部完成；当前全848节原例/实验实跑通过，但不是完整教学验收。

2026-12-18T11:37:31Z已冻结848节当前content，并固定运行器/页面/runtime输入。随后派第一套100题，作者只读公开契约/题位/工具资料，无课件上下文；题面和解析分开。尚未封存盲答或计分，账本0个已结算套；不提前派第二套。冻结版全848节原例/实验以及11个练习的起始失败、正确实现、核心规则错误变体实跑通过，当前content逐文件仍与快照一致。CLI和Tokio项目真实页面交互通过；这些验证不替代独立教学覆盖。后续以当前套缺口与分域取舍定向完善，五阶段达标后转交付复验。

### 并行接续：控制域预审

按用户要求适当并行，下一批控制域68节分成28节函数/表达式和40节分支/循环/模式，两位独立审查者只读固定副本；主会话已按实际目录顺序读取全部68节，整理118个外域直接依赖。原68节执行基线通过，但不作为教学深度通过。现已用小程序核对while条件逐步状态、非Copy引用模式诊断和常量模式判断；重复闭包问号课及提前使用后域机制仍待两组报告共同定案。主会话已结合两报告定向精简control-002实参数量/位置例，保留标量函数显示左到右求值，移除parse/Result/Vec/借用/闭包组合；control-009只用具名函数与fn指针，捕获闭包边界移入library-038；control-036保留const/普通调用，删除checksum切片/String组合。另补control-001调用返回说明，纠正control-057引用模式Copy限定、control-064接收者/返回维度、control-065常量路径及对象rules格式、control-066逐步状态。foundations-029与ownership-024两句试读衔接也已修订。18个修订/补课目标在双屏原例/实验/定位/还原通过，36项无页面错误。

第一套已结算92/100，缺口并入7节现有课：From<u32>到f64、slice/Vec首项、Option::copied、HashSet删除、Clippy全警告门禁、Cargo精确/兼容版本范围和Path文本视图，不新增课。旧分和出题前快照保持不变；7目标原例/实验及5个新规则片段通过。完整控制域类别与重复课合并方案尚未应用，后续仅影响新快照。

同时启动去答案固定课件的独立试读与完整副本维护预检，材料与命题者隔离。预检不是最终交付版验收，全部通过条件不变。

### 第二批逐节取舍

每项已按原显示顺序审读问题、规则、步骤、实验、测验、源码与输出，独立审读再核对。合并行保留所述关键规则；删除行的目标仅为旧链接最近概念入口，不表示该API仍教学。

| 原ID | 原标题 | 处理 | 保留课／旧链接去向 | 理由 |
|---|---|---|---|---|
| `foundations-001` | 从 main 输出第一行文字 | 保留 | [foundations-001](index.html#foundations-001) | 主干或改变常用写法的关键分支 |
| `foundations-002` | 用 Cargo 创建并运行最小项目 | 保留 | [foundations-002](index.html#foundations-002) | 主干或改变常用写法的关键分支 |
| `foundations-003` | 按位置和错误码读编译诊断 | 保留 | [foundations-003](index.html#foundations-003) | 主干或改变常用写法的关键分支 |
| `foundations-004` | let 绑定与类型推断 | 保留 | [foundations-004](index.html#foundations-004) | 主干或改变常用写法的关键分支 |
| `foundations-005` | 用类型标注明确数值类型 | 合并 | [foundations-004](index.html#foundations-004) | 类型标注与上下文推断属于同一任务 |
| `foundations-006` | 默认绑定不能再次赋值 | 保留 | [foundations-006](index.html#foundations-006) | 主干或改变常用写法的关键分支 |
| `foundations-007` | 声明以后先初始化再读取 | 保留 | [foundations-007](index.html#foundations-007) | 主干或改变常用写法的关键分支 |
| `foundations-008` | mut 允许更新但不改变类型 | 保留 | [foundations-008](index.html#foundations-008) | 主干或改变常用写法的关键分支 |
| `foundations-009` | shadowing 创建同名新绑定 | 保留 | [foundations-009](index.html#foundations-009) | 主干或改变常用写法的关键分支 |
| `foundations-010` | const 需要类型和常量初值 | 保留 | [foundations-010](index.html#foundations-010) | 主干或改变常用写法的关键分支 |
| `foundations-011` | 有符号与无符号整数全表 | 保留 | [foundations-011](index.html#foundations-011) | 主干或改变常用写法的关键分支 |
| `foundations-012` | usize 与 isize 跟随目标平台 | 保留 | [foundations-012](index.html#foundations-012) | 主干或改变常用写法的关键分支 |
| `foundations-013` | 整数的进制、分隔符与后缀 | 保留 | [foundations-013](index.html#foundations-013) | 主干或改变常用写法的关键分支 |
| `foundations-014` | MIN、MAX 与超出范围的字面量 | 保留 | [foundations-014](index.html#foundations-014) | 主干或改变常用写法的关键分支 |
| `foundations-015` | f32 与 f64 的类型和默认值 | 保留 | [foundations-015](index.html#foundations-015) | 主干或改变常用写法的关键分支 |
| `foundations-016` | 浮点字面量与方法接收者类型 | 保留 | [foundations-016](index.html#foundations-016) | 主干或改变常用写法的关键分支 |
| `foundations-017` | 浮点近似与相等比较 | 保留 | [foundations-017](index.html#foundations-017) | 主干或改变常用写法的关键分支 |
| `foundations-018` | bool 只取 true 与 false | 保留 | [foundations-018](index.html#foundations-018) | 主干或改变常用写法的关键分支 |
| `foundations-019` | char 表示一个 Unicode 标量值 | 保留 | [foundations-019](index.html#foundations-019) | 主干或改变常用写法的关键分支 |
| `foundations-020` | 字符转义仍只产生一个标量值 | 保留 | [foundations-020](index.html#foundations-020) | 主干或改变常用写法的关键分支 |
| `foundations-021` | 双引号文字是字符串字面量 | 保留 | [foundations-021](index.html#foundations-021) | 主干或改变常用写法的关键分支 |
| `foundations-022` | 普通字符串的转义与原始字符串 | 保留 | [foundations-022](index.html#foundations-022) | 主干或改变常用写法的关键分支 |
| `foundations-023` | 字节字面量的类型是 u8 | 保留 | [foundations-023](index.html#foundations-023) | 主干或改变常用写法的关键分支 |
| `foundations-024` | 元组按位置保存不同类型 | 保留 | [foundations-024](index.html#foundations-024) | 主干或改变常用写法的关键分支 |
| `foundations-025` | 单元素元组需要尾逗号 | 合并 | [foundations-024](index.html#foundations-024) | 单元素元组逗号是元组基础的短分支 |
| `foundations-026` | let 一次解构一个元组 | 保留 | [foundations-026](index.html#foundations-026) | 主干或改变常用写法的关键分支 |
| `foundations-027` | 数组的元素类型和长度都固定 | 保留 | [foundations-027](index.html#foundations-027) | 主干或改变常用写法的关键分支 |
| `foundations-028` | 用重复形式初始化数值数组 | 保留 | [foundations-028](index.html#foundations-028) | 主干或改变常用写法的关键分支 |
| `foundations-029` | 数组索引从零开始且使用 usize | 保留 | [foundations-029](index.html#foundations-029) | 主干或改变常用写法的关键分支 |
| `foundations-030` | 安全数组索引总要满足边界 | 保留 | [foundations-030](index.html#foundations-030) | 主干或改变常用写法的关键分支 |
| `foundations-031` | 字节字符串指向 u8 数组 | 保留 | [foundations-031](index.html#foundations-031) | 主干或改变常用写法的关键分支 |
| `foundations-066` | 按字节序读取两个字节的整数 | 合并至已有后域课 | [modeling-064](index.html#modeling-064) | 协议端序并入已有布局与协议对照 |
| `foundations-032` | 单元类型有唯一的值 () | 保留 | [foundations-032](index.html#foundations-032) | 主干或改变常用写法的关键分支 |
| `foundations-033` | 永不正常返回的函数使用 never 类型 | 移域保留 | [foundations-033](index.html#foundations-033) | 函数/条件之后解释不正常返回，不作为基础数值先修 |
| `foundations-034` | 加减乘不会自动混合数值类型 | 保留 | [foundations-034](index.html#foundations-034) | 主干或改变常用写法的关键分支 |
| `foundations-035` | 一元负号只用于有符号数值 | 保留 | [foundations-035](index.html#foundations-035) | 主干或改变常用写法的关键分支 |
| `foundations-036` | 整数除法向零截断 | 保留 | [foundations-036](index.html#foundations-036) | 主干或改变常用写法的关键分支 |
| `foundations-037` | 整数余数跟随被除数的符号 | 保留 | [foundations-037](index.html#foundations-037) | 主干或改变常用写法的关键分支 |
| `foundations-038` | 浮点除以零产生非有限结果 | 保留 | [foundations-038](index.html#foundations-038) | 主干或改变常用写法的关键分支 |
| `foundations-039` | 用括号明确运算分组 | 保留 | [foundations-039](index.html#foundations-039) | 主干或改变常用写法的关键分支 |
| `foundations-040` | 复合赋值更新已有数值 | 保留 | [foundations-040](index.html#foundations-040) | 主干或改变常用写法的关键分支 |
| `foundations-041` | 比较操作产生 bool 结果 | 保留 | [foundations-041](index.html#foundations-041) | 主干或改变常用写法的关键分支 |
| `foundations-042` | && 与 \|\| 决定是否执行右侧 | 保留 | [foundations-042](index.html#foundations-042) | 主干或改变常用写法的关键分支 |
| `foundations-043` | 布尔 ! 将真值取反 | 保留 | [foundations-043](index.html#foundations-043) | 主干或改变常用写法的关键分支 |
| `foundations-044` | 整数按位运算逐位处理 | 保留 | [foundations-044](index.html#foundations-044) | 主干或改变常用写法的关键分支 |
| `foundations-045` | 移位由左操作数决定结果类型 | 保留 | [foundations-045](index.html#foundations-045) | 主干或改变常用写法的关键分支 |
| `foundations-071` | 循环旋转把移出的位放回另一端 | 删除独立课节 | [foundations-045](index.html#foundations-045) | 循环位旋转属于位API专题 |
| `foundations-070` | 算术、移位与按位运算的优先级 | 合并 | [foundations-044](index.html#foundations-044) | 位掩码混写的常用分组在位操作旁简述 |
| `foundations-046` | 整数 as 按目标位宽转换 | 保留 | [foundations-046](index.html#foundations-046) | 主干或改变常用写法的关键分支 |
| `foundations-047` | 浮点转整数的截断、饱和与显式舍入 | 保留 | [foundations-047](index.html#foundations-047) | 主干或改变常用写法的关键分支 |
| `foundations-068` | 浮点取整方法分别向哪里舍入 | 合并 | [foundations-047](index.html#foundations-047) | 常用取整方向与浮点转整数一并对照 |
| `foundations-048` | 整数转浮点可能丢失精度 | 保留 | [foundations-048](index.html#foundations-048) | 主干或改变常用写法的关键分支 |
| `foundations-049` | 浮点变宽与变窄的精度 | 保留 | [foundations-049](index.html#foundations-049) | 主干或改变常用写法的关键分支 |
| `foundations-050` | bool 可以显式转成整数 | 保留 | [foundations-050](index.html#foundations-050) | 主干或改变常用写法的关键分支 |
| `foundations-051` | 字符数值转换使用 Unicode 码点 | 保留 | [foundations-051](index.html#foundations-051) | 主干或改变常用写法的关键分支 |
| `foundations-052` | 普通整数溢出受检查配置控制 | 保留 | [foundations-052](index.html#foundations-052) | 主干或改变常用写法的关键分支 |
| `foundations-053` | wrapping 运算明确要求回绕 | 保留 | [foundations-053](index.html#foundations-053) | 主干或改变常用写法的关键分支 |
| `foundations-054` | overflowing 同时给出结果和标志 | 合并 | [foundations-053](index.html#foundations-053) | overflowing与wrapping按同一加法输入对照 |
| `foundations-055` | saturating 把结果限制在边界 | 合并 | [foundations-053](index.html#foundations-053) | saturating与wrapping按同一加法输入对照 |
| `foundations-056` | 整数除数为零总会 panic | 保留 | [foundations-056](index.html#foundations-056) | 主干或改变常用写法的关键分支 |
| `foundations-057` | 最小有符号整数除以负一 | 合并 | [foundations-056](index.html#foundations-056) | MIN/-1与除零同属除法操作数有效性边界 |
| `foundations-065` | 有符号整数的最小值怎样取绝对值 | 删除独立课节 | [foundations-035](index.html#foundations-035) | 幅度API/解析混合不是基础取负的新主干 |
| `foundations-058` | 移位次数越界也是溢出条件 | 保留 | [foundations-058](index.html#foundations-058) | 主干或改变常用写法的关键分支 |
| `foundations-059` | NaN 不等于自身也无法排序 | 保留 | [foundations-059](index.html#foundations-059) | 主干或改变常用写法的关键分支 |
| `foundations-069` | f64 min 和 max 遇 NaN 返回另一项 | 删除独立课节 | [foundations-059](index.html#foundations-059) | min/max的NaN政策是接口专项，不作基础主线 |
| `foundations-067` | 用 next_up 找到下一个可表示的 f64 | 删除独立课节 | [foundations-017](index.html#foundations-017) | next_up/位模式/次正规数是浮点专题细节 |
| `foundations-072` | checked_pow 检查整数幂与零指数 | 删除独立课节 | [foundations-052](index.html#foundations-052) | 整数幂零指数为专项接口约定 |
| `foundations-073` | checked_add_signed 给无符号位置应用有符号偏移 | 删除独立课节 | [foundations-046](index.html#foundations-046) | 有符号偏移API不是基本转换独立主干 |
| `foundations-074` | overflowing_neg 同时返回反向结果与溢出标志 | 删除独立课节 | [foundations-035](index.html#foundations-035) | overflowing_neg与checked组合是接口专项 |
| `foundations-075` | is_multiple_of 对零除数有明确布尔约定 | 删除独立课节 | [foundations-056](index.html#foundations-056) | is_multiple_of零除数不是普通运算通则 |
| `foundations-077` | checked_ilog2 返回最高有效位编号 | 删除独立课节 | [foundations-013](index.html#foundations-013) | ilog有效位编号为位API专题 |
| `foundations-078` | EPSILON 只描述 1.0 附近的可表示间距 | 合并 | [foundations-017](index.html#foundations-017) | EPSILON非万能容差并入浮点近似说明 |
| `foundations-060` | {} 与 {:?} 使用不同表示 | 保留 | [foundations-060](index.html#foundations-060) | 主干或改变常用写法的关键分支 |
| `foundations-061` | 按位置或名字选择格式参数 | 保留 | [foundations-061](index.html#foundations-061) | 主干或改变常用写法的关键分支 |
| `foundations-062` | 输出花括号要成对转义 | 合并 | [foundations-061](index.html#foundations-061) | 格式花括号转义并入参数与格式语法 |
| `foundations-063` | 二进制、八进制与十六进制输出 | 保留 | [foundations-063](index.html#foundations-063) | 主干或改变常用写法的关键分支 |
| `foundations-064` | 宽度与精度只控制显示 | 保留 | [foundations-064](index.html#foundations-064) | 主干或改变常用写法的关键分支 |
| `foundations-076` | 负整数的十六进制显示使用对应宽度的补码 | 合并 | [foundations-063](index.html#foundations-063) | 有符号进制显示以短边界说明，不另成节 |
| `foundations-080` | 有符号整数与浮点 signum 的零语义 | 删除独立课节 | [foundations-059](index.html#foundations-059) | signum符号零为浮点接口专项 |
| `foundations-081` | 求不小于输入的最小二次幂 | 删除独立课节 | [foundations-052](index.html#foundations-052) | 二次幂档位计算非目标任务常用能力 |
| `foundations-082` | Wrapping 包装类型让加法在调试构建也回绕 | 删除独立课节 | [foundations-053](index.html#foundations-053) | 包装类型与回绕方法同一目的，不提前跳trait |
| `foundations-083` | 浮点负零和负 NaN 的符号位判断 | 删除独立课节 | [foundations-059](index.html#foundations-059) | NaN符号位与负零方法组合非主干 |
| `foundations-084` | f64::clamp 的 NaN 上下限与 NaN 读数 | 删除独立课节 | [foundations-059](index.html#foundations-059) | clamp/捕获panic/钩子是跨机制专题组合 |
| `foundations-085` | 有符号整数除零与 MIN / -1 的 panic 与替代方法 | 合并 | [foundations-056](index.html#foundations-056) | 普通除法边界并回056，checked分支待Option讲后使用 |
| `foundations-086` | static mut 的读写需要 unsafe | 删除独立课节 | [foundations-010](index.html#foundations-010) | 可变static/unsafe不是基础const的主线延伸 |
| `foundations-087` | 解构赋值先整体求值右侧再写入左侧 | 合并至已有后域课 | [control-053](index.html#control-053) | 已有赋值求值课承接，不搬Slot/Drop组合 |
| `foundations-088` | div_euclid 与 rem_euclid 保证非负余数 | 合并 | [foundations-037](index.html#foundations-037) | 非负余数可作为普通余数的短对照 |
| `foundations-089` | 元组、数组与切片逐项比较与浮点偏序 | 合并至已有后域课 | [traits-041](index.html#traits-041) | 字典序/NaN通则已纠正并入偏序课 |
| `foundations-090` | char::to_digit 的进制范围与字母映射 | 删除独立课节 | [foundations-051](index.html#foundations-051) | to_digit进制范围为字符API专题 |
| `foundations-091` | 下划线通配模式立即析构，下划线前缀绑定保留 | 合并至已有后域课 | [resources-024](index.html#resources-024) | 通配忽略/临时值/命名值已纠正并入资源释放 |
| `foundations-092` | abs_diff 返回无符号差值 | 删除独立课节 | [foundations-034](index.html#foundations-034) | abs_diff属于差值接口专项 |
| `foundations-093` | checked_next_multiple_of 与溢出返回 None | 删除独立课节 | [foundations-052](index.html#foundations-052) | next_multiple_of专项接口无需独立课 |
| `foundations-094` | 整数与浮点 midpoint 的取整方向 | 删除独立课节 | [foundations-036](index.html#foundations-036) | midpoint专项取整不影响普通除法主规则 |
| `foundations-095` | wrapping_add_signed 与 checked_add_signed | 删除独立课节 | [foundations-046](index.html#foundations-046) | 有符号偏移回绕/checked组合非基本转换 |
| `foundations-096` | char 范围遍历跳过代理码点并保留非字符标量 | 删除独立课节 | [foundations-020](index.html#foundations-020) | 代理码点迭代/Vec/闭包组合是叶子 |
| `foundations-097` | swap_bytes 反转字节序与补码负数往返 | 合并至已有后域课 | [modeling-064](index.html#modeling-064) | 编码解码往返并入已有协议课，不展开swap_bytes |
| `foundations-098` | 科学计数法的默认精度与指数写法 | 删除独立课节 | [foundations-064](index.html#foundations-064) | 科学记数最短尾数为格式API细节 |
| `foundations-099` | div_ceil 向上取整的整数除法 | 合并 | [foundations-036](index.html#foundations-036) | 分页所需上取整以常见除法分支对照 |
| `foundations-100` | from_str_radix 的符号、前缀与溢出分类 | 合并至已有后域课 | [library-125](index.html#library-125) | 解析范围和源码字面量区别并入已教Result后的文本课 |
| `foundations-101` | cast_signed 与 cast_unsigned 按位重解释 | 删除独立课节 | [foundations-046](index.html#foundations-046) | 同宽cast_*是已有as语义的专项入口 |

## 第三批：函数、控制流与作用域（合并后复核中）

原control68节由两独立审查者分组完整审读（28函数/表达式、40分支/循环/模式），主会话也按实际目录读取全部字段、源码与输出。以主干和关键分支取舍，保留43节、10连续类别；19节合并或删除，6节保留ID移域。全课829节（738主干、91补充），基础57/所有权44未再裁剪。

移域：control-064到建模方法；control-049/057/059到闭包/迭代；control-058/062到错误传播。各自真实先修在实际顺序提前出现；不再让基础函数依赖未教的Option/Result/Vec/借用。目录、源码路径、课ID与先修不依赖ID前缀推断。

关键规则并入已有课：尾调用与分号、break值与共同类型、while的continue重新检查、for来源只求值一次、包含范围的空/MAX边界、rest模式、局部fn全块可见、常量路径优先于绑定、static常量初值。ControlFlow推广、标签遮蔽与循环Drop组合不独立展开，不把删除目标当成保留全部专题API。

原第一套848节快照与92/100原分不改，所有修订进入下一套新快照。七课补缺与控制定向修订的独立复核提出两处小修：control-065已合入corrected control-043，不搬错误测验或错名；library-038补固定版闭包强制转换直达出处。最新源摘要在全量复验前记录并在后续核对，没有用旧runtime清单冒充最新绑定。

实际验证：43控制课、6移域课原例/实验通过；全829原例/实验通过，65项测试通过。双屏各访问43+6课，运行/实验/定位/草稿切课/刷新/还原，19旧链接与10类别，共100项通过，无页面错误。829节全目录双屏连续切换通过，编辑器保持6个监听器。独立控制合并复核仍在进行，不称完整退出或全课全面性通过。

### 第三批逐节取舍

| 原ID | 原标题 | 处理 | 保留课／旧链接去向 | 理由 |
|---|---|---|---|---|
| `control-001` | 用参数类型说明函数接收什么 | 保留 | [control-001](index.html#control-001) | 主干或独立关键失败分支，保留有意义最小对照 |
| `control-002` | 函数实参的数量、类型与求值顺序 | 保留 | [control-002](index.html#control-002) | 主干或独立关键失败分支，保留有意义最小对照 |
| `control-003` | 重新赋值整数形参只改变函数内的绑定 | 保留 | [control-003](index.html#control-003) | 主干或独立关键失败分支，保留有意义最小对照 |
| `control-004` | 用返回类型约束函数的正常出口 | 保留 | [control-004](index.html#control-004) | 主干或独立关键失败分支，保留有意义最小对照 |
| `control-005` | 区分内层块的结果和函数的尾表达式 | 保留 | [control-005](index.html#control-005) | 主干或独立关键失败分支，保留有意义最小对照 |
| `control-006` | 尾部调用加分号会丢弃被调用函数的结果 | 合并或删除独立课 | [control-005](index.html#control-005) | 重复尾调用分号规则并回块表达式 |
| `control-007` | 省略返回类型的函数返回单元值 | 保留 | [control-007](index.html#control-007) | 主干或独立关键失败分支，保留有意义最小对照 |
| `control-008` | 用 return 提前结束当前函数 | 保留 | [control-008](index.html#control-008) | 主干或独立关键失败分支，保留有意义最小对照 |
| `control-009` | 用函数指针参数接收具名函数 | 保留 | [control-009](index.html#control-009) | 主干或独立关键失败分支，保留有意义最小对照 |
| `control-049` | 闭包里的 return 只结束当前闭包调用 | 保留ID移域 | [control-049](index.html#control-049) | 闭包自己的return需函数与if/闭包基础 |
| `control-010` | if 的条件必须产生 bool | 保留 | [control-010](index.html#control-010) | 主干或独立关键失败分支，保留有意义最小对照 |
| `foundations-033` | 永不正常返回的函数使用 never 类型 | 保留 | [foundations-033](index.html#foundations-033) | 主干或独立关键失败分支，保留有意义最小对照 |
| `control-011` | else if 只执行第一个成立的分支 | 保留 | [control-011](index.html#control-011) | 主干或独立关键失败分支，保留有意义最小对照 |
| `control-012` | 把 if else 的结果交给变量或函数 | 保留 | [control-012](index.html#control-012) | 主干或独立关键失败分支，保留有意义最小对照 |
| `control-013` | if 的正常分支结果必须兼容 | 保留 | [control-013](index.html#control-013) | 主干或独立关键失败分支，保留有意义最小对照 |
| `control-014` | 没有 else 的 if 不能提供整数结果 | 保留 | [control-014](index.html#control-014) | 主干或独立关键失败分支，保留有意义最小对照 |
| `control-015` | 提前 return 的分支不需要提供 if 的正常结果 | 保留 | [control-015](index.html#control-015) | 主干或独立关键失败分支，保留有意义最小对照 |
| `control-016` | 用 break 结束 loop 的重复执行 | 保留 | [control-016](index.html#control-016) | 主干或独立关键失败分支，保留有意义最小对照 |
| `control-017` | 用 break value 取出 loop 的结果 | 保留 | [control-017](index.html#control-017) | 主干或独立关键失败分支，保留有意义最小对照 |
| `control-018` | 同一 loop 的多个 break 要给出兼容结果 | 合并或删除独立课 | [control-017](index.html#control-017) | 多个break兼容结果并回loop产值 |
| `control-019` | 未标标签的 break 只退出最内层循环 | 保留 | [control-019](index.html#control-019) | 主干或独立关键失败分支，保留有意义最小对照 |
| `control-020` | 用循环标签退出指定的外层 loop | 保留 | [control-020](index.html#control-020) | 主干或独立关键失败分支，保留有意义最小对照 |
| `control-021` | continue 跳过本轮剩余代码 | 保留 | [control-021](index.html#control-021) | 主干或独立关键失败分支，保留有意义最小对照 |
| `control-022` | 带标签的 continue 开始外层循环下一轮 | 合并或删除独立课 | [control-020](index.html#control-020) | 带标签continue并回两层跳转目标 |
| `control-023` | while 先检查条件，循环体可能一次也不执行 | 保留 | [control-023](index.html#control-023) | 主干或独立关键失败分支，保留有意义最小对照 |
| `control-024` | while 中 continue 会重新检查条件 | 合并或删除独立课 | [control-023](index.html#control-023) | continue重新检查while条件并回while |
| `control-025` | for 逐个取得数组元素，结束后自然退出 | 保留 | [control-025](index.html#control-025) | 主干或独立关键失败分支，保留有意义最小对照 |
| `control-026` | for 的 a..b 包含起点，不包含终点 | 保留 | [control-026](index.html#control-026) | 主干或独立关键失败分支，保留有意义最小对照 |
| `control-027` | for 的 a..=b 也包含终点 | 保留 | [control-027](index.html#control-027) | 主干或独立关键失败分支，保留有意义最小对照 |
| `control-028` | 起点大于终点的整数范围不会倒着遍历 | 合并或删除独立课 | [control-027](index.html#control-027) | 反向/等端点空范围并回范围规则 |
| `control-029` | for 的遍历来源只在进入循环时求值一次 | 合并或删除独立课 | [control-025](index.html#control-025) | 来源求值一次并回for主干 |
| `control-030` | break 退出循环或让带标签的块产值 | 合并或删除独立课 | [control-017](index.html#control-017) | for/while不带值break并回loop结果，标签块为短注 |
| `control-031` | 分支内的局部变量不能在 if 之后直接使用 | 保留 | [control-031](index.html#control-031) | 主干或独立关键失败分支，保留有意义最小对照 |
| `control-032` | for 循环变量的遮蔽只覆盖循环体 | 保留 | [control-032](index.html#control-032) | 主干或独立关键失败分支，保留有意义最小对照 |
| `control-033` | 循环体内的 let 会在每轮重新初始化 | 保留 | [control-033](index.html#control-033) | 主干或独立关键失败分支，保留有意义最小对照 |
| `control-034` | 函数内的 const 也不能依赖运行时参数 | 合并或删除独立课 | [foundations-010](index.html#foundations-010) | 函数局部常量不依赖运行时参数已有通则 |
| `control-035` | 嵌套 fn 不能读取外层函数的局部变量 | 保留 | [control-035](index.html#control-035) | 主干或独立关键失败分支，保留有意义最小对照 |
| `control-054` | 局部函数名从所在块的起点生效 | 合并或删除独立课 | [control-035](index.html#control-035) | 局部item全块可见并回函数作用域 |
| `control-036` | const fn 的常量调用与普通调用 | 保留 | [control-036](index.html#control-036) | 主干或独立关键失败分支，保留有意义最小对照 |
| `control-037` | 用固定数组模式绑定元素 | 保留 | [control-037](index.html#control-037) | 主干或独立关键失败分支，保留有意义最小对照 |
| `control-038` | 用剩余模式匹配连续位置 | 合并或删除独立课 | [control-037](index.html#control-037) | rest模式基础并回数组，引用切片后域已教 |
| `control-039` | 函数参数也可以用不可反驳的元组模式 | 保留 | [control-039](index.html#control-039) | 主干或独立关键失败分支，保留有意义最小对照 |
| `control-040` | match 按顺序选择第一个匹配的整数分支 | 保留 | [control-040](index.html#control-040) | 主干或独立关键失败分支，保留有意义最小对照 |
| `control-051` | match 只求值一次匹配对象，if-else 链逐条件求值 | 保留 | [control-051](index.html#control-051) | 主干或独立关键失败分支，保留有意义最小对照 |
| `control-041` | match 的各分支要形成兼容的结果类型 | 保留 | [control-041](index.html#control-041) | 主干或独立关键失败分支，保留有意义最小对照 |
| `control-052` | match 分支可混入 continue 和 break | 保留 | [control-052](index.html#control-052) | 主干或独立关键失败分支，保留有意义最小对照 |
| `control-042` | match 必须覆盖待匹配类型的全部可能值 | 保留 | [control-042](index.html#control-042) | 主干或独立关键失败分支，保留有意义最小对照 |
| `control-043` | match 中的普通名称会建立新绑定 | 保留 | [control-043](index.html#control-043) | 主干或独立关键失败分支，保留有意义最小对照 |
| `control-044` | 用 const 块要求表达式在编译期求值 | 保留 | [control-044](index.html#control-044) | 主干或独立关键失败分支，保留有意义最小对照 |
| `control-045` | 用整数范围模式匹配一段值 | 保留 | [control-045](index.html#control-045) | 主干或独立关键失败分支，保留有意义最小对照 |
| `control-046` | static 与 const 具有不同的存储身份 | 保留 | [control-046](index.html#control-046) | 主干或独立关键失败分支，保留有意义最小对照 |
| `control-047` | 静态初值必须可在编译期计算 | 合并或删除独立课 | [control-046](index.html#control-046) | 静态初值要求并回static主干 |
| `control-048` | 用原始标识符引用保留关键字名称 | 保留 | [control-048](index.html#control-048) | 主干或独立关键失败分支，保留有意义最小对照 |
| `control-053` | 赋值先求右侧值，再确定左侧位置 | 保留 | [control-053](index.html#control-053) | 主干或独立关键失败分支，保留有意义最小对照 |
| `supplements-001` | async fn 的调用与 Future 值 | 保留 | [supplements-001](index.html#supplements-001) | 主干或独立关键失败分支，保留有意义最小对照 |
| `control-055` | const fn 不能通过函数指针调用 | 合并或删除独立课 | [control-036](index.html#control-036) | const函数指针资格为叶子不另课 |
| `control-056` | ControlFlow 上的问号提前 Break | 合并或删除独立课 | [resources-011](index.html#resources-011) | ControlFlow推广为非必修识读，不先于Result |
| `control-057` | for 模式解出引用与 Copy 值 | 保留ID移域 | [control-057](index.html#control-057) | 引用/Copy遍历需先教借用 |
| `control-058` | 闭包里的 ? 只从闭包返回 | 保留ID移域 | [control-058](index.html#control-058) | Option闭包问号需先教传播和闭包 |
| `control-059` | while let 链在条件失败时消耗当前项 | 保留ID移域 | [control-059](index.html#control-059) | while let链消费迭代项需先教Option/Iterator |
| `control-060` | 闭包里的问号只从闭包返回 | 合并或删除独立课 | [control-058](index.html#control-058) | 完全重复闭包Option问号原例 |
| `control-061` | RangeInclusive<u8> 遍历到终点不会溢出 | 合并或删除独立课 | [control-027](index.html#control-027) | MAX端点正常终止并回范围关键分支 |
| `control-062` | 闭包里的问号与错误类型转换 | 保留ID移域 | [control-062](index.html#control-062) | Result闭包映射错误需先教错误转换和闭包 |
| `control-063` | continue 与 break 时本轮局部值的析构 | 合并或删除独立课 | [resources-022](index.html#resources-022) | 循环跳转Drop组合放已有资源作用域说明 |
| `control-064` | 值接收者返回 Self 串联配置步骤 | 保留ID移域 | [control-064](index.html#control-064) | 按值self方法链放建模/移动之后 |
| `control-065` | match 模式中的常量路径与局部绑定 | 合并或删除独立课 | [control-043](index.html#control-043) | 常量路径与局部绑定并回match名称规则 |
| `control-066` | while 条件块内的绑定不进入循环体 | 合并或删除独立课 | [control-023](index.html#control-023) | 条件块作用域/求值并回while，删Cell/Vec谜题 |
| `control-067` | 内层同名循环标签遮蔽外层标签 | 合并或删除独立课 | [control-020](index.html#control-020) | 同名标签遮蔽为叶子，保留常用标签跳转 |


## 第四批：建模第一组短语法合并（历史825版）

主会话与独立初审均按真实顺序读完原80节及源码。先就地修14目标和第二套九缺口后，第一组仅合并4节短语法：将字段简写纳入构造主例，单元结构体与类型别名纳入形态对照，Self纳入关联构造。不是按课数硬裁剪，不删已教规则；高级trait/Serde/配置应用等后置和连续类别方案仍未实施。

| 原ID | 去向 | 实际承接与边界 |
|---|---|---|
| modeling-003 | [modeling-001](index.html#modeling-001) | Player使用同名字段简写，规则明确field:field及名称不同需显式对应；缺字段实验保留。 |
| modeling-007 | [modeling-006](index.html#modeling-006) | 同页Ready单元结构体与()类型区别、普通_state参数和构造调用。 |
| modeling-059 | [modeling-006](index.html#modeling-006) | type Distance=Metres只给类型别名，构造器仍Metres；不创建新类型或复制值命名空间。 |
| modeling-012 | [modeling-011](index.html#modeling-011) | new返回Self并构造Self，read_x用self借读实例，大小写含义分开。 |

稳定ID不重编号，4旧入口单步跳转；旧草稿留原ID不迁入目标。11直接依赖的真实lesson/源码/输出均阅读后同步先修，其中原012与已有011去重，不创建自依赖。当前建模76、全825（734主干/91补充），97条单步redirect。

三个承接课先实跑通过再删除4原目录；原课件已保完整备份。随后3承接＋11影响课共14原例/实验通过；新增合并/规则/ID回归，全66测试通过，全课结构和CATALOG一致。双屏3承接课与四旧链接/草稿隔离共8项通过；独立四合并复核确认4取舍、3目标和11映射，随后825全量原例/实验通过。核查者一次检索误见公共验收状态行的范围偏差保留，不将其当评分复核。完整建模整理仍未结束，不称完整退出通过。第二阶段首套仍按已冻结829版独立命题，后续正式825不改原题快照或第一阶段92/91成绩。


### 建模第二组：借用模式（历史实施时点，后续确认见收尾记录）

将 [modeling-023](index.html#modeling-023) 与 [modeling-033](index.html#modeling-033) 合并到 [modeling-022](index.html#modeling-022)。同页按借用对象默认绑定、拥有位置显式ref/ref mut、Rust2024完整外层引用模式展开；保留原默认共享/可变类型检查，加入显式借用与完整拼写的小对照。并非声称ref总冗余：只有默认模式已借用的位置不能再直接添标记，拥有位置仍可显式借字段。

目标原例/实验通过；另外当前源仅去掉显式ref以及隐含借用模式冗余ref的两负例分别E0382/2024限制通过。两旧目录先备份再删除，当前建模74、全823（732主干/91补充），99单步redirect。没有其他有效课直接依赖两退休ID。该合并实施时双屏旧草稿／链接、独立定向复核及823全量尚待；随后双屏4项、67测试、独立两项confirm和823全量均通过，收尾修订后823全量再次通过。保留历史825／829证据，不混用版本。第二阶段首套按原829版结算75／80，用户随后接受阶段并要求停止命题。完整建模结构未继续重构，不因此声称全域已整理。
