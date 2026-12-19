# Rust 完整知识点大纲

正式制作清单943节：817节语言与标准库主干，126节Tokio/Web补充。实际验收范围见VERIFICATION.md。

## 01 程序起步、类型与表达式（57 节）

### 首次运行与诊断

- `foundations-001` [从 main 输出第一行文字](index.html#foundations-001)：可执行程序从main开始。把源码保存为main.rs，在macOS/Linux该目录的终端执行rustc --edition=2024 main.rs -o hello，再执行./hello；前一步编译生成另一份可执行文件，后一步才运行。main.rs是源文本，不是hello程序本身；修改源文本后须重新编译再运行。println!的文字出现在程序标准输出，不把编译器进度文字算作该输出。
- `foundations-print` [用显示与调试格式观察文字](index.html#foundations-print)：println! 的格式字符串使用双引号。{} 按普通显示格式输出后面提供的值，{:?} 按调试格式输出；文字的调试表示带外层引号。格式选择在编译时检查，不会修改被显示的值。
- `foundations-002` [用 Cargo 创建并运行最小项目](index.html#foundations-002)：Cargo.toml 描述包，src/main.rs 是默认可执行入口。edition="2024" 选择 Rust 2024 语法规则，不表示编译器版本。cargo check 不执行程序，cargo build 生成产物；原生 cargo run 构建并启动程序。网页的运行是构建后直接执行产物，不是原生 cargo run。
- `foundations-003` [按位置和错误码读编译诊断](index.html#foundations-003)：编译错误会阻止生成本次程序；诊断标出文件、行列和原因，有错误码时可用 rustc --explain 查询，warning 本身通常不阻止编译。
### 绑定与初始化

- `foundations-004` [let 绑定与类型推断](index.html#foundations-004)：let把初始值绑定到名字；未写类型时编译器根据初值及使用位置推断类型。let name: Type = value显式约束初值，无后缀整数可由上下文定型；已定型值不会因接收类型而隐式转换，绑定类型也不在运行时随值变化。
- `foundations-007` [声明以后先初始化再读取](index.html#foundations-007)：let 可以先声明、后完成一次初始化；编译器必须能确认每次读取前已初始化，未初始化的局部变量没有可读取的默认值。
- `foundations-008` [不可变绑定与 mut 的更新权限](index.html#foundations-008)：未使用 mut 的绑定在初始化后不能再次赋值，即使新旧数值相同；重复赋值是编译错误 E0384。let mut 允许更新同一个绑定，但不改变其类型。 let mut 允许对已初始化绑定再次赋值，但新值仍须满足该绑定已经确定的类型。
- `foundations-009` [shadowing 创建同名新绑定](index.html#foundations-009)：再次写 let 可用同一个名字建立新绑定；新绑定能有不同类型，初始化表达式仍可使用前一个同名绑定。
- `foundations-010` [const 需要类型和常量初值](index.html#foundations-010)：const 必须显式写出类型并提供能在编译时求值的初值，不能用运行时局部变量作为该初值；常量项始终不可变，名称不能出现在赋值左侧，不能用 mut 或运行时重新赋值。
### 整数与字面量

- `foundations-011` [按符号与位宽选择整数类型](index.html#foundations-011)：固定宽度整数为 i8/i16/i32/i64/i128 与 u8/u16/u32/u64/u128；i 系列能表示负值，u 系列的最小值为零。
- `foundations-012` [usize 与 isize 跟随目标平台](index.html#foundations-012)：usize 和 isize 的位宽与编译目标的指针位宽相同；不能把本机测到的位宽写成所有平台的保证。 expected.txt 中的 64 对应本任务的 aarch64-apple-darwin 目标；这个数是当前目标的执行结果，换编译目标后需按目标位宽更新参考输出。
- `foundations-013` [整数的进制、分隔符与后缀](index.html#foundations-013)：十进制以及 0b/0o/0x 前缀表示整数的不同进制，数字中的下划线只帮助阅读，整数类型后缀决定字面量的类型。
- `foundations-014` [MIN、MAX 与超出范围的字面量](index.html#foundations-014)：整数类型的 MIN/MAX 给出可表示边界；默认 rustc 会拒绝超出目标类型范围的整数字面量，该诊断不同于运行时算术溢出。
### 浮点类型与布尔值

- `foundations-015` [f32 与 f64 的类型和默认值](index.html#foundations-015)：f32 与 f64 分别使用 IEEE 754 binary32 与 binary64 表示；未受其他上下文约束的浮点数默认为 f64。
- `foundations-016` [浮点字面量与方法接收者类型](index.html#foundations-016)：浮点字面量可使用小数或十进制指数形式，f32 和 f64 后缀指定类型。特殊值通过类型的关联常量取得，例如 f64::NAN 和 f64::INFINITY。裸写 NaN 或 inf 会被解析为普通名字。 当数值上的同名方法无法确定接收者类型时，给变量写类型或给字面量写后缀。点号选择方法，括号执行调用；small.abs() 返回绝对值，类型仍与 small 相同。
- `foundations-018` [bool 只取 true 与 false](index.html#foundations-018)：bool 只有 true 与 false 两个值；整数或字符串不会自动变成布尔值。
### 字符、文本与字节

- `foundations-019` [char 表示一个 Unicode 标量值](index.html#foundations-019)：单引号字面量的 char 表示一个 Unicode 标量值，大小为四字节；一个显示出来的字形可能由多个标量值组成，不能都放进一个 char。
- `foundations-020` [字符转义仍只产生一个标量值](index.html#foundations-020)：字符字面量中的简单转义或 Unicode 转义表示一个标量值；Unicode 转义不能使用代理项或超出 U+10FFFF 的数值。
- `foundations-021` [双引号文字是字符串字面量](index.html#foundations-021)：双引号字符串字面量形成 UTF-8 文本的共享引用，类型写作 &str。一个 &str 可以包含多个标量值；单引号的 char 只能表示一个标量值。
- `foundations-022` [普通字符串的转义与原始字符串](index.html#foundations-022)：r 开头的原始字符串不处理反斜线转义；开始与结束使用同样数量的 #，可用增加 # 的方式包含引号。 普通字符串的单字符短转义是 \n、\r、\t、\0、\"、\'、\\。其中 \\ 表示一个反斜线，\n 表示换行，\" 表示双引号。其他字符可以用 Unicode 转义表示，如 \u{c} 表示换页符。编译器会拒绝无法识别的转义。
- `foundations-023` [字节字面量的类型是 u8](index.html#foundations-023)：b'A' 是 u8 字节字面量而不是 char；直接内容受 ASCII 限制，8 位转义可表示 0 到 255 的任意字节。
### 复合值

- `foundations-024` [元组按位置保存不同类型](index.html#foundations-024)：元组把固定数量的值按位置组合，每个位置可有不同类型；用 .0、.1 等固定字段编号访问对应元素。单元素元组的值和类型都要写尾逗号，例如(9,)和(u8,)；(9)只是整数表达式的分组，不会建立元组。
- `foundations-027` [数组的元素类型和长度都固定](index.html#foundations-027)：数组类型 [T; N] 同时包含元素类型与固定长度；所有元素必须同型，长度不同也属于不同的数组类型。
- `foundations-028` [用重复形式初始化数值数组](index.html#foundations-028)：[value; N] 是数组的重复形式，N 是编译期确定的长度。本节用 u8 作初值，先求值一次，再复制结果填满多个元素。逗号分隔的列表从左到右分别计算每个元素。
- `foundations-029` [数组索引从零开始且使用 usize](index.html#foundations-029)：数组用 [index] 访问元素，首个索引为零；索引表达式要求 usize，不能用已确定为其他整数类型的变量直接索引。
- `foundations-030` [安全数组索引总要满足边界](index.html#foundations-030)：安全索引要求 index 小于数组长度；超界访问会 panic，不能读取相邻内存，编译器还能提前诊断部分必然越界的表达式。
- `foundations-031` [字节字符串指向 u8 数组](index.html#foundations-031)：b"..." 字节字符串产生对 [u8; N] 的共享引用，类型是 &[u8; N]，N 为实际字节数。源码中直接写出的字符必须是 ASCII；八位转义可以表示不构成合法 UTF-8 的字节。
- `foundations-032` [单元类型有唯一的值 ()](index.html#foundations-032)：空元组类型 () 也叫单元类型，只有单元值 ()。这个值表示没有需要携带的结果，但它仍是已经初始化的实际值。
- `foundations-060` [{} 与 {:?} 使用不同表示](index.html#foundations-060)：{} 请求面向使用者的显示，{:?} 请求调试表示；整数两者都支持，元组和数组通常用 {:?}，不支持的格式会在编译时被拒绝。
### 算术、比较与逻辑

- `foundations-034` [加减乘不会自动混合数值类型](index.html#foundations-034)：内建 +、-、* 的两个数值操作数须为同一类型，结果仍为该类型；不同整数宽度或整数与浮点数不能直接混算。
- `foundations-035` [一元负号只用于有符号数值](index.html#foundations-035)：一元 - 对有符号整数或浮点数取负，不能直接用于无符号整数；负整数的书写是对正数字面量应用一元操作符。
- `foundations-036` [整数除法向零截断](index.html#foundations-036)：整数/的结果向零截断，正负数都不按四舍五入或向下取整计算。无符号分页计算需要向上取整时可用div_ceil，例如10u32.div_ceil(4)为3；它仍返回整数，零除数仍会panic，不用先转浮点求商。
- `foundations-037` [整数余数跟随被除数的符号](index.html#foundations-037)：整数%基于向零截断的商计算余数；非零余数的符号与被除数相同，不一定非负。需要非负整数余数时可用rem_euclid；例如(-7i32).rem_euclid(3)得到2，对应商由div_euclid给出。除零和MIN/-1的失败条件仍需检查。
- `foundations-039` [用括号明确运算分组](index.html#foundations-039)：乘、除、余数的优先级高于加减；同级算术按左结合分组，括号可以明确另一种分组。分组规则不等同于带副作用的操作数求值顺序。 方法调用的优先级高于一元负号。-2_i32.pow(2) 先对正数求平方，再对结果取负。要让负数成为方法接收者，把负号和 2_i32 括起来。
- `foundations-040` [复合赋值更新已有数值](index.html#foundations-040)：+=、-= 等复合赋值把运算结果写回可变数值绑定；左侧必须是可赋值的位置，整个赋值表达式的结果是单元值 ()。
- `foundations-041` [比较操作产生 bool 结果](index.html#foundations-041)：==、!=、<、<=、>、>= 对可比较的数值产生 bool；数学式 a < b < c 不能直接连写，必须分别比较后组合。
- `foundations-042` [&& 与 || 决定是否执行右侧](index.html#foundations-042)：&& 与 || 要求 bool 操作数，左侧已决定结果时跳过右侧；短路会影响右侧的副作用或错误是否实际发生。
- `foundations-043` [布尔 ! 将真值取反](index.html#foundations-043)：! 应用于 bool 时把 true 与 false 互换，结果仍是 bool。! 是一元操作符，优先级高于 && 和 ||。
### 浮点计算与特殊值

- `foundations-017` [浮点近似与相等比较](index.html#foundations-017)：多数十进制小数不能被二进制浮点精确表示；存储和计算会舍入，不能要求近似小数计算总得到十进制的精确结果。浮点近似比较应使用任务指定的容差，不用格式显示的小数位数推断相等；f64::EPSILON只描述1.0附近的相邻间距，不是任意量级的通用绝对误差上限。
- `foundations-038` [浮点除以零产生非有限结果](index.html#foundations-038)：浮点除法遵循浮点规则，非零数除以零可得到无穷，零除以零得到 NaN；可用 is_infinite/is_nan 检查，不沿用整数除零的 panic 规则。
- `foundations-059` [NaN 不等于自身也无法排序](index.html#foundations-059)：NaN 与任意浮点值的 ==、<、<=、>、>= 比较都为 false，!= 为 true；检查 NaN 应用 is_nan，不能与 NAN 常量直接比较。
- `foundations-float-remainder` [浮点余数与 NaN](index.html#foundations-float-remainder)：浮点 % 与整数 % 不使用相同的零除数失败方式。有限浮点数对零取余得到 NaN；非零除数的余数不保证非负，使用 is_nan 检查 NaN。自定义类型的运算规则由其实现决定，在 trait 章节另讲。
### 位运算

- `foundations-044` [整数按位运算逐位处理](index.html#foundations-044)：整数&、|、^、!分别逐位求与、或、异或、取反，结果保留整数类型；&和|用于bool时求值两侧，不能当作短路操作符。混写时加法强于移位，按位&强于^、^强于|，按位操作强于比较；常用掩码判断写成(value & mask) == mask明确意图。 bool 同样支持 &、|、^：分别表示两者都真、至少一个真、真假不同。三者都按普通二元规则求值两侧；^ 不属于短路操作符。
- `foundations-045` [移位由左操作数决定结果类型](index.html#foundations-045)：<< 与 >> 移动整数位，结果类型由左操作数决定；有符号数右移补符号位，无符号数右移补零。
### 数值转换

- `foundations-046` [整数 as 按目标位宽转换](index.html#foundations-046)：整数 as 转换按目标位宽处理位模式：变窄截断高位，变宽按源类型零扩展或符号扩展，同宽转换保留位模式。as 会直接产生按这些规则转换后的值，不报告运行时范围错误。
- `foundations-047` [浮点转整数的截断、饱和与显式舍入](index.html#foundations-047)：浮点数 as 整数先向零截断；超出目标整数范围时饱和到边界，NaN 转为零，而不是 panic 或整数式回绕。 round选择最近的整数值，中点取离零更远的一项；trunc向零、floor向负无穷、ceil向正无穷取整，返回值仍是浮点类型。需要整数类型时再显式转换，不能把显示的小数精度当作数值取整。
- `foundations-048` [整数转浮点可能丢失精度](index.html#foundations-048)：整数 as 浮点数取可表示的最近值，必要时舍入；整数原值可能无法精确保留，超出浮点范围时得到同号无穷。范围足够大不等于精度足以保留每个整数。
- `foundations-049` [浮点变宽与变窄的精度](index.html#foundations-049)：f32 as f64 可精确保留原浮点值；f64 as f32 可能舍入，有限值过大时变为同号无穷。
- `foundations-050` [bool 可以显式转成整数](index.html#foundations-050)：bool as 整数把 false 转为零、true 转为一；整数 as bool 不属于合法的 as 转换。
- `foundations-051` [字符数值转换使用 Unicode 码点](index.html#foundations-051)：char as 整数先取 Unicode 码点，再按需要做整数转换；u8 as char 得到对应码点的字符，但一般整数不能直接 as char。字符的码点不是数字字符所表示的数值，也不是UTF-8编码的首字节。
### 整数运算边界

- `foundations-052` [普通整数溢出受检查配置控制](index.html#foundations-052)：运行时整数 +、-、* 溢出在启用 overflow-checks 时 panic；Cargo 开发与 release 的默认检查配置不同，不能将默认构建行为写成无条件的语言保证。 要在更宽的类型里计算，先把操作数转成该类型。乘法完成后再转换结果，已经来不及改变中间结果的位宽。有符号整数MIN没有同宽的正数对应；对已存入变量的MIN取负可能溢出，合法的最小负数字面量写法另行判断。
- `foundations-053` [选择回绕、饱和或溢出标志](index.html#foundations-053)：wrapping_add 等方法把整数结果按位宽回绕，正常调用不因加法越界而 panic；该语义不随普通溢出检查配置改变。 saturating_add 将超界结果限制在MAX，未超界时保留实际结果；saturating_sub 低于下界时限制在MIN。overflowing_add 返回(回绕结果, 是否溢出)元组，标志不表示结果非零，也不表示调用失败。三者不会因普通加法溢出检查配置改变语义。
- `foundations-056` [整数除数为零总会 panic](index.html#foundations-056)：整数 / 和 % 的除数为零时都会panic；有符号整数MIN / -1与MIN % -1也会因商不可表示而panic，余数的数学结果为0不能放行。关闭普通overflow-checks仍检查这两种特殊失败条件。MIN / 1则正常得到MIN。
- `foundations-058` [移位次数越界也是溢出条件](index.html#foundations-058)：普通移位次数为负或达到左操作数位宽时属于溢出检查范围；wrapping_shl 明确将次数按位宽取模，且不因次数越界触发这项检查。不能把 wrapping_shl 的方法契约套到普通移位上，普通移位需按当前检查配置判断。 本例使用 rustc 默认的开发检查配置，这个配置会检查普通算术运算的溢出。wrapping_shl 的取模语义不依赖溢出检查是否开启。
### 格式输出

- `foundations-061` [按位置或名字选择格式参数](index.html#foundations-061)：格式占位符可用自动顺序、显式位置或名字选择参数，也可捕获当前绑定；格式字符串须为字面量，参数对应关系在编译时检查。{{与}}输出字面花括号，不能用反斜线转义代替；原始字符串也仍解析格式占位符。
- `foundations-063` [二进制、八进制与十六进制输出](index.html#foundations-063)：{:b}、{:o}、{:x}/{:X}选择整数输出进制，#可添加进制前缀；显示进制不改变数值或类型。负整数的十六进制格式显示对应位宽的补码，不带负号，例如-1i8为ff、-1i16为ffff；普通十进制仍显示-1。
- `foundations-064` [宽度与精度只控制显示](index.html#foundations-064)：格式宽度指定最小显示宽度而不截断较长数值；数值零填充不改变保存的值。 普通浮点 .N 精度指定小数位数并舍入输出文本，不写回原值；整数补零使用宽度和 0 标志。

## 02 函数、控制流与作用域（32 节）

### 函数与表达式

- `control-001` [用参数类型说明函数接收什么](index.html#control-001)：普通函数的每个参数都要在签名中声明类型，不能依靠某一次调用来推断参数类型。
- `control-004` [用返回类型约束函数的正常出口](index.html#control-004)：签名中的 -> T 约束函数结果；每条正常结束或显式返回的路径都必须提供与 T 兼容的值。
- `control-005` [区分内层块的结果和函数的尾表达式](index.html#control-005)：内层块算出的值不会自动成为函数结果；正常返回取决于函数体自身的尾表达式，内层块必须位于这条取值路径上。算术、函数调用和块都能作为表达式提供值；let语句建立绑定。size()作尾表达式可返回调用结果，size();只丢弃该次结果，不改变size的返回类型。正常完成且没有尾值/显式返回的块得到()，发散路径不能如此概括。
- `control-007` [省略返回类型的函数返回单元值](index.html#control-007)：普通函数省略 -> 返回类型时，返回类型固定为单元类型 ()；函数体中的整数表达式不会让编译器改为推断其他返回类型。
- `control-002` [函数实参的数量、类型与求值顺序](index.html#control-002)：调用普通函数时，实参按参数顺序对应，数量必须一致且各位置的类型必须兼容。 函数调用从左到右准备各个实参。全部实参准备好后，才开始执行被调用函数。按位置传值不改变这个求值顺序；有副作用时不要凭算术分组猜测先后。
- `control-function-entry` [用另一个函数名提供简短入口](index.html#control-function-entry)：普通函数调用需要提供声明的全部参数。要提供少参数入口，可以另定义一个函数并在内部补固定值；同一作用域中的两个自由函数不能只靠参数数量区分同名定义。
- `control-003` [重新赋值整数形参只改变函数内的绑定](index.html#control-003)：以整数值调用函数时，mut 形参是函数内的可变绑定；给形参重新赋值不会给调用者的整数变量重新赋值。
### 位置赋值与求值顺序

- `control-053` [赋值先求右侧值，再确定左侧位置](index.html#control-053)：普通赋值先计算右侧值，再计算左侧目标位置，最后把值写入该位置。左侧已有位置必须可赋值；本例不使用解构赋值，后续模式章节再对照。 左侧下标表达式使用它求值时的变量值；右侧已完成的修改会影响随后的位置计算。 赋值表达式的结果是单元值 ()；本节读取赋值后数组和下标的状态。
- `control-compound-order` [内建数值复合赋值先求右值](index.html#control-compound-order)：复合赋值两边在单态化前都已知为原始数值类型时，先求右值，再求左侧位置，最后更新。泛型或自定义类型有不同求值规则，需在相应trait与借用知识之后再对照；不能把这里的结论推广到所有+=。
### 条件分支与初始化

- `control-010` [if 的条件必须产生 bool](index.html#control-010)：if条件必须为bool，整数即使非零也不能直接充当条件。条件为true执行成立分支，为false执行else分支；一次只执行被选择的分支。
- `control-011` [else if 只执行第一个成立的分支](index.html#control-011)：if / else if 链按顺序检查条件；第一个成立的分支执行后，后面的条件和分支都跳过。
- `control-012` [把 if else 的结果交给变量或函数](index.html#control-012)：if else 可以放在取值位置，选中分支的结果就是整个 if 表达式的结果。
- `control-013` [if 的正常分支结果必须兼容](index.html#control-013)：同一个 if 表达式的正常取值分支必须能形成共同结果类型，不能根据运行时条件在整数与字符串等不兼容类型之间变化。
- `control-014` [没有 else 的 if 不能提供整数结果](index.html#control-014)：没有 else 的 if 要与条件为假时的单元结果兼容，因此成立分支不能正常产出整数作为整个 if 的结果。
- `control-initialization` [每条到达读取的分支都要先初始化](index.html#control-initialization)：先声明的局部变量在每条能到达后续读取的路径上都须已初始化。if/else可以在互斥分支中各初始化一次，不需要mut；不能因为局部bool当前写成true就省掉另一条普通分支的初始化。
### 提前返回与不返回

- `control-008` [用 return 提前结束当前函数](index.html#control-008)：执行 return value 会立刻退出当前函数并把值交给调用者，当前路径上尚未执行的后续语句不再执行。
- `foundations-033` [永不正常返回的函数使用 never 类型](index.html#foundations-033)：never 类型 ! 没有任何值；函数返回位置的 -> ! 声明该函数不会正常返回，panic! 这样的计算与返回单元值 () 不同。
- `control-015` [提前 return 的分支不需要提供 if 的正常结果](index.html#control-015)：if 的一个分支若以 return 退出当前函数，该分支不会正常产生 if 的结果，可与另一条正常产出值的分支组合；return 的值仍受函数返回类型约束。
### 循环与范围

- `control-025` [for 逐个取得数组元素，结束后自然退出](index.html#control-025)：for 可以直接按数组的迭代顺序取得元素，每轮给循环变量绑定当前元素，元素耗尽后自然退出；此处只使用整数数组。for的来源表达式只在进入时求值一次，然后从已建立的迭代状态逐项读取，不每轮重新调用来源函数；来源耗尽后继续循环后的语句。
- `control-026` [for 的 a..b 包含起点，不包含终点](index.html#control-026)：整数范围 a..b 在 for 中依次给出从 a 开始且小于 b 的整数，不产生 b。
- `control-027` [半开范围与包含范围的端点](index.html#control-027)：整数范围 a..=b 在起点不大于终点时包含两个端点；相同端点的包含范围产生一个整数，半开a..a为空。起点大于终点时普通整数范围为空，不自动倒序。包含范围可以正常产出u8::MAX后结束，不要求把最大值再加一；若统计0..=255u8的256项，计数器需能表示256，不将私有实现标志当语言规则。
- `control-023` [while 先检查条件，循环体可能一次也不执行](index.html#control-023)：while每轮进入循环体前都检查bool条件；第一次为false就执行零次。continue返回该循环的条件检查，不是无条件重进循环体。更新状态若总被跳过，循环可能不终止。
- `control-016` [用 break 结束 loop 的重复执行](index.html#control-016)：loop 会反复执行循环体；执行不带标签的 break 后，会离开当前最内层循环，并继续执行该循环之后的代码。
- `control-017` [用 break value 取出 loop 的结果](index.html#control-017)：loop 中的 break value 将 value 作为整个 loop 表达式的结果；单独break的退出结果是()。指向同一loop的所有可能break出口必须形成兼容类型，不能混用整数和()；只执行一条出口不免除其他出口的类型检查。for/while自身结果是()，指向它们的break不能带值；需要带出结果用loop或更新外层绑定。
- `control-021` [continue 跳过本轮剩余代码](index.html#control-021)：continue 不结束循环，而是跳过当前一轮尚未执行的代码，转到该循环的下一轮。
### 标签与跳转目标

- `control-019` [未标标签的 break 只退出最内层循环](index.html#control-019)：循环嵌套时，未带标签的 break 作用于最内层循环，外层循环仍可继续。
- `control-020` [用循环标签退出指定的外层 loop](index.html#control-020)：break 'label可以退出包围当前位置的指定标记循环；携带的值成为目标loop结果。无标签break只退出最近循环。循环标签与单引号char不是同一种语法。
- `control-label-targets` [标签选择下一轮循环或退出普通块](index.html#control-label-targets)：continue 'label跳过目标循环本轮剩余代码，再开始该循环下一轮。break 'label value可以退出带标签的普通块并提供结果；continue不能指向普通块。
### 局部作用域

- `control-031` [分支内的局部变量不能在 if 之后直接使用](index.html#control-031)：if 分支块里建立的局部绑定只在该块的范围内可见；即使知道该分支会执行，也不能在 if 之后直接使用这个绑定名。
- `control-032` [for 循环变量的遮蔽只覆盖循环体](index.html#control-032)：for 的循环变量只在循环体中可见。循环变量与外层绑定同名时，循环体内使用新的循环绑定；循环结束后，代码继续使用外层绑定。
- `control-033` [循环体内的 let 会在每轮重新初始化](index.html#control-033)：循环体内的 let 初始化语句在每轮执行时都会重新建立绑定；需要跨轮累计的整数状态应在循环外建立。
- `control-035` [嵌套 fn 不能读取外层函数的局部变量](index.html#control-035)：函数体内定义的 fn 仍是函数项，它不能捕获外层函数的参数或局部变量；需要的数据应通过它自己的参数传入。块内fn项的名字从该块起点可见，声明前调用也能找到它，且可遮蔽外层同名函数；let绑定的可见范围从声明完成后开始，不能把fn项规则推广为所有局部名字。

## 03 所有权与借用（22 节）

### 拥有值、移动与复制

- `ownership-001` [把 String 移到新绑定](index.html#ownership-001)：String是拥有文本的值。所有权(ownership)表示谁负责持有和释放这个值；普通局部String未被移出时，在其释放作用域结束时自动释放。按值移动(move)把这个责任交给接收方，不复制文本，旧绑定不能继续读已移走的值。
- `ownership-003` [整数按值赋值会复制](index.html#ownership-003)：内建整数、bool、char和浮点类型实现Copy：按值赋值复制值，原绑定仍可读取。Copy是类型性质，不由mut、字节大小或显示内容决定。修改一个独立副本不修改原值；这不等于建立可变引用。
- `ownership-005` [显式 clone 得到独立 String](index.html#ownership-005)：String::clone 产生独立拥有的字符串；修改克隆值不会修改原值，且原绑定仍可使用。
### 按值参数与返回

- `ownership-006` [按值参数接走 String](index.html#ownership-006)：String 按值参数取得实参所有权，调用后原绑定不可用；i32 等 Copy 参数只接收副本，函数内修改副本不改变调用者的值。
- `ownership-008` [把接到的所有权返回给调用者](index.html#ownership-008)：函数返回拥有的 String，把所有权交给接住返回值的绑定，旧实参不自动恢复。返回值既可来自按值参数，也可在函数内创建；块尾表达式同样能把拥有的值移出块。
### 作用域与释放责任

- `ownership-010` [局部所有者随块作用域结束而释放](index.html#ownership-010)：局部 String 没有被移出内层块时，直到该块结束才会被释放。println! 对它的临时借用可以更早结束；借用结束不等于 String 已被释放。块外也不能再用这个局部绑定。
- `ownership-012` [用 drop 提前释放 String](index.html#ownership-012)：std::mem::drop 按值接收参数。调用 drop(text) 时，String 的所有权从 text 移到函数参数。函数返回前释放这个 String。后续再读取已移出的值会被编译器拒绝。
- `ownership-013` [分支可能移动也会影响后续使用](index.html#ownership-013)：如果某条可达分支移动了 String，分支汇合后不能无条件读取原绑定；仅在执行时没有走该分支不能证明静态安全。
- `ownership-014` [循环必须为下一轮保留可用所有者](index.html#ownership-014)：循环体按值消费同一 String 后，下一轮不能再消费已移动的值；每轮重新产生或重新初始化所有者才能继续。
### 共享引用与可变引用

- `ownership-015` [用共享引用让函数读取 String](index.html#ownership-015)：&String 参数借读现有 String，不取得字符串所有权。共享引用本身是 Copy：把引用赋给另一个绑定，只复制引用，不克隆所指文本。
- `ownership-016` [解引用 Copy 值会得到副本](index.html#ownership-016)：对 &i32 使用 * 并按值赋给整数绑定会复制指向的值；引用及原整数仍有效。
- `ownership-017` [不能通过共享引用移出 String](index.html#ownership-017)：&String 是指向 String 的共享引用。对 reference 解引用后，可以读取所指内容，但不能把这个 String 按值移走；读取内容不等于取得所有权。
- `ownership-018` [共享引用不能修改 String](index.html#ownership-018)：let mut text 允许通过 text 修改 String；reference: &String 是共享引用，不能提供 push_str 所需的可变借用。绑定的 mut 不会改变已有引用的类型和权限。
- `ownership-019` [创建可变引用要求目标位置可变](index.html#ownership-019)：对普通局部 String 创建 &mut String，要求目标存储位置可变；局部变量由绑定上的 mut 提供这种可变性。
- `ownership-020` [绑定的 mut 与引用权限分开判断](index.html#ownership-020)：绑定的 mut 控制能否重新给引用变量赋值，&T 或 &mut T 控制目标访问权限。不带 mut 的绑定也能经 &mut T 修改目标；mut r 若持有 &T，只允许换成另一个共享引用。
### 借用冲突与最后使用

- `ownership-023` [多个共享引用可以同时读取](index.html#ownership-023)：同一 String 的多个共享引用可以在重叠的使用区间中共同读取；创建更多共享引用不会获得修改 String 的权限。
- `ownership-024` [共享与可变借用：按最后使用判断冲突](index.html#ownership-024)：共享引用的借用可在最后一次使用后结束，不必等绑定所在块结束。reader 后面还要读取时，共享借用持续到那次读取，期间不能可变借用同一 String。
- `ownership-025` [可变借用：独占访问与顺序使用](index.html#ownership-025)：同一值的两个可变借用不能重叠使用。第一个引用最后使用后可以建立第二个借用；判断依据是实际使用，不是引用名字或是否仍在同一块内。
- `ownership-026` [活跃的可变借用限制所有者直接访问](index.html#ownership-026)：可变引用仍需使用时，不能通过所有者直接读取或修改同一值；借用期间的独占访问也约束所有者。
### 引用值的移动与重借用

- `ownership-022` [可变引用赋值会移走引用值](index.html#ownership-022)：没有目标类型引导的普通 let 赋值会移动 &mut String 引用值，因为可变引用不是 Copy；随后使用原引用绑定会失败。显式目标类型或明确的函数参数位置可能触发重借用，不能把所有引用传递都等同于这个普通赋值。
- `ownership-030` [重借用：暂时借出父引用的目标](index.html#ownership-030)：&mut *parent 从父可变引用建立子可变借用，不移动 parent。&*parent 建立共享子借用，let shared: &String = parent 也可在目标类型处发生共享重借用。子引用仍在使用时，父引用不能冲突访问同一目标。
- `ownership-031` [函数参数中的隐式重借用](index.html#ownership-031)：把 r 传给形参为 &mut String 的函数时通常会隐式重借用；调用结束后可继续用 r，不应把这种调用等同于普通 let 赋值移动。

## 04 结构体、枚举与模式（50 节）

### 解构与基本匹配

- `foundations-026` [let 一次解构一个元组](index.html#foundations-026)：let (a, b) = tuple 用位置模式分别绑定元组字段，模式的字段数量必须与元组一致。 单元素元组模式写成 (count,)；没有逗号的 (count) 只是分组模式，绑定整个元组。
- `control-037` [用固定数组模式绑定元素](index.html#control-037)：固定数组可用 [a, b, c] 等模式解构；没有剩余模式时，模式元素数量必须与数组的静态长度相同。数组和元组同层至多用一个..忽略中间连续位置，例如[head,..,tail]取首尾；剩余位置可以为空。固定数组基础不要求先使用动态切片、引用模式或Vec。
- `control-039` [函数参数也可以用不可反驳的元组模式](index.html#control-039)：函数参数可用元组模式直接解构实参，但参数模式必须匹配其类型的所有可能值，不能用仅接受某个整数的模式限定调用。
- `control-040` [match 按顺序选择第一个匹配的整数分支](index.html#control-040)：match 将待匹配的整数依次与分支模式比较，只执行第一个成功匹配的分支，后续分支不会继续执行。
- `control-042` [match 必须覆盖待匹配类型的全部可能值](index.html#control-042)：match 的模式必须穷尽待匹配类型的可能值；只覆盖当前变量碰巧持有的值不够，可用 _ 补足其余情况。
- `control-041` [match 的各分支要形成兼容的结果类型](index.html#control-041)：match 是表达式，各个正常执行完毕的分支必须形成兼容结果类型；只会在运行时选择一个分支，不会免除其他分支的类型检查。
- `control-043` [match 中的普通名称会建立新绑定](index.html#control-043)：match模式中未解析为常量/变体路径的普通名称会建立新绑定，匹配任意同类型值，并在分支内遮蔽外层同名let绑定。这里expected解析为绑定，模式不会读取外层let变量做相等比较；若名字解析为常量/变体路径则按路径模式匹配，单段LIMIT也可如此。常量路径模式优先于同名绑定解释，不能概括为所有裸名都建立新绑定。
- `control-045` [用整数范围模式匹配一段值](index.html#control-045)：整数 a..=b 范围模式按值覆盖两个端点之间的整数，端点须是有效的常量模式边界，不能直接使用运行时局部变量作为边界。
- `control-051` [match 只求值一次匹配对象，if-else 链逐条件求值](index.html#control-051)：match 先求值一次匹配对象，然后按分支顺序匹配；同一 match 的各分支不会重新求值匹配对象。 if-else 链的每个条件表达式独立求值；前面的条件为 false 时，后面的条件会再次求值，可能再次产生副作用。 条件表达式有副作用时，先用 let 绑定一次结果，再比较或 match，避免重复调用。
### 字段位置与所有权

- `ownership-034` [元组的不同字段可以分别可变借用](index.html#ownership-034)：编译器能识别元组不同字段的位置，因此可同时持有其不同字段的可变引用；借同一字段两次仍冲突。
- `ownership-052` [移动一个字段后其余字段仍可用](index.html#ownership-052)：按值取出 String 字段会部分移动，未移动字段仍可用，整体不可用；取出 Copy 字段只复制。可变元组补回被移出的字段后可恢复整体。字段引用还在使用时，也不能移动整个所有者。
### 结构体构造与更新

- `modeling-001` [按字段构造命名结构体](index.html#modeling-001)：struct为每个字段规定名称与类型；构造值时必须提供全部字段并匹配各字段类型，字段书写顺序不限。同名变量可简写field，等价于field: field；名称不同要明确写field: variable，简写不提供默认值。
- `modeling-002` [读取与修改结构体字段](index.html#modeling-002)：用 value.field 访问字段；直接赋值修改字段要求实例绑定可变，不能在结构体定义中把单个字段声明为 mut。
- `modeling-004` [用更新语法补齐未指定字段](index.html#modeling-004)：Type { field: value, ..base } 从同类型的 base 取出其余字段；..base 写在构造字段列表末尾。
- `modeling-005` [判断结构更新后哪些字段仍可用](index.html#modeling-005)：结构更新只移动实际从 base 取得的非 Copy 字段；显式覆盖的原字段不被移动，Copy 字段复制后仍可用。
- `modeling-065` [字段初值按构造表达式的书写顺序求值](index.html#modeling-065)：结构体表达式的字段初值按源码书写顺序从左到右求值；字段名称决定结果放进哪个字段。类型声明中的字段顺序不决定初值的求值顺序。
- `modeling-078` [结构体更新先求值显式字段再补齐 base](index.html#modeling-078)：结构体更新表达式先求值显式写出的字段，再求值 ..base 并用未指定的字段补齐；显式覆盖的字段不从 base 移出。 ..base 只移动实际取用的非 Copy 字段，被覆盖的 base 字段和 Copy 字段仍可用；若本次取用的所有字段均为Copy，更新不移走任何字段，base仍可整体使用；这不意味着结构体自动实现Copy。单独把整个base赋值给其他绑定，是否移动仍取决于结构体自身实现。
- `modeling-006` [用元组结构体区分同形数据](index.html#modeling-006)：元组结构体按位置构造并用.0访问；同形但名称不同的结构体仍是独立类型。struct Ready;定义无字段的单元结构体，Ready构造其值；它与单元类型()不是同一类型。type别名的类型身份与构造器区别在抽象机制章节讲解。
### 方法与关联函数

- `modeling-008` [在 impl 中用 &self 读取实例](index.html#modeling-008)：impl Type中的&self函数是方法，点号调用借读实例而不移走它。本例返回i32副本，没有留下继续使用的输出引用；若返回引用，借用可能继续保持，不能把所有方法返回都当借用结束。
- `modeling-009` [用可变接收者修改实例](index.html#modeling-009)：&mut self 方法取得实例的可变借用；经普通变量调用时该变量须可变，方法内可修改字段。
- `modeling-010` [用值接收者消耗实例](index.html#modeling-010)：self 接收者按值传入实例；对非 Copy 类型调用会移动实例，调用者不能再次把原实例作为完整值使用。
- `modeling-011` [从类型调用关联构造函数](index.html#modeling-011)：没有self接收者的关联函数用Type::function调用；new只是常用函数名，不是自动生成的构造机制。在具体类型的impl中，Self表示该实现类型，可用于返回类型和构造表达式；self是方法接收者值，不是类型名称。
- `control-064` [值接收者返回 Self 串联配置步骤](index.html#control-064)：按值接收 self 并返回 Self 的方法会消费旧值并交出所有权，可连续调用形成链式构造（builder 风格）。 方法接收者与返回类型分别决定访问权限和调用结果。&mut self不强制返回()，也可返回&mut Self支持原地链式调用。本例只演示按值self返回Self，不声称验证了可变借用式方法对照。
- `modeling-013` [区分方法调用的自动借用与普通传参](index.html#modeling-013)：方法调用会为匹配接收者尝试解引用和借用，所以 value.read() 可调用 &self 方法；普通函数实参不会自动补上同样的 &。
- `modeling-014` [方法返回的引用继续借用接收者](index.html#modeling-014)：&self方法返回省略生命周期的引用时，输出借用关联接收者。返回值只是字段引用，不拥有独立String；引用仍要使用时不能冲突修改实例。多个输入的显式生命周期关系在后章讲解。
- `modeling-053` [两个可变方法不能同时借出不同字段](index.html#modeling-053)：直接借用结构体的不同字段时，编译器按字段位置判断借用是否重叠；不同字段可同时持有可变引用。 &mut self 方法调用借用整个实例；返回的字段引用会延长这次实例借用。两个方法的返回引用同时使用时，借用检查报告 E0499。 一个 &mut self 方法可以同时返回多个不相交字段的可变引用，调用方再分别使用这些字段。
### 枚举与有效载荷

- `modeling-015` [无数据枚举表示互斥状态](index.html#modeling-015)：enum 的每个无数据变体用 Enum::Variant 构造；不同变体的值都属于同一个枚举类型。 状态变体不是普通整数。协议需要稳定编号时，应明确制定编号规则；枚举判别值与整数转换在本章后面的编号主题中讲解，不从当前声明顺序猜外部协议。
- `modeling-016` [让枚举变体携带位置数据](index.html#modeling-016)：元组变体用 Enum::Variant(...) 构造；不同变体可以携带不同数量和类型的数据，枚举值一次只处于一个变体。
- `modeling-017` [让枚举变体携带命名字段](index.html#modeling-017)：结构体变体用 Enum::Variant { field: value } 构造，字段属于该变体的有效载荷，不能脱离变体直接访问枚举字段。
- `modeling-018` [穷尽处理枚举的全部变体](index.html#modeling-018)：match 必须覆盖枚举所有可能变体；新增变体后，原来没有兜底分支的匹配可能因不再穷尽而编译失败。
- `modeling-019` [从元组变体绑定有效载荷](index.html#modeling-019)：Enum::Variant(name) 模式只匹配指定变体并绑定其数据；按值匹配时非 Copy 有效载荷会被移动到绑定中。
- `modeling-020` [按字段名解构并重命名绑定](index.html#modeling-020)：Type { field: local } 模式按字段名解构并把值绑定到 local，Type { field } 是同名绑定简写；字段顺序不影响匹配。
- `modeling-021` [在一个模式中解构嵌套变体](index.html#modeling-021)：嵌套模式逐层检验枚举变体与字段子模式，只有每层都匹配才进入分支；内层未覆盖的组合也须有后续分支。
### 借用模式与字段访问

- `modeling-022` [匹配借用值时取得字段引用](index.html#modeling-022)：用非引用结构模式匹配&value或&mut value时，默认绑定模式会调整为共享或可变借用，字段绑定取得引用而非移出数据。在拥有的位置上，ref name和ref mut name可显式借用字段，不改变字段本身的类型。Rust 2024中，默认绑定模式已借用时不能直接再添mut/ref/ref mut或引用模式；可省去冗余标记，或写完整外层引用模式后在默认move位置显式借用。
- `modeling-027` [区分忽略字段与下划线开头的绑定](index.html#modeling-027)：_ 通配模式不绑定也不移动匹配字段；_name 仍是普通绑定，按值匹配非 Copy 字段会移动数据，只抑制未使用变量警告。
- `modeling-028` [用 .. 忽略其余字段](index.html#modeling-028)：结构或元组模式中的 .. 忽略未列出的字段；元组类模式至多使用一个 ..，否则无法确定其余字段位置。
### 守卫与组合模式

- `modeling-024` [给匹配分支增加 guard 条件](index.html#modeling-024)：match guard 在模式匹配后检验条件，条件为 false 时继续后续分支；带 guard 的分支不能独自证明该变体已穷尽覆盖。
- `modeling-051` [守卫通过后才移交按值绑定的字段](index.html#modeling-051)：match 在求值守卫时借读模式匹配的位置。非 Copy 字段不能在守卫中被移走；守卫通过后，才把字段移交给命中分支的按值绑定。守卫失败时，后续分支仍可取得原值。 match 的 guard 检查期间对模式绑定保持共享访问，不能在 guard 中移出非 Copy 值；选定分支后，分支体才可按模式取得该值的所有权。
- `modeling-062` [match 守卫完成前不能修改模式绑定的目标](index.html#modeling-062)：match守卫决定是否采用该分支。在守卫完成之前，模式绑定对应的位置以共享访问参与判断，不能通过绑定修改或移动它，即使绑定类型含&mut。 守卫通过后，分支体才按绑定的可变权限更新。先检查后更新能保留拒绝分支的原数据。
- `modeling-025` [用 @ 同时筛选和保留匹配值](index.html#modeling-025)：name @ subpattern 既要求子模式匹配，又把该子模式匹配的值绑定给 name；name 保存实际值，不是子模式描述的范围。
- `modeling-026` [用 or 模式合并具有一致绑定的变体](index.html#modeling-026)：A(x) | B(x) 共用分支时，各替代模式必须绑定相同名称，并使对应绑定具有相同类型与绑定方式。
- `modeling-056` [matches! 按值绑定会移动内部值](index.html#modeling-056)：matches! 展开为 match 表达式并返回 bool；模式中按值绑定非 Copy 字段会把该字段移出原值，原值变成部分移动。 通配模式 _ 不绑定也不移动内部值；Status::Done(_) 只检查变体，原值仍可使用。 用 &value 作为匹配对象，或写 ref text，可以只借用字段而不移动原值。
- `control-052` [match 分支可混入 continue 和 break](index.html#control-052)：never 类型 ! 可强制转换为任意期望类型；continue 和 break 都是发散控制流表达式，不产生正常分支值。 match 各正常完成分支的值类型必须兼容；带 continue/break 的发散分支可参与类型统一，不必提供数值。 continue 进入下一轮循环，break 结束当前循环；带守卫的分支匹配失败后继续尝试后续分支。
### 条件模式与成功绑定

- `modeling-032` [判断绑定位置能否接受可反驳模式](index.html#modeling-032)：普通 let、函数参数和 for 绑定要求不可反驳模式；多变体枚举的单一变体模式可失败，应使用 match、if let 或 let else 处理失败。
- `modeling-029` [用 if let 处理一个目标变体](index.html#modeling-029)：if let pattern = value 只在模式匹配时执行成功分支；其余变体进入 else 或被跳过，不要求列出每个变体。
- `modeling-030` [用 while let 重复处理当前变体](index.html#modeling-030)：while let 在每次循环前重新匹配条件值，匹配失败即退出；循环体须更新被匹配状态或以明确方式终止重复。
- `modeling-031` [用 let else 保留成功绑定并提前离开](index.html#modeling-031)：let pattern = value else { ... }; 的成功绑定进入后续作用域，else 必须发散，例如 return 或 break，不能执行完再继续。
- `modeling-055` [if let 链的匹配、短路与连接规则](index.html#modeling-055)：Rust 2024 的 if let 链用 && 连接多个 let 条件，条件按从左到右短路；前面的条件不匹配时，后面的表达式不求值。 只有全部 let 条件都匹配，才进入 then 分支并使用全部绑定；任一条件不匹配都进入 else。 let 链只在 Rust 2024 或更新 edition 可用；Rust 2021 会报 let chains are only allowed in Rust 2024 or later。 let条件用&&连接，不能用||连接两个let条件，即使整体加括号也不合法。普通布尔OR可作一个括号条件；需要任选一个变体时，用明确分支处理。
### 枚举编号与转换边界

- `modeling-066` [不同变体不能复用同一个判别值](index.html#modeling-066)：同一枚举的不同变体不能使用相同的判别值。编译器在定义处拒绝重复编号并报告 E0081；变体是否使用、名称是否不同都不改变这项限制。 未显式写出的判别值取上一项加一。协议需要稳定编号时，为各变体写明互不相同的值；显式编号仍须落在 repr 指定类型的范围内。
- `modeling-061` [含数据枚举用匹配取得类型码](index.html#modeling-061)：无字段枚举可以用数值 as 取得判别值；含数据变体的枚举不允许这种转换。repr(u8) 约束表示与编号，不把含数据枚举变成整数。 需要类型码时，通过匹配每个变体明确返回编号。匹配引用可保留原枚举及其载荷。

## 05 泛型、trait 与闭包（100 节）

### 类型身份与泛型基础

- `traits-062` [type alias 保留原来的类型身份](index.html#traits-062)：type Alias = Original 只是同一种类型的另一名称，两者可直接互换；别名不能区分单位或绕过针对原类型的实现限制。
- `traits-001` [同一个 T 要求同一种具体类型](index.html#traits-001)：函数签名中多处出现同一个类型参数 T 时，单次调用只能为 T 选择一种具体类型。
- `traits-002` [用 T 和 U 表达两种独立类型](index.html#traits-002)：不同类型参数可以分别推断为不同具体类型；只有需要相同类型时才复用同一个参数名。
- `traits-003` [让调用上下文推断类型参数](index.html#traits-003)：泛型实参由参数和期望返回类型共同推断；信息不足时可用类型注解或 ::<类型> 明确选择。
- `traits-004` [把类型参数放进结构体字段](index.html#traits-004)：结构体实例的具体类型包含其类型实参；同一泛型结构体的不同实例可使用不同实参。
- `traits-005` [泛型枚举的空变体仍需确定参数](index.html#traits-005)：枚举的类型参数属于整个枚举，未携带 T 的变体也需要由上下文确定 T。
- `traits-006` [在 impl 后重新声明类型参数](index.html#traits-006)：impl<T> 为整个实现块声明 T；类型定义中的参数不会自动进入另一个 impl 的作用域。
- `traits-007` [方法可以引入自己的类型参数](index.html#traits-007)：泛型类型的方法可以另外声明 U；方法的 U 与实现块的 T 分别由各自使用位置确定。
- `traits-008` [只为一个具体类型添加固有方法](index.html#traits-008)：impl Wrapper<u32> 定义的方法只属于这个具体实例类型，不会自动出现在 Wrapper<其他类型> 上。
- `modeling-074` [类型参数状态：publish 消费草稿返回新类型](index.html#modeling-074)：类型参数可表示状态：Article<Draft> 与 Article<Published> 是不同类型，只在对应状态的 impl 上提供方法。 publish(self) 按值消费旧状态并构造新类型返回；方法调用后旧状态类型不能再调用其专属方法，状态转换由类型系统检查。
### 常量参数与声明作用域

- `traits-009` [用常量参数保留数组长度](index.html#traits-009)：const N: usize 可让函数和结构体接受不同长度的数组；N 仍是类型的一部分，长度不相同的数组类型不同。
- `traits-010` [区分常量实参和泛型常量表达式](index.html#traits-010)：稳定 Rust 中常量参数可用于运行时表达式，但类型或数组重复长度中通常只能作为独立参数使用；N + 1 不能按普通表达式直接替代长度。
- `traits-011` [为泛型结构体设置默认类型参数](index.html#traits-011)：结构体默认类型参数用于在类型位置省略该类型实参；构造表达式仍受类型推断约束，默认参数不保证消除所有歧义。
- `traits-076` [嵌套函数需要声明自己的泛型参数](index.html#traits-076)：函数体中的 fn 仍是独立函数项，不继承外层函数声明的泛型参数。需要泛型时，必须在自己的签名中声明。 内外两处同名 T 分别属于各自的函数项；调用时由实参确定内层类型。类型通过调用对应，两个参数的作用域没有合并。
### 借用期与类型关系

#### 输入输出的有效关系

- `ownership-056` [返回局部数据的引用会悬垂](index.html#ownership-056)：函数不能返回借用局部 String 的引用，因为函数结束时所有者被释放；返回拥有的 String 是合法的安全对照。
- `ownership-057` [一个引用输入可省略输出生命周期](index.html#ownership-057)：函数只有一个引用输入生命周期时，返回引用的省略生命周期与该输入关联；省略是签名规则，不是把返回引用变成独立所有者。
- `ownership-059` [显式生命周期：描述输入与返回的关系](index.html#ownership-059)：多个引用输入的自由函数不能省略不明确的返回关系。fn choose<'a>(x: &'a str, y: &'a str) -> &'a str 把返回引用关联到两输入共同有效区间。标注只描述关系，不延长任何所有者的寿命。
- `ownership-060` [分别命名生命周期可只约束选定输入](index.html#ownership-060)：返回值只借自第一个参数时，签名可以让第二个参数具有独立生命周期；第二个所有者先释放后，返回值仍可在第一个输入有效时使用。
- `ownership-062` [字符串字面量可提供 'static 引用](index.html#ownership-062)：字符串字面量可提供&'static str，文本存储有效期覆盖程序。局部String的引用不能仅靠标注static延长目标寿命；这个局部引用与字面量文本是两种不同来源。
- `ownership-063` [返回可变引用会延续输入借用](index.html#ownership-063)：函数返回与 &mut 输入关联的可变引用后，可变借用会延续到返回引用的最后一次使用；在此之前，调用者不能直接访问原 String。
- `ownership-064` [直接借用临时值可以延长其作用域](index.html#ownership-064)：let r = &String::from(...) 中的直接借用可把临时 String 的作用域延长到所在块；改成 String::from(...).as_str() 的方法调用形式通常会因临时值过早释放而失败，不能把延长规则泛化到任意表达式。
#### 泛型借用与标记关系

- `traits-012` [同时声明生命周期和类型参数](index.html#traits-012)：生命周期参数必须写在类型和常量参数之前；生命周期参数描述借用关系，类型参数描述被借用值的类型。
- `traits-013` [让借用字段同时保留 T 和生命周期](index.html#traits-013)：View<'a, T> 中的 &'a T 同时限制被借用值的类型和借用有效期；实例不能借助泛型保存已经失效的引用。
- `traits-014` [T: 'a 约束类型里的引用](index.html#traits-014)：T: 'a 表示 T 内部携带的引用都至少对 'a 有效，并不要求一个 T 值实际存活到作用域末尾。
- `traits-015` [用 'a: 'b 表达生命周期长短关系](index.html#traits-015)：'a: 'b 表示 'a 至少覆盖 'b；这允许把较长借用用于较短借用所需的位置，不会延长原值寿命。
- `traits-016` [方法的借用期可以独立于结构体参数](index.html#traits-016)：泛型结构体的方法可声明新的生命周期参数；返回字段中的引用与返回新传入引用应使用各自真实的生命周期关系。
### trait声明与实现

#### 基本行为和约束

- `traits-017` [用 trait 声明类型必须提供的行为](index.html#traits-017)：trait 声明方法签名，impl Trait for Type 为具体类型提供实现；缺少必需方法或签名不匹配会被编译器拒绝。
- `traits-018` [trait 接收者决定借用或消费](index.html#traits-018)：trait 方法的 &self、&mut self 和 self 分别要求共享借用、独占借用和按值接收；实现必须遵守声明的接收方式。
- `traits-019` [默认方法可以调用必需方法](index.html#traits-019)：trait 中带方法体的默认实现可调用同一 trait 的必需方法，具体类型只实现必需部分即可复用默认行为。
- `traits-021` [泛型函数只能使用已声明的行为](index.html#traits-021)：T: Trait 让函数体可以调用该 trait 承诺的方法。某个具体实参即使恰好还有其他固有方法，泛型函数没有相应约束时也不能调用这些额外方法。
- `traits-022` [用加号组合多个 trait 约束](index.html#traits-022)：T: First + Second 要求同一个 T 同时实现两种行为，两个约束都在函数体中可用。
- `traits-023` [where 把复杂约束写到签名末尾](index.html#traits-023)：where 子句表达与参数列表中 bounds 相同的要求，并可约束复合类型；移到 where 不会增加或放宽能力。
- `traits-025` [约束决定某组方法是否存在](index.html#traits-025)：在 impl<T: Bound> Wrapper<T> 中定义的方法，只能由满足 Bound 的实例调用；结构体本身可以保留更宽的适用类型范围。
- `traits-024` [用 blanket impl 覆盖满足条件的类型](index.html#traits-024)：impl<T: Bound> Trait for T 为所有满足条件的 T 提供实现；调用者无需逐个写相同实现。
- `traits-028` [supertrait 是实现要求](index.html#traits-028)：trait Child: Parent 要求 Child 的实现类型也实现 Parent，使 Child 的默认方法能使用 Parent 行为；supertrait 约束不会自动生成 Parent 实现或继承字段。
#### 关联项与实现选择

- `traits-029` [用显式限定选择同名方法](index.html#traits-029)：<Type as Trait>::method 明确选择某个 trait 实现，避免固有方法、不同 trait 方法或无接收者关联函数之间的同名歧义。
- `traits-020` [覆盖默认方法会替换该实现](index.html#traits-020)：impl 中定义同名 trait 方法会替换默认行为；Rust 没有通过 fully qualified syntax 调回已经被覆盖的 trait 默认方法的机制。
- `modeling-067` [接收者候选顺序决定点号调用选哪个方法](index.html#modeling-067)：本例Job值的候选先含Job，再含&Job、&mut Job；每个候选处先找固有方法，再找可见trait方法。&Job匹配到trait的&self，早于需要&mut Job的固有方法。完整Deref候选链在资源应用中解释，不能泛称所有固有方法总优先。 对可变的 Job 值调用 job.label() 时，&Job 候选先于 &mut Job，因此接收 &self 的 trait 方法被选中，固有方法不会被调用。显式写 (&mut job).label() 让可变引用候选最先匹配，才选中固有方法。 限定路径 Job::label(&mut job) 与 Label::label(&job) 直接指定实现，不经过候选比较。
- `modeling-070` [同一 impl 内不能同名定义关联函数与方法](index.html#modeling-070)：同一 impl 块内所有项共享命名空间，不能同时定义同名关联函数与实例方法，即使接收者不同也报 E0592。 固有实现与 trait 实现属于不同 impl，可以同名共存；不同 trait 提供同名关联函数时直接写 Type::name 有歧义（E0034），需用完全限定语法 <Type as Trait>::name 选择。
- `traits-026` [关联类型固定一次实现的输出类型](index.html#traits-026)：trait 的关联类型由每个实现确定；调用者可用 Trait<Item = u32> 约束关联类型 Item。泛型 trait 的类型实参则可用于区分同一类型的不同实现。
- `traits-027` [关联常量由实现提供固定值](index.html#traits-027)：trait 关联常量声明名称和类型，具体实现提供值；调用者可通过实现类型或明确的 trait 路径访问关联常量，无需先创建实例。
- `traits-074` [关联常量默认值可以由具体实现覆盖](index.html#traits-074)：trait 的关联常量可在声明处给默认值；具体实现省略该常量时使用默认值，也可以提供自己的值。 默认方法通过 Self::常量 读取当前实现选择的常量。覆盖常量不要求同时覆盖使用它的默认方法。
- `traits-078` [trait 实现只能定义已声明的关联项](index.html#traits-078)：impl Trait for Type 只能定义该 trait 声明的关联项；必需项要实现，有默认实现的项可以省略或重写。不能在 trait 实现里另添未声明的辅助方法。 只属于具体类型的辅助方法写在 impl Type 中，称为固有方法。两种实现块可以同时存在，各自限定自己的合同。
- `traits-052` [trait 默认类型参数可被显式替换](index.html#traits-052)：trait Combine<Rhs = Self> 在省略参数时使用 Self，显式选择 Rhs 则得到另一项实现；默认泛型参数不等同于关联类型。
- `traits-082` [两个 trait 的同名关联类型需要显式声明相等](index.html#traits-082)：两个 trait 都声明关联类型 Item 时，泛型签名里的 T::Item 有歧义，编译器报 E0221。限定路径 <T as Source>::Item 只说明取哪一边，不表示两边的关联类型相等。 要在泛型函数里把 Source::Item 传给 Sink::write，需在约束里写 Sink<Item = <T as Source>::Item>，显式声明两个关联类型相等。泛型函数体按声明的约束检查，某个具体类型恰好两边相同不足以替代约束。
- `traits-031` [重叠实现会被一致性检查拒绝](index.html#traits-031)：同一 trait 的两个实现只要可能适用于同一具体类型就构成重叠；blanket impl 不能与覆盖其中某个类型的实现自由并存。
- `traits-105` [泛型上下文只暴露 trait 约束的方法](index.html#traits-105)：泛型函数在编译时只知道 T: Label，因此只能调用 trait 约束中可见的方法；具体类型上额外的固有方法在泛型体内不可见。 具体值点号调用按接收者候选顺序解析；本例同名方法都接收&self，在同一候选处固有方法优先。泛型体的额外固有能力不能靠本次实参类型来补足。
### 函数值与闭包

#### 语法与捕获

- `control-009` [用函数指针参数接收具名函数](index.html#control-009)：fn(i32) -> i32 这样的函数指针参数可接收签名兼容的普通函数，并通过该参数调用；这里只使用非泛型函数。 每个函数项有自己的类型。同签名的两个函数项仍各有具体类型。编译器在期望 fn 指针的地方可转换签名匹配的函数项。
- `library-038` [闭包的参数类型由使用确定](index.html#library-038)：闭包可用 |参数| 表达式定义，未标注类型会根据首次约束确定，不能把同一个闭包再当作接受另一参数类型的泛型函数。非捕获且非async的闭包可转为兼容签名的fn指针；捕获外部绑定的闭包需要环境，不能如此转换。具名函数指针用法已在control-009讲解，函数表的具体推断不作为闭包初识前置。
- `control-049` [闭包里的 return 只结束当前闭包调用](index.html#control-049)：return 的目标是最近的函数体或闭包体。闭包体内的 return 只结束当前这次闭包调用，外层函数继续执行后续语句。 闭包调用正常返回本次调用的值；省略 return 的尾表达式同样作为该次调用的返回值。let _ = -1; 计算并忽略整数值后继续执行后续语句，因此闭包会继续到后面的尾表达式；它不是提前返回。
- `library-039` [只读捕获通常实现 Fn](index.html#library-039)：闭包只读取捕获值时可通过共享借用调用，实现 Fn、FnMut 与 FnOnce；捕获的借用在最后一次使用前仍约束原值的操作。
- `library-040` [修改捕获值需要 FnMut 调用能力](index.html#library-040)：闭包修改捕获的 total 而不移出该值时，实现 FnMut 与 FnOnce；调用需要可变访问闭包，捕获的可变借用不能与对 total 的其他访问重叠。
- `library-041` [移出捕获值的闭包只能调用一次](index.html#library-041)：闭包体把捕获的非 Copy 值移出时只实现 FnOnce，调用消费闭包；第二次调用是使用已移动值的编译错误。
- `library-042` [move 捕获不等于只能调用一次](index.html#library-042)：move 要求按值捕获环境，是否实现 Fn 或 FnMut 仍由闭包体怎样使用捕获值决定；只读拥有的 String 可以反复调用。
#### 回调接口与复制能力

- `library-043` [FnMut 的重复调用与输入借用](index.html#library-043)：只调用一次的接口可接受 FnOnce，反复调用且允许修改状态的接口需要 FnMut；更强的 Fn 约束会排除本可满足任务的修改状态闭包。 FnMut 调用时通过 &mut self 访问闭包环境。返回类型无法关联这一次 &mut self 的借用，因此闭包不能把这次从自有捕获值借出的引用交给调用者。要返回从调用者数据借出的引用，可以让闭包显式接收引用参数，并让输出引用关联该参数。
- `modeling-058` [枚举元组变体构造器可以作为函数项](index.html#modeling-058)：枚举元组变体在值命名空间定义构造器。只写 Event::Count 得到构造器函数项，可转换为签名匹配的 fn 指针；写 Event::Count(值) 才构造枚举值。 具名字段变体用结构体表达式构造。需要构造回调时，可以用非捕获闭包包装该表达式。
### 标准trait契约

#### 显示与构造

- `traits-036` [Debug 提供开发时的结构化显示](index.html#traits-036)：派生 Debug 要求字段可 Debug，并为 {:?} 提供结构化表示；其输出格式不是跨版本稳定的序列化契约。
- `traits-037` [Display 由类型选择面向读者的表示](index.html#traits-037)：Display的fmt方法控制{}表示，通常手写实现，不承诺解析回原值。Formatter是格式化接收端，fmt::Result表达成功或格式化错误；本例原样返回write!产生的结果，不在此系统展开错误恢复。
- `traits-072` [自定义 Debug 输出脱敏字段](index.html#traits-072)：为类型手动实现 Debug 可以控制 {:?} 输出；敏感字段可以在自定义实现中替换为固定占位文本。 派生 Debug 逐字段使用各字段类型的 Debug 实现，不会根据 password 等字段名自动隐藏内容。可为敏感字段的类型手写 Debug，让外层派生实现复用脱敏格式。 脱敏只影响 Debug 输出；显式业务读取方法仍可返回真实值。
- `traits-038` [Display 自动带来 ToString](index.html#traits-038)：标准库为实现 Display 的类型提供 ToString 的 blanket impl；通常实现 Display 即可获得 to_string，无需另写冲突实现。
- `traits-035` [Default 提供约定的初始值](index.html#traits-035)：Default::default 构造类型约定的默认值，结构体派生实现要求并依次使用每个字段的 Default；枚举派生要求用 #[default] 标出一个单元变体，带数据变体即使字段可 Default 也不能直接标记。默认值不等同于业务上的有效值或任意类型的全零表示。
- `traits-063` [newtype 建立本地的新类型身份](index.html#traits-063)：单字段 tuple struct 创建与内层不同的新类型，不能直接混用；包装外部类型后可为本地 wrapper 实现外部 trait，需显式解包或转换。
- `traits-048` [AsRef 借出已有数据的视图](index.html#traits-048)：AsRef<T> 提供廉价且不失败的 &T 视图，适合借出一个字段；as_ref 不转移所有权。标准库也没有为任意 T 自动提供 AsRef<T> 的反身 blanket impl。
- `traits-064` [newtype 需要显式委托所需行为](index.html#traits-064)：wrapper 不自动继承内层方法或 trait 实现；可只暴露少量固有方法并手写 trait 委托，是否实现 Deref 应根据是否需要指针式转换决定。
#### 复制与派生界限

- `traits-032` [Clone 的重复值不保证独立底层数据](index.html#traits-032)：Clone 显式创建新值，克隆引用仍指向同一数据；实现 Clone 的类型可以自定义复制行为，不能把所有 clone 理解为深拷贝。
- `traits-077` [Clone 派生要求每个字段支持 Clone](index.html#traits-077)：derive(Clone) 为结构体逐字段调用 Clone。字段类型必须满足 Clone；外层产生新值，不代表所有底层数据都独立。 共享引用 &T 实现 Clone，无需 T 本身实现 Clone，结果仍指向原目标。可变引用 &mut T 不实现 Clone，不能通过派生复制独占访问。
- `traits-033` [Copy 必须同时满足 Clone 契约](index.html#traits-033)：Copy 是无自定义复制方法的隐式按位复制能力，要求类型也实现 Clone；Copy 类型的 Clone 行为应与复制一致，且类型不能实现 Drop。 实现 Drop 的类型不能实现 Copy；同时为同一类型实现或派生 Copy 与 Drop 会编译失败并报 E0184。需要显式复制带析构逻辑的值时，保留 Drop 并实现 Clone。
- `traits-034` [字段决定结构体能否实现 Copy](index.html#traits-034)：结构体只有在全部字段都可 Copy 时才可实现 Copy；共享引用字段可 Copy，即使被引用类型不可 Copy，独占引用则不可 Copy。
- `traits-051` [泛型派生可能添加字段不需要的约束](index.html#traits-051)：泛型结构体derive(Clone)可能给T增加字段实际不需要的Clone界限。本例函数指针只需要复制指针，手写Clone不要求其返回类型T可Clone。Default的空容器应用在集合章对应讲解，不声称本例已执行。
- `traits-079` [Copy 派生可能收紧泛型参数条件](index.html#traits-079)：derive(Copy) 为泛型结构体生成的实现会要求相关泛型参数满足 Copy。对只存 &T 的包装，这可能比字段需要的条件更严格；共享引用本身不要求 T:Copy。 手写 Copy 可以只依赖字段真正提供的能力，但仍必须实现 Clone。这里 Clone 返回 *self，与 Copy 的复制行为一致；复制的是引用，不复制底层 String。
- `traits-088` [闭包的 Copy 与 Clone 取决于捕获的值](index.html#traits-088)：本例move闭包捕获i32而实现Copy，可以按值传入两次；另一个move闭包捕获String而实现Clone、不实现Copy。此结论限定本例捕获方式，不表示所有读取String的闭包都拥有String，也不排除它还实现Fn等调用能力。 把非 Copy 闭包按值传入一次后原绑定被移走，再次使用报 E0382；需要复用先调用 clone()。
#### 相等顺序和散列

- `traits-039` [PartialEq 可以定义自己的相等含义](index.html#traits-039)：PartialEq 的 eq 决定 ==，派生实现逐字段比较；手写实现必须保持对称性及适用时的传递性，!= 应与 == 一致。
- `traits-084` [派生 PartialEq 检查所有字段的相等关系](index.html#traits-084)：派生PartialEq要求对应字段都相等。本例相同id、不同label，因此不相等。不要把编译器当前生成的比较副作用调用顺序当跨实现保证；比较顺序若业务可观察，应显式设计接口。
- `traits-040` [Eq 额外承诺自反性](index.html#traits-040)：Eq 是建立在 PartialEq 之上的无方法标记，承诺 a == a；浮点 NaN 不满足这一点，所以浮点类型不实现 Eq。
- `traits-041` [PartialOrd 允许两个值不可比较](index.html#traits-041)：PartialOrd::partial_cmp 返回 Option<Ordering>，None表示不可比较，不能当作Equal。元组按字典序逐项比较，仅前项相等才继续；到达NaN字段时才可能None，前项已经确定大小时不比较后面的NaN。trait实现取决于元素类型，不取决于某次值是否含NaN。
- `traits-042` [Ord 必须给出一致的全序](index.html#traits-042)：Ord::cmp 为每一对值给出 Ordering，并与 Eq、PartialEq 和 PartialOrd 保持一致；编译成功不能证明手写实现满足这些契约。
- `traits-043` [派生顺序按字段和枚举判别值比较](index.html#traits-043)：派生 Ord 对结构体按字段声明顺序做字典序比较；枚举先比较判别值再比较字段，因此改变声明顺序或判别值可能改变排序含义。
- `traits-044` [Hash 必须尊重相等关系](index.html#traits-044)：相等的值必须产生相等散列结果；不能加入让相等值散列不同的数据。只对相等关系使用的字段散列是清楚的充分写法，不是唯一允许实现。不相等值允许碰撞，不固定跨版本散列数值。
- `traits-067` [泛型比较需要约束且只借用操作数](index.html#traits-067)：<、<=、>、>= 要求 PartialOrd，==、!= 要求 PartialEq；比较表达式隐式共享借用两个操作数，不消费 left 或 right。泛型函数可在比较后返回拥有的非 Copy 参数。
#### 转换与运算接口

- `traits-045` [From 适用于不会失败的值转换](index.html#traits-045)：From<T> 表达不会失败、语义无损且保留值含义的转换；可能失败或只是恰好不panic的转换不应据此实现From。标准库具体提供From<u32> for f64：f64::from(n)精确保留所有u32整数值，不只是本次小值；u64到f64则可能丢精度，不能从From通用要求推定任意转换都存在。
- `traits-046` [实现 From 即可获得 Into](index.html#traits-046)：标准库由 U: From<T> 自动提供 T: Into<U>；实现侧通常写 From，接收侧使用 Into<U> 约束并由目标类型确定转换方向。
- `traits-073` [实现 From 不会改变 as 的转换规则](index.html#traits-073)：as 只执行语言允许的转换类别，不调用用户的 From、Into 或 TryFrom 实现。自定义结构体不会因为实现 From 而成为可用的 as 目标。 From<T>::from 按具体实现构造目标值；也可由 From 得到 Into，再通过期望类型选择转换。
- `traits-add-assign` [Add 与 AddAssign 分别返回新值和更新目标](index.html#traits-add-assign)：Add::add按值接收左侧，返回关联Output；AddAssign::add_assign取得左侧可变引用并更新目标。两个trait需分别实现，+可用不自动使+=可用；本例右侧借用Weight不移走extra。
- `traits-086` [为 T 实现 Add 不覆盖引用操作数](index.html#traits-086)：impl Add for Meters使用默认Rhs=Self，覆盖Meters+Meters；它不自动提供引用操作数组合。显式Add<Rhs>可选择其他右侧类型，不能把默认情形泛化为所有Add实现。 标准整数的引用组合可用，是标准库显式提供了引用转发实现（forward_ref_binop），不是语言对引用的自动转换。
- `traits-092` [为自定义类型实现 Neg 让一元负号可用](index.html#traits-092)：为自定义类型实现 std::ops::Neg 后，一元负号 -value 会调用 neg(self)，返回关联类型 Output 指定的结果。 Neg for Offset按值接收self，调用时非Copy输入会移走；在neg函数内部借用不能恢复调用者所有权。要保留原值可显式clone、使用Copy类型，或为&Offset设计Neg实现并传引用操作数。
### 标记类型与方差

- `traits-095` [PhantomData 标记没有实际字段存储的类型关系](index.html#traits-095)：PhantomData<T>是零大小、对齐为1的标记，声明逻辑类型关系，不实际存一个T。它影响泛型类型的检查和方差等规则；Send/Sync与销毁检查在对应线程/资源应用中解释，不把零大小当任意安全保证。
- `traits-100` [PhantomData 与函数指针方差](index.html#traits-100)：PhantomData<fn() -> &'a str> 只把 'a 放在返回位置，因此类型对 'a 协变，可把 Producer<'static> 缩短为 Producer<'a>。 PhantomData<fn(&'a str)>中借用期位于函数参数位置，对'a逆变。当'long覆盖'short时，可把Consumer<'short>用于Consumer<'long>的位置；不允许按协变方向随意缩短。Consumer<'a>到Consumer<'static>的方向本身无需额外'a: 'static，这不把局部文本延长为static。
### 隐藏返回类型与借用对象

#### 匿名泛型和隐藏结果

- `traits-053` [参数位置的 impl Trait 是独立匿名泛型](index.html#traits-053)：两个 impl Trait 参数分别对应独立的匿名类型参数，可以接收不同具体类型；这两个匿名参数不像复用同一个 T 那样要求类型相同，也不能由调用者逐个显式指定。
- `traits-054` [返回位置的 impl Trait 隐藏一种具体类型](index.html#traits-054)：返回 impl Trait 时，函数选择一个固定具体类型并只公开声明的行为；不同分支不能返回不同实现类型来充当同一个返回类型。
- `traits-081` [不同声明的 impl Trait 返回不同隐藏类型](index.html#traits-081)：每个返回位置的 impl Trait 声明都引入一个独立的隐藏具体类型，即使两个函数的隐藏类型恰好相同、公开的 trait 也相同。 同一函数的所有正常返回路径须同型；两个独立返回impl Trait的结果不直接统一。可以用已教枚举或适当的共同借用对象类型处理异构需求，不在此提前使用Iterator或Box。
- `traits-066` [Rust 2024 可精确指定 impl Trait 捕获](index.html#traits-066)：Rust 2024 的返回位置 impl Trait 默认可捕获作用域生命周期；use<...> 限制精确捕获。返回不依赖输入引用的拥有值时，可排除无关生命周期以避免延长借用；声明必须与真实隐藏类型一致。
#### dyn接口与大小界限

- `traits-055` [借用 trait 对象及其父接口](index.html#traits-055)：&dyn Trait 是指向某个实现值的共享引用，调用行为在运行时由实际类型选择；同一个引用绑定可先后指向不同实现类型，而不复制这些实现值。 NamedSound: Sound提供父接口约束，&dyn NamedSound可向上转换为&dyn Sound，仍指向同一实现值。稳定Rust1.86起支持此转换；拥有指针与可变引用转换在相应资源/借用应用中再对照。
- `traits-060` [用 ?Sized 放宽泛型的隐含大小约束](index.html#traits-060)：类型参数默认要求 Sized，T: Trait + ?Sized 配合 &T 可接收 dyn Trait 等动态大小类型；?Sized 只放宽大小约束，不赋予按值存放未知大小值的能力。
- `traits-056` [dyn compatibility 限制可分发的接口](index.html#traits-056)：可用作 trait 对象的 trait 必须满足 dyn compatibility。trait 不能整体要求 Self: Sized，也不能含关联常量；可分发方法不能带类型参数，也不能在接收者之外使用 Self。生命周期参数本身不因此被禁止。
- `traits-057` [dyn trait 也要固定关联类型](index.html#traits-057)：普通关联类型不会直接禁止 trait 对象，但使用 dyn Trait 时需指定关联类型，如 dyn Source<Item = u32>；这不同于被排除的泛型关联类型。
- `traits-058` [Self: Sized 可排除一个对象不可调用的方法](index.html#traits-058)：在不兼容的关联函数或方法上加 where Self: Sized，可将该成员排除在 trait 对象的可调用接口之外；满足其余条件的 trait 仍可用于 dyn，具体类型仍能调用被排除的成员。
- `traits-059` [按异构需求选择静态或动态分发](index.html#traits-059)：泛型与 impl Trait 保留具体类型并进行单态化，dyn Trait 擦除具体类型并动态分发；固定类型调用与同一数组容纳不同实现是不同需求，不能仅凭一次计时比较优劣。
- `traits-061` [trait 对象的生命周期约束内部借用](index.html#traits-061)：dyn Trait + 'a 限制对象实现值内部引用的有效期，与外层引用的借用期是不同关系；借用位置常能推断对象生命周期，不能因此假定所有 dyn 对象都是 static。
- `traits-104` [为 dyn Trait 实现 Debug 并区分具体类型](index.html#traits-104)：为dyn Role + '_实现Debug可为借用trait对象提供显示；'_不要求对象内部引用一概static。具体类型仍用自身Debug。Box拥有对象的委托在资源应用中对照。 具体类型按静态分派走自己的 Debug 实现，不受 trait 对象实现影响。
- `engineering-105` [std::any::Any 与 TypeId 做运行时类型识别](index.html#engineering-105)：std::any::Any 为所有 'static 类型提供运行时类型识别；Box<dyn Any>、&dyn Any 可通过 is/downcast_ref/downcast_mut/downcast 检查并取回具体类型。 TypeId 是编译期类型在运行时的唯一标识，可比较；type_name 返回类型名字符串，但仅用于诊断显示，不保证跨编译器版本稳定。

## 06 缺失值、错误与恢复（57 节）

### Option与缺失值

- `modeling-034` [用 Option 表示可能缺少的值](index.html#modeling-034)：Option<T>具有Some(T)与None两个变体，T是内部值类型；单独None无法推断T时须给上下文类型，Option<T>不能直接当作T。内建整数的checked_add返回Option<该整数类型>：数学和可表示时Some(和)，越界时None，不回绕、不因该加法越界panic，结果不随普通overflow-checks开关改变。它不扩大整数类型；例如u8的成功或越界都明确保留为Option<u8>。
- `modeling-035` [匹配 Some 与 None 后取得值](index.html#modeling-035)：从 Option<T> 取得 T 需区分 Some 与 None；按值匹配 Some 会按 T 的移动或复制规则取得内部值，None 分支没有 T 可用。
- `modeling-036` [借用 Option 而保留原有值](index.html#modeling-036)：as_ref 与 as_mut 把借用的 Option<T> 投影成 Option<&T> 与 Option<&mut T>，可匹配或修改内部值而不移走原 Option。
- `modeling-037` [明确 unwrap 和 expect 的失败条件](index.html#modeling-037)：unwrap 与 expect 按值取得 Some 内部值，遇到 None 会 panic；expect 只为 panic 添加预期说明，不提供可恢复的缺值分支。
- `modeling-052` [NonZero 类型把零值排除在类型之外](index.html#modeling-052)：NonZeroU16/NonZeroUsize只表示非零整数。new(0)返回None，非零返回Some；get取回内部整数。固定非零分母排除除零，但其他运算条件仍需检查。Option的存储表示对照在布局章讲解，不把本机Option<u16>大小当标准保证。
- `errors-copy-view` [从可选引用复制或克隆出拥有值](index.html#errors-copy-view)：Option<&T>::copied在T:Copy时复制所指值，cloned在T:Clone时克隆所指值，返回Option<T>。None仍为None，原来源不移走；它们是Option方法，不是Iterator同名适配器。Option<&mut T>也可复制所指Copy值，不代表可变引用本身Copy。
### 可选状态的缺省与更新

- `modeling-038` [为 Option 选择立即计算或延迟计算的备用值](index.html#modeling-038)：unwrap_or和or的备用实参在调用前求值。unwrap_or_else和or_else接收可调用值（具名函数或闭包），只在None时调用；or与or_else保留Option外层。
- `modeling-039` [取走或替换 Option 中的值](index.html#modeling-039)：take 与 replace 通过可变借用返回原 Option 值，并分别把槽位留下 None 或新的 Some；移动的是返回的旧值，原槽位仍有效。
- `resources-001` [get_or_insert_with 只在缺失时建立值](index.html#resources-001)：get_or_insert_with只在None时调用构造函数，填入Some并返回内部值的可变借用；已有Some时保留值、不调用构造函数，仍返回内部可变借用。
- `modeling-073` [Option::insert 替换旧值并返回可变引用](index.html#modeling-073)：Option::insert 无论原来是 None 还是 Some，都写入新值并返回指向新值的 &mut T；原来的 Some 值被丢弃并立即析构。 Option::get_or_insert_with 只在 None 时调用构造函数插入，已有 Some 时保留原值并返回其可变引用。
### 可选值的变换与组合

- `modeling-040` [用普通函数转换 Some 的内部类型](index.html#modeling-040)：Option::map只对Some调用转换函数，返回Option<U>，None保持None且不调用。具名函数和闭包都可作为转换；map按值接收Option，非Copy载荷可能移动。
- `modeling-075` [借用 Option 后 map 仍由返回值决定内部类型](index.html#modeling-075)：Option::map 按值消费 Option，Some 时对内部值应用闭包并返回 Some(新值)，None 时直接返回 None 且不调用闭包。 需要保留原Option时，as_ref/as_mut先得到Option<&T>或Option<&mut T>；再map的输出为Option<U>，U由转换函数返回类型决定。本例返回长度，所以是Option<usize>，不是Option<&String>。
- `resources-003` [用 filter 拒绝不满足条件的 Some](index.html#resources-003)：Option::filter 对 Some 内部值的共享引用执行谓词，不通过则返回 None。filter 只决定是否保留原值，不变换值的类型，也不对 None 调用谓词。
- `traits-094` [Option::is_some_and 消费自身与 is_none_or](index.html#traits-094)：is_some_and按值接收Option，Some时调用谓词，None返回false。is_none_or的None为true且不调用。按值接收会移动非Copy的Option<String>，但Copy的Option<i32>仍可复制复用；不能泛称所有调用后原绑定不可用。 Option::is_none_or(self, f) 在 None 时返回 true 且不调用闭包，Some 时调用闭包返回其结果；需要保留原 Option 时先用 as_ref()。
- `modeling-072` [Option<Option<T>> 区分缺失与空值与 flatten](index.html#modeling-072)：Option<Option<T>> 的 is_some 只反映外层；匹配 None、Some(None)、Some(Some(v)) 三种情形才能区分缺失与存在但为空。 Option::flatten 把 Some(inner) 展开为 inner，None 保持 None，因此 Some(None) 与 None 都变成 None，丢失存在但为空的信息。
- `resources-002` [用 and_then 串联可能缺失的步骤](index.html#resources-002)：当后一步返回 Option 时，and_then 直接返回该 Option，避免 map 产生嵌套 Option；前一步为 None 时短路。
- `modeling-060` [Option::xor 只保留恰好一项 Some](index.html#modeling-060)：Option::xor 消耗两个 Option。恰好一项是 Some 时返回该项；两项都为 None 或都为 Some 时返回 None。 它只检查是否存在，不比较内部值，也不要求 PartialEq。返回 None 本身不能区分未提供输入与同时提供两个输入。
- `modeling-063` [Option 的 zip 与 unzip 不能恢复单侧输入](index.html#modeling-063)：Option::zip 仅在两边都是 Some 时得到 Some((T,U))；任一侧 None 都得到 None。它按值接收两个 Option。 Option<(T,U)>::unzip 把 Some 中的成对数据拆成两个 Some，把 None 拆成两个 None。zip 已丢失单侧数据时，unzip 无法恢复原先只有一侧 Some 的输入。
### Result与成功失败

- `modeling-041` [用 Result 区分成功值与错误值](index.html#modeling-041)：Result<T, E> 有 Ok(T) 与 Err(E) 两个变体；T 和 E 分别约束成功与错误数据，可用明确类型构造任一结果，不要求自定义错误 trait。
- `modeling-042` [匹配 Ok 与 Err 分别处理数据](index.html#modeling-042)：match Result 必须处理 Ok 与 Err；各分支只取得所属变体的数据，按值绑定非 Copy 数据会移动该数据。
- `modeling-043` [借用 Result 的两个分支](index.html#modeling-043)：Result::as_ref 产生 Result<&T, &E>，Result::as_mut 产生 Result<&mut T, &mut E>。两者都只借用当前分支的载荷，不消耗原 Result。
- `modeling-048` [识别被忽略的 Result 警告](index.html#modeling-048)：Result 标有 must_use，直接忽略函数返回的 Result 会触发 unused_must_use 警告；let _ = operation(); 明确选择忽略本次返回值，这种写法并未处理 Err。
- `resources-026` [unwrap、expect 与 unwrap_err 的取值规则](index.html#resources-026)：unwrap 和 expect 在值为 Some 或 Ok 时取出其中的值，在值为 None 或 Err 时 panic。expect 与 unwrap 的区别只是 panic 信息中多一段说明文字。只有能证明值一定是 Some 或 Ok 时，才适合使用 unwrap 或 expect。 Result::unwrap_err 在 Err 时取得错误值，遇到 Ok 时用 Debug 格式化成功值并 panic。因此成功类型 T 必须实现 Debug。用 match 或 matches! 检查 Err 分支时，只需要匹配要核对的值。
- `engineering-099` [Result::unwrap 要求错误类型实现 Debug](index.html#engineering-099)：Result::unwrap 在 Err 分支要用 Debug 格式化错误值，因此签名要求 E: Debug；错误类型未实现 Debug 时即使值是 Ok 也编译失败（E0277）。 Option::unwrap 不格式化内部值，对 T 没有 Debug 约束；Result::unwrap_or 直接返回备用值，对 E 也没有 Debug 约束。
- `resources-021` [main 返回 Result 时怎样表示失败](index.html#resources-021)：main 可以返回 Result<(), E>，其中 E: Debug。返回 Ok(()) 时进程以成功状态结束；返回 Err(e) 时，标准库把 e 的 Debug 输出写到标准错误，进程以失败状态结束。失败状态是一个非零值，具体数值由实现决定。
### 成功错误变换与恢复

- `modeling-045` [转换成功数据并保留原错误](index.html#modeling-045)：Result::map 只在 Ok 时调用转换函数，把 Result<T, E> 转成 Result<U, E>；Err 原样传递且不执行成功转换函数。
- `modeling-047` [转换错误数据并保留成功值](index.html#modeling-047)：Result::map_err 只在 Err 时调用转换函数，把 Result<T, E> 转成 Result<T, F>；Ok 的类型和值保持不变。
- `resources-005` [inspect 观察成功值并保留原 Result](index.html#resources-005)：inspect 仅在 Ok 时以共享引用调用观察函数，随后返回原来的 Result；观察回调返回单元值 ()，不会像 map 那样替换成功载荷。
- `resources-006` [inspect_err 保留错误值并记录上下文](index.html#resources-006)：inspect_err 以共享借用观察 Err 后返回原 Result，既不把错误转换成成功，也不更改错误类型；实际恢复仍需显式处理。
- `modeling-079` [unwrap_or_else 的备用闭包参数：Result 带错误，Option 不带](index.html#modeling-079)：Result::unwrap_or_else 的备用闭包接收一个参数，类型是错误类型 E；Ok 时不调用闭包。 Option::unwrap_or_else 的备用闭包不接收参数；闭包实参仍在方法调用前准备，Some 时不调用备用闭包，只有 None 时才执行闭包体。
- `errors-default-loss` [默认提取可能把失败与真实空值合并](index.html#errors-default-loss)：Result::unwrap_or_default在Ok时取得成功值，在Err时丢弃错误并取T::default()，要求T:Default。String默认值为空文本，失败与真实空结果可变成同一值；不需要E:Debug，也不是重试或错误恢复。
- `resources-007` [用 and_then 串联可失败计算](index.html#resources-007)：Result::and_then 的后一步返回 Result，前一步 Err 会短路，后一步须使用相同错误类型。用调用记录验证失败后不继续执行。
- `resources-008` [用 or_else 按错误类型选择恢复方式](index.html#resources-008)：Result::or 对任意 Err 采用右侧 Result，保留原 Ok；右侧参数先求值。or_else 仅在 Err 时调用闭包，可按错误分类恢复并改变错误类型。io::ErrorKind::NotFound 表示目标不存在，不包含 PermissionDenied 等其他失败。
### 缺失失败的层次转换

- `modeling-044` [把 Result 的指定分支转成 Option](index.html#modeling-044)：ok 与 err 按值把目标分支转为 Some，把另一分支转为 None，并丢弃另一分支所携带的数据。
- `modeling-046` [给缺失的 Option 补上错误值](index.html#modeling-046)：Option::ok_or(error) 把 Some(T) 变为 Ok(T)，把 None 变为 Err(error)；error 实参会预先求值，成功时也会被构造。
- `resources-004` [用 ok_or_else 把缺失变成错误](index.html#resources-004)：ok_or_else 把 Some 转成 Ok、None 转成 Err，并仅在 None 时构造错误；ok_or 的错误参数在调用前求值。用计数区分急切参数与惰性闭包。
- `resources-009` [用 transpose 调整可选失败值的层次](index.html#resources-009)：Option<Result<T, E>>::transpose 交换两层：None 变为 Ok(None)，Some(Ok(v)) 变为 Ok(Some(v))，Some(Err(e)) 变为 Err(e)。缺失与失败仍是两种不同的状态。Result<Option<T>, E> 的 transpose 是反向变换。
- `resources-010` [as_deref 从 Result 借出 Deref 目标](index.html#resources-010)：Result<String,String>::as_deref共享借读当前分支，得到Result<&str,&String>。成功值借为String的标准文本视图，错误仅借String本身；不移动原Result。完整Deref目标规则在资源章展开。
- `resources-077` [as_deref 把 Option 中的拥有值投影为目标引用](index.html#resources-077)：Option<String>::as_ref得到Option<&String>，as_deref得到Option<&str>，借出String的标准文本视图。二者都不移走原String；完整泛型Deref目标规则在资源章展开。 两种方法均保留原 Option 的所有权，None 仍对应 None。期望 Option<&str> 不会自动把 Option<&String> 逐项解引用；可以显式 map 内部引用。
### 问号与可失败转换

- `resources-011` [在 Result 函数中用问号提前返回](index.html#resources-011)：对 Result 使用 ? 时，Ok 取出成功值并继续执行下一句；Err 从所在函数提前返回，函数内后续语句不再执行。? 的效果等同于对 Result 做 match。
- `resources-012` [Option 的问号不能自动转成 Result 错误](index.html#resources-012)：在返回 Option 的函数中，对 Option 使用 ? 时，None 会直接成为函数的返回值。在返回 Result 的函数中，None 没有对应的错误值，所以必须先用 ok_or_else 等方法把 Option 变成 Result，再使用 ?。 在返回 Option 的函数中，对 Result 使用 ? 不能把 Err 转成 None，会报 E0277；可以先用 .ok() 把 Result 转成 Option，再用 ? 传播 None。
- `traits-047` [TryFrom 用 Result 保留转换失败](index.html#traits-047)：TryFrom返回Result<Self,Self::Error>，关联Error由具体实现选定；TryFrom<T> for U自动提供T:TryInto<U>。反身或已有Into方向的TryFrom可使用Infallible错误。可失败转换不应再在同方向实现From，否则可能与标准实现重叠。借用文本解析在文本应用中另讲。
- `traits-103` [反身 From 已由标准库实现](index.html#traits-103)：标准库提供From<T> for T，反身转换直接返回输入值。再为同一类型手写From<Self>会与之重叠报E0119。它不自动克隆，非Copy输入仍按值移动。
- `traits-091` [实现 FromStr 使用自定义关联错误类型](index.html#traits-091)：str::parse 调用目标类型的 FromStr 实现，错误类型是关联类型 Self::Err；实现者决定解析规则与错误分类。 FromStr::from_str 不会自动跳过空白，前后空白或不匹配的前后缀由实现自行拒绝。
- `control-058` [闭包里的 ? 只从闭包返回](index.html#control-058)：闭包里的 ? 在失败时只从闭包返回 None/Err，本例外层接收闭包结果后继续执行；外层若自己再使用?或return，仍可能向外传播。这与闭包内return的目标只属于本次闭包调用一致。 闭包的返回类型由显式标注、闭包体和使用上下文决定，不自动继承外层函数返回类型。此处闭包返回Option<i32>，?在Some时取i32，None时返回闭包的None；最后需再用Some包装成功值，不把取出的i32当作Option。
- `resources-013` [用错误枚举保留不同失败原因](index.html#resources-013)：错误 enum 用不同变体区分失败原因，变体还可以保存相关的数据。调用者按变体选择处理方式，不需要解析错误字符串。
- `resources-014` [为错误实现面向使用者的 Display](index.html#resources-014)：实现 Display 后，{} 按 fmt 中写入的文字显示错误；{:?} 按 Debug 显示。fmt 只负责生成文字，不修改错误数据，文字也不表示错误的类别。
- `resources-016` [用 From 定义底层错误到业务错误的转换](index.html#resources-016)：为业务错误实现 From<底层错误> 后，可以用 from 或 into 把底层错误转换成业务错误，并把原错误保存到变体中。From 只转换值，不会失败，也不改变控制流。
- `resources-017` [问号通过 From 统一不同错误类型](index.html#resources-017)：标准Result的?在错误类型不同时用From<源错误> for 返回错误转换，然后从当前函数提前返回；方向相反的From不能代替。相同错误类型由反身转换支持。
- `control-062` [闭包里的问号与错误类型转换](index.html#control-062)：闭包里的 ? 失败时只从闭包返回，不结束外层函数；闭包返回类型决定 ? 使用的 From 转换目标错误类型。 Result的?通过From把源错误转成当前函数/闭包的错误类型。本例ParseIntError没有到String的From，可用map_err显式转换；也可选择合适错误类型或实现适当From，不将map_err写成唯一合法修法。
### 错误链与业务上下文

- `resources-015` [用 Error::source 保留底层错误链](index.html#resources-015)：实现 std::error::Error 的类型必须同时实现 Debug 和 Display。source 默认返回 None；包装错误需要覆盖 source，返回底层错误的共享引用。Display 文案和结构体字段都不会自动成为错误链。
- `resources-018` [错误传播不等于恢复或添加上下文](index.html#resources-018)：?不会自动读取调用处字段名或输入来生成上下文；需要时由map_err或自己的错误转换显式加入。?可能调用自定义From，不表示自定义转换不能添加自己的信息，也不自动恢复。source显式保留底层原因。
### 断言panic与恢复边界

- `resources-028` [assert 与 debug_assert 的启用条件不同](index.html#resources-028)：assert! 在所有构建配置中都求值条件。debug_assert! 由 debug_assertions 配置控制：配置为 false 时，debug_assert! 连条件表达式都不求值。必须执行的代码不能放在 debug_assert! 的条件中。 直接调用 rustc 时，未指定优化或调试断言选项的默认情况启用调试断言；只加 -O 时默认关闭。-C debug-assertions 可显式改变该行为。 未覆盖 Cargo 配置时，cargo run 使用 dev profile，默认启用调试断言。cargo run --release 使用 release profile，默认关闭调试断言。debug_assert_eq! 与 debug_assert_ne! 同样受这个设置控制。
- `resources-065` [assert! 何时计算消息参数](index.html#resources-065)：普通 assert! 在调试构建和发布构建中都会检查条件。只有条件为 false 时，宏才计算自定义错误消息里的格式化参数。
- `resources-029` [catch_unwind 只捕获展开的 panic](index.html#resources-029)：catch_unwind 执行一个闭包：闭包正常返回时，catch_unwind 返回 Ok(返回值)；闭包 panic 并展开时，catch_unwind 返回 Err(panic 载荷)。catch_unwind 不能捕获 abort。panic 发生时，panic hook 先运行，然后才开始展开。
- `resources-030` [UnwindSafe 约束捕获后仍可见的状态](index.html#resources-030)：catch_unwind 要求闭包实现 UnwindSafe。这个约束提醒：panic 之后，闭包修改过的外部状态可能不再满足程序的不变量。AssertUnwindSafe 表示作者已经检查过这种风险；它不会恢复状态，也不增加内存安全保证。
- `resources-031` [abort 不展开也不保证析构](index.html#resources-031)：process::abort 直接结束进程，不展开调用栈。panic 策略为 abort 时，panic 同样直接结束进程。这两种情况下，都不能依赖 Drop::drop 或 catch_unwind 完成清理。

## 07 文本、集合与迭代（164 节）

### 数组与切片

#### 拥有数组与构造

- `ownership-036` [数组整体赋值：元素类型决定复制或移动](index.html#ownership-036)：固定长度数组只有元素类型为 Copy 才是 Copy。整数数组整体赋值会复制，原数组仍可读；含 String 的数组会整体移动。长度固定不等于可以复制。
- `ownership-038` [数组元素：借用、克隆与按值解构](index.html#ownership-038)：数组索引不能直接移出非 Copy 元素。只读时借用，需要独立副本时 clone；拥有固定数组时也可用 let [a, b] = values 按值解构，移动各元素。
- `library-100` [数组 map 移动元素，each_ref 借出每项引用](index.html#library-100)：数组自己的 map 按值接收 [T; N]，闭包接收每个 T，返回相同长度的 [U; N]。它与 Iterator::map 是不同接口。 each_ref 借用数组，得到 [&T; N]。再对这个引用数组调用 map，只移动引用项，不移动原数组中的 String。
- `library-129` [array::from_fn 按索引构造定长数组](index.html#library-129)：std::array::from_fn 接收一个以 usize 索引为参数的闭包，按目标数组类型 [T; N] 的长度 N 逐项调用闭包构造元素。 from_fn 的结果保持数组类型与固定长度；闭包可以捕获外部变量，map 对数组逐元素变换仍返回同长度数组。
#### 借用视图与安全拆分

- `ownership-039` [切片是半开区间的借用视图](index.html#ownership-039)：&array[start..end] 借用半开区间，不复制元素。切片从零计索引，长度为 end-start；省略起点或终点分别表示 0 或源长度。len..len 是合法空切片，越界或反向范围会 panic。
- `ownership-041` [可变切片的修改作用于原数组](index.html#ownership-041)：&mut array[start..end] 借用原数组选定区间，经切片写入会改变对应元素；切片不是独立拥有的新数组。
- `ownership-043` [split_at_mut 返回可同时使用的两片](index.html#ownership-043)：普通范围索引不能证明同一数组的两次可变借用互不重叠。需要同时操作两边时，用 split_at_mut 返回不重叠的两片；分割点允许等于长度，超过长度会 panic。
- `ownership-066` [目标类型决定引用强制转换的位置](index.html#ownership-066)：显式类型的绑定和函数参数提供目标类型，允许把数组引用隐式转换为切片引用；不复制元素。普通绑定推断仍保留具体数组引用类型，不会为后续赋值主动改成切片类型。
- `library-128` [slice::split_first 与 split_last](index.html#library-128)：slice::split_first 在空切片返回 None，非空时返回 Some((&first, rest))，其中 rest 是去掉首项后的子切片；单元素切片的 rest 为空切片。 slice::split_last 对称地返回最后一个元素与前面部分；两者都只借用原切片，不复制或移动元素。
- `library-102` [split_at_checked 用 Option 表示切片拆分越界](index.html#library-102)：slice::split_at_checked 在位置不超过 len 时返回 Some((左片, 右片))，两片是对原切片的共享引用；位置大于 len 时返回 None。 位置 0 与 len 都有效，一侧为空。它不因索引越界 panic，与 split_at 的错误处理方式不同。
### Vec构造与状态

#### 构造与初始化

- `library-015` [Vec 的长度与容量含义不同](index.html#library-015)：Vec<T>是可增长的同类型序列。len统计已初始化元素，capacity表示无需重新分配可容纳的元素数；with_capacity只预留至少指定容量，不创建元素。不能据capacity索引。clear移除全部元素、长度变零且保留容量。
- `library-114` [vec! 重复形式按运行期数量创建元素](index.html#library-114)：vec![value; count] 创建恰好 count 个元素，count 可以是运行时确定的 usize。元素表达式只求值一次，然后被克隆或复制到其余元素；元素类型必须满足 Clone。 vec![a, b, ...] 逐个列出元素，各表达式按书写顺序分别求值。两种写法都能建立 Vec，但求值次数不同。 数组的 [value; N] 重复形式要求 N 是编译期常量，而 vec! 的重复数量可以是运行时值。
- `collections-empty-default` [空Vec的Default不要求元素Default](index.html#collections-empty-default)：Vec<T>::default是空Vec，不构造T。Queue<T>含Vec<T>时手写Default可不要求T:Default；derive(Default)却会为泛型参数添加Default界限。
#### 元素借读与长度变化

- `library-016` [Vec 尾部入栈与空栈出栈](index.html#library-016)：push 在尾部添加元素，pop 移出最后一个元素并返回 Option<T>；空 Vec 的 pop 返回 None，成功取出后长度减少。
- `library-017` [Vec 借用元素时显式处理越界](index.html#library-017)：get返回Option<&T>，get_mut返回Option<&mut T>；越界返回None，索引越界panic。first是首项get(0)用途，空容器None；copied/cloned取拥有值已有06规则。活跃元素借用不能与Vec的可变操作交叠，不依本次实际重分配决定。 as_mut_slice 借用 Vec 的整段已初始化元素，返回 &mut [T]；修改切片元素就是修改原 Vec。引用活跃时不能另用 Vec 修改或重分配缓冲，切片的长度也不提供追加容量。
- `collections-resize` [resize_with只为新增位置调用构造](index.html#collections-resize)：resize_with增长时为每个新增位置调用闭包；相同长度不调用，缩短移除尾部元素。不根据capacity决定调用次数。
### 迭代器起步

#### 推进与输入所有权

- `library-044` [next一次推进并返回可选Item](index.html#library-044)：Iterator的关联Item指定每项类型，next通过&mut self推进，返回Option<Item>。Some携带本次项，None表示本次无项。一般Iterator不保证永久None；数组迭代器耗尽后没有更多项。
- `library-045` [iter、iter_mut 与 into_iter 的所有权](index.html#library-045)：Vec::iter产生&T，iter_mut产生&mut T，拥有Vec的into_iter产生T并消费Vec。对引用调用into_iter不等于消费拥有集合；for通过IntoIterator取得迭代器。 直接把不可Copy的&mut切片变量传for会移动引用；需要保留该引用时写view.iter_mut()或&mut *view作短暂重借用。此规则应用已教重借用，不因引用目标是数组就Copy。
- `control-057` [for 模式解出引用与 Copy 值](index.html#control-057)：for x in &arr 的 x 是 &T，for x in &mut arr 的 x 是 &mut T；引用模式&x / &mut x在x按值取得整个元素时需要Copy；使用&_忽略非Copy元素不移动它，不能把限制推广到所有引用模式。 非 Copy 元素不能通过 &x 从共享引用移出，报 E0507；需要所有权时按值遍历或使用引用。 for 的 pattern 决定绑定类型与可变性：&mut x 绑定得到复制值，修改要写 for x in &mut arr 再解引用。
#### 惰性转换与最小收集

- `library-046` [适配器只在消费时推进](index.html#library-046)：map 等适配器创建时不执行逐项转换，next、for 或终结操作才驱动计算；只消费前缀时，后续元素的闭包调用也不会发生。
- `collections-collect` [用目标类型收集迭代项](index.html#collections-collect)：collect消费迭代器，通过目标的FromIterator构造结果；Vec保当前流顺序和重复项。未能推断目标时需注解或collect::<Vec<_>>()，不自动改变已确定Item类型。
- `library-058` [copied 与 cloned 将借用项变为拥有值](index.html#library-058)：copied 把 &T 转为 T 且要求 T: Copy，cloned 则调用 Clone；直接 collect 一个引用迭代器得到的仍可能是引用集合，不会隐式克隆元素。Option<&T>::cloned是另一个具体方法，要求T: Clone：Some(&value)得到Some(value.clone())，None仍为None，结果为Option<T>。它不移动来源，得到的值是否共享底层数据仍取决于T的Clone实现。
### 迭代变换

#### 变换筛选与展开

- `library-047` [map 按值接收当前 Item](index.html#library-047)：map 的闭包取得当前 Item 并产生新的 Item；输入是 &T 时只移动引用，输入是拥有的 T 时可以移出其内容，元素数量与源一一对应。
- `library-048` [filter 借用 Item 判断并保留原值](index.html#library-048)：filter 判断函数接收 &Item，满足条件时产出原 Item；源为 &T 时判断参数是 &&T，过滤不会自动把引用变为拥有值。
- `library-049` [filter_map 用 Option 表示保留或跳过](index.html#library-049)：filter_map 的闭包取得 Item 并返回 Option<U>，Some 输出 U、None 丢弃当前项；可以同时变换与过滤，但不保留被丢弃项的失败原因。
- `library-050` [flat_map 将每项展开为零个或多个结果](index.html#library-050)：flat_map 的闭包返回一个可转换为迭代器的值。适配器按外层顺序依次消费每个内层序列。内层没有元素时，适配器继续处理下一个外层元素。
- `library-126` [Iterator::flatten 展开嵌套并丢弃 None/Err](index.html#library-126)：Iterator::flatten 要求 Item: IntoIterator，按项展开后顺序连接所有子迭代器产生的元素。 Option 与 Result 实现 IntoIterator：Some/Ok 贡献一个元素，None/Err 贡献零个元素；collect 到 Result<Vec<_>, E> 在首个 Err 处短路。
#### 前缀位置与连接

- `library-051` [take 限制消费数量](index.html#library-051)：take(n) 最多输出前 n 项，n 为零时不推进源；源不足 n 项时只输出已有项。take 可限制无限输入的输出数量，但不能保证前置 filter 最终能找到足够的匹配项。
- `library-052` [skip 丢弃前缀仍会执行其计算](index.html#library-052)：skip(n) 在开始输出前消费并丢弃 n 项，前缀上的 map 等闭包仍执行；超过有限源长度得到空序列，先 filter 还是先 skip 会改变被跳过的项。 nth(n) 从迭代器当前位置消费并丢弃前 n 项，再消费并返回下一项；缺项时返回 None。每次调用都会推进状态，不是针对原始序列的随机索引。
- `library-065` [by_ref 让消费操作临时借用迭代器](index.html#library-065)：by_ref 返回迭代器的可变借用；对这个 &mut Iterator 使用 take 或 collect 后，仍可继续使用原迭代器。适配器消费的是借用，但已经取走的项不会重新出现。
- `library-053` [zip 在较短输入结束时停止](index.html#library-053)：zip 逐对产出两输入的 Item 元组，任一输入结束就停止且不补齐；空输入使结果为空，不能据结果数量假定另一输入没有额外被推进。
- `library-054` [enumerate 的序号属于当前迭代序列](index.html#library-054)：enumerate从零为当前输出项编号。放在filter前能携带源序号，放在filter后是连续结果序号；它不自动保存原集合索引。
- `library-055` [chain 顺序连接相同 Item 的输入](index.html#library-055)：chain 先产出第一序列再产出第二序列，要求两者 Item 类型相同；空第一序列直接进入第二序列，不负责合并排序或去重。
- `library-093` [skip_while 只跳过开头满足条件的项](index.html#library-093)：skip_while 只在开头连续满足条件时跳过项；遇到第一个不满足条件的项后停止跳过，之后即使再次满足也保留。 filter 会检查所有项并删除所有不满足条件的项，与 skip_while 只跳过前缀不同。
- `library-107` [step_by 按当前输入的位置取样](index.html#library-107)：step_by(step) 从首项开始，随后按步长在输入迭代器中取样。step 必须大于零，零步长会 panic。 上游 filter 改变 step_by 收到的序列和位置。先取样后过滤保留原取样位置，两种顺序可能得到不同的项。被跳过项的精确求值时机不由本例承诺。
#### 停止融合与预读

- `control-059` [while let 链在条件失败时消耗当前项](index.html#control-059)：Rust 2024 的 while 条件支持 let 链：先匹配 let 模式，成功后继续求值 && 后的布尔条件；任一条件失败即退出循环。 next尝试取下一项，Some时该项已取出，随后布尔条件失败也不会放回。None表示本次无项，一般迭代器不保证以后永远None；本例数组迭代器结束后collect只取得剩余项。
- `collections-fused` [普通None与永久结束分开](index.html#collections-fused)：普通Iterator允许None后恢复；fuse在首次None后永久返回None。FusedIterator承诺首次None后始终None，不由某次短输出推断。
- `library-105` [scan 的 None 结束当前遍历，filter_map 跳过当前项](index.html#library-105)：scan 的闭包收到可变状态和当前项，返回Option输出项。下游collect等遍历在它首次返回None时停止；filter_map的None只跳过该输入。 scan本身不必是融合迭代器。当前遍历停止后再次next仍可能产生Some，需永久停止时可用fuse。
- `library-120` [map_while与take_while的停止条件和融合保证](index.html#library-120)：map_while 在闭包返回 None 时结束当前 for/collect 遍历，产生 None 的元素已被取走不返回；但 MapWhile 未实现 FusedIterator，首个 None 之后再调用 next 的行为未指定（1.100.1 实际继续返回后续元素）。 take_while在谓词false后永久停止且失败项已取走；源本次返回None不等于谓词false，之后能否恢复取决于源。只有源Fused时TakeWhile才具有对应FusedIterator实现；需要首次任意None后永久停止可加fuse。
- `library-117` [Peekable 的 peek 与 next_if 消费规则和末尾空段](index.html#library-117)：Peekable::peek可先向底层next取项缓存，但不消费包装器逻辑位置；重复peek读同一缓存。next_if只在谓词true时消费，否则None且缓存项保留；next消费下一逻辑项。 循环按分隔符切分时，连续分隔符产生空段，末尾分隔符也会留下末尾空段。改成只在非空时 push 会同时去掉中间空段和末尾空段。
- `collections-peek-prefix` [预读后决定是否接收边界项](index.html#collections-peek-prefix)：peek可能向底层next取一项缓存，但不推进Peekable逻辑位置；确认接收再next。若先map_while取项再返回None，边界项已经离开底层。
### 迭代消费与能力

#### 累积与全部存在

- `library-056` [fold 从初值按顺序累积](index.html#library-056)：fold 反复将累积值与当前 Item 交给闭包，空输入返回给定初值；非交换运算会体现迭代顺序，累积类型可以不同于 Item。
- `library-095` [reduce 没有初值，空输入返回 None](index.html#library-095)：Iterator::reduce 用首个元素作为初始累积值；没有元素时不调用闭包，直接返回 None。 Iterator::fold 使用调用者提供的初值，空输入直接返回该初值；非空输入按顺序把累积值和当前项交给闭包。 reduce 的闭包返回下一累积值，整体结果是 Option<T>；非空输入得到 Some，空输入得到 None。
- `library-059` [Sum 的输入类型与汇总结果](index.html#library-059)：数值 sum 的空输入结果为零、product 为一，结果类型需推断或标注；整数累积仍受溢出规则约束，不能把空结果或溢出误作未找到元素。 当前标准库的整数Sum实现接收该整数类型本身或它的引用，不提供u16的Sum<u8>。输入Item已经确定时，结果类型标注不转换这些项；需要扩宽累计时，先用map转换每项。自定义Sum允许不同的Self与Item。 未加后缀的整数字面量可以由使用上下文确定类型，这是推断，不是转换已确定的u8项。
- `library-063` [收集 Result 在首个 Err 处短路](index.html#library-063)：collect::<Result<Vec<T>,E>>() 将全体 Ok 收集成 Ok(Vec<T>)，首个 Err 使整体返回该错误并停止推进；空输入为 Ok(空集合)，先前成功值不会随错误一起返回。
- `library-064` [收集 Option 要求每项都存在](index.html#library-064)：collect::<Option<Vec<T>>>() 在全部 Some 时返回 Some(集合)，首个 None 使整体为 None；空输入返回 Some(空集合)，与 filter_map 跳过 None 的语义不同。
- `library-084` [try_fold 失败后继续使用剩余迭代器](index.html#library-084)：try_fold 以可变借用推进迭代器；Result 闭包返回 Ok 时继续累计，返回 Err 时立即短路并返回该错误。触发失败的项已被取出，后续项仍可继续迭代；需要保留部分累计值时，闭包须把累计值放进错误载荷。
- `library-099` [partition 按谓词把元素分入两个集合](index.html#library-099)：Iterator::partition 消耗迭代器，谓词为 true 的元素进入返回元组的第一项，false 的进入第二项。目标集合需要 Default 和 Extend<Item>。 谓词接收 &Item，即使迭代器产生拥有的 String，谓词也只是借读待分类元素；元素随后移入选中的目标集合。 本例目标为 Vec，按迭代顺序追加元素，所以每组保留输入中的相对顺序。换用其他集合时，应按其接口判断顺序，不能把 Vec 的行为推广到所有集合。
#### 查询搜索与比较

- `library-060` [find 返回首个匹配 Item 并停下](index.html#library-060)：find 的判断闭包借用 Item，成功返回原 Item，失败返回 None；只检查到首个匹配项，使用可变迭代器时其后剩余项可以继续读取。
- `collections-position` [查找相对位置与保留原行号](index.html#collections-position)：position从当前剩余迭代器零点计数并消耗匹配项；保留原行号需先enumerate再跳过/查找。find接收&Item，position接收Item。
- `library-061` [any 遇到首个真值就停止](index.html#library-061)：any 将 Item 交给判断闭包，遇到 true 立即返回 true；空输入返回 false，短路之后的项不会进入判断函数。
- `library-062` [all 的空输入结果为真](index.html#library-062)：all 将 Item 交给判断闭包，遇到 false 立即停止；空输入返回 true，若业务要求至少有一个满足项，不能只检查 all。
- `library-119` [Iterator::eq 在首个不等处短路并比较长度](index.html#library-119)：Iterator::eq 逐个比较两侧元素，在首个不等处短路返回 false，同时消耗两侧迭代器；两侧长度不同也返回 false。 zip().all() 只比较到较短一侧，长度不同仍可能为 true；需要比较后继续使用迭代器时先用 by_ref 保留。
- `library-123` [Iterator::cmp 按字典序比较两条迭代流](index.html#library-123)：Iterator::cmp 按字典序比较两个迭代器，返回首个不相等元素的 Ordering；一方是另一方前缀时较短者 Less，两者完全相同返回 Equal。 Iterator::eq 判断两个迭代器产生的元素序列是否完全相等，长度不同或任一元素不等都返回 false。
#### 双端数量与重复

- `library-089` [用 ExactSizeIterator 查询剩余项数](index.html#library-089)：ExactSizeIterator::len 返回准确的剩余项数。返回 impl Trait 的函数需要在签名公开这个约束，调用者才可调用 len。
- `library-103` [size_hint 是剩余数量的界限，count 才是实际计数](index.html#library-103)：Iterator::size_hint 返回剩余项数的下界与可选上界，不是一般意义上的精确长度。None 表示没有已知上界。查询提示不消费迭代项。 filter 的实际产出取决于谓词。输入迭代器有上界，不代表每项都会保留；count 消费迭代器并统计真正产出的项。
- `library-066` [rev 需要双端迭代能力](index.html#library-066)：rev 交换前端与后端取项方向，要求 DoubleEndedIterator；不是每个 Iterator 都能反转，混合 next 与 next_back 时两端共享同一剩余区间。
- `library-115` [rev 放在适配器前后的结果与双端能力](index.html#library-115)：rev 交换迭代器前端与后端的取项方向，不改变元素集合；rev 放在 take/enumerate/filter 之前或之后会改变命中的元素和编号。 rev 要求迭代器实现 DoubleEndedIterator。Take<I> 在 I: DoubleEndedIterator + ExactSizeIterator 时保留该能力，所以 take(2).rev() 可编译；skip_while 以及 filter 之后的 take 不满足该条件，后面接 rev 报 E0277。需要反转时先 collect 到 Vec 等双端容器再 rev。
- `library-096` [max_by_key 与 min_by_key 的并列选择](index.html#library-096)：Iterator::max_by_key 遇到并列最大值时返回最后一个元素。 Iterator::min_by_key 遇到并列最小值时返回第一个元素。 rev 反转迭代顺序后，并列元素的前后关系也反转；需要自定义并列规则时可用 max_by 或 min_by 显式比较。 max_by_key 和 min_by_key 返回 Option<Item>，空迭代器返回 None；本例输入非空，才能用 unwrap 取出选中的记录。
- `library-136` [cycle 无限重复序列，空输入立即结束](index.html#library-136)：cycle需要源迭代器Clone，非空有限源可不断重复。收集前限制消费：take约束产出数但不保证上游及时产出；zip还需要另一侧在有限步内结束，两个无限流zip仍可能无限。 输入为空时 cycle 不产生任何元素，直接结束；单个元素时序列就是该元素的无限重复。
### 文本与编码

#### 拥有文本与借用视图

- `ownership-044` [从 String 取得字符串切片 &str](index.html#ownership-044)：String::as_str 返回指向原字符串内容的 &str 共享引用；str 是字符串切片类型，文本存储仍由源 String 拥有。
- `ownership-045` [用 &str 参数接收两种字符串来源](index.html#ownership-045)：参数为 &str 的函数可以接收字符串字面量，也能接收由 &String 强转得到的字符串切片引用；调用不会取得调用者 String 的所有权。
- `ownership-050` [把 str 转成独立拥有的 String](index.html#ownership-050)：str::to_owned 复制文本为独立 String；新 String 可在来源字符串的作用域结束后继续使用，借用的 &str 则不能。
- `library-006` [push 与 push_str 原地追加文本](index.html#library-006)：push 追加一个 char，push_str 追加借用文本；两者修改同一 String 且不转移输入 &str 的所有权，可能增长容量。String::pop 移除末尾的整个 Unicode 标量值并返回 Option<char>：非空时 Some(取出的 char)，空字符串时 None。不是删除一个 UTF-8 字节，也不保证一次删除整个可见字形。
- `library-007` [加号拼接会消费左侧 String](index.html#library-007)：String + &str 消费左侧 String 并返回拼接结果，右侧只被借用；format! 创建新 String，适合需要继续保留原字符串的拼接。
#### UTF8计数边界与校验

- `library-003` [区分 bytes、chars 与可见字形](index.html#library-003)：bytes 产生 UTF-8 字节，chars 产生 Unicode 标量值；一个可见字形可能包含多个标量值，标准库没有字素簇分割接口。
- `ownership-047` [字符串索引：字节范围与 UTF-8 边界](index.html#ownership-047)：String 和 str 不提供单个整数的字符索引。&text[start..end] 使用字节范围，端点必须在长度内且落在 UTF-8 字符边界；截入多字节字符内部会 panic。
- `ownership-049` [保留字符串切片会延长源的共享借用](index.html#ownership-049)：由 String 取得的 &str 切片还会读取时，源 String 不能执行要求 &mut self 的修改；禁止修改不依赖此次操作是否真的重新分配。
- `library-004` [字符串切片的 UTF-8 边界与原地追加](index.html#library-004)：文本范围按字节定位且两端必须是 UTF-8 边界；get 在越界或边界无效时返回 None，直接范围索引会 panic，不支持整数索引取得 char。 String::extend_from_within 把字符串内的有效字节范围追加到同一个 String 末尾。调用需要可变引用。先用 get 检查范围，在借用结束后再追加，内容无需存进另一个 String。
- `library-133` [split_at_checked 对非字符边界返回 None](index.html#library-133)：str::split_at_checked 在字节位置是合法 UTF-8 字符边界且不超过 len 时返回 Some((左, 右))，落在字符中间或越界返回 None。 str::split_at 要求位置是合法字符边界，落在多字节字符中间会 panic；需要可失败结果时使用 split_at_checked。
- `library-001` [from_utf8 检查字节后借出字符串](index.html#library-001)：str::from_utf8校验借来的字节切片，成功返回指向原字节的&str，不复制；错误含有效前缀位置，非法编码不自动替换。拥有Vec校验与取回字节在下一课说明。
- `library-012` [UTF-8 字符串和字节向量之间转移所有权](index.html#library-012)：String::from_utf8 接收 Vec<u8> 的所有权并验证编码，合法空字节序列得到空 String；失败返回包含原字节的 FromUtf8Error，可以取回字节，不能把错误字节当作 str 使用。 String::as_bytes 借出字节切片，原变量继续拥有 String。String::into_bytes 消耗 String，将原来的字节缓冲区交给 Vec<u8>，过程中不复制内容。获得向量后可以直接修改字节；以后的扩容可能改变缓冲区地址。 String::from_utf8 验证成功后使用原 Vec 的字节缓冲区。验证失败时，FromUtf8Error 保留原向量，into_bytes 按值交回它。
#### UTF16与定位换算

- `library-005` [char_indices给出真实UTF8字节起点](index.html#library-005)：char_indices 返回每个 Unicode 标量值及其起始字节偏移。这个偏移是 UTF-8 字节位置，不是第几个字符；结合下一偏移或文本长度才能取得完整字符切片。
- `collections-utf16-columns` [把UTF16列号转换为UTF8字节边界](index.html#collections-utf16-columns)：UTF16列按代码单元计数，char::len_utf16返回1或2。代理对中间列没有对应UTF8边界；函数分别返回InsideSurrogate或PastEnd，不猜字符每个固定字节数。
- `library-137` [String::from_utf16 解码代理对，孤立代理按 lossy 替换](index.html#library-137)：String::from_utf16 把 UTF-16 码元序列解码为 UTF-8 字符串，遇到未配对的代理码元返回 Err。 String::from_utf16_lossy 把每个未配对的代理码元替换为 U+FFFD，再编码为 UTF-8；替换后字符数与字节数按实际标量计算。
### 文本编辑与解析

#### 原地编辑与替换

- `library-002` [remove 用字节位置取走完整字符](index.html#library-002)：String::remove 的索引必须是有效 UTF-8 字符边界；remove 会删除并返回从该边界开始的一个 char，后续字节位置随文本缩短。索引越界或位于字符中间会 panic。
- `library-086` [insert_str 的位置必须是 UTF-8 字符边界](index.html#library-086)：String::insert_str 在字节位置插入借用文本；位置必须不大于 len 且位于 UTF-8 字符边界，否则运行时 panic。位置合法只说明插入点，不会删除原文本。
- `library-118` [String::drain 的字节范围与字符边界](index.html#library-118)：String::drain按合法字节范围建立借出String的Drain迭代器，迭代项char；collect为String收集被移除文本。正常丢弃Drain会删除全部指定范围，即使未取完；期间不能另外修改原String。 范围落在多字节字符内部时 panic（byte index is not a char boundary），字符串保持原样；可先用 is_char_boundary 检查端点。
- `library-013` [replace 返回新的文本](index.html#library-013)：replace 替换所有不重叠匹配并返回新 String，原文本保留；没有匹配时内容相同，空模式会在每个字符边界匹配。
- `library-014` [小写转换可能改变文本长度](index.html#library-014)：to_lowercase 与 to_uppercase 返回新的 String；Unicode 大小写转换可能一对多，不能假设字节数或标量值数量不变。ASCII 的 "hi".to_uppercase() 得到 "HI"；这些方法不等同于完整 Unicode case folding。 to_ascii_lowercase只改ASCII大写，非ASCII保持原样；不等于Unicode归一化。
- `library-101` [escape_default 与 escape_debug 按不同规则转义文本](index.html#library-101)：str::escape_default 按默认字符转义规则产生迭代器，非 ASCII 字符使用 Unicode 转义。escape_debug 按调试风格转义，保留可打印汉字，转义控制字符和双引号。 它们处理字符串内容，不自行在完整结果外添加包围引号。这些转义迭代器可用 Display 展示，也可收集为字符串。 两种接口对常用控制字符使用相同的短转义：换行写为 \n，回车写为 \r，制表符写为 \t。
- `library-116` [String::retain 逐字符过滤，Vec::retain 按整项决定](index.html#library-116)：String::retain 的闭包收到 char，逐个决定字符去留，可删掉字符串内部的空白字符。 Vec<T>::retain 的闭包收到 &T（String 时为 &String），只决定整条是否保留，不能改写保留项内部字符；标签内部空格原样保留，visited 对每个元素调用一次。
#### 行空白与分隔策略

- `library-008` [按 Unicode 或 ASCII 空白切分文本](index.html#library-008)：split_whitespace 按 Unicode 空白分割且不产生空字段；空输入、连续空白和首尾空白都不会增加词数。这个方法只识别空白，不处理标点，也不执行自然语言分词。 split_ascii_whitespace 只用 ASCII 空白切分，如空格和制表符。U+00A0 是 Unicode 不换行空格，由 split_whitespace 识别为分隔符，使用 ASCII 接口时留在片段中。
- `library-010` [lines 处理换行与末尾空行](index.html#library-010)：lines 去掉 LF 或 CRLF 行结束符；空文本不产生行，末尾单个行结束符不额外产生空行，孤立 CR 不作为行结束符。
- `library-009` [固定分隔符保留空字段](index.html#library-009)：split按每个分隔符切分，首尾和相邻分隔符保留空字段；split_terminator省略末尾的空字段，其余空字段仍保留。空输入用split返回一个空字段，而split_terminator不产生字段。
- `library-109` [用空分隔符按字符边界切分字符串](index.html#library-109)：split 的空字符串分隔符在 UTF-8 字符边界匹配，得到每个 Unicode 标量对应的字符串片段，并保留开头和末尾的空字段。它不在字符内部的任意字节处切开。 空输入用空分隔符仍产生两个空字段；用非空且未匹配的分隔符时，完整输入作为唯一字段。chars 遍历标量，不产生这两个端点空字段。
- `library-130` [split_inclusive 把分隔符留在前一段末尾](index.html#library-130)：split_inclusive 在每个匹配分隔符处切分，并把分隔符保留在前一段末尾；最后没有分隔符的尾部也作为一段输出。 split 保留末尾空字段，split_terminator 去掉末尾空字段；split_inclusive 不产生空的末尾段（末尾分隔符附在最后一段上）。
- `library-104` [rsplitn 从末端拆出有限段数](index.html#library-104)：str::rsplitn(count, pattern) 从末端查找分隔符，按从右到左的顺序给出最多 count 段。最后一段保留剩余所有内容和内部未拆分的分隔符。 splitn 从起始端拆分。count 是最多段数，不是最多分隔符数；两种接口都借出原文本的切片。
- `library-124` [rsplit_once 按最后一个分隔符切一次](index.html#library-124)：str::split_once 按第一个匹配分隔符切开，rsplit_once 按最后一个匹配分隔符切开；两者都返回 Option<(&str, &str)>，无匹配返回 None。 空分隔符匹配字符串开头或结尾，split_once("") 返回 ("", s)，rsplit_once("") 返回 (s, "")。
- `collections-match-direction` [从左右选择不重叠文本匹配](index.html#collections-match-direction)：match_indices/rmatch_indices按各自方向选择不重叠匹配，返回字节偏移和匹配片段。重叠候选时选中的位置可以不同；倒排左扫结果不会重新选匹配。
#### 首尾清理与数字解析

- `library-011` [trim 只移除首尾空白](index.html#library-011)：trim 返回借用的子切片，按 Unicode 空白移除两端而保留内部字符；全空白文本得到空切片，原 String 内容不变。
- `library-122` [strip 系列只删一次，trim_*_matches 反复删](index.html#library-122)：strip_prefix 与 strip_suffix 最多删除一次匹配的前缀/后缀，返回 Option<&str>；不匹配返回 None。 trim_start_matches/trim_end_matches反复删除首尾非空模式匹配，返回&str而不是Option；空字符串模式不改变文本，并非重复strip到不匹配。
- `library-125` [parse 拒绝首尾空白与千位分隔符](index.html#library-125)：整数与浮点 parse 不跳过首尾空白，也不接受千位分隔符或下划线；格式不匹配返回 Err。 超出目标整数范围时parse返回Err，而不是截断或回绕。from_str_radix按指定进制解析字符与范围，不接受源码的0x/0b前缀或下划线；有符号类型接受开头正负号，无符号只接受加号。失败保留在Result，不称为已经解析成功。
- `collections-radix` [先处理数字前缀再选进制](index.html#collections-radix)：整数parse默认十进制，from_str_radix按指定进制校验数字和范围，不自动去掉0x。前缀与严格符号策略由调用者明确选择。
- `collections-nonzero-parse` [文本解析也需满足非零约束](index.html#collections-nonzero-parse)：NonZeroU16的FromStr校验数值与非零约束，0为Err；普通u16允许0。parse不自动创造有效业务值，也不说明Option布局。
- `collections-borrow-fields` [借用字段解析关联输入有效期](index.html#collections-borrow-fields)：TryFrom<&'a str>可将输入借用期关联到Fields<'a>。FromStr::from_str参数借用期不与Self关联，不能据此让结果字段借用任意临时输入；需拥有String字段或显式借用接口。
#### 借用拥有转换

- `traits-097` [ToOwned允许不同的拥有类型](index.html#traits-097)：ToOwned的关联Owned要求能Borrow<Self>，str的拥有形式String；元素T:Clone时[T]的拥有形式Vec<T>。Clone的返回Self与此不同；不要求所有借用形式都是Sized。 Clone要求Self:Sized并返回Self；可Clone类型有同型ToOwned实现。Cow使用ToOwned的拥有形式，具体Cow在后面应用，不把此源未使用的Cow当已演示。
- `library-074` [Cow 在需要修改借用数据时才克隆](index.html#library-074)：Cow 同时表示 Borrowed 与 Owned，读取可沿用借用；to_mut 在 Borrowed 时克隆为拥有值，在 Owned 时直接修改已有值，into_owned 也只在仍借用时克隆。 String::from_utf8_lossy 对合法 UTF-8 借出文本，对非法序列使用替换字符 U+FFFD 并生成拥有型 String。
- `library-121` [from_utf8_lossy 按最大非法子部替换](index.html#library-121)：from_utf8_lossy 按“最大非法子部”替换为 U+FFFD：截断的多字节前缀合为一个替换字符，独立坏字节各自替换一个。 前缀后跟非续字节时只替换该前缀，后续合法 ASCII 原样保留；合法 UTF-8 输入返回 Cow::Borrowed 不复制。
### 顺序容器更新

#### 保序删除与移动

- `library-018` [插入和移除保持其余元素顺序](index.html#library-018)：insert 允许索引等于长度并移动后续元素；remove 要求索引小于长度且保持剩余元素相对顺序，两者在中间操作需要线性移动。
- `library-019` [swap_remove 用顺序换取常数移除](index.html#library-019)：swap_remove 将最后元素填到被移除位置，不保持剩余顺序；索引必须小于长度，适合元素位置没有业务含义的集合。
- `library-020` [retain 根据条件原地保留元素](index.html#library-020)：retain 恰好访问每个原元素一次，并按原顺序保留满足条件的元素；retain 在原 Vec 上删除元素，不产生新 Vec，空 Vec 也不会调用判断函数。
- `library-090` [retain_mut 在筛选时修改元素](index.html#library-090)：正常遍历时，retain_mut 按原顺序给每个原元素提供一次可变引用。返回 true 的元素保留更新后的值及原相对顺序。retain 则给判断函数提供共享引用。
- `library-021` [append 移动全部元素并清空来源](index.html#library-021)：Vec::append 将来源 Vec 的元素依次移到目标尾部并把来源长度变为零；来源容器仍可继续使用，不要求元素实现 Clone。
- `library-098` [split_off 在索引处拆成两个 Vec](index.html#library-098)：Vec::split_off(at) 把 [at, len) 的元素移入新分配的 Vec；原 Vec 保留 [0, at) 的元素和原容量。元素不需要实现 Clone。 at 等于 len 时返回空 Vec；at 等于 0 时移出全部元素，原 Vec 仍保留原容量；at 大于 len 时 panic。 split_off 返回拥有元素的新 Vec。若只需两个引用视图，可使用切片的 split_at；若要取走全部内容和容量，可用 std::mem::take。
- `library-088` [移出或替换 Vec 的一个区间](index.html#library-088)：Vec::drain 和 Vec::splice 都返回移出旧元素的迭代器，期间独占借用向量。提前丢弃迭代器仍移除整个区间。splice 还会插入替换序列，空区间只插入。
#### 空间管理与双端队列

- `library-110` [reserve 为当前长度预留追加空间](index.html#library-110)：reserve(additional) 准备空间，使容量至少为当前 len+additional；已初始化元素和 len 保持不变。已有容量足够时不增长，容量不足时允许多预留，不能把 additional 当作在 capacity 上累加。 reserve_exact 同样保证 len+additional，尽量不额外预留，但分配器可能给更多空间，不承诺结果恰好等于目标。with_capacity 的参数也只是下限。 try_reserve 使用同样的追加容量含义，以 Result 报告容量溢出或分配失败。本例 u16 的 usize::MAX 项已无法满足字节容量上限，直接返回 Err，不申请这一巨大元素区。
- `library-022` [VecDeque 支持队列两端操作](index.html#library-022)：VecDeque 在两端插入和移除，push_back 与 pop_front 组成先进先出队列；空队列移除返回 None，顺序取决于选择的操作端。 with_capacity 只预留空间，最终保留的元素上限需要由调用方控制。
- `library-023` [环形队列的逻辑顺序与存储切片](index.html#library-023)：VecDeque 的逻辑序列可能分为两段，as_slices 返回按顺序拼接的两个切片；make_contiguous 只重新组织存储，不改变逻辑顺序。
- `library-024` [按操作成本选择 Vec、VecDeque 或 LinkedList](index.html#library-024)：默认优先 Vec，频繁两端操作考虑 VecDeque；LinkedList 提供链表拆分和拼接能力，但节点分配与缓存局部性使它通常不比前两者快，不能仅凭插删名称选择。
### 映射与集合

#### 键值查询更新

- `traits-065` [Borrow 对相等和哈希的要求比 AsRef 更强](index.html#traits-065)：Borrow 要求拥有值与借出视图的 Eq/Ord/Hash 行为等价，可支撑集合用借用键查询；AsRef 只承诺廉价引用转换，不具有这些等价契约。
- `library-025` [HashMap相等键插入替换旧值](index.html#library-025)：HashMap::insert 对相等键替换值并返回旧值，首次插入返回 None；替换已有条目时原存储键保留，键相等由 Eq 与 Hash 契约共同决定。
- `library-026` [用借用键查询 HashMap](index.html#library-026)：HashMap<String,V>可用&str查询而不创建String，get返回Option<&V>，缺键时None且不插入。remove同样接受符合Borrow约束的&str，借用键的Hash/Eq须与拥有键一致；存在时删除条目并返回拥有的Some(V)，不存在时返回None。返回旧值不是引用，删除后get再查询此键得到None，集合仍可用。
- `collections-disjoint-map` [一次取得多个不同键的可变引用](index.html#collections-disjoint-map)：get_disjoint_mut检查实际返回的可变引用不重叠，各项为Option<&mut V>，缺键None；重复查询到同一存在键时panic。重复缺失键没有可变目标，本机返回多个None，不能误称它们必panic。两个独立get_mut不能交叠使用同一map的独占借用。
- `library-027` [用 Entry 读取已有值并按需生成默认值](index.html#library-027)：entry 按一个键取得 Occupied 或 Vacant 状态，or_insert 返回已有值或新默认值的可变借用；在该借用有效期间不能再次可变借用 map。 or_insert 在调用前就会计算默认值。or_insert_with 接收闭包，只有键不存在时才调用闭包并插入返回值。
- `library-028` [HashMap 遍历顺序不构成契约](index.html#library-028)：HashMap 的迭代顺序任意且不承诺插入顺序；业务结果需要固定顺序时必须显式排序或选有序容器，不能把某次打印顺序写成标准保证。
- `library-029` [BTreeMap 按键排序遍历](index.html#library-029)：BTreeMap按Ord的键顺序迭代，同键只保存一个值，顺序不取决于插入时间。get(&key)按键查找，返回Option<&V>；get_mut(&key)返回Option<&mut V>，可经引用修改原值。两者缺键时返回None，不插入条目。查询键可用满足Borrow的视图，视图排序须与拥有键一致；这些是BTreeMap的具体接口，不由HashMap同名方法推定。
- `library-030` [BTreeMap 的范围查询有界限条件](index.html#library-030)：range 根据包含或排除的键边界返回有序借用条目；没有命中得到空迭代器，起点大于终点或相等且两端均排除会 panic。
- `library-139` [BTreeMap::split_off 的键归属与可变绑定](index.html#library-139)：BTreeMap::split_off(&key) 把键大于或等于 key 的条目移入新 map，原 map 保留更小的键；key 本身不必存在。 键不必实际存在，例如10/30/50在25处分成10与30/50；不从本次3已存在推必须存在。 split_off 接收 &mut self，要对结果再次切分时，中间变量必须声明为 let mut。
- `library-091` [用 BTreeMap::append 合并两张表](index.html#library-091)：BTreeMap::append 将来源表的条目合并到接收表，并清空来源表。遇到相等键，采用来源表的值。两个表仍可继续使用；移动条目不要求键和值实现 Clone。
- `library-131` [or_insert_with_key 把键传给闭包](index.html#library-131)：Entry::or_insert_with_key 在键不存在时把键的引用传给闭包，用键构造初始值；键已存在时保留原值不调用闭包。 or_insert_with闭包无形式参数，但可捕获外部键信息；with_key提供已进入Entry的键引用，免为闭包另复制键。不是只有with_key才能生成依键值。
- `collections-extract-map` [按条件抽取条目并限制本轮数量](index.html#collections-extract-map)：HashMap::extract_if移出已经访问且满足条件的条目，未访问项保留。take约束产出数量；抽取顺序不保证，不固定取出的具体id。
#### 集合成员与关系

- `library-031` [HashSet 的插入结果表示成员是否新增](index.html#library-031)：HashSet::insert 在新增成员时返回 true、已有等价成员时返回 false，重复插入不替换原成员；需要替换代表值时使用replace。HashSet::remove按等价成员删除，原本存在且实际删除返回true，否则返回false；可借用键查询，Hash/Eq须与成员一致。它修改本集合，之后contains反映删除后的成员状态，不从BTreeSet同名方法推定该契约。
- `library-032` [集合并集交集与有向差集](index.html#library-032)：difference有方向，只保留左独有；intersection保共同成员；union保任一来源的成员且等价项只一次。三者借用来源不修改，HashSet输出顺序不保证；空集合为并集单位元。
- `library-034` [BTreeSet 提供有序成员与范围查询](index.html#library-034)：BTreeSet 依据 Ord 去重并按值排序迭代，range 可在有序成员中选择区间；空命中仍为空，边界有效性与 BTreeMap::range 相同。
- `library-085` [BTreeSet 差集与交集的元素来源](index.html#library-085)：BTreeSet::difference 借用两个集合，按 Ord 升序产出左侧存在而右侧不存在的成员，不修改任一来源；BTreeSet::remove 删除等价成员并返回是否原本存在。差集迭代器仍会使用时，对来源集合的可变删除与其共享借用冲突。 intersection 遍历两个集合共有的等价项。两个元素比较相等但其他字段不同时，返回的引用可来自任一集合。需要指定来源时，遍历所需集合并用另一份集合的 contains 筛选。
- `library-106` [集合子集与无交集回答不同问题](index.html#library-106)：is_subset 判断左集合的全部成员是否都包含在右集合中；is_disjoint 判断双方是否没有共同成员。部分重叠既不是子集，也不是无交集。 空集合是任意集合的子集，也与任意集合无交集。判断全部权限是否满足时，使用 required.is_subset(&granted)。
- `library-112` [HashSet 交集的返回引用来源没有保证](index.html#library-112)：HashSet::intersection 产出两个集合共有的等价项，但返回的引用来自哪一边没有保证。当两个元素按 Eq 相等而其他字段不同时，结果可能带左集合或右集合的代表。 需要固定来源时，遍历指定集合并用另一集合的 contains 筛选；不要依赖 intersection 的返回引用来自哪边。输出顺序同样不固定。
- `traits-093` [跨类型相等需要各方向实现与一致契约](index.html#traits-093)：PartialEq<Rhs>只提供声明方向，反向需另实现。若有双向或比较链，结果必须对称、传递；近似容差不应伪装这些相等保证。此例按精确共同厘米单位比较，u64扩宽避免u32乘100越界。 Vec::contains要求元素PartialEq<Self>，仅跨类型比较不足。本例derive的自比较与跨类型精确换算一致。
- `library-057` [collect 的目标类型决定构造结果](index.html#library-057)：collect 通过目标类型的 FromIterator 消费所有项，必须能推断或显式指定结果类型；收集到集合保留其自身的顺序和去重契约，不保证照搬源容器性质。
### 优先队列

- `library-035` [BinaryHeap 默认优先取最大值](index.html#library-035)：BinaryHeap::peek 借用最大值，pop 移出最大值，空堆均返回 None；默认是最大堆，其优先级由 Ord 定义。
- `library-036` [Reverse 将最大堆改成最小优先](index.html#library-036)：用 Reverse<T> 包装元素会反转 Ord，BinaryHeap<Reverse<T>> 因而先取原值最小的元素；相同优先级没有先进先出保证。
- `library-037` [堆遍历与排序取出是不同操作](index.html#library-037)：BinaryHeap::iter 和 into_iter 不按大小排序；反复 pop 按最大优先取出，into_sorted_vec 消费堆并按升序返回 Vec，不能混淆这三种顺序。
### 分组排序与序列算法

#### 分组与窗口位置

- `library-067` [windows 与 chunks 的分组边界](index.html#library-067)：windows(n) 产生重叠且长度恰为 n 的窗口，chunks(n) 产生不重叠块且末块可以不足 n；n 为零会 panic，空切片没有分组。
- `library-127` [slice::chunk_by 按相邻元素谓词分组](index.html#library-127)：slice::chunk_by 从首元素开始分组，只要相邻两个元素满足谓词就留在当前组，谓词返回 false 时开始新组；返回连续的 &[T] 序列。 chunk_by 保留原顺序并覆盖全部元素，单元素分组也会保留；谓词比较的是相邻元素，不是与组首比较。
- `library-134` [chunks_mut借不重叠块写回原序列](index.html#library-134)：chunks_mut(n) 把可变切片分成不重叠的连续可变子切片，每块长度 n，最后一块可不足 n；n 为 0 时 panic。 每块都是独立的 &mut [T]，可以在同一轮循环中修改；分块修改直接写回原切片。
- `library-135` [rchunks 从末尾向前分组](index.html#library-135)：rchunks(n) 从切片末尾向前按 n 个一组，组按末尾到开头依次产出，不足 n 的组留在最后产出。 chunks从开头向后分组。n>len且输入非空时两者各给一个整片；空片无组，n=0时panic。每块内部仍按原元素顺序，不会逐元素反转。
- `library-132` [enumerate 遍历 windows 的起点下标](index.html#library-132)：windows(k) 产生 n-k+1 个长度为 k 的重叠窗口，k > n 时为空，k == 0 时 panic。 enumerate仍是当前窗口流从零开始的序号；本例windows每次滑动一项、先编号后筛选，所以序号恰等于原切片窗口起点。若先skip/过滤再编号，不保证对应原下标。
#### 排序范围与选择

- `library-068` [稳定排序保留同键记录的相对顺序](index.html#library-068)：sort 保留比较相等元素的原相对顺序，sort_unstable 不提供该保证；两者原地排序并需要全序，不能靠一次运行观察证明不稳定排序会或不会交换等价项。
- `collections-cached-sort` [缓存排序键避免重复计算](index.html#collections-cached-sort)：sort_by_cached_key的键函数至多对每个元素调用一次，保存键再排序；同键记录保原相对顺序。不承诺键函数调用次序。
- `collections-select-nth` [按名次分区不等于全部排序](index.html#collections-select-nth)：select_nth_unstable(k)把排序后位于从0起索引k的元素放到切点（第k+1小），左侧不大于切点，右侧不小于切点，两侧内部不保证有序。k须小于len，重复值可分居两侧。
- `library-069` [浮点排序必须明确 NaN 的比较规则](index.html#library-069)：f64 不实现 Ord，partial_cmp 遇到 NaN 返回 None；sort_by 可使用 total_cmp 建立包含 NaN 与正负零的全序，该顺序的相等含义不同于浮点 ==。 正零与负零用 == 比较时相等。保留一位小数时，负零显示为 -0.0，正零显示为 0.0。若显示规则要求零值统一，可在 value == 0.0 的分支使用正零作为显示值，并保留原样本用于符号判断。
- `library-079` [Ordering 在主条件相等时比较次条件](index.html#library-079)：cmp 返回 Less、Equal 或 Greater，Ordering::then 仅在主比较为 Equal 时采用次比较；组合比较可明确同分顺序，reverse 反转比较方向而不改变相等关系。
- `library-078` [范围边界、contains 和 RangeBounds](index.html#library-078)：Range 是左闭右开，RangeInclusive 包含双端；contains 检查成员关系而不推进范围，反向范围和排除右端的相等范围为空，不把表达式的终点当成最后产出值。 RangeBounds<T> 为半开范围、闭合范围、单边无界范围以及 (Bound<T>, Bound<T>) 提供统一的边界查询。Included 包含端点，Excluded 排除端点，Unbounded 让该侧没有限制。
- `library-113` [RangeInclusive 耗尽后不再包含任何值](index.html#library-113)：RangeInclusive 自身实现 Iterator，next 等消费会推进其状态。耗尽后 contains 恒为 false、is_empty 恒为 true；耗尽后的 start/end 具体值未指定，不要依赖它们。 在消费前克隆区间可以保留原始范围；克隆已耗尽的区间只得到同样耗尽的状态。by_ref 借用原迭代器消费，不复制其状态。
- `library-080` [clamp 先要求合法的上下界](index.html#library-080)：整数 clamp 将结果限制在包含双端的区间，等于边界时保留边界值；上下界倒置会 panic，不能据一次正常返回推断任意边界都合法。
- `library-070` [binary_search 返回命中位置或插入位置](index.html#library-070)：binary_search 要求切片按相同比较规则有序，Ok 是命中索引、Err 是保持有序的插入位置；重复值可命中任一等价项，空切片返回 Err(0)，未排序输入的结果无意义。
- `library-071` [partition_point 找到真前缀的结束位置](index.html#library-071)：partition_point 要求判断结果先全真后全假，返回第一个假项的位置；全真返回长度、全假或空切片返回零，任意未分区输入不能用于推断正确边界。
#### 复制追加与相邻合并

- `library-108` [copy_within 允许源与目标区间重叠](index.html#library-108)：slice::copy_within 把源区间的元素复制到以 dest 开始的相同长度目标区间。源与目标可以重叠，结果像先取出源元素再写入目标。 元素须T:Copy。 源范围须0<=start<=end<=len，dest+源长度不得超过len；越界或反向范围panic。空源可在dest=len处复制零项，不改长度，不把末尾边界一概拒绝。
- `library-138` [copy_from_slice 与 extend_from_slice 的长度规则](index.html#library-138)：copy_from_slice 要求源切片与目标切片长度相等，按元素覆写目标区域且不改变长度；长度不等时直接 panic。 元素要求Copy。 Vec::extend_from_slice将源元素克隆追加到末尾，增长长度并要求T:Clone；数组长度固定，无该方法。这里只对比Vec与数组，不把接口存在范围泛化到所有可变长容器。
- `library-073` [切片原地旋转有合法位移范围](index.html#library-073)：rotate_left 或 rotate_right 按指定数量原地循环移位，位移零或等于长度合法，超过长度会 panic；空切片只允许零位移。
- `library-072` [dedup 只去掉相邻重复值](index.html#library-072)：Vec::dedup 移除相邻连续重复项并保留每组首项；非相邻重复值仍保留，先排序再去重会改变原顺序，不能当作保序全局去重。
- `library-087` [dedup_by_key 只合并相邻的相同键](index.html#library-087)：Vec::dedup_by_key 只删除键连续相同的后续元素并保留每组第一项；dedup_by_key 不记忆更早的非相邻键。先按同一键稳定排序可聚拢相同键，并保留等键记录的原相对顺序；不稳定排序不保证留下原序列最早项。
- `library-092` [dedup_by 先收到待删后项再收到保留前项](index.html#library-092)：Vec::dedup_by 的闭包接收两个 &mut 参数：第一个是待删除的后项，第二个是保留的前项；返回 true 时删除第一个参数。 合并信息必须写入第二个参数（保留的前项）；第一个参数会被移除，修改它的值不会留在结果中。 dedup_by 只合并相邻的重复项；非相邻的相同标签不会被合并。
### 泛型集合与迭代接口

- `traits-071` [切片转定长数组要求长度精确匹配](index.html#traits-071)：&[u8] 转 [u8; N] 的 TryInto 只在切片长度恰好为 N 时成功，并把元素复制进数组。 长度小于或大于 N 都返回 Err(TryFromSliceError)，不会截断多余元素，也不会用零补齐；对 Err 调用 unwrap 会 panic。 直接写 bytes[..4] 会先检查切片范围，越界时 panic；TryInto 则把长度不匹配作为 Result 返回。
- `traits-068` [用 Index 和 IndexMut 提供读写下标](index.html#traits-068)：读取下标使用 Index，赋值位置使用 IndexMut。IndexMut 继承 Index，index_mut 通过 &mut self 返回 &mut Output。泛型需要能写入下标时用 IndexMut 约束，容器本身能被可变借用只是调用 index_mut 的前提。
- `traits-090` [实现 Iterator 的 next 与 IntoIterator 按引用遍历](index.html#traits-090)：实现Iterator需声明Item并提供next；sum/collect是默认方法，但仍须其目标满足Sum<Item>/FromIterator<Item>。Iterator有通用IntoIterator实现，for可使用它；为自定义容器借用需另实现IntoIterator。 for 循环对表达式调用 IntoIterator::into_iter；为 &Bag 实现 IntoIterator 后可以按引用遍历，原值仍可用。
- `collections-intoiterator` [分别为拥有容器和共享引用实现遍历](index.html#collections-intoiterator)：IntoIterator的Item指定每项，IntoIter指定返回的迭代器类型。为Tags与&Tags分别实现，for按实际输入类型选择；共享实现不移走原String。
- `collections-sum` [Sum的结果类型与输入Item可不同](index.html#collections-sum)：Iterator::sum要求结果类型实现Sum<Item>，自定义Sum可以选择不同结果与Item。默认方法存在不免除此界限；空输入结果由具体Sum实现决定。
- `traits-070` [trait 方法返回 impl Iterator 时各实现可选不同类型](index.html#traits-070)：trait 方法可以声明返回 impl Iterator<Item = ...>；每个实现分别选择一个具体的隐藏迭代器类型，调用方只依赖 Iterator 行为。 返回位置impl Trait在trait方法中稳定于Rust1.75。 不同 trait 实现可以返回各自不同的具体迭代器类型；这与单个函数的不同分支必须返回同一具体类型不同。 泛型调用方通过 Source 约束调用 values()，并使用 Iterator 的 sum 等消费方法，无需知道隐藏类型名称或使用 Box。
- `traits-083` [Fn(&str) -> &str 的省略返回与输入同寿命](index.html#traits-083)：Fn(&str)->&str的省略相当于for<'a> Fn(&'a str)->&'a str，需对任意输入借用期提供覆盖该期的返回引用，不强制物理借自输入；'static输出也可满足。 Fn(&str)->&'outer str把返回期关联外层，输入期独立。本例返回局部tag引用的捕获闭包满足后一种，不满足任意输入期的前一种；具体E0597不推广全部不满足场景。
- `traits-085` [GAT 借出 self 数据需要 where Self: 'a](index.html#traits-085)：泛型关联类型（GAT）可以带生命周期参数：type Borrowed<'a> where Self: 'a; 表示对每个满足 Self: 'a 的 'a 选择一个关联类型。 这类关联输出要随本次&mut self借用期选择不同引用类型，普通单一关联类型不能表达该族。trait声明的Self:a是本接口必需良构约束；Words没有内部借用、对所有a满足条件，因此实现别名无需重复，不推广到所有实现。
### 组合实践

- `modeling-054` [配置更新保留未知项和原顺序](index.html#modeling-054)：自编配置任务：按输入行顺序存全部键值，包括未知键。parse拒空键、缺冒号、重复键和去掉正常行结束符后残留的回车，不静默丢行；值允许冒号且保文本。set先校验键和值不含换行、键不含冒号，再原位更新或尾部追加。失败不修改。 Vec条目保顺序，render逐项连接为key:value。空输入为空配置，空行视缺冒号而拒绝；不把此简化格式冒通用配置语法。
- `modeling-057` [改挂上级前检查会不会形成环](index.html#modeling-057)：自编索引树：new建立无环初态，parents仅经校验修改。先检查child/parent有效，再沿拟设置上级链查是否到child，失败不写。最多检查节点数count次，不在损坏有环链上无限等待。 正常内部状态索引有效且无环；parent查询只用于固定已验证索引。本例不实现通用图平台或允许外部直接改parents。成功才写，错误分类保留。

## 08 模块、Cargo、宏与测试（86 节）

### 模块与crate

#### 根与模块树

- `engineering-014` [一个 package 的库与程序是不同 crate](index.html#engineering-014)：同一个 package 的库 crate 和二进制 crate 分别编译。库目标默认沿用包名，把短横线转为下划线。清单中的 [lib] name 可以为库指定另一个名称。二进制通过库目标名访问库的公开函数。
- `engineering-015` [内联模块形成独立命名空间](index.html#engineering-015)：mod 在 crate 内定义一个模块，模块是一个独立的命名空间。两个模块可以定义同名的函数，调用时用模块路径区分。
- `engineering-016` [mod 声明把外部源文件纳入模块树](index.html#engineering-016)：mod parser; 声明一个模块，模块的内容来自 src/parser.rs。只把文件放进 src 目录，文件不会自动参与编译。
- `engineering-019` [use 只为当前作用域引入名称](index.html#engineering-019)：use 在当前作用域中为一个路径绑定名称，不会复制条目。use ... as ... 为路径指定另一个名称。父模块中的 use 不会自动作用于子模块。 同一作用域内，重复显式导入同一短名会冲突。通配导入可以带入重叠候选，使用歧义短名时编译失败，显式导入可选定该短名。
- `engineering-020` [用 crate self 与 super 定位模块路径](index.html#engineering-020)：路径开头的 crate 表示当前 crate 的根，self 表示当前模块，super 表示父模块。模块路径只在编译时使用，与程序运行时的工作目录无关。
- `engineering-110` [module_path! 报告 crate 名与模块路径](index.html#engineering-110)：module_path!给书写位置所在模块的路径，首段为实际crate名。Cargo库默认由包名规范化，但[lib] name可覆盖；二进制由bin目标名确定。此单文件rustc未指定crate-name，取文件stem main，不泛称库总取包名。 嵌套模块的路径以 :: 连接，函数体内调用时报告该函数所在模块，而不是调用点。
#### 公开路径与封装

- `engineering-017` [公开条目的访问仍受路径可见性约束](index.html#engineering-017)：默认条目私有，pub改变被标注条目可见性；跨crate通过原路径调用时，该路径各模块和函数都须可达。pub use可另外建立公开路径，不由函数pub自动公开父模块。
- `engineering-018` [把可见性限制在 crate 或祖先模块](index.html#engineering-018)：pub(crate) 让条目在整个 crate 内可见。pub(super) 让条目在父模块内可见。pub(in 路径) 让条目在指定的祖先模块内可见，路径必须是条目所在模块的祖先。
- `engineering-021` [pub use 为外部 API 提供新路径](index.html#engineering-021)：pub use 把一个条目重新导出到当前路径。即使条目所在的模块是私有的，外部也可以通过 pub use 提供的路径访问这个条目。
- `engineering-022` [公开类型不自动公开 struct 字段](index.html#engineering-022)：pub struct 只公开类型名称，字段的可见性需要单独声明。pub enum 公开时，它的所有变体同时公开。
- `engineering-084` [枚举变体字段共享枚举的可见性](index.html#engineering-084)：枚举变体及其字段共享枚举的可见性，不能为变体或变体字段另加 pub 等可见性限定。 能否访问仍要核对路径；枚举可达时，其变体字段不遵循普通结构体字段默认私有的规则。
- `engineering-089` [结构体更新也要求所有字段可见](index.html#engineering-089)：Type { field: value, ..base } 要求该结构体的全部字段在构造处可见，包括没有显式写出的字段。持有一个合法的 base，并不能绕过私有字段的访问边界。 需要从模块外更新公开配置时，可由定义模块提供方法。方法内部能访问私有字段，返回新值并保留封装。
- `modeling-076` [私有字段加构造器校验维护不变量](index.html#modeling-076)：本例Percent定义在validated模块，字段私有，模块外只可通过公开new构造；new拒越界不返回非法Percent，get公开借读。定义模块自身仍负责不绕过不变量，私有并非自动数值校验。
- `modeling-050` [non_exhaustive 为外部枚举匹配保留未来分支](index.html#modeling-050)：enum 上的 #[non_exhaustive] 允许定义 crate 继续穷尽当前变体，但要求外部 crate 的 match 保留通配分支以接住未来变体。这个枚举属性不禁止外部构造当前公开变体；结构变体自身的同名属性才会另行限制外部结构表达式构造。
- `modeling-068` [跨 crate 的 non_exhaustive 结构体不能直接构造](index.html#modeling-068)：结构体上的 #[non_exhaustive] 限制其他 crate 使用结构体字面量构造（包括带 ..base 的更新语法），报 E0639；定义 crate 内不受限制。 其他 crate 的字段模式必须写 .. 忽略未列出的字段，否则报 E0638；公开字段读取和库提供的构造函数仍可用。
- `traits-030` [外部类型的固有方法与 trait 实现](index.html#traits-030)：不能直接为外部类型实现外部 trait；本地 trait 或符合规则的本地类型可成为合法实现入口，泛型实参的顺序还受未覆盖参数限制。 不带 trait 名的 impl Type 是固有实现。它只能写在定义 Type 的 crate 中。需要为另一个 crate 的类型提供本地方法时，可声明本地 trait、为外部类型实现它，并在调用处让 trait 可见。
- `traits-096` [sealed trait 用私有父 trait 限制外部实现](index.html#traits-096)：sealed trait 模式让公开 trait 以私有模块中的父 trait 作为 supertrait；只有实现私有父 trait 的类型才能实现公开 trait。 私有父 trait 对下游 crate 不可见且无法实现，因此公开 trait 的实现集合被密封在当前 crate 内；同 crate 内类型未实现 Sealed 时尝试实现 Public 会报 E0277。
### 编译期与条件选择

- `control-036` [const fn 的常量调用与普通调用](index.html#control-036)：const fn 声明函数允许在常量上下文求值，但普通调用仍可使用运行时实参；只有调用位置要求常量时，求值才必须在编译期完成。
- `control-044` [用 const 块要求表达式在编译期求值](index.html#control-044)：const { ... }建立常量求值上下文。本例必经的初始化要求编译期求值成功，失败断言导致编译失败；未执行路径中的const块允许求值或不求值，不能一概保证诊断。普通块运行时panic不是同一检查阶段。
- `control-046` [static 与 const 具有不同的存储身份](index.html#control-046)：static项有指定存储位置；同项访问同存储。const表示常量值，各处使用不保证同一存储身份。static初值需常量求值，不可变static读取不赋予修改权限；复制到mut局部只修改局部。
- `control-048` [用原始标识符引用保留关键字名称](index.html#control-048)：r#name 在允许的位置把关键字作为标识符，保留实际名称；Rust 2024 的 gen 等保留字需要这种写法，r# 不改变变量或函数的类型。
- `engineering-008` [同一工具链编译不同edition的crate](index.html#engineering-008)：Cargo.toml 中的 edition 决定 crate 使用哪一套语言规则，不决定编译器的版本。同一个编译器可以编译不同的 edition。
- `modeling-069` [原始标识符写在字段、方法与模式里仍要保留 r#](index.html#modeling-069)：原始标识符 r#name 让关键字作标识符：字段定义 r#type、方法 fn r#match、绑定 r#fn 都合法。访问字段和模式中仍须写 item.r#type、Item { r#type, .. }，省略 r# 会按关键字解析而编译失败。 格式字符串占位符不接受 r# 前缀，{r#fn} 报 invalid format string；关键字变量可直接写不带 r# 的占位符（如 {fn} 捕获绑定 fn），或用位置参数 {} 传入。 字符串字面量里的 r#"..."# 是原始字符串定界符，与原始标识符无关，只是不处理转义。
- `engineering-010` [默认feature与显式选择](index.html#engineering-010)：Cargo feature 可以决定哪些条目参与编译。default 列表决定默认启用项。--no-default-features 关闭默认列表，--features 按名称启用需要的项。#[cfg] 按实际启用的 feature 保留或移除条目。
- `engineering-013` [选择条件编译并检查功能名](index.html#engineering-013)：#[cfg(条件)] 是属性，条件不满足时，被标注的代码不参与编译。cfg!(条件) 是宏，只返回 true 或 false；普通 if 的两个分支都会参与类型检查。 cfg_attr 在条件为真时附加指定属性。条件为假时省略该属性，原条目仍参与编译。 Cargo 把清单已声明的所有特性名传给 rustc 的 cfg 检查。合法但未启用的特性通过检查，条件求值为 false。拼错名字会触发 unexpected_cfgs。设为 deny 时，该诊断阻止编译。
- `engineering-101` [cfg! 宏可用于常量与表达式](index.html#engineering-101)：cfg!(条件) 宏在编译期求值为 true 或 false 字面量，可用于 const 初始化、match 分支和普通表达式。 #[cfg(条件)] 是属性，条件不满足时直接移除被标注条目；cfg! 不删除分支，普通 if 的两侧仍参与类型检查。
### 声明宏

#### 匹配与转写

- `engineering-023` [声明宏分别匹配表达式和语句](index.html#engineering-023)：macro_rules! 的 matcher 匹配语法片段，transcriber 生成仍需通过 Rust 检查的代码。expr 接收表达式，可转写到值位置；stmt 接收语句，let 语句不产生可用于乘法等值位置的表达式。
- `engineering-107` [macro_rules 的 literal 与 expr 片段](index.html#engineering-107)：literal匹配字面量形式（可含数字前的负号），不能匹配2+3或变量。stringify展示输入token文本，字符串字面量通常保引号；不把它当稳定源码序列化契约。 expr按定义edition匹配表达式；本宏用format按Display展示求值结果，生成代码仍需对应类型满足Display，不能因匹配成功跳过类型检查。
- `engineering-024` [宏片段的 edition 与规则匹配顺序](index.html#engineering-024)：宏的匹配规则由宏定义所在的 edition 决定。在 Rust 2024 中，expr 片段可以匹配顶层的 const 块和 _ 表达式；expr_2021 片段保持 Rust 2021 的匹配范围，不匹配这两种写法。 macro_rules! 按声明顺序尝试各规则，采用第一个成功匹配的规则。匹配范围有重叠时，将更具体的规则放在前面可以先识别该输入。
- `engineering-025` [重复匹配把多个实参展开为多个操作](index.html#engineering-025)：宏规则中的 $(...),* 匹配零项或多项，$(...),+ 至少匹配一项。$(...)? 匹配零项或一项，这种重复不能指定分隔符。
- `engineering-026` [宏重复使用 expr 可能重复执行副作用](index.html#engineering-026)：宏规则捕获的 expr 在展开代码中出现几次，就可能被求值几次。如果实参有副作用，副作用也会执行多次。要只求值一次，可以先把实参保存到局部变量中。
- `engineering-092` [宏重复展开要求绑定次数一致](index.html#engineering-092)：匹配中的两个独立重复组可以各自捕获多项。转写将多个宏变量放进同一重复段时，这些变量必须在对应层级绑定相同次数，编译器才能逐次形成结果。 捕获与转写的重复嵌套层级要对齐；共同展开的数量不一致属于编译展开错误。程序尚未运行，没有按短列自动配对的运行时过程。
- `engineering-090` [转发 expr 片段保留不透明的语法结构](index.html#engineering-090)：外层宏捕获 expr 后再转发给另一个 macro_rules!，内层收到的是不透明的表达式语法片段。内层可以用 expr 再接收，但不能把它当作原始 token 用字面量规则拆开匹配。 ident、lifetime 和 tt 是可用字面 token 再匹配的例外。tt 捕获一个 token tree，例如一个字面量或一组带定界符的 token；它的捕获范围与完整 expr 不同。
- `engineering-094` [宏的重复匹配不能靠向前看保留最后一个标识符](index.html#engineering-094)：当前位置存在重复ident与末ident两种选择时，匹配器不任意向前看来决定，报告局部歧义。只有调用输入加符号而matcher结构不分离，不能保证解歧；本例第一规则用明确分号分开，能正常匹配。 需要用不会与重复元素混淆的显式分隔符（如 ;）把最后一项隔开，或调整规则结构。加入可选的重复分隔符（如 $(,)?）不能消除歧义。
- `engineering-100` [宏片段后随记号限制：ty 后不能跟 +](index.html#engineering-100)：macro_rules! 对片段说明符限制后随记号：ty 片段后只能跟 { [ => , > = : ; | as where，不能直接跟 +；expr 片段后只能跟 => , ;，不能直接跟 ?。 使用允许逗号分隔，或让片段位于嵌套matcher末尾，可把外部操作记号隔离。闭合定界符表示该matcher结束，不把它当作ty/expr后随记号列表里的普通token。
#### 名称卫生与导出

- `engineering-027` [宏的文本作用域与导出路径不同](index.html#engineering-027)：macro_rules! 的文本作用域从定义之后开始，可延伸到后续子模块。宏也可通过路径调用。#[macro_export] 将宏导出到 crate 根。 按文本作用域查找同名宏时，后出现的定义会遮蔽同一作用域内更早的定义。子块的同名宏也从定义处起遮蔽外层宏，离开子块后外层定义重新可用。
- `engineering-028` [声明宏的局部绑定不会捕获调用者变量](index.html#engineering-028)：macro_rules采用混合位置卫生性：局部变量/标签按定义位置，普通函数等按调用位置。展开定义的局部绑定不覆盖调用方同名绑定；操作定义位置不可见的调用方局部，可显式传ident或表达式，不泛称所有访问都必须传名称。
- `engineering-057` [声明宏中的函数名从哪里查找](index.html#engineering-057)：macro_rules! 具有混合位置卫生性：局部变量和标签按定义位置查找，普通函数名等其他符号按调用位置查找。$crate 明确指向宏定义所在 crate，不受调用方依赖改名影响；它仍受条目可见性限制。
- `engineering-108` [宏调用与函数调用属于不同命名空间](index.html#engineering-108)：macro_rules! 定义的宏与函数位于不同命名空间：同名宏 answer!() 与函数 answer() 可以共存，带感叹号调用宏、不带感叹号调用函数。 方法调用只在接收者类型的方法集合和 trait 中查找，不会与同名自由函数或宏冲突。
### 标准宏与借用格式

- `engineering-104` [concat! 只接受字面量，运行时拼接用 format!](index.html#engineering-104)：concat在展开期组合字面量，结果&'static str。普通变量/const标识符及算术表达式不是所需字面量；部分内建宏可先展开成字面量，不能泛称任何宏调用形式都非法。 需要在运行时组合变量或动态值时使用 format!（或 push_str），它返回拥有所有权的 String。
- `engineering-095` [include_str! 的路径必须是字面量](index.html#engineering-095)：include_str! 的路径参数必须是字符串字面量，或能在宏展开时产生字面量的内建宏（如 concat!）。类型为 &str 的 const 标识符不是字面量，编译报 argument must be a string literal。 路径相对调用源文件，文件内容在编译期读取并嵌入；运行时工作目录不影响读取结果。
- `engineering-029` [编译期嵌入文件与已有产物](index.html#engineering-029)：include_str在编译时按当前源文件相对路径嵌入文本为&'static str。构建后修改磁盘文件，已有产物不改变；再次构建才采用新输入。
- `engineering-097` [format_args! 借用参数不能逃出作用域](index.html#engineering-097)：format_args! 返回 std::fmt::Arguments，它是借用视图：保存格式片段和对参数/临时值的引用，不拥有数据；在 let 初始化器里可借助临时寿命延长用于当前作用域。 携局部参数或临时借用的Arguments必须满足来源有效期；本实验内块赋值被E0716拒绝，不能说合法编译后已经悬垂。无格式化参数时format_args!("ready")可提供Arguments<'static>，是可返回特例；拥有动态结果用format生成String。
- `engineering-098` [dbg! 返回原值并在 stderr 打印位置](index.html#engineering-098)：dbg! 是返回原值的表达式宏：每个参数只求值一次，在 stderr 打印文件、行号和表达式/值，并把结果作为表达式值返回；多参数返回元组。 dbg在release仍执行，要求参数Debug，按值取得并返回参数；非Copy输入可移动，打印到stderr，不保证整个程序完全无其他影响。当前stdout与诊断分别核对。
### Cargo与构建

#### 版本依赖与工作区

- `engineering-009` [rust-version 声明最低编译器要求](index.html#engineering-009)：Cargo.toml 中的 rust-version 声明这个包要求的最低 Rust 版本。如果当前编译器的版本低于 rust-version，Cargo 拒绝构建。rust-version 只是一个声明，不会安装编译器，也不能证明代码在旧版本上能编译。
- `engineering-011` [锁文件与 locked 约束依赖解析](index.html#engineering-011)：Cargo.toml 记录依赖的要求，Cargo.lock 记录 Cargo 实际选定的依赖版本。使用 --locked 时，Cargo 要求 Cargo.lock 已经存在，并且不需要更新；否则构建失败。version写作=1.54.2只接受精确1.54.2；写作1.54.2默认等价于^1.54.2，允许>=1.54.2且<2.0.0的兼容版本。0.x兼容上界按最左非零部分确定，例如0.8.9允许<0.9.0，不可照搬1.x上界。锁文件记录实际版本，不扩大清单允许范围；--locked不等于禁止联网，离线条件另由--offline约束。
- `engineering-012` [离线构建依赖本地已有材料](index.html#engineering-012)：--offline 禁止 Cargo 访问网络，Cargo 只能使用本地已有的依赖。--frozen 等同于同时使用 --offline 和 --locked，所以 Cargo.lock 需要更新时构建失败。
- `engineering-058` [工作区成员、依赖名与字段继承](index.html#engineering-058)：Cargo 代码使用直接依赖的名称，显式重命名时使用清单中的依赖键。传递依赖不会自动成为可导入的 crate。调用者仍可推断公开函数返回的值，并调用它的公开方法。 Cargo 工作区负责共同管理成员；各成员的编译依赖要在自己的清单声明。相对 path 指向目标包目录，以声明依赖的清单所在目录为起点。 [workspace.package] 中的 edition 供成员继承。成员在自己的 [package] 中写 edition.workspace = true 才会采用根清单中的值，也可以显式填写自己的 edition。既未继承也未填写时，Cargo 使用 2015 edition。
- `engineering-062` [同名依赖的不同版本定义不同类型](index.html#engineering-062)：同一个应用可以同时依赖一个包的两个版本。分别编译的两个 crate 各自定义 Report，即使名称和字段相同，Rust 也会把它们当作不同类型。 清单里的依赖键给应用两条导入路径。跨版本交接时按公开字段显式构造目标版本的值。
- `engineering-feature-forward` [依赖特性的归属转发与合并](index.html#engineering-feature-forward)：依赖项的 default-features = false 仅停止该依赖声明请求默认特性。features 列表可以请求具体特性。同一次构建中，如果普通依赖路径指向同一版本和来源的包，Cargo 会合并这些路径请求的特性。 每个包各自拥有特性名称。启用依赖包的 audit 不会自动启用当前包的同名特性。当前包可用 audit = ["audit_data/audit"] 在启用自身特性时明确把请求转给依赖。
#### 项目创建与构建目标

- `engineering-001` [新建项目与初始化已有目录](index.html#engineering-001)：cargo new 在新目录中创建 Cargo 项目，cargo init 在已有目录中创建 Cargo 项目。两个命令都生成 Cargo.toml 和 src/main.rs。Cargo.toml 保存包的信息，src/main.rs 是程序的入口。 当前只在自有fixture目录验证已有note不被init删除，不说它能修复任意现有清单或覆盖已有main。 创建命令是一次性操作：目标已存在时new拒绝，已是Cargo项目时init拒绝，不为重复运行自动删除已有目录；导出后创建新项目时用新的练习目录。
- `engineering-002` [check通过不保证泛型实例代码生成成功](index.html#engineering-002)：cargo check检查名称、类型等条件，不生成最终程序、不运行main；不能据check成功证明运行期写入或全部泛型实例的代码生成成功。 cargo check 会检查类型，但省去最后的代码生成。一些错误只在生成具体的泛型实例时出现。依赖 const 参数的内联 const 块可能在此阶段求值失败。
- `engineering-004` [二进制目标选择、default-run与required-features](index.html#engineering-004)：cargo run 先构建，再运行程序。cargo run 命令中，-- 之后的参数交给程序，-- 之前的参数由 Cargo 处理。 Cargo 可以从 src/main.rs 和 src/bin 下发现多个可执行目标。有多个目标且命令不指定 --bin 时，用 [package] 的 default-run 选默认程序。没有明确目标也没有默认值时，cargo run 会要求指定目标。 [[bin]] 中的 required-features 由 Cargo 检查。缺少必选特性时，cargo build 跳过该目标，显式用 --bin 选择时则报告缺少特性。源码的 #[cfg] 只决定编译器保留哪些条目。
#### 检查文档与生成

- `engineering-005` [检查格式与运行同一计算](index.html#engineering-005)：cargo fmt 按 rustfmt 的规则调整源文件的格式。cargo fmt --check 只检查格式，不修改文件。格式化不改变程序的计算，格式检查与类型检查是两种不同的检查。
- `engineering-006` [让 Clippy 检查可编译的冗余写法](index.html#engineering-006)：Clippy 检查能通过编译的代码，并对冗余或有问题的写法发出 lint 警告。本例的 needless_bool lint 针对 if 条件 { true } else { false } 这种冗余写法。cargo clippy -- -D warnings把warnings组内的全部警告提升为错误，包括rustc警告和Clippy警告；有任何警告就不能通过。特定lint的-D只控制该lint，不等价于全警告门禁。
- `engineering-007` [生成带公开 API 注释的文档](index.html#engineering-007)：cargo doc 把文档注释和代码条目生成 HTML 文档。生成文档不会运行文档中的代码，也不会验证程序的行为。 doc(hidden) 让默认生成的文档省略条目，条目的 Rust 可见性由 pub 等修饰决定。
- `engineering-073` [构建脚本的依赖放进 build-dependencies](index.html#engineering-073)：build.rs 是独立的构建脚本 crate，编译时只链接 [build-dependencies]；普通 [dependencies] 对构建脚本不可见。 普通程序使用的依赖仍在 [dependencies]；构建脚本需要调用的辅助 crate 必须放入 [build-dependencies]。 构建脚本通过 OUT_DIR 写出生成文件，主程序用 include! 引入；cargo build 会先编译并运行构建脚本。
- `engineering-generated-input` [构建输入追踪与源码包材料](index.html#engineering-generated-input)：Cargo.toml 的 [package].include 指定纳入源码包的路径模式。编译时读取的文件和程序运行时需要的文件都要检查是否进入源码包。cargo package --list 列出打包时实际选择的文件。 build.rs把受控整数输入生成Rust常量到OUT_DIR，include在编译时纳入。rerun-if-changed登记输入，文件更改后才可靠重生成；源码包include必须带构建输入。
- `engineering-096` [proc-macro crate 只能导出过程宏入口](index.html#engineering-096)：proc-macro=true专用crate只导出proc_macro/proc_macro_derive/proc_macro_attribute入口。普通共享函数放普通库；本例过程宏需独立编译不能同crate调用。 输入只接受一个字符串literal token，转义和rawstring保原token交concat处理；不用TokenStream拼写trim引号生成源码。固定suffix由Literal::string构造，未知形态给编译错误。
### 测试组织

#### 入口与执行判断

- `engineering-030` [写一个实际执行断言的测试](index.html#engineering-030)：cargo test编译后执行选中测试。#[test]注册无参数同步自由函数，body断言通过才算成功；assert_eq可用字面量格式参数补说明，不把编译成功当断言成立。
- `engineering-081` [标准 test 函数用无参数入口取得测试数据](index.html#engineering-081)：标准#[test]标记无参数、没有泛型参数的自由函数。测试数据由测试体自行建立或调用普通辅助函数取得，框架不会自动注入形参。 测试返回类型须满足Termination，可以是单元或支持的Result等类型。cargo test --no-run只编译，普通cargo test才执行断言。
- `engineering-082` [标准测试入口必须是同步函数](index.html#engineering-082)：内建 #[test] 标记非 async、无参数、无泛型参数的自由函数，返回类型须实现 Termination。测试体是否出现 await 不会改变 async 签名。 cargo test 编译测试入口并执行断言。不符合入口要求时编译器会拒绝函数；需要异步执行时须选择能驱动 Future 的测试入口。
- `engineering-078` [assert_eq 还要求比较值支持 Debug](index.html#engineering-078)：assert_eq! 使用相等比较，并在失败时用调试格式展示两侧值，因此要求比较关系与 Debug。即使本次值相等，类型要求仍在编译时检查。 assert!(布尔表达式) 只接收条件，布尔比较所用的对象不因此额外需要 Debug。两者都需要实际执行才验收断言结果。
- `engineering-038` [返回 Result 的测试用问号传播失败](index.html#engineering-038)：标准测试返回Result<(),E>时需要该返回实现Termination（此形式E:Debug）。Ok()通过、Err失败；?只返回当前测试错误，不能同should_panic使用。
- `engineering-037` [should_panic需核对目标原因](index.html#engineering-037)：#[should_panic] 要求测试函数发生 panic，否则测试失败。加上 expected = "文本" 后，panic 信息还必须包含这段文本，否则测试失败。
- `engineering-test-output` [测试编译、清单与输出捕获](index.html#engineering-test-output)：cargo test --no-run构建不执行；-- --list列出不执行；普通test执行body，--show-output显示成功测试捕获日志。输出时间可变，不作语言保证。
- `engineering-test-discovery` [函数内部test不会成为注册入口](index.html#engineering-test-discovery)：标准test自由函数在模块层级可注册，函数体内test条目不能由libtest命名注册，产生unnameable_test_items警告；不是标test就必执行。
- `engineering-068` [选择普通测试与标记忽略的测试](index.html#engineering-068)：cargo test 默认不执行带 #[ignore] 的测试。--ignored 只选择这些测试，普通测试被筛掉；--include-ignored 同时选择普通测试和被忽略的测试。这些参数写在 Cargo 的 -- 之后，交给测试执行器。
#### 目标选择与共享源码

- `engineering-031` [cfg(test) 只在当前 crate 的测试编译中启用](index.html#engineering-031)：#[cfg(test)] 标注的代码只在当前 crate 的测试构建中参与编译。普通构建会移除这些代码。集成测试把库当作普通依赖编译，库中的 #[cfg(test)] 代码不会参与编译。
- `engineering-032` [测试私有函数与选择单个测试](index.html#engineering-032)：源文件中的 tests 子模块可以通过 super 访问父模块的私有函数。测试私有函数不需要把它改成 pub，其他 crate 仍然不能访问这个函数。 Cargo 先用 --lib 等选项选择测试目标，再把测试名过滤串交给测试程序。默认过滤按完整测试名做子串匹配。传入 -- --exact 后，测试名必须与包括模块路径在内的完整名称完全相同。
- `engineering-033` [区分单元测试、集成测试与 Cargo 示例](index.html#engineering-033)：tests/*.rs 中的集成测试是独立 crate，只能按库的公开 API 调用；src/main.rs 不自动提供库 API。cargo test --lib 只选择库的测试目标，默认 cargo test 还选择符合默认条件的集成等目标；通过前者不能代替后者。 [dev-dependencies] 为测试、示例和基准提供依赖。常规库目标不会使用这类依赖，正式 API 使用的依赖应在 [dependencies]。 Cargo 默认会在 cargo test 中编译 examples/ 下的普通示例，以检查示例还能构建。不会自动运行这些示例的 main。cargo run --example 名称 才会选择并执行指定示例。 未指定目标时，cargo check 检查所选包的库与二进制目标。cargo check --all-targets 同时选择示例、测试和基准等目标。两条 check 命令都只检查编译，不执行示例的 main。
- `engineering-034` [共享测试辅助代码放进子模块](index.html#engineering-034)：tests 目录中的每个顶层 .rs 文件分别编译成一个测试 crate。公共的辅助代码放在 tests/common/mod.rs 中，每个测试文件用 mod common; 引入。不同的测试 crate 不共享内存中的状态。
- `engineering-077` [二进制入口也能包含单元测试](index.html#engineering-077)：src/main.rs 是二进制目标，也可以包含 #[test]。默认 cargo test 在清单未关闭测试时会运行该目标的单元测试；cargo test --bin 名称可明确选择二进制目标。 单元测试由测试框架调用，普通 main 不作为测试执行。需要观察普通入口时单独执行 cargo run。 cargo test --lib 只选择库目标；只有 src/main.rs 且没有库目标的包不能用 --lib 运行其中的单元测试。默认 cargo test 会构建的目标不都作为独立测试执行，例如通常只编译检查 examples。
- `engineering-070` [Cargo 默认在首个失败目标后停止，--no-fail-fast 继续](index.html#engineering-070)：Cargo 默认在首个失败的测试目标后停止，不再运行后续目标；--no-fail-fast 是 Cargo 的选项，放在 -- 之前，会继续运行其余目标，但整体退出状态仍为非零。
- `engineering-083` [Cargo 的 tests 目标选择包含库内单元测试](index.html#engineering-083)：cargo test --tests 选择清单中启用 test 的测试目标，默认包括库、二进制和集成测试；它不是只选择 tests 目录。库内单元测试也属于所选目标。 --tests 不运行文档测试。test=false 控制相应目标的默认测试选择；doctest=false 使默认 cargo test 跳过库文档测试，但显式 cargo test --doc 仍选择库文档测试。
- `engineering-workspace-tests` [工作区的默认成员与测试包选择](index.html#engineering-workspace-tests)：cargo test默认选择工作区default-members；虚拟工作区未指定时默认所有成员，非虚拟含根包默认根包。--workspace选所有，-p package只选指定包；选到目标不等于未执行断言也算通过。
### 文档测试

- `engineering-035` [用 README 维护 Rustdoc 示例与链接](index.html#engineering-035)：rustdoc将Rust代码块作为文档测试处理，正常块编译并执行；只能使用crate公开API，隐藏#行仍参与。Rust2024可能合并多个兼容测试编译，不表示这些块共享局部作用域。 rustdoc 文档链接的目标可以是 Rust 项路径，例如函数名或 Type::method。用单独的显示文字和括号中的目标时，修改目标不会改变可见文字。严格检查可将 rustdoc::broken_intra_doc_links 提升为错误。 crate 级的 doc 属性可以接收 include_str! 读出的 README 内容。rustdoc 读取同一份 Markdown 生成 API 文档，cargo test --doc 编译并运行其中的 Rust 代码块。 相邻文档代码块的局部作用域独立，不共享局部类型定义。后一块直接用前一块定义的类型可报E0422；需块内补定义或隐藏准备行。不能把作用域独立误写成每块必单独编译或单独进程。
- `engineering-036` [no_run 与 compile_fail 检查不同条件](index.html#engineering-036)：文档代码块标有 no_run 时，文档测试只编译代码块，不执行。标有 compile_fail 时，文档测试要求代码块编译失败。
- `engineering-072` [cargo test 只运行库目标的文档测试](index.html#engineering-072)：cargo test 会为库目标运行文档测试；src/lib.rs 中的 Rust 文档代码块由 rustdoc 编译并执行。 二进制目标的文档注释不会作为 cargo test 的文档测试执行；src/main.rs 中即使有会失败的文档示例，cargo test 也不会运行它。 cargo test --doc 选择文档测试，同样只运行库目标的文档测试；不能把 --doc 与 --bins 等目标选择选项混用。
### 诊断与测试边界

- `engineering-caller-location` [诊断位置由track_caller链传递](index.html#engineering-caller-location)：#[track_caller] 让函数取得调用方的位置。连续标注公开入口和辅助函数时，Location::caller() 沿调用链使用外层调用点。遇到未标注的函数，位置从其中的调用点重新算起。
- `engineering-091` [Cargo 的 panic 配置与标准测试策略](index.html#engineering-091)：Cargo 的 profile panic 选择正常目标的展开或中止策略；稳定版标准测试框架要求unwind，忽略这个profile设置。测试、基准、构建脚本和proc macro属于该设置的例外。 基准目标用于性能测量，构建脚本在编译中准备产物，过程宏在编译时变换代码；本例只演示普通程序与标准测试。 标准测试忽略profile的panic设置而要求unwind，catch_unwind可捕获展开。AssertUnwindSafe不改变策略也不回滚；具体Drop清理在资源章应用。
- `engineering-106` [用 trait 依赖注入做单元测试替身](index.html#engineering-106)：通过 trait 抽象外部依赖（如时钟、网络、文件系统），被测函数接收泛型或 dyn 引用，可以在测试中注入返回固定结果的替身实现。 本例两个实现都是确定性示范，测试不依赖真实时间。真实生产依赖需对应真实接口，不能由trait或DemoClock名称推断本例读取系统时间。
- `engineering-071` [deprecated 标记旧 API 并触发 lint 诊断](index.html#engineering-071)：#[deprecated] 保留函数定义，在调用处产生弃用诊断；默认级别为警告。用 #![deny(deprecated)] 或向 rustc 传 -D deprecated 可将该诊断提升为错误，使构建失败。 since是API版本说明，不决定Rust编译器版本；不自动切实现。
- `engineering-075` [expect 标注的 lint 需要实际触发](index.html#engineering-075)：#[expect(lint)] 表示预期指定 lint 会触发；触发时抑制该条 lint 诊断。 expect lint属性稳定于Rust1.81。 指定 lint 没有触发时，编译器报告 unfulfilled_lint_expectations，默认级别为 warn。 expect 与 allow 不同：allow 不要求对应 lint 发生。expect 的 reason 文本说明标注原因。
- `engineering-079` [forbid 阻止子作用域降低 lint 等级](index.html#engineering-079)：forbid与deny都会把对应lint作为错误；forbid还禁止后续属性降低该lint等级。父作用域forbid不能被子作用域allow覆盖。 lint等级约束在属性层级检查。函数体是安全实现，也仍受外层forbid规定的等级约束。
- `engineering-must-use` [函数must_use不会传递给转发函数](index.html#engineering-must-use)：函数上的must_use只检查直接调用该函数返回值是否使用。forwarded把prepared结果作为尾值返回，因此未忽略；忽略普通u32的forwarded返回不继承prepared属性。Result自身的must_use为类型属性，不依返回函数是谁。

## 09 资源管理、智能指针与内部可变性（61 节）

### Box 与间接存储

- `resources-019` [Box 的唯一所有权与取出内部值](index.html#resources-019)：Box<T> 唯一拥有堆上的值。把 Box 赋给另一个变量会转移整个 Box 的所有权。对拥有的 Box<T> 解引用，既能借用 T，也能在按值赋值时把 T 移出来。Box 析构时释放堆分配。如果 T 已经移出，T 由新所有者负责释放。
- `traits-049` [Deref 让引用按 Target 自动转换](index.html#traits-049)：Deref<Target = U> 让 &T 在适用位置转换成 &U 并影响方法查找；这种指针式行为不会让 T 自动实现 U 已实现的所有 trait。
- `traits-075` [DerefMut 为包装类型提供可变解引用](index.html#traits-075)：Deref定义Target，并通过deref(&self)返回共享目标引用。DerefMut以Deref为前提，通过deref_mut(&mut self)返回同一个Target的可变引用。 调用需要&mut目标的方法时，需要可变绑定与可变解引用。只实现Deref不能把共享目标访问升级为可变访问。
- `traits-102` [trait 方法与固有方法的点号解析顺序](index.html#traits-102)：点号方法调用按候选接收者顺序查找：沿自动解引用得到类型，并在每项后插入共享/可变引用候选。每个候选处先查固有方法，再查可见trait方法；不是先搜完所有固有方法才搜trait。 本例Wrapper自己的&self固有方法先被找到。移除后当前Wrapper无Tagged实现，才沿Deref找到Inner固有方法。若Wrapper有可见trait候选，该方法可能先于内层固有方法。显式限定调用可明确选择trait。
- `resources-032` [用 Box 让递归类型具有有限大小](index.html#resources-032)：直接按值包含自身的递归字段无法得到有限大小。Box<List>是固定大小的拥有句柄，下一List在间接存储，Nil提供终止形态；这里List为Sized，Box<List>只需一个指针，Box<[T]>等宽指针另论。
- `resources-recursive-vec` [Vec 子节点也提供递归类型的间接边界](index.html#resources-recursive-vec)：Vec<Tree>的拥有句柄大小固定，元素不按值无限嵌进Tree本体，所以此递归枚举不需额外Box<Vec<Tree>>。Box单个后继与Vec多个子节点表达不同形态。 借用递归依Leaf及有限children终止。iter/map/sum使用07已有规则，布局字段顺序和ZST容量留12，不由这段程序证明。
- `resources-080` [Vec 转为拥有切片后不保留追加容量](index.html#resources-080)：Vec::into_boxed_slice 消费 Vec，生成拥有元素的 Box<[T]>，并丢弃多余容量。元素和长度保留，未初始化的追加余量不属于切片。 Box<[T]>::into_vec 消费盒子，使用原来的元素分配生成 Vec，不重新分配也不克隆元素。对于本例非零大小的 u16，恢复的 Vec 容量等于切片长度；Vec→Box 的前向转换已经丢弃旧追加容量，可能为缩减容量调整分配。
### 拥有 trait 对象与错误

- `traits-069` [拥有 trait 对象的内部借用生命周期](index.html#traits-069)：本例函数返回类型中的Box<dyn Render>没有其他适用的生命周期界限，省略时默认要求'static。表达式上下文可以推断对象生命周期，不能推广为任何位置的Box<dyn Trait>都默认static。 Box<dyn Render + 'a>要求实现值的相关内部借用至少在'a期间有效；更长的借用也允许。外层Box拥有实现值，不拥有被借用的输入String。 对象生命周期界限不同于外层引用借用期，也不强制对象在该时点销毁。
- `resources-box-upcast` [Box 父接口转换与可变重借用](index.html#resources-box-upcast)：Rust1.86起trait对象支持父接口向上转换。Box<dyn NamedSound>转Box<dyn Sound>移动拥有句柄，不克隆Bell；转换后只通过父接口使用。 &mut *named显式建立短期可变重借用再转成父接口。具有明确目标类型的强制转换位置也可隐式重借用，因此let parent: &mut dyn Sound = named仍可保留named；不应一概叫按值移动。无转换目标类型的let parent = named则按普通赋值移动该可变引用。
- `traits-087` [Box<Self> 接收者让 trait 对象可被消耗](index.html#traits-087)：self: Box<Self>可作为可分发的拥有接收者，经Box<dyn Job>调用并消费Box。本例step返回Box<dyn Job>继续拥有同一个Task；其他dyn兼容条件仍需满足。 按值self方法可声明而不显式写Self: Sized，但不能据此保证能经dyn调用。本例done显式where Self: Sized，因此在trait对象上被该约束拒绝；不能把它误标成另一种移动动态大小值的E0161。 普通Task没有Box<Self>接收者，须先装入Box。保持trait可形成对象与某个方法能通过该对象调用是两项判断。
- `resources-any-owned` [Any 的拥有 downcast 失败交回原 Box](index.html#resources-any-owned)：Any只适用于'static实现类型；拥有的String可以满足，不要求Box变量永远存活。Box<dyn Any>::downcast<T>消费Box，成功返回Box<T>，失败在Err中交回原Box。 借用downcast_ref返回Option<&T>，拥有downcast返回Result<Box<T>, Box<dyn Any>>。两者的访问权和失败形式不同，不据Display文本判断类型。
- `resources-box-view` [Result 中 Box 成功载荷的借用投影](index.html#resources-box-view)：Result::as_deref共享借读分支：Box<i32>经Deref得到&i32，错误String只得到&String，不继续解引用错误。原Result继续拥有Box或错误。
- `resources-020` [用 Box dyn Error 统一异类错误](index.html#resources-020)：Box<dyn Error> 擦除静态类型，不能直接用 match 按具体错误类型分类；可以用 downcast_ref::<T>() 从共享 dyn Error 借出具体错误，再调用该类型的接口。 编译器不会检查你是否处理了每种具体错误；需要穷尽分类时应使用自定义错误枚举。 downcast_ref 返回 Option<&T>；实际类型不匹配时为 None。它只借用错误对象，不消费 Box<dyn Error>。 downcast_ref 要求被下转的具体类型满足 'static，因此参数写作 &(dyn Error + 'static)。 外层错误对象可以短期借用，+'static约束被擦除实现值，不要求该借用本身static。
- `resources-083` [io::Error::new 包装自定义错误并保留外层类别](index.html#resources-083)：io::Error::new(kind, error) 用指定的 ErrorKind 包装一个自定义错误载荷；kind() 返回外层指定的类别，get_ref() 借出载荷，into_inner() 取出拥有的载荷 Box。 自定义载荷须可转换到Box<dyn Error + Send + Sync>，即通常满足Error+Send+Sync+'static；本例字段只有u16而满足。不把普通Box<dyn Error>自动视为可跨线程的载荷。 io::Error 的 Error::source 委托给内部载荷自己的 source 实现，而不是把载荷本身当作 source 返回。 Display 文本相同不代表 kind 相同；按错误类别重试时，要看外层 kind 或恢复自定义载荷后判断。
### 析构与资源替换

#### 自动析构与拥有值

- `traits-050` [Drop 的析构方法由 Rust 调用](index.html#traits-050)：Drop提供自定义析构回调；语言调用回调后仍负责字段析构。不能直接调用Drop::drop，要提前销毁用std::mem::drop；完整顺序随后按局部值与字段分别讲。
- `resources-022` [Drop 在局部值离开作用域时执行](index.html#resources-022)：实现 Drop 的类型在值离开作用域时自动调用 Drop::drop。同一作用域中的局部变量按声明顺序的逆序析构。值被移动后，原绑定不再拥有这个值，也不会为它调用 Drop::drop。
- `resources-023` [结构体字段按声明顺序析构](index.html#resources-023)：结构体析构时，先执行结构体自己的 Drop::drop，再按字段声明顺序析构各个字段。局部变量按声明的逆序析构，结构体字段则按声明顺序析构。初始化时字段的书写顺序不影响析构顺序。
- `resources-024` [用 drop 提前结束资源的所有权](index.html#resources-024)：std::mem::drop 按值接收参数，并在调用处结束参数的所有权，它的 Drop::drop 立即执行。对于非Copy类型，原绑定随后不能再使用。程序不能直接调用Drop::drop。let _ = value的通配模式不复制、移动或借用已有value，不等价于drop(value)；新建临时值let _ = Resource(...)才按临时作用域在语句结束时释放。_name是普通命名绑定，仍遵守移动及作用域规则。
- `resources-092` [遮蔽与嵌套块的析构顺序](index.html#resources-092)：同一作用域内的局部值按声明顺序的逆序析构；内层块结束先析构块内局部值，再继续外层。 let 遮蔽创建新绑定，旧绑定仍拥有其值并存活到作用域结束（按声明顺序参与逆序析构），不会在遮蔽处立即析构；drop 可提前析构指定绑定。
- `resources-025` [实现 Drop 的类型不能移走单个字段](index.html#resources-025)：实现 Drop 的类型不能直接移出非 Copy 字段，因为 Drop::drop 需要完整的 self。通过共享引用或可变引用访问字段仍然允许。
#### 替换与控制流清理

- `resources-045` [覆盖赋值析构旧值，mem::replace 返回旧值](index.html#resources-045)：普通覆盖赋值先求右侧值，再求左侧位置，析构原位置旧值，最后存入新值。mem::replace 把新值放入可变借用的位置并返回旧值，替换时不析构任一值；旧值的析构由返回值的新所有者决定。
- `resources-046` [mem take 用 Default 留下合法替代值](index.html#resources-046)：std::mem::take 把一个位置上的值替换为 T::default()，并返回原来的值，要求 T: Default。替换后这个位置仍然是已初始化的值，默认值也不一定是零。
- `resources-047` [Option take_if 按条件转移内部值](index.html#resources-047)：Option::take_if 在值为 Some 时，把内部值的可变引用 &mut T 传给谓词。谓词返回 true 时，take_if 取出内部值并返回 Some(值)，原位置变成 None。谓词返回 false 时，take_if 返回 None，原位置保留内部值，谓词对内部值的修改也保留。原值为 None 时，take_if 返回 None，不调用谓词。 take_if自Rust1.80稳定；谓词是可变访问而非事务，不回滚。
- `resources-081` [构造中断先清理已求值的临时字段](index.html#resources-081)：结构体初值按构造表达式的书写顺序求值。求值中途通过 ?、return 或 panic 的栈展开离开时，尚未组成完整结构体；已经求出的临时操作数按求值顺序的逆序清理，不调用未完成结构体的 Drop。 panic=abort 不进行栈展开；当前原例通过 ? 正常返回 Err。 构造成功后，结构体已经拥有全部字段。释放完整对象时先运行它自己的 Drop，再按字段声明顺序释放字段；不要把构造临时值的逆序与完整字段的声明顺序混用。
- `resources-027` [panic 展开会清理经过的局部资源](index.html#resources-027)：panic 策略为 unwind 时，panic 沿调用栈展开，并析构已经完成初始化的局部值。这与函数返回 Err 不同：返回 Err 时按正常控制流离开作用域。panic 策略为 abort 时不会展开。
- `resources-073` [mem::forget 消耗拥有值但跳过析构](index.html#resources-073)：mem::forget按值取得参数的所有权，但不执行其析构。值已移走，原绑定不能再使用。安全Rust也不保证每个值的析构一定执行。 本例只用Drop输出审计，没有持有文件或外部资源。实际拥有资源的类型被忘记时，可能保留资源；这不是释放操作。
- `resources-box-leak` [泄漏 Box 存储不延长内部借用](index.html#resources-box-leak)：Box::leak消费Box<T>并返回选定'a的&'a mut T，要求T覆盖'a；泄漏外层分配不延长T内部引用。没有内部短借用时可选择static，不能泛称任意Box都变static。 本例一小分配在进程内不自动回收，只在number有效期间读取。普通应用优先保拥有值；需要接受泄漏代价的static文本完整对照在12，不执行悬垂访问。
### 引用计数所有权

#### Rc 与弱观察者

- `resources-033` [Rc 克隆增加共享所有者而不复制内部值](index.html#resources-033)：Rc::clone 新增一个指向同一个值的强所有者，不调用 T 的 clone，也不复制内部的值。最后一个强所有者释放时，内部的值才被析构。 Rc用于单线程共享，不提供跨线程传递能力，也不自动提供可变引用。
- `resources-034` [Weak 不延长内部值的生命周期](index.html#resources-034)：Rc::downgrade 创建一个 Weak，Weak 不拥有 T，也不增加强引用计数。Weak::upgrade 在 T 仍有强所有者时返回 Some(Rc)，在最后一个强所有者释放后返回 None。
- `resources-rc-extract` [Rc::try_unwrap 失败交回拥有句柄](index.html#resources-rc-extract)：try_unwrap消费Rc，强引用多于1时Err交回Rc；只有一个强所有者时Ok移出T，Weak不阻止。取出后旧Weak不能升级，但已移出的T仍存活。
- `resources-090` [Rc::into_inner 失败时仍消耗输入](index.html#resources-090)：Rc::try_unwrap 在强引用多于 1 时失败并返还 Err(Rc)；Rc::into_inner 在强引用多于 1 时返回 None，但仍然消耗传入的 Rc。 into_inner 返回 None 时原值仍由其他 Rc 共享，传入的那个引用已释放；当最后两个 Rc 依次调用 into_inner 时，恰好一次返回 Some(T)。
- `resources-071` [unwrap_or_clone 从 Rc 取得拥有值](index.html#resources-071)：Rc::unwrap_or_clone 消耗一个 Rc<T> 并返回 T。只有一个强引用时取出原值；还有其他强引用时调用 Clone，返回克隆值。 弱引用不迫使这个接口克隆。取出唯一拥有值后，原分配没有强引用，旧 Weak 不能升级；仍被共享时，其他强引用继续保有原值。
- `resources-036` [Rc 的 get_mut 要求没有其他强弱引用](index.html#resources-036)：Rc::get_mut 在没有其他 Rc、也没有 Weak 指向同一个值时，返回 Some(&mut T)。即使强引用计数是 1，只要还有 Weak，Rc::get_mut 就返回 None。
- `resources-rc-cow` [Rc 写时复制与弱关联断开](index.html#resources-rc-cow)：make_mut需满足内部克隆能力。无其他强/弱引用时直接修改；唯一强所有者但有Weak时断开旧Weak关联，不克隆T；有其他强所有者时为当前句柄克隆T以保留旧共享值。
- `resources-088` [Rc 的 PartialEq 比较内容而 ptr_eq 比较分配](index.html#resources-088)：本例Rc<String>的==比较文本内容，独立分配也可相等；派生比较逐字段进行。一般Rc<T>在T:Eq时可对同分配直接判相等，不保证每次都调用T::eq。 ptr_eq只判断是否同一分配，与内容相等不同。克隆句柄同分配，独立构造同内容不保证同分配。
#### Arc 与独占操作

- `resources-037` [Arc 原子计数与共享所有权](index.html#resources-037)：Arc::clone增加同分配强所有者，不cloneT。Arc用原子计数管理句柄；Send是允许拥有值跨线程传递的条件，Sync是允许共享引用跨线程的条件。标准Arc<T>的相应能力要求T:Send+Sync，原子计数不使任意T线程安全。本例仅单线程观察所有权。 最后强所有者正常释放时析构T；Arc不提供DerefMut。跨线程具体Send/Sync与同步在11章解释，本例不依赖线程运行。
- `resources-038` [Arc 不自动提供内部值的共享可变访问](index.html#resources-038)：Arc<T> 不提供 DerefMut，不能通过 Arc 直接取得 &mut T。Arc::get_mut 在没有其他 Arc、也没有 Weak 指向同一个值时，才返回 Some(&mut T)。
- `resources-arc-cow` [Arc 写时复制不等于共享可变访问](index.html#resources-arc-cow)：没有其它强或弱引用时，Arc::make_mut 直接借出内部值的可变引用。有其它强所有者时，它先克隆内部值，把当前 Arc 切换到新的分配，再返回可变引用。原来的强所有者继续持有旧值。 只有当前Arc强所有者而仍有Weak时，Arc::make_mut使旧Weak与当前值脱离，返回可变引用，不克隆内部值。旧Weak升级失败，当前Arc继续拥有值；有其它强所有者时则需克隆以保留旧共享值。
- `concurrency-019` [Arc 取出失败的强所有权与 into_inner](index.html#concurrency-019)：try_unwrap失败在Err保留强句柄；因此依次两次尝试都可失败。into_inner消费强句柄，即使None也释放它；每个强句柄都交入该接口时恰好一次Some。 本例依次调用所以最后一个返回Some，跨线程胜者不保证顺序，线程应用完整原稿留11。不把try_unwrap(...).ok()当into_inner的并发保证。
- `resources-arc-cyclic` [构造对象时保存自身 Weak](index.html#resources-arc-cyclic)：Arc::new_cyclic先准备分配并把Weak借给构造闭包，闭包返回完整对象前upgrade为None；闭包可cloneWeak存到对象，构造完成后可升级。Weak不形成强自环。 升级得到的临时Arc在语句结束释放；最后强句柄释放后不能升级。本例无线程，Weak是sync::Weak而非rc::Weak。
### Cell 与值访问

- `resources-039` [Cell 通过值的读写提供内部可变性](index.html#resources-039)：通过&Cell<T>调用set/replace可以修改值，不经这些共享接口借出内部普通引用。get复制值所以要求T:Copy；拥有&mut Cell<T>时get_mut可借出&mut T，不可概括Cell所有接口都不返回内部引用。
- `resources-040` [Cell take 用默认值换出非 Copy 内容](index.html#resources-040)：Cell::take 要求 T: Default。take 用 T::default() 替换内部值，并把旧值的所有权返回给调用者。因此，通过共享引用也能取出 String 这种非 Copy 的值。
- `resources-085` [Cell::swap 用共享引用交换内容](index.html#resources-085)：Cell::swap 接受两个共享引用 &Cell<T>，通过内部可变性交换内容，原绑定不被移动或独占借用，交换后仍可读取。 本例a和b独立；同一Cell与自身交换不改变值。部分重叠的Cell可使swap panic，不执行unsafe构造重叠。 std::mem::swap 要求两个独占可变借用 &mut T；把共享引用 &Cell<T> 传给它会因 mutability 不匹配报 E0308。
- `resources-097` [Cell::set 当场析构旧值，into_inner 取出当前值](index.html#resources-097)：Cell::set 把新值写入内部位置，被覆盖的旧值在调用处立即析构；Cell::replace 则返回旧值而不析构它。 Cell::into_inner 消费 Cell 并移出内部值，返回的值成为普通局部变量，之后按作用域正常析构。
- `engineering-088` [Cell 记录内建与泛型复合赋值顺序](index.html#engineering-088)：复合赋值的两边在单态化前都已知为原始类型时，先求右侧，再求左侧位置，最后更新值。这与普通二元算术的从左到右不同。 有泛型或自定义类型时，复合赋值按对应 trait 方法调用处理：先求左侧接收者，再求右侧参数。后来把 T 实例化为 u32 不会改回原始类型分支。实际代码应尽量避免依赖这种带副作用的顺序。
- `resources-cleanup-test` [捕获展开时 Drop 用 Cell 记录清理](index.html#resources-cleanup-test)：标准cargo test采用unwind，忽略普通目标profile.dev的abort。Cleanup的Drop把Cell置true；捕获返回Err时展开路径上已初始化资源已清理。这里不运行panic=abort普通目标。 AssertUnwindSafe不回滚，不保证任意资源都已释放；捕获边界外仍拥有的资源不会因内部panic被销毁。本Cell仅记录该Cleanup，析构不得再次panic。
### RefCell 与守卫

#### 动态借用与投影

- `resources-041` [RefCell 的运行时共享与独占守卫](index.html#resources-041)：RefCell 允许通过共享引用取得 Ref 或 RefMut。多个 Ref 可以同时存在；RefMut 必须独占。borrow 或 borrow_mut 违反这条规则时 panic。
- `resources-042` [try_borrow 以 Result 报告借用冲突](index.html#resources-042)：try_borrow/try_borrow_mut冲突返回Err，不建立新守卫也不修改值或释放旧守卫。前者Result<Ref<T>,BorrowError>，后者Result<RefMut<T>,BorrowMutError>；borrow_mut直接返回RefMut，不能把Result的is_err方法当守卫方法。
- `resources-043` [RefCell 的借用持续到 guard 被释放](index.html#resources-043)：动态借用持续到Ref/RefMut守卫实际释放，不因最后一次读取自动结束。drop或离开作用域是常见释放方式，移交给消费它的函数也可释放；重新借用还须没有其他冲突守卫。
- `resources-ref-projection` [Ref 子字段视图仍借用整个 RefCell](index.html#resources-ref-projection)：Ref::map消费守卫并借出子字段视图，返回的Ref继续保有同一个RefCell的共享借用，不能把动态借用拆成互不相关字段。释放视图后可再借整个Cell。
- `resources-075` [Ref 投影失败仍返回原共享借用守卫](index.html#resources-075)：Ref::filter_map 消费一个 Ref 守卫，映射得到 Some 时返回 Ok 中的投影 Ref；映射得到 None 时把原 Ref 守卫放进 Err 交还。两种返回分支都可能继续持有共享借用。 RefCell 仍有共享 Ref 时不能取得 RefMut。drop 最后的共享守卫才结束对应动态借用；仅观察 Result 分支不意味着已经释放守卫。
#### 共享可变值与弱回指

- `resources-044` [Rc RefCell 分别负责共享和可变访问](index.html#resources-044)：Rc<RefCell<T>> 中，Rc 让多个所有者共享同一个 RefCell，RefCell 在运行时检查借用是否冲突。通过一个 Rc 修改后，其他 Rc 能读到新值。但所有 Rc 指向同一个 RefCell，借用冲突对每个 Rc 都生效。
- `resources-035` [强引用环会阻止引用计数回到零](index.html#resources-035)：两个 Rc 互相强引用时，双方的强引用计数都不会回到 0，两个值都不会析构。不需要所有权的回指应当使用 Weak。
### 临时值作用域

- `resources-057` [Rust 2024 在 if let 的 else 前释放条件临时值](index.html#resources-057)：Rust 2024 中，if let 匹配失败时，匹配对象的临时值先于 else 析构。匹配成功时，临时值保留到成功的块结束。match 的匹配对象没有这个独立的临时作用域，通常要到包含 match 的语句结束才析构。
- `resources-058` [Rust 2024 块尾临时值先于块内局部值释放](index.html#resources-058)：Rust 2024 缩短了块尾表达式中临时值的作用域。属于块尾表达式临时作用域的值，在块内局部变量之前析构。let 初始化式中的特定借用写法还可延长临时值的生命周期。
### 一次初始化

- `concurrency-030` [OnceLock 保存一次并交回未采用的值](index.html#concurrency-030)：OnceLock::get未初始化时立即None，不执行初始化；set首次保存值返回Ok，已有值时Err交回这次提交值。get_or_init只在需要时执行初始化闭包，成功后共享同一值。 into_inner消费容器取得Option<T>。wait阻塞等待及并发初始化在11用实际线程演示，本章不调用可能无限等的wait。OnceLock自1.70稳定，wait自1.86稳定。
- `concurrency-031` [OnceLock 初始化 panic 后允许重试](index.html#concurrency-031)：get_or_init 的初始化闭包 panic 时，这次调用失败，OnceLock 仍然没有值，也不会被毒化。之后的调用可以再次执行初始化闭包。 初始化中重入同一单元是错误，结果未指定；当前实现可能死锁，本教程不运行。
- `concurrency-049` [OnceLock 的 take 取走值并复位](index.html#concurrency-049)：OnceLock::take 通过 &mut self 取出已存值，返回 Option<T> 并使单元重新处于未初始化状态。没有值时返回 None。 take需要&mut self，当前独占容器；成功后下一get_or_init可重新初始化。无需线程，也不通过共享引用复位。
- `library-083` [LazyLock 在首次访问时初始化共享值](index.html#library-083)：LazyLock 在首次强制访问时调用初始化函数，后续访问共享同一值；静态初值的惰性构造与 const 编译期求值不同，初始化 panic 的毒化行为须按接口保证解释。
- `concurrency-044` [call_once_force 重试中毒的 Once 初始化](index.html#concurrency-044)：Once 只控制初始化动作是否完成。call_once 的回调 panic 会令 Once 中毒，后续普通 call_once 也会 panic。 call_once_force 可忽略先前中毒并调用回调。回调正常返回后完成初始化；回调自身 panic 则仍中毒。完成后普通或强制调用都不重复执行回调。 catch_unwind 捕获展开并返回 Err；默认 panic hook 仍可能向标准错误输出。不能用标准错误是否安静判断捕获是否成功。
- `concurrency-053` [static 保存 OnceLock 状态而不移出拥有值](index.html#concurrency-053)：OnceLock::new可常量求值，static保存同一初始化状态；初始化String闭包在运行时执行，静态锁状态构造不等于文本已编译期生成。 不能从static移出非Copy OnceLock<String>。Copy静态值可按值复制，不能把“所有static只能借用”当通用规则。原static Mutex线程互斥应用完整留11。

## 10 输入输出、文件、进程与 CLI（88 节）

### 输入输出与内存流

#### 字节读取与写入

- `io-read-basic` [Read 一次读取允许短读](index.html#io-read-basic)：Read::read借入可写字节缓冲，返回本次已填字节数，可以小于请求。非空缓冲上的Ok(0)通常表示当前EOF；空缓冲无需读取也可Ok0，不能据此判断EOF。 &[u8]实现Read，读取推进切片视图而不删除原字节。read_to_end不断读取并追加Vec，返回本次追加量；持续流必须有EOF，当前输入是有限切片。
- `io-write-basic` [Write 的短写、重试与已写前缀](index.html#io-write-basic)：Write::write只报告本次实际写入量，允许短写。默认write_all持续推进剩余字节，Interrupted重试，非空剩余收到Ok0返回WriteZero；其他错误返回。 write_all失败不撤销已写前缀。Sink是本例受控内存目标，首次Interrupted未写数据，后续每次最多2字节；flush只返回Ok，不表示磁盘持久性。
- `engineering-085` [默认 write_all 跳过空正文的底层写入](index.html#engineering-085)：Write::write_all 的默认实现只在剩余切片非空时调用 write；初始切片为空就直接返回 Ok(())，不调用底层 write。 剩余数据非空时，write 返回 Ok(0) 表示没有进展，默认 write_all 返回 WriteZero。本例没有覆盖 write_all，观察的是默认实现。
- `io-cursor-basic` [Cursor 把内存字节作为输入输出流](index.html#io-cursor-basic)：Cursor在拥有或借用的内存缓冲上提供Read/Write及位置。new即使有内容仍从0开始，读写推进位置不删除已读字节；into_inner消费Cursor交回完整底层值。 本例Vec<u8>可写，XY覆盖前2字节；后续读取cd。Cursor不是磁盘文件，便于用确定输入核流接口；其他后端的可写范围后面比较。
- `engineering-059` [用 read_exact 读满固定宽度的数据](index.html#engineering-059)：read_exact持续读取直到目标缓冲填满，提前EOF返回UnexpectedEof，Interrupted重试。失败不保证缓冲内容或已读量，也不回滚读取器位置；空缓冲已满足请求。
- `io-read-frame` [固定帧的正常 EOF 与中途截断](index.html#io-read-frame)：本协议每帧2字节。先用非空缓冲读取首字节：Ok0表示当前无新帧，返回OkNone；已取得首字节后read_exact必须读满余下一字节，否则UnexpectedEof。 短读不等于截断，Interrupted可重试；其他错误不丢弃。此处有限OneByte切片每次最多1字节，不执行等待无限输入。
- `engineering-065` [用 Read::chain 顺序读取两个输入源](index.html#engineering-065)：Read::chain 取得两个读取器，构造一个仍实现 Read 的适配器。先读第一个输入，到达它的 EOF 后再读第二个。需要在适配器用完后继续持有第一个读取器时，可以先用 by_ref 取得可变引用。
- `io-read-limit` [Read::take 限制字节数而不证明源 EOF](index.html#io-read-limit)：Read::take给读取器字节预算，上限用尽向调用者返回EOF，但原源可能有剩余。limit返回剩余预算，真实EOF也可能先发生；不等于Iterator::take按项计数。 借用原源让适配器结束后继续读取。文本预算可能切在UTF8内部而导致文本解码错误，当前全ASCII按字节观察；非ASCII用字节缓冲或完整协议。
- `io-read-partial` [读取失败后的已追加字节与显式回退](index.html#io-read-partial)：read_to_end失败前已读字节可留在Vec。记录original_len后显式truncate只回退目标新增部分，不回退源位置，不把保前缀叫事务。 本例chain先提供ab再遇受控错误，原saved前缀保留。若应避免部分输出，先读取临时Vec、成功后合并；不要filter掉读取错误。
- `resources-067` [read_to_end 遇到 Interrupted 会自动重试](index.html#resources-067)：本例Flaky::read首次直接返回Interrupted，没有自行重试。Read::read是由具体实现提供，不能泛称所有具体读取器内部都不重试。 Read::read_to_end 在读取循环中忽略 Interrupted 并重试，直到读到 EOF 或遇到其他错误；成功时返回本次追加的字节数。 read_to_end 遇到 Interrupted 之外的错误会立即返回该错误；之前已读到的字节可能已追加到目标 Vec。
#### 位置与后端范围

- `engineering-086` [Cursor 的位置与底层数据分别维护](index.html#engineering-086)：Cursor::new 的初始位置是零，即使底层缓冲已经有内容。读写从当前位置开始并推进位置；读取不会删除底层缓冲中的前缀。 into_inner 消费 Cursor 并返回完整底层值，不按当前位置裁切。需要未读后缀时，应先保留 position，再从完整缓冲中取后缀。 set_position(u64) 直接设置位置，返回 ()，可以超过当前缓冲末尾。seek 返回 io::Result<u64>，相对定位若产生负位置则报错。set_position 只改游标，不会把缓冲长度改到同样大小。 get_ref 借读底层值，get_mut 返回可变引用；直接改变底层缓冲长度或内容不会自动更新游标，调用者须保证后续操作的位置仍有意义。into_inner 消费整个 Cursor 并交回底层值。 位置超过缓冲末尾时，读取返回 EOF；直接用该位置作切片起点却会越界。取得后缀前应校验位置能转换为 usize 且不超过 len，或用 get 对缺失范围返回 None。本例 whole 的位置是 4，长度是 6，属于可切片范围。
- `engineering-069` [Cursor 的可增长与固定切片写入](index.html#engineering-069)：Cursor<Vec<u8>> 写入越过末尾时会扩容并用零填补空档；Cursor<&mut [u8]> 受底层切片长度限制，非空 write_all 无法写入时返回 WriteZero。seek 只设置位置，不扩展存储。
### 文本格式与标准流

- `traits-101` [write! 在 fmt::Write 与 io::Write 之间的选择](index.html#traits-101)：write!/writeln!调用目标的write_fmt；String使用fmt::Write，Vec<u8>使用io::Write。每个调用只需对应目标的方法可用；本例同时操作两个类型，故两trait各以别名导入避免重名。 对 String 写入格式化文本，对 Vec<u8> 写入 UTF-8 字节；writeln! 在 String 追加换行字符，在 Vec 追加 0x0A 字节。
- `io-write-target` [文本 Write、字节 Write 与动态目标](index.html#io-write-target)：fmt::Write处理文本，String实现它；io::Write处理字节，Vec<u8>实现它。W:fmt::Write+?Sized配合&mut W可接受dyn fmt::Write，不把字节writer当文本writer。 默认fmt::write_fmt通过write_str写格式片段，Reject返回fmt::Error由入口返回，不能吞失败。字节write_all处理短写，record.as_bytes借同一UTF8文本而不转移String。
- `io-formatter-options` [Formatter 的宽度、填充和精度传递](index.html#io-formatter-options)：Display接收调用方Formatter，其宽度、填充、对齐和文本精度可通过f.pad处理。直接把同一个Formatter交给内层Display::fmt也保留选项。 write!(f,"{}",self.0)内部模板使用默认显示选项，不自动传外层宽度精度。这里文本精度按Unicode标量而非UTF8字节，宽度不表示终端列宽。
- `engineering-043` [通过标准流读取数据和输出结果](index.html#engineering-043)：每个进程有三个独立的标准流：stdin、stdout 和 stderr。程序从 stdin 读取输入，把结果写到 stdout，把错误信息写到 stderr。写入可能失败，需要用 ? 传播错误。
### 路径与原生文本

#### 路径值与名称

- `library-075` [Path 借用、PathBuf 拥有与路径拼接](index.html#library-075)：Path 借用路径，PathBuf 拥有路径；join 遇到绝对右路径会替换左路径，普通拼接不访问文件系统也不消解符号链接或所有 ..，平台路径语法需要明确。
- `resources-084` [单段相对路径的 parent 和 pop](index.html#resources-084)：单段相对路径a.txt的parent返回Some空Path，不是None。这是路径组件语义，不能推出所有文件系统操作都把空路径当作当前目录。 PathBuf::from("a.txt").pop() 返回 true 并留下空路径；空路径 join("a.txt") 得到 "a.txt"。根路径 "/" 的 pop() 返回 false 且仍为 "/"。
- `resources-099` [PathBuf::push 遇到绝对路径时替换整个路径](index.html#resources-099)：PathBuf::push 与 Path::join 遇到绝对路径参数时用该参数替换原有路径；相对参数才追加到末尾。 当前采用Unix路径拼写；Windows的根/盘符前缀有额外规则，不能把这里的字符串输出作跨平台保证。 push 与 pop 只做路径组件拼接和删除，不访问文件系统，也不消解 .. 或符号链接。
- `library-097` [file_stem 与 extension 按最后一个点拆分名称](index.html#library-097)：Path::extension 返回末尾文件名最后一个点之后的扩展名；仅有前导点的隐藏名称没有扩展名。 Path::file_stem 返回去掉最后一个扩展名的主名；没有扩展名时保留完整文件名。 两个方法返回 Option<&OsStr>，借读操作系统原生名称，不读写文件系统。
- `library-111` [替换或追加 PathBuf 的扩展名](index.html#library-111)：PathBuf::set_extension 替换末尾扩展名，空参数移除该扩展名。add_extension 在已有完整文件名后追加扩展名，空参数保留原路径；add_extension 从 Rust1.91稳定。 两者在没有 file_name 时返回 false，不改变路径；有文件名时返回 true。true 表示具备该文件名处理条件，不保证路径内容发生变化。这些方法修改路径值，不重命名文件系统中的文件。
- `io-path-suffix` [替换扩展名与追加完整文件名后缀](index.html#io-path-suffix)：with_extension替换最后扩展，weather.csv与weather.tsv都会变weather.summary，可能碰撞。with_added_extension在完整名称后追加后缀，保留原名区别与父目录。 这些接口只生成PathBuf，不重命名文件或检查目标存在；真实写入仍须决定覆盖／create_new与处理错误。with_added_extension自Rust1.91稳定。
- `library-094` [Path::strip_prefix 按路径组件匹配前缀](index.html#library-094)：Path::strip_prefix 按路径组件匹配前缀，而不是按字符前缀；/tmp/output 不以组件 /tmp/out 开头，返回 Err。 匹配成功返回去掉前缀后的相对 Path 借用；/tmp/out/a/b.txt 去掉 /tmp/out 得到 a/b.txt。 strip_prefix 只做路径语法比较，不访问文件系统，不解析符号链接或 ..。 相同组件前缀不构成安全目录隔离，剩余..或符号链接仍可改变实际目标；本题Unix路径拼写。
#### 系统文本与原样检查

- `library-076` [OsString 保留操作系统原生文本](index.html#library-076)：OsString 与 OsStr 不保证有效 UTF-8；to_str 无法无损表示时返回 None，to_string_lossy 可能替换非法内容，不能用显示字符串无损还原原路径。Path::to_str返回Option<&str>，路径的原生表示可无损作为UTF-8时返回Some，否则None；等同于对该Path的as_os_str视图调用to_str，不改变原路径或访问文件系统。路径合法不代表其文本必为UTF-8。
- `engineering-040` [OsString 转成 String 必须处理失败](index.html#engineering-040)：OsString 保存平台原生的字符串，不保证是有效的 UTF-8。into_string 把 OsString 转成 String，返回 Result：内容是有效 UTF-8 时返回 Ok(String)，否则返回 Err，Err 中保留原来的 OsString。
- `io-path-name` [按原样输入限制单个普通名称](index.html#io-path-name)：file_name只取末尾普通组件，可忽略前面的组件或尾部分隔符。要求输入原样就是单个普通名称时，比较返回OsStr与整个原输入；Some本身不是限制证明。 本例Unix宿主路径语法：report及隐藏名成立，./前缀、尾斜杠、目录路径不成立，..不是普通末尾名称。纯路径比较不访问文件系统，也不防符号链接或竞态。
### 文件与目录

#### 归属、创建与查询

- `io-owned-fixture` [实际新建独占示例目录并检查清理](index.html#io-owned-fixture)：create_dir原子占用空闲目录名，AlreadyExists仅换候选；本例最多32次，其他错误立即返回。不预删碰撞目录，不复用已有数据。 demo只使用传入的绝对root和新文件名。fixture::run正常或Err后都清理本次目录，清理失败返回/报告；不切换进程cwd。当前可信单用户环境不讨论外部恶意替换路径的安全隔离。
- `engineering-041` [read_to_string 同时校验读取与 UTF-8](index.html#engineering-041)：fs::read_to_string 把整个文件读入一个 String。文件无法读取，或者内容不是有效的 UTF-8 时，read_to_string 返回 Err(io::Error)。文件不存在时错误类别为 ErrorKind::NotFound；文件可读取但内容不是有效UTF-8时为 ErrorKind::InvalidData。它使用文件打开和Read文本读取的契约，不自动丢弃或替换坏字节。
- `engineering-039` [创建末级目录与递归准备目录](index.html#engineering-039)：create_dir只创建末级目录，父目录需已存在且末级名空闲。create_dir_all可创建缺失中间目录，已经存在的目录也成功；普通文件占据目录位置会报错。 本例root是本次独占新目录，data也用create_dir建立。create_dir_all失败之前可能已有部分目录建立，不是事务。所有示例目录最终只由fixture清理。
- `resources-074` [路径存在性查询区分缺失和查询错误](index.html#resources-074)：Path::exists 在查询元数据失败时也返回 false，不能仅凭 false 认定目标不存在。Path::try_exists 返回 io::Result<bool>，以 Err 保留查询错误。 Ok(false) 与 Err 分别表示不存在和查询失败。查询后文件系统仍可能变化，不能把查询当成创建的原子保证。本例在新目录中运行，NUL 不能成为普通路径字符。
- `resources-091` [read_dir 遇到缺失路径返回错误](index.html#resources-091)：fs::read_dir 打开目录并返回迭代器结果；路径不存在返回 NotFound 错误，路径是普通文件时返回 NotADirectory 错误。 read_dir 只遍历给定目录的直接子项，不递归进入子目录；每个条目还需要用 entry? 处理单项错误。
- `engineering-042` [打开文件：创建、截断与追加](index.html#engineering-042)：File::create创建缺失文件或截断已有文件。OpenOptions各开关默认false；create允许缺失时新建，append保旧内容并写到当时末尾，append也提供写权限。 create(true).append(true)可处理已有/缺失日志；多次写入不构成整体事务，创建或write失败都保Result。本例root内自有文件不存在覆盖读者数据。
- `io-create-new` [create_new 原子拒绝覆盖已有名称](index.html#io-create-new)：File::create_new原子检查名称空闲并新建，已存在返回AlreadyExists而不截断已有内容。父目录必须存在；不需要exists后再create的两次有竞态操作。 本例只在自有root中操作，已有notes保原内容；first新建可写，missing/report父目录缺失。创建成功不等于后续写入成功，每步Result都检查。
- `engineering-076` [truncate 在成功打开文件时清空原内容](index.html#engineering-076)：OpenOptions::truncate(true) 在文件成功打开时将已有文件的长度截为 0，需要写入权限。本例用 write(true) 启用写入。 write(true) 本身不会清空已有内容；从文件开头写入较短内容时，未覆盖的尾部仍保留。truncate 不负责创建文件，创建行为由 create 或 create_new 决定。 只有 read(true) 且要求 truncate(true) 的选项组合无效，应检查打开操作返回的错误。错误类别和文本可能随平台变化。
#### 位置、长度与更新

- `engineering-060` [复制文件句柄与重新打开的偏移](index.html#engineering-060)：File::try_clone产生另一个可持有的句柄，但共享读写位置；重新File::open同一路径获得独立位置。释放一个句柄不影响另一个继续使用。 本例有限稳定ASCII文件，每次read_exact1字节，当前偏移按实际调用推进。按同一路径不表示同一打开状态。
- `io-file-length` [文件长度与句柄偏移分别维护](index.html#io-file-length)：File::set_len改变文件长度，不改变现有句柄偏移。需要读取／定位／覆盖时read(true).write(true)打开；File::open只读，后续write失败。 SeekFrom::End(0)显式定位新末尾，write从当前位置写；这里文件稳定且仅一个写者。读取长度和当前位置不能混同。
- `engineering-066` [追加写入始终写到末尾，继续读取前恢复位置](index.html#engineering-066)：OpenOptions::append(true) 使写入从当时的文件末尾开始。提前 seek 到其他位置不会把追加改成覆盖。读与追加共用句柄时，写入可能改变读取位置；需要继续先前的读取时，在写入前保存位置，写入后显式恢复。
- `resources-066` [从文件末尾读取固定字节时要处理短文件](index.html#resources-066)：SeekFrom::End(n) 以文件末尾为基准，目标偏移是 len + n；负数使目标小于 0 时，标准库返回 InvalidInput。 读取末尾固定字节前，先取得文件长度，用 saturating_sub 把起点夹到 0；短文件因此从开头读取全部内容。 seek 到起点后，read_to_end 从当前位置读到 EOF 并把字节追加到 Vec。
- `engineering-063` [UTF-8 校验失败时，缓冲内容与读取位置分别怎样变化](index.html#engineering-063)：Read::read_to_string 将 UTF-8 文本追加到传入的 String。因输入不是有效 UTF-8 而失败时，String 保持不变；这一保证不意味着输入源回退到读取前的位置。其他 I/O 错误需要按各自契约处理。
- `engineering-109` [read_to_string 失败时保留目标 String](index.html#engineering-109)：Read::read_to_string因无效UTF8返回InvalidData时，目标String不变；不规定必须采用某种临时缓冲算法，其他I/O错误按各自契约处理。目标不变不保证输入位置回退。 read_to_string 成功时把读到的文本追加到目标 String 末尾，并返回读入的字节数。
- `io-replaced-path` [路径替换不改变此前已打开的文件](index.html#io-replaced-path)：Unix同文件系统内rename暂存文件可替换已有目标路径；此前打开句柄仍访问原文件，重新按路径打开才得到新文件。名字与已打开文件身份不同。 本例仅自己root内两文件；rename不保证跨文件系统或所有平台相同。未声明sync_data/sync_all，不称断电持久发布。
#### 目录、链接与权限

- `io-directory-entry` [用目录项完整路径读取文件](index.html#io-directory-entry)：DirEntry::file_name只是末尾名称，entry.path含read_dir输入路径前缀。读取用entry.path，展示用file_name；裸名称由调用进程cwd解释，不自动指向被遍历目录。 本例只遍历一个普通直接子项，entry?与file_type?保留错误。to_string_lossy只作显示，不拿显示文本还原真实路径；一般顺序不保证，多个结果需按任务排序。
- `io-link-metadata` [符号链接本身、目标与目录项类型](index.html#io-link-metadata)：symlink_metadata查询末级链接自身，metadata跟随符号链接查询目标；链接存在不保证目标存在。DirEntry::file_type也查询目录项自身，Path::is_file跟随目标且隐藏查询错误。 当前Unix相对链接目标从链接所在root解释，所有路径由本例独占创建。metadata失败是Result，不当作普通文件；目录迭代每个entry亦需?。
- `io-remove-file` [删除缺失文件与保留其他错误](index.html#io-remove-file)：remove_file缺失返回NotFound；清理任务允许缺失时可把它当已完成，其他错误仍保留，不能把所有Err视为成功。remove_file不是递归目录删除。 仅删除自己root下创建的文件，目录删除错误后仍由fixture收尾。查询后再删除不是原子检查，直接按删除结果处理。
- `io-hard-link` [硬链接共享文件而不是复制内容](index.html#io-hard-link)：hard_link新增同文件的另一个名称，不复制内容；通过任一名字就地写入另一名可见。删除一个名字不使其他硬链接名字失效。 目标名字已存在时报AlreadyExists且保原文件。当前同一自有目录、稳定路径的本地文件系统演示；不当作抗任意并发路径替换的隔离。
- `resources-064` [复制前判断两个路径是否指向同一个文件](index.html#resources-064)：在 Unix 本地文件系统上，设备编号 dev 与 inode 编号 ino 一起标识文件。硬链接可让不同路径拥有相同的这两个编号。 本例在源和目标路径保持稳定的条件下检查文件身份。目标缺失可以继续复制，其他元数据错误立即返回。复制到同一个文件可能截断原内容。
- `resources-069` [remove_dir 只删除空目录](index.html#resources-069)：std::fs::remove_dir 只能删除空目录；目录中还有文件或其他条目时返回 Err。本例的非空目录得到 DirectoryNotEmpty 并保持存在。 先删除目录内的文件，再调用 remove_dir 才能成功；remove_dir 不会递归删除内容。 remove_dir_all 会递归删除目录及其内容；需要只删除空目录时应使用 remove_dir，避免意外清理文件。
- `resources-072` [remove_dir_all 删除目录时不跟随符号链接](index.html#resources-072)：remove_dir_all 递归删除指定目录的内容，再删除目录自身。遇到符号链接时删除链接本身，不进入链接指向的目标目录。 当前Unix符号链接接口，准备与删除均只在本次root内；外部替换路径不属于可信单用户演示假设。完成后也清理本次root，绝不预删固定旧目录。
- `engineering-087` [相对符号链接目标以链接目录为基准（Unix）](index.html#engineering-087)：read_link 返回符号链接保存的目标路径，不自动规范化。Unix 的相对链接目标相对于链接所在目录，而不是调用进程的当前目录。 要按返回的相对目标打开文件，需结合链接的父目录。若目标已经是绝对路径，Path::join 会采用绝对目标。示例只在独立运行目录创建和清理自己的 fixture。
- `engineering-067` [先解析符号链接，再处理路径中的 ..（Unix）](index.html#engineering-067)：fs::canonicalize 查询文件系统，返回解析符号链接后的规范绝对路径。先解析符号链接，再处理后面的 ..，目标可能与文字消去得到的路径不同。目标不存在时返回 I/O 错误，不能用于给尚不存在的文件做纯文字整理。
- `io-permissions-restore` [保存并恢复原 Unix 权限模式](index.html#io-permissions-restore)：Unix上set_readonly(true)清除所有写位，false会设置写位，不恢复原先模式。需保存原Permissions并显式恢复；当前只修改自己新建文件。 先保存操作Result再调用恢复，操作失败也尝试恢复。mode&0o777只看普通读写执行位，不据此推断完整ACL或所有平台权限。
- `io-file-lock` [分别打开文件并试探排他锁](index.html#io-file-lock)：File锁自Rust1.89稳定；try_lock立即尝试，WouldBlock表示另一个句柄的锁占用，Error携带其他I/O错误。重复对同一或克隆的持锁句柄加锁结果未指定，可能死锁，本例不做。 锁是否强制阻止不持锁读写取决平台，不能由加锁推出读写全被阻断。当前macOS本地新文件，各句柄分别open；第一个只try_lock，不调用无限等锁接口，释放后第二个再尝试。
### 缓冲读取

- `engineering-044` [read_line 追加到缓冲区并保留换行](index.html#engineering-044)：BufRead::read_line把读到的一行追加到String，保留LF或CRLF，返回本次字节数；0表示当前末尾。复用需按任务clear，不以String已有长度当本次读取量。
- `engineering-064` [用 fill_buf 查看缓冲，用 consume 推进读取位置](index.html#engineering-064)：BufRead::fill_buf 借出当前未读字节；缓冲为空时才从底层补充。查看切片不会消费字节。consume(n) 标记其中 n 字节已经读过，n 不能超过当前未读字节数。一次 fill_buf 不保证包含完整输入或完整一行。
- `engineering-045` [逐行读取文本并传播每条错误](index.html#engineering-045)：BufRead::lines 逐行返回 io::Result<String>，每一行已经去掉行尾的 LF 或 CRLF。读取失败或者内容不是 UTF-8 时，对应的项是 Err。对每一项使用 ? 会传播错误；使用 filter_map(Result::ok) 会跳过出错的行，不报告错误。
- `io-byte-marker` [按字节读取前言再读文本正文](index.html#io-byte-marker)：read_until按字节读取直到分隔符或EOF，并把分隔符也追加Vec；返回字节数不证明命中，需检查最后字节。前言可含非UTF8，正文lines需文本有效。 lines.next().transpose把Option<Result<String>>变Result<Option<String>>，无正文是OkNone，空行是Some空String，编码或读取失败保Err。
- `engineering-080` [BufRead::split 读取字节记录，lines 解码文本](index.html#engineering-080)：BufRead::split按给定字节分隔输入，产生Result<Vec<u8>>，每段不含分隔字节，不要求记录是UTF8。 BufRead::lines产生Result<String>，需要把记录解码为有效UTF8。下游collect<Result<...>>遇首个Err停止收集。
- `io-buffer-position` [BufReader 的逻辑位置与底层交接](index.html#io-buffer-position)：BufReader可预读，调用者逻辑位置与底层物理位置不同。into_inner丢弃未消费缓冲，不自动回退底层；可定位底层交接前用seek(Current(0))同步逻辑位置。 当前Rust1.100.1请求容量4、Cursor有限输入；物理4和缓冲2是本次观察，不推任意reader或所有实现。stream_position保留缓冲，seek同步清空。
### 缓冲写入

#### 提交与错误

- `resources-063` [BufWriter 缓冲写入与收尾失败后重试](index.html#resources-063)：BufWriter 的 write_all 可能只把数据放进缓冲。析构会尝试写出并忽略错误。into_inner 显式写出并返回失败；失败时可从 IntoInnerError 取回原 BufWriter 和其中尚未写出的数据。
- `resources-070` [into_parts 拆开 BufWriter 并取回未写出的缓冲](index.html#resources-070)：BufWriter::into_parts 消耗缓冲写入器，返回底层写入器与未写缓冲的结果，不尝试 flush。调用方负责继续处理这些字节。 缓冲结果通常为 Ok(Vec<u8>)。若底层写入器曾 panic，可返回 WriterPanicked；本例的 Vec 写入器没有该情形。不能把 write_all 成功等同于底层已经收到所有字节。
- `resources-082` [BufWriter::into_inner 只写出缓冲，不调用底层 flush](index.html#resources-082)：BufWriter::into_inner 尝试把外层缓冲中的字节写给底层写入器，然后返回底层写入器；它不调用底层 Write::flush。 需要底层刷新时，在 into_inner 前对 BufWriter 调用 flush，或在取回底层写入器后显式调用 flush。into_parts 只拆开两者，不写出缓冲。 底层 flush 的失败不会由 into_inner 触发；into_inner 只报告写出外层缓冲时的错误。
- `resources-093` [BufWriter 丢弃时忽略刷出错误](index.html#resources-093)：本例空缓冲容量至少16，写8字节留在缓冲。需要检查收尾可flush，或用into_inner检查外层缓冲写出错误；后者不转发底层Write::flush。 BufWriter的Drop尝试写出缓冲，底层返回Err会被忽略，不能据此报告成功。底层主动panic另论，不能泛称Drop永不panic；之前有底层write panic时也不能任意重试。
- `io-copy-flush` [io::copy 已写入量与缓冲刷新错误](index.html#io-copy-flush)：io::copy把输入字节交给指定Write，成功返回该对象接受的总量；目标为BufWriter时可能仍在缓冲。BufWriter::flush先写出缓冲再调用底层flush。 本例write错误留下3缓冲字节、未调用底层flush；底层write成功而flush错误时字节已交付，缓冲空且flush调用1。结果计数与实际状态分开，不由Err推全部没写。
#### 定位、行与片段

- `io-buffer-seek` [BufWriter 定位前先写出缓冲](index.html#io-buffer-seek)：BufWriter的seek先尝试写出缓冲，再把定位交给底层。写出失败时返回错误，不转发底层seek；已写部分可能存在，不回滚。 本例Sink第一次write返回Other且无进展，第二次成功后定位0修补003。Cursor内存是受控模拟，不称磁盘持久。
- `io-line-writer` [LineWriter 在换行和显式刷新时提交](index.html#io-line-writer)：LineWriter在遇换行时写出完整行，未换行的短尾部可留缓冲；flush提交剩余并报告错误。缓冲满或大写入也可触发底层写，不把换行说成唯一写出条件。 当前Vec底层接受所有字节，first空、line为start换行、next在flush后出现；这不是文件断电持久性保证。
- `resources-087` [BufWriter 大写入绕过内部缓冲](index.html#resources-087)：with_capacity只保证至少请求容量，当前实现的write_all大块可先写出已有缓冲再直交底层。具体调用记录依实际capacity和writer接受量，不能把请求8说成所有实现必恰8。 小写能容纳时可留缓冲，后续写入余量不足也可触发已有缓冲写出，并非必须实际填满。into_inner写出外层缓冲而不调用底层flush，into_parts只拆出不提交。
- `resources-086` [默认 write_vectored 只写第一个非空片段](index.html#resources-086)：默认write_vectored把第一个非空IoSlice交给write；全部为空时仍调用write(empty)。返回值由底层write决定，允许短写或Err，不保证无条件Ok0。 需要写完片段时按实际写入量advance_slices推进；Interrupted重试，仍有非空数据但Ok0报告WriteZero，其他错误返回。不通过break伪报完整成功。
### 时间与经过时长

- `library-077` [Duration 用非负时长处理减法边界](index.html#library-077)：Duration 表示非负秒与纳秒；checked_sub 在结果为负时返回 None，saturating_sub 返回零，直接减法会 panic，不能把时长当作带符号时间差。
- `library-081` [Instant 用于单调经过时间](index.html#library-081)：Instant 表示单调时间点，适于测量经过时间，不能当日历时间；测试核对时间差的合法性质，不断言实测耗时等于某个常数。
- `library-082` [SystemTime 的先后比较可能失败](index.html#library-082)：SystemTime 是系统时钟时间，duration_since 在被减时间晚于当前值时返回错误；不能用系统时钟差代替总是非负的单调经过时间。
### 参数、环境与进程

#### 启动与输入

- `engineering-048` [启动自己子程序并分别检查退出码与输出](index.html#engineering-048)：Command直接启动程序，arg一项、args逐项，不通过shell。output含ExitStatus/stdout/stderr，错误文字不自动决定状态；main正常返回ExitCode保析构。 本例只启动自己可执行文件的有限子模式，每个结果量有界；managed用try_wait检查750ms预算，超时kill后wait并检查清理错误。它不是任意大输出进程管理器，不能先等退出再读无限管道输出。 managed只用于本课已审读的有限子模式和固定小输出。等待期限750ms在内部收尾，不放宽网页2秒预算；超时/查询错误尝试kill与wait。大输出需要同时读取管道，不可复用本辅助。写入许可也仅固定1字节，不能推广任意大输入。
- `io-child-args` [Command 参数原样传递不经 shell 展开](index.html#io-child-args)：Command::arg传一项、args把每项传成独立参数；直接启动不通过shell，因此空格不分词、星号不扩文件，空String仍是一项。 子程序固定输出有限参数列表，status单独检查；路径/原生参数可用OsString，不用拼接shell字符串。Windows特殊命令处理另有平台规则，本例直接当前Rust程序。 managed只用于本课已审读的有限子模式和固定小输出。等待期限750ms在内部收尾，不放宽网页2秒预算；超时/查询错误尝试kill与wait。大输出需要同时读取管道，不可复用本辅助。写入许可也仅固定1字节，不能推广任意大输入。
- `io-child-input` [写入子进程 stdin 后关闭写端形成 EOF](index.html#io-child-input)：Stdio::piped建立管道，spawn后Child.stdin是写端。take取出句柄后由新持有者释放，子read_to_string才能读EOF；wait不能关闭外部另持有的句柄。 wait_with_output会关闭仍由Child持有的stdin。此处用有界finish先显式take/drop原持有端，输出是固定短文本；写失败也cancel/wait，不能用sleep建立EOF。 managed只用于本课已审读的有限子模式和固定小输出。等待期限750ms在内部收尾，不放宽网页2秒预算；超时/查询错误尝试kill与wait。大输出需要同时读取管道，不可复用本辅助。写入许可也仅固定1字节，不能推广任意大输入。
- `io-child-cwd` [子进程工作目录不改变父进程](index.html#io-child-cwd)：Command::current_dir只为子进程设置工作目录；父进程不切cwd。相对路径从各进程cwd解释，使用绝对current_exe避免可执行路径基准变化。 本例目录和文件由fixture独占创建，子有限输出由managed等待回收后才清理。失败状态、stdout与stderr独立，不读取个人文件。 managed只用于本课已审读的有限子模式和固定小输出。等待期限750ms在内部收尾，不放宽网页2秒预算；超时/查询错误尝试kill与wait。大输出需要同时读取管道，不可复用本辅助。写入许可也仅固定1字节，不能推广任意大输入。
- `resources-089` [保留 Child 句柄，显式取消并回收](index.html#resources-089)：Child的Drop不杀进程也不等待。真正丢弃唯一句柄后标准库不能取回它，故drop(child)仅作静态说明，本课实跑保留Child并验证显式管理，不假称实跑证明Drop。 子程序收到父G许可才写marker；取消分支不发许可直接kill并wait_with_output回收。输入许可决定顺序而非sleep，路径用arg原样传入不拼shell。finish只限短受控子程序，清理错误不能忽略。 managed只用于本课已审读的有限子模式和固定小输出。等待期限750ms在内部收尾，不放宽网页2秒预算；超时/查询错误尝试kill与wait。大输出需要同时读取管道，不可复用本辅助。写入许可也仅固定1字节，不能推广任意大输入。
- `engineering-102` [正常退出码、信号终止与启动失败](index.html#engineering-102)：Unix进程被信号终止时ExitStatus::code为None；正常退出得到Some退出码，success只在正常0时true。发送可忽略信号不保证终止，本例kill未许可的受控自身子程序并回收。 不能启动程序时Command::spawn返回ioError而非非零ExitStatus。本例不存在程序路径在自己root内未创建，不会意外执行全局未知名称。当前Unix实测None，Windows强制终止状态规则不在本例验证。 managed只用于本课已审读的有限子模式和固定小输出。等待期限750ms在内部收尾，不放宽网页2秒预算；超时/查询错误尝试kill与wait。大输出需要同时读取管道，不可复用本辅助。写入许可也仅固定1字节，不能推广任意大输入。
#### 参数、环境与Cargo路径

- `engineering-046` [args_os 保留不能表示为 UTF-8 的参数](index.html#engineering-046)：env::args() 的迭代器遇到非 Unicode 参数时会 panic。env::args_os() 以 OsString 保留系统传入的参数。文件参数可由 args_os 读取，再存为 PathBuf。 managed只用于本课已审读的有限子模式和固定小输出。等待期限750ms在内部收尾，不放宽网页2秒预算；超时/查询错误尝试kill与wait。大输出需要同时读取管道，不可复用本辅助。写入许可也仅固定1字节，不能推广任意大输入。
- `engineering-047` [区分编译期与运行期的环境变量](index.html#engineering-047)：env::var 返回 Result<String, VarError>：环境变量不存在时返回 Err(NotPresent)，值不是 Unicode 时返回 Err(NotUnicode)。env::var_os 返回 Option<OsString>，保留系统的原始值。 env! 在编译时读取环境变量，把结果作为字符串常量保存在程序中。缺失变量会使编译失败。option_env! 在缺失时得到 None。std::env::var 读取当前进程运行时的环境。 managed只用于本课已审读的有限子模式和固定小输出。等待期限750ms在内部收尾，不放宽网页2秒预算；超时/查询错误尝试kill与wait。大输出需要同时读取管道，不可复用本辅助。写入许可也仅固定1字节，不能推广任意大输入。
- `engineering-103` [env! 编译期读取环境变量，std::env::var 读取运行时环境](index.html#engineering-103)：env! 在编译期读取环境变量，缺失时编译失败；option_env! 在编译期读取，缺失时返回 None。 std::env::var读取当前运行进程环境。Cargo原生run/test会提供相应Cargo环境；网页先build再直接执行复制产物，不保证CARGO_PKG_NAME存在。当前网页unset是该执行路径结果，不是Cargo通用规则。
- `io-cargo-cwd` [Cargo run、test 与包内路径的工作目录](index.html#io-cargo-cwd)：原生cargo run保持调用Cargo的cwd，不因-p选择成员包而切目录。cargo test为每个包的单元／集成测试设置包根cwd。进程cwd是共享状态，不是每线程独立，应使用明确路径不并行切cwd。 env!(CARGO_MANIFEST_DIR)在编译时嵌入本包清单目录，可明确join包内文件。网页程序路径是build后directexec，当前命令cwd分别由配方给出；不注入运行环境伪装Cargo。原生导出命令另实际验证。
### 词频 CLI 项目

#### 读取与统计

- `engineering-049` [词频项目一：解析输入源与正整数 top](index.html#engineering-049)：wordfreq 的调用格式是 wordfreq [--top N] [FILE]。parse_args 逐个检查 args_os 中的参数：--top 最多出现一次，N 必须是能表示为 usize 的正整数；FILE 最多一个。--top 缺少值、N 为 0 或负数、未知选项、多余文件都会返回 ArgsError。文件名保存为 PathBuf。
- `engineering-050` [词频项目二：统一读取标准输入与文件](index.html#engineering-050)：read_input 负责读取文本：有 FILE 时用 fs::read_to_string 读取文件，没有 FILE 时从标准输入读取。两种情况都返回 io::Result<String>。内容是有效的 UTF-8（包括空文本）时返回 Ok；文件不存在、内容不是 UTF-8 或读取失败时返回 Err。
- `engineering-051` [词频项目三：按空白切词后逐词转小写](index.html#engineering-051)：words 用 split_whitespace 按空白切分文本，再把每个词转成小写，作为统计时使用的键。Rust 和 rust 转成同一个词 rust；标点保留，go! 仍然是 go!。空输入返回空的 Vec。to_lowercase 不等于完整的 Unicode case folding，例如 ß 不会变成 ss。
- `engineering-052` [词频项目四：entry 更新相同键的次数](index.html#engineering-052)：count_words 用 HashMap 统计每个词出现的次数。counts.entry(word).or_insert(0) 返回这个词对应计数的可变引用，键不存在时先插入 0。每遇到一个词，就把对应的计数加 1。
#### 输出与验收

- `engineering-053` [词频项目五：排序同时比较次数与词序](index.html#engineering-053)：sort_counts 把统计结果排序：次数多的在前；次数相同时，按词的字符串顺序升序排列。比较器先比较次数，次数相同再比较词。排序之后，结果不再受 HashMap 迭代顺序的影响。
- `engineering-054` [词频项目六：排序后截取 top 并写出行](index.html#engineering-054)：write_rows 在排序完成后调用。如果指定了 --top N，先用 truncate(N) 只保留前 N 行；N 大于行数时保留全部行。每一行输出一个词、一个空格、次数和一个换行。output 的类型是 impl Write，测试可以用内存缓冲区检查输出。
- `engineering-055` [词频项目七：错误只写 stderr 并返回失败](index.html#engineering-055)：main 调用 execute 完成解析、读取、统计和写出。execute 返回 Ok(()) 时，main 返回 ExitCode::SUCCESS。execute 返回 Err 时，main 把错误信息写到标准错误，并返回 ExitCode::FAILURE。 参数或读取错误在write_rows之前返回，stdout无词行；写入失败可能已输出部分前缀，不能承诺任何Err都stdout为空。main诊断写stderr且返回失败，不能回滚目标。
- `engineering-056` [词频项目八：验收缺失的次级排序](index.html#engineering-056)：端到端验收须同时检查状态、stdout和stderr，正常输出应独立于HashMap遍历顺序。只按次数排序遗漏同频词比较，结果可能偶然通过一个输入，不能当完整实现。

## 11 标准线程、同步与网络（73 节）

### 线程创建与回收

#### 创建、结果与失败

- `concurrency-001` [创建线程并取回返回值](index.html#concurrency-001)：thread::spawn 在新线程中运行一个闭包，返回 JoinHandle<T>，其中 T 是闭包返回值的类型。对 JoinHandle 调用 join 会等待线程结束，并返回 Result<T>。
- `concurrency-002` [回收所有线程后汇总结果](index.html#concurrency-002)：要确认所有线程都已结束，需要保存每个线程的 JoinHandle，然后对每个句柄调用 join。join 的顺序只决定取结果的顺序，不决定线程的执行顺序。
- `concurrency-003` [join 的线程失败与正常业务错误](index.html#concurrency-003)：闭包正常返回Err值时join为Ok(Err)，线程panic展开才外层Err。abort策略不会展开或返回join，本课不运行abort。 Cleanup在本线程中执行Drop，panicking只查当前展开状态，正常业务Err是false；本例保默认panic hook，处理外层Err不意味着stderr安静。
- `threads-panic-payload` [join 的拥有 panic 载荷与 downcast](index.html#threads-panic-payload)：join的Err携带拥有的Box<dyn Any+Send>，downcast<T>成功得到Box<T>，失败在Err交回原Box。使用ok()丢弃失败载荷是本例明确选择，不是panic没有载荷。 保默认panic hook向stderr报告，join仍Err而父线程继续。panic_any9与文本panic的实际类型不同；不将线程panic当业务Result。
- `concurrency-007` [Builder 配置线程名与创建错误](index.html#concurrency-007)：thread::Builder 先配置线程的属性，再调用 spawn 创建线程。Builder::spawn 返回 io::Result<JoinHandle<T>>：创建线程失败时返回 Err。线程执行时的 panic 由 join 的返回值报告。 thread::spawn 创建的线程默认没有名字。Builder::name 接收 String，可在创建线程前设置名字。线程内用 current().name() 读取 Option<&str>。
- `threads-identity` [线程名可重复，身份用 ThreadId 比较](index.html#threads-identity)：ThreadId标识线程身份，不同线程不同，名字可重复。句柄thread.id与当前线程current.id一致，不依可打印数字或名称区分身份。 先两次join再处理失败，不因第一条panic遗弃第二条。Builder创建失败也需处理，此例创建成功路径；不扩线程管理平台。
- `concurrency-054` [available_parallelism 返回 io::Result<NonZeroUsize>](index.html#concurrency-054)：std::thread::available_parallelism 返回 io::Result<NonZeroUsize>；成功值保证非零，取 usize 需要调用 .get()，查询失败时返回 Err。 成功返回NonZeroUsize是默认并行度估计，不是确切物理CPU数、线程数量上限或性能保证。查询可能Err，可按需求返回错误或选后备值，不规定唯一处理。
#### 拥有捕获与作用域

- `concurrency-004` [用 move 将拥有的数据交给线程](index.html#concurrency-004)：spawn要求闭包及返回值的类型满足Send+'static，不能持有不满足界限的短期局部借用。拥有String可满足并在线程结束时释放，'static不是要求对象永久存活；move引用不延长输入有效期。
- `concurrency-005` [作用域线程借用局部数据](index.html#concurrency-005)：thread::scope允许线程借用外部数据，在离开前等待未显式join的线程。需要线程返回值可保存ScopedJoinHandle并join；数据须活过scope。自动回收panic与显式Err处理另节解释。
- `threads-scope-panic` [作用域自动回收的 panic 与显式 join](index.html#threads-scope-panic)：scope自动join未显式处理的线程，若其panic则scope也panic；显式join并处理Err可以正常离开scope。不是线程panic自动变成业务Err。 当前两次受控panic都保默认hook，catch_unwind捕获scope展开；没有运行abort策略。
- `concurrency-006` [作用域线程修改互不重叠的切片](index.html#concurrency-006)：thread::scope 中的线程可以借用局部数据，但借用规则不变：同一个数据同一时间只能有一个可变引用。split_at_mut 把一个可变切片分成互不重叠的两段，每段可以分别交给一个线程。
### 线程类型与局部状态

- `concurrency-008` [Send 判断值能否跨线程转移](index.html#concurrency-008)：Send是类型的安全线程转移能力，编译器根据组成通常自动推导，move不增加此能力。String可Send，Rc采用非原子共享计数而不可Send，即使当前只有一份句柄。 spawn对闭包捕获和返回值要求Send及合适static类型界限；static不是值永久存活，拥有String可在线程结束释放。实际字段捕获另节解释，不在此粗推整个结构体。
- `concurrency-009` [Sync 判断共享引用能否跨线程](index.html#concurrency-009)：Sync 表示 &T 可以安全地转移到其他线程，也就是多个线程可以同时通过共享引用使用 T。T: Sync 等价于 &T: Send。Cell 和 RefCell 不满足 Sync。
- `threads-field-capture` [线程闭包只捕获实际使用的不相交字段](index.html#threads-field-capture)：Rust2021起闭包按实际使用的不相交字段捕获。move只使用report.rows会移走Vec而不捕获Rc_title；spawn检查闭包实际捕获值，不按整个原结构体粗略判断。 rows迭代消耗整个Vec而title仍留原线程，使用整个report或借其整体会改变捕获情况。Send不由move自动创建，不影响引用期。
- `traits-089` [Box<dyn Error> 不自动实现 Send](index.html#traits-089)：Box<dyn Error>不自动Send；要转移拥有错误，可使用Box<dyn Error+Send>且具体类型符合。单纯拥有转移不额外要求Sync；若共享引用则另检查Sync。 trait对象自动能力也可来自其父trait，不泛称只有显式列出的能力。本例require_send只做类型检查并返回值，不启动线程；checked不是消息已跨线程。
- `threads-phantom-send` [零大小 PhantomData 仍影响线程类型能力](index.html#threads-phantom-send)：PhantomData<T>是零大小标记，不存实际T却让类型按T的自动Send/Sync参与推导。Rc标记使包装类型不能Send，String标记仍可Send，不因标记为空忽略线程契约。 本例只有静态类型检查，不启动线程。原泛型PhantomData基础在05，布局数值与dropcheck后章，不以实际标记空证明所有包装同布局。
- `threads-arc-read` [多个线程借读同一个 Arc 数据](index.html#threads-arc-read)：Arc::clone增加同分配强所有者，不复制内部Vec，线程借读len需内部类型Send/Sync与来源寿命条件。Arc本身不提供共享可变引用。 所有join先收集，失败也不提前丢其余句柄。工作线程结束后其Arc释放，主线程唯一持有data。计数当前无竞争并在join后观察，不据运行中瞬态计数设计同步。
- `threads-arc-into-inner` [各线程交出 Arc 时只有一方取回拥有值](index.html#threads-arc-into-inner)：每份强Arc都调用into_inner时恰好一次Some(T)，其余None；线程胜者不固定。None也消费强句柄，与try_unwrap失败Err保句柄不同。 两次join都先执行，再处理结果，不依线程身份推谁获得值。只对返回并集数量和内容验收。
- `threads-cyclic-observer` [构造弱自引用后在线程中升级观察](index.html#threads-cyclic-observer)：new_cyclic闭包内尚未完成拥有对象，upgrade为None；构造完成且强所有者存在时观察线程可升级。Weak不形成强环，也不保证永久可升级。 主线程保registry活到worker_join后，保证该次线程升级成功；随后释放最后强句柄才None。不把WeakNone等于任何情形的T已经析构。
- `concurrency-041` [thread_local 的独立实例与 with 访问范围](index.html#concurrency-041)：thread_local! 声明线程局部键 LocalKey，每个访问它的线程拥有独立的值。with 将当前线程实例的共享引用短暂传给闭包。用 Cell 可通过该引用更新当前线程的计数。 LocalKey::with 把线程局部值的引用交给访问闭包。这个引用只在访问回调约定的范围内有效，不能把依赖它的文本切片返回到 with 外；需要保留结果时返回拥有的副本。线程实例仍存活不延长该访问引用的有效期。
### 消息通道

#### 所有权、关闭与非阻塞接收

- `concurrency-010` [通道发送转移消息的所有权](index.html#concurrency-010)：channel创建发送端与接收端。send按值取得消息，非Copy String成功发送后原绑定不能再用；Copy消息传副本，原绑定仍可用。send成功不保证消费者业务处理完成。 接收返回拥有消息，recv结果与线程是否退出是两件事，保留JoinHandle进行join。丢句柄不等待是静态规则，此例不执行无法确认已回收的分离线程。
- `concurrency-011` [recv 等待消息并报告断开](index.html#concurrency-011)：缓冲区为空并且仍有发送端时，recv 等待新消息。缓冲区为空并且所有发送端都已释放时，recv 返回 Err(RecvError)。
- `concurrency-012` [克隆发送端并按来源核对消息顺序](index.html#concurrency-012)：Sender::clone 创建另一个发送端，两个发送端指向同一个队列。同一个发送端发送的消息按发送顺序到达；不同发送端发送的消息，先后顺序不确定。
- `threads-receiver-transfer` [同一 Receiver 的拥有转交与剩余消息](index.html#threads-receiver-transfer)：Receiver不Clone，但消息T:Send时其拥有值可移动到另一线程；线程可把同一Receiver作为返回值交回，随后继续读取原队列，不复制队列。 先三个消息入无界队列再关闭发送端，worker只取A并返回rx。join后的主线程取得BC，所有发送端关闭且队列空才结束。
- `concurrency-013` [关闭全部发送端后排空缓冲](index.html#concurrency-013)：对 Receiver 使用 for 循环时，只有所有发送端都已释放并且缓冲区为空，循环才会结束。只要还有一个发送端没有释放，循环就不会结束。
- `concurrency-014` [接收端关闭后取回未发送消息](index.html#concurrency-014)：Receiver 释放后，send 返回 Err(SendError)，SendError 中保存这次没有发送成功的消息。send 返回 Ok 只表示发送时接收端仍然存在，不表示消息已经被处理。
- `concurrency-015` [try_recv 区分空队列与已断开](index.html#concurrency-015)：try_recv 不等待，立即返回。返回 Err(Empty) 表示缓冲区为空，但仍有发送端；返回 Err(Disconnected) 表示缓冲区为空，并且所有发送端都已释放。
- `concurrency-048` [try_iter 只读取通道当前可取得的消息](index.html#concurrency-048)：Receiver::try_iter 不等待，只取得当前可用消息；队列暂时为空和发送端全部断开，都可以使这次迭代返回 None。 它取得消息而非借读peek，已有消息会被从队列移除。 一次 try_iter 结束不关闭 Receiver。需要区分暂时为空和断开时使用 try_recv；需要等待下一条消息时使用 recv。
#### 容量与等待

- `concurrency-016` [recv_timeout 区分等待到期与关闭](index.html#concurrency-016)：recv_timeout使用指定等待预算，Timeout只结束本次等待不关闭通道；Disconnected是发送端全部释放且队列空。实际返回时间受调度等影响，不是严格实时上界，不assert精确毫秒。
- `concurrency-017` [try_send 在缓冲满或断开时交回消息](index.html#concurrency-017)：sync_channel(n) 的 send 在缓冲满时等空间；try_send 不阻塞，Full(T) 表示当前无法立即发送，Disconnected(T) 表示接收端已断开。两种错误都返回未发送的 T；有缓冲通道的 Full 可等待接收腾出空间后重试，Disconnected 不能靠原通道等待空间恢复。
- `concurrency-018` [零容量通道完成直接交接](index.html#concurrency-018)：mpsc::sync_channel(0) 创建没有缓冲区的通道。send 会等到接收端调用 recv 取走消息后才返回。send 返回 Ok 表示消息已经被接收端取走，不表示接收端已经处理完这个消息。
- `concurrency-050` [标准通道的本地使用与 Send Sync 条件](index.html#concurrency-050)：channel<T>() 创建本地通道不要求 T:Send。Sender<T> 在 T:Send 时实现 Send 和 Sync，Receiver<T> 在 T:Send 时实现 Send，但不实现 Sync。 SyncSender是前节sync_channel有界发送端，不因消息非Sync就不能共享发送端。 共享 &Sender<T> 跨线程需要 Sender<T>:Sync。这与 Sender 可 clone、Receiver 只能单独接收是不同能力；条件由消息类型静态决定，不因当前队列为空放宽。 T:Send 就足以让 Sender<T> 与 SyncSender<T> 同时满足 Send、Sync，不额外要求 T:Sync；Receiver<T> 仍不实现 Sync。无界 channel 的 send 不因等待缓冲空间而阻塞；有界和零容量 sync_channel 的 send 有各自等待条件。
### 互斥与共享数据

#### 守卫与临界区

- `concurrency-020` [MutexGuard 提供临界区访问并负责解锁](index.html#concurrency-020)：Mutex::lock返回锁guard的Result，取得后可经Deref访问内部值，可变guard可修改。Guard实际释放时解锁，最后读取不自动提前释放。当前基本例无其他线程。
- `threads-guard-borrow` [守卫不可 Send 但可按条件共享借读](index.html#threads-guard-borrow)：MutexGuard自身不Send，T:Sync时Guard可Sync，所以&guard可被作用域线程借读；不可让子线程持有此guard后再等同锁。 主线程保guard在scope内存活，worker只从共享借用读取5，不重新lock。借用期与Send/Sync是分别条件。
- `concurrency-021` [Arc<Mutex<T>> 让多个线程安全更新](index.html#concurrency-021)：Arc 让多个线程共同拥有同一个 Mutex。Mutex 保证一次只有一个线程取得锁，读和写都在持有锁期间完成。
- `concurrency-022` [显式释放 guard 缩短持锁范围](index.html#concurrency-022)：具名MutexGuard持锁到实际释放，最后使用位置不会自动解锁。drop/离块是常见释放方式，移交给消费函数也可释放；锁忙与毒化结果分别判断。
- `threads-loop-guard` [while let 条件临时锁守卫延续到成功块](index.html#threads-loop-guard)：while let条件的临时MutexGuard在成功循环体仍可存活；任务取走不表示条件守卫已析构。用单独语句存拥有结果可使临时guard在分号处释放。 这里只用try_lock观察忙而不再次阻塞lock，不执行持锁join的死锁路径。普通具名guard按作用域析构规则处理。
- `concurrency-042` [通配符 _ 不保留临时锁守卫](index.html#concurrency-042)：当右侧调用新建 MutexGuard 临时值时，let _ = 不建立绑定，这个临时值在语句结束时被释放。若右侧是已有具名 guard，通配符不会移动它，仍由原绑定持有。 具名绑定 let _guard 会拥有守卫直到所在块结束，期间同一线程再次 try_lock 返回 Err(WouldBlock)。 let_underscore_lock 是默认 deny 的 lint：直接写 let _ = mutex.lock() 会因立即丢弃同步锁守卫而编译失败；需要显式忽略时通常应使用 drop 或具名绑定。
- `threads-static-mutex` [static Mutex 的编译期状态与线程修改](index.html#threads-static-mutex)：Mutex::new是constfn可构造static状态，内部T满足Send时Mutex可Sync。持锁线程各加1，scope结束后计数2，不需懒初始化。 不能从static移出非CopyMutex，Copy静态u32可复制，不泛称所有static只能借用。本例内部访问全通过guard，未使用static_mut。
- `threads-work-queue` [共享接收队列只在领取时持锁](index.html#threads-work-queue)：Receiver不是Sync，可用Mutex串行访问并Arc共享锁；每次只在recv期间持锁，获得拥有消息后在锁外处理。分配与公平性无固定保证，不规定每线程领取数。 发送端先全部释放，有限缓冲读尽会Err，工作线程能退出。两次join都先执行再处理失败，结果并集不丢不重；真正持续队列仍须关闭/取消协议。
#### 毒化与拥有访问

- `concurrency-023` [取回 MutexGuard 并清除毒化标志](index.html#concurrency-023)：持锁线程 panic 展开通常令 Mutex 带毒化标志，lock 返回携带 guard 的 PoisonError。into_inner 只取回 guard，不修复数据也不清除标志；is_poisoned 查询当前标志。修复并调用 clear_poison 后，后续 lock 才不再因该标志返回 Err；毒化仍只是建议性信号。
- `concurrency-045` [Mutex 毒化要结合守卫的展开时点判断](index.html#concurrency-045)：Mutex 毒化是建议性信号。通常守卫随 panic 展开释放时会标记毒化；捕获 panic 后才正常释放守卫，可能没有毒化标志。不要把未毒化当作数据回滚或不变量成立的证明。 本例按 Rust 1.100.1 标准库验证：守卫放在 catch_unwind 外时，捕获之后正常 drop，标志为 false；放在闭包内时，随展开 drop，标志为 true。AssertUnwindSafe 只处理捕获的编译约束，不恢复数据。
- `concurrency-052` [Mutex::get_mut 取得可变引用但不加锁](index.html#concurrency-052)：Mutex::get_mut 接收 &mut Mutex<T>，靠编译期独占借用直接取得 LockResult<&mut T>，不尝试加锁；已中毒时返回 Err(PoisonError<&mut T>)，可用 into_inner 取回 &mut T。 get_mut不补救被forget的guard留下的锁状态，不能从独占引用推以前所有运行时锁都已释放。 共享 &Mutex<T> 不能调用 get_mut（E0596）；try_lock 是运行时获取，已持锁返回 WouldBlock，中毒返回 Poisoned。
- `concurrency-056` [Mutex::into_inner 取出被保护的值](index.html#concurrency-056)：Mutex::into_inner 消费互斥锁并返回 LockResult<T>；未被毒化时得到 Ok(T)，直接取回内部值而不需要加锁。 锁被毒化时 into_inner 返回 Err(PoisonError<T>)，可用 PoisonError::into_inner 取回内部值。
- `concurrency-024` [用一致锁顺序避免循环等待](index.html#concurrency-024)：两个线程以不同的顺序获取两把锁时，可能互相等待。所有线程按相同的顺序获取锁，可以避免这种循环等待。
### 读写锁

- `concurrency-025` [RwLock 允许多个读者与独占写者](index.html#concurrency-025)：RwLock 有两种锁：read 返回的读 guard 可以同时存在多个，write 返回的写 guard 必须独占。读 guard 只能读取数据，写 guard 可以修改数据。
- `threads-rw-downgrade` [写锁原子降级为共享读守卫](index.html#threads-rw-downgrade)：RwLockWriteGuard::downgrade自Rust1.92稳定，消费写守卫并原子返回读守卫；中间不释放锁，所以其他写者不能插入。共享读者可继续读同版本。 降级不承诺公平/无饥饿；snapshot最后使用后也需实际释放。worker只tryread/trywrite，不执行无限等待，scope回收后drop读guard允许写。
- `concurrency-026` [RwLock 的写者毒化与调度限制](index.html#concurrency-026)：RwLock 通常在写锁持有期间发生 panic 并展开时被毒化。读锁持有者 panic 不会触发毒化。标准库对读者与写者的优先顺序没有固定保证。
- `concurrency-047` [Mutex 与 RwLock 对内部类型有不同 Sync 约束](index.html#concurrency-047)：Mutex<T>实现Sync要求T:Send；RwLock<T>实现Sync要求T:Send+Sync。Mutex串行访问内部值，RwLock允许多个线程同时取得内部值的共享引用。 Cell<u32>是Send而非Sync。Mutex<Cell<u32>>可以在线程间共享，RwLock<Cell<u32>>不满足Sync；只调用write也不改变锁类型本身的静态条件。
### 条件等待与阶段会合

#### 谓词与超时

- `concurrency-027` [Condvar 等待时释放锁并循环检查谓词](index.html#concurrency-027)：Condvar::wait 按值接收 MutexGuard，原子地释放互斥锁并开始等待，使其他线程在解锁后发出的通知能够唤醒它。返回前会重新取得同一把锁，交回新的守卫。可能发生伪唤醒，因此每次返回都要在持锁状态下重新检查谓词。 同一个Condvar随时间搭配不同Mutex可能panic，使用固定状态锁；等待仍可能无法结束，需应用自己确保更新/失败收尾。 wait 返回 LockResult<MutexGuard<T>>。重新取得锁时若发现 Mutex 已被毒化，会返回携带守卫的 PoisonError；收到通知本身不是毒化原因。通知与谓词更新必须配合，不能把一次通知当作条件必然成立。
- `concurrency-028` [notify_all 唤醒后仍由谓词决定是否继续](index.html#concurrency-028)：notify_all 唤醒所有正在等待的线程，通知本身不保存为消息。wait_while 在每次取得锁之后检查条件，条件成立时继续等待，条件不成立时返回 guard。
- `concurrency-051` [Condvar 的 wait_timeout 与 timed_out 谓词复查](index.html#concurrency-051)：wait_timeout允许伪唤醒，单次返回的timed_out=false不证明通知或条件成立，true不替代持锁谓词检查。不能把一次rawwait固定输出true当标准保证。 wait_timeout_while在谓词true且预算未尽时继续等待，通知/伪唤醒后重新检查并用剩余预算，条件false或已知到期才返回。当前无更新的空队列用helper处理伪唤醒，允许提前通知不被保留。 本例更新与等待使用同一Mutex，worker不靠sleep保证先后，状态在锁下保存。持锁退出后join，10/20ms是预算而非精确返回耗时。
#### 会合与初始化应用

- `concurrency-029` [Barrier 让固定数量线程按阶段会合](index.html#concurrency-029)：Barrier::wait 等到指定数量的线程都调用了 wait 才返回。每一轮中，只有一个线程的返回值表示它是 leader。Barrier 可以重复使用。哪个线程是 leader、线程通过的顺序都不确定。
- `threads-once-publish` [发布成功回执与 OnceLock 等待读取](index.html#threads-once-publish)：OnceLock::wait等待成功初始化，不自带失败或超时结果。不能对可能初始化失败的程序单凭wait保证结束；本例先确认发布回执及join，随后wait只借读已发布值，不冒称观察到阻塞。 完成通道使用500ms预算，初始化线程任务是有限set＋send；join确认线程结束，set第二候选Err返回自己的String。原始wait在发布期间等待的接口语义保说明，失败路径需单独协议。 join对有限worker本身仍需完成，本回执预算不提供取消任意卡死初始化函数的能力；当前worker没有等待其他许可。
- `threads-once-retry` [初始化线程 panic 回收后重试 OnceLock](index.html#threads-once-retry)：OnceLock初始化panic使单元仍为空且不毒化，后续调用可重试；线程joinErr和单元状态分别核对，默认panic hook仍报告。 scope内显式join处理Err，避免由自动join再次传播panic。只用有限受控闭包，无重入同单元死锁；LazyLock初始化panic永久毒化的前章规则不同。
- `threads-once-reset` [回收借读线程后独占复位 OnceLock](index.html#threads-once-reset)：OnceLock::take需要&mut self，取走已存拥有值并复位。先回收所有借读线程结束借用，才能独占访问；take不是并发共享复位接口。 本例scope的worker只读取已有值并立即返回，scope结束后才take。get_or_init计数是本线程普通变量，未共享给线程修改。
### 原子操作

#### 读写、更新与位运算

- `concurrency-032` [原子 load 与 store 选择合法排序](index.html#concurrency-032)：AtomicUsize 的 load 和 store 是一次原子读取和一次原子写入，通过共享引用就可以调用。load 只接受 Ordering::Relaxed、Ordering::Acquire、Ordering::SeqCst。store 只接受 Ordering::Relaxed、Ordering::Release、Ordering::SeqCst。 原子保证单次操作不可分割，Relaxed不建立其他数据发布同步；本例同线程Release/Acquire调用只示合法接口，不验证跨线程发布。
- `concurrency-033` [fetch_add 保证整个递增不可分割](index.html#concurrency-033)：fetch_add 是一次原子操作：读取旧值、加上指定的数、写回新值，并返回旧值。先 load 再 store 是两次独立的原子操作，即使使用 SeqCst，也不是一次原子递增。
- `concurrency-034` [swap 与位运算原子地返回旧状态](index.html#concurrency-034)：swap 把原子变量的值替换成新值，并返回替换之前的旧值。fetch_or 对旧值和参数做按位或，把结果写入原子变量，并返回操作之前的旧值。 随后的load在有其他写者时可能已看到再更新，本例只把具体操作返回的旧值作为该次回执。
- `concurrency-046` [fetch_xor 原子翻转并返回旧状态](index.html#concurrency-046)：AtomicBool::fetch_xor 将旧值与参数进行异或，原子地写入结果并返回操作之前的值。参数true使布尔状态翻转，false不改变它。 随后的load在有其他写者时可能已看到再更新，本例只把具体操作返回的旧值作为该次回执。 两次原子翻转形成确定的状态序列，但哪个线程先执行不固定。join后可以按回执集合与最终状态验收，不依赖线程身份或调度。
- `concurrency-055` [fetch_max 与 fetch_min 返回旧值](index.html#concurrency-055)：fetch_max原子更新为当前值与参数最大值，fetch_min更新为最小值，二者返回旧值。数值不变时仍是读改写RMW，不可宣称无写入部分或当作普通load。 本例无竞争，后续load读本次结果；并发时他人可在随后load前更新，返回旧值才属于本次操作。排序参数的load/store半部按RMW契约处理。
- `concurrency-057` [fetch_nand 的与非语义与旧值返回](index.html#concurrency-057)：AtomicU8::fetch_nand 把当前值与参数做按位与非（先与再取反），写回结果并返回旧值。 随后的load在有其他写者时可能已看到再更新，本例只把具体操作返回的旧值作为该次回执。 fetch_and 与 fetch_or 同样返回旧值；三者都接收 Ordering 参数，旧值与新值不同。
- `concurrency-043` [独占访问原子值时使用 get_mut 和 into_inner](index.html#concurrency-043)：AtomicUsize::get_mut 需要 &mut self，返回内部整数的 &mut usize。可变引用保证此时没有其他线程并发访问同一原子数据，所以可以进行普通整数读写。 into_inner(self) 消耗原子对象并返回内部整数；取得值后不能再使用被移走的原子对象。这两个接口都不接收 Ordering 参数。 共享访问原子对象时使用 load、store 等原子接口。get_mut 适用于初始化、独占修改等阶段，不提供绕过共享访问规则的方式。
- `concurrency-058` [AtomicU32::from_mut 借用普通整数共享同一存储](index.html#concurrency-058)：AtomicU32::from_mut 接收 &mut u32 并返回 &AtomicU32，不复制数据，原子视图与原绑定指向同一存储，且无需 unsafe。 自Rust1.98稳定，仅在对应原子与u32基础对齐兼容且目标支持原子访问时可用。这个原子借用结束后才直接用原值，不提供混合共享普通写入的许可。 通过原子视图做 fetch_add 后，原绑定或原容器读到更新后的值；fetch_add 返回操作前的旧值。
#### 条件更新与排序

- `concurrency-035` [compare_exchange 区分成功和失败排序](index.html#concurrency-035)：compare_exchange 在当前值等于 expected 时，把值改成 new，返回 Ok(旧值)。当前值不等于 expected 时不修改，返回 Err(当前值)。success 排序用于成功时的读改写，failure 排序只用于失败时的读取，所以 failure 不能是 Release 或 AcqRel。 failure可Relaxed/Acquire/SeqCst；success可用所有Ordering，Acquire使写入半部Relaxed、Release使读取半部Relaxed，AcqRel两者兼有。Err是该失败瞬间观察，不保证返回后无人再改。
- `concurrency-036` [weak CAS 在伪失败后重新尝试](index.html#concurrency-036)：compare_exchange_weak 与 compare_exchange 的区别是：即使当前值等于 expected，compare_exchange_weak 也可能返回 Err，这称为伪失败。重试时应当用 Err 中的值更新 expected，再重新计算要写入的值。
- `concurrency-037` [try_update 用可重试闭包决定更新](index.html#concurrency-037)：try_update 接收一个闭包，闭包根据旧值返回 Option：返回 Some(新值) 时把原子变量更新为新值，返回 None 时不更新，try_update 返回 Err。有多个线程同时更新时，闭包可能执行多次。try_update 自 Rust 1.95 起稳定，旧名称 fetch_update 自 Rust 1.99 起弃用。
- `concurrency-038` [Acquire 与 Release 在读取发布值时同步](index.html#concurrency-038)：Acquire 读到 Release 写入的值，或读到由该 Release 开始的释放序列中的值时，两者建立同步。发布前的操作先于这次读取之后的操作。单独的 Relaxed 读写不建立这种同步。 当前所有data访问也是原子，不通过潜在UB验证弱排序。打印排序标记不是运行观测证据。
- `concurrency-039` [SeqCst 为相关原子操作增加共同总序](index.html#concurrency-039)：SeqCst 读取具有 Acquire 语义，SeqCst 写入具有 Release 语义。所有 SeqCst 操作还参与一个与每个线程的程序顺序一致的总序。总序仍允许不同线程的单次操作交错。
### 线程停驻

- `concurrency-040` [park 与 unpark 使用令牌并复查状态](index.html#concurrency-040)：每个线程最多有一个令牌。unpark 让目标线程的令牌变为可用。park 在令牌可用时消费令牌并返回，也可能在没有令牌时返回。多次 unpark 不累积令牌，等待方仍需检查业务条件。 当前程序未在同线程运行其他使用park的库，单令牌可被其他park使用者消费；最终true由join确认，不由通知次数证明。
### 本地网络通信

- `threads-tcp-basic` [TCP 监听端、连接与字节流读取](index.html#threads-tcp-basic)：TcpListener::bind回环端口0由系统分配空闲端口，local_addr给实际地址；TcpStream连接后accept获得另一端。TCP是有序字节流，不保消息边界，一次read不保证等于一次write。 本例连接已建立后才accept，单个已知本机连接；读写有500ms预算且固定4字节，read_exact填满，所有句柄由作用域结束释放。服务可能失败仍需处理Result，不称所有网络必成功。 accept前已成功建立唯一客户端连接，固定本机无外部客户端干扰条件；若需要独立服务持续接收，应使用后节非阻塞／截止收尾。
- `engineering-061` [关闭 TCP 写方向后仍可读取响应](index.html#engineering-061)：TcpStream写完数据不自动关闭写方向；shutdown(Write)结束本端发送，使对端读完已有字节后EOF，本端仍能读取响应。Shutdown(Both)还关闭读取，不能当同一协议。 server先读至EOF再回复。本例回环监听非阻塞accept有750ms预算和取消状态，双方读写500ms；客户端结果无论Err/Ok都先stop并join服务器，再传播结果。不能在?提前返回丢server句柄，未执行缺半关闭的无限等待变体。
- `engineering-093` [UdpSocket 保留数据报边界与空报文](index.html#engineering-093)：UdpSocket::recv_from 每次接收一个数据报，返回已写入缓冲的字节数与来源SocketAddr；较大的缓冲不会把多条消息拼成一条。空数据报可以成功返回0，这个0不表示流式EOF。 函数在一次调用中借用可变字节切片写入，返回后可借读buffer[..count]。缓冲应装得下一整条报文，过小可能丢弃超出部分，平台错误路径另需核对；本例16字节足够。 UDP不保证可靠交付、顺序或仅一次到达。原例记录本机成功接收的结果，错误由?传播；超时只防止无限等待，不以耗时判断消息语义。 本机接收500ms期限与网页2秒预算区别，实际网络失败返回Err不改预期伪造可靠性。

## 12 unsafe、布局与外部边界（27 节）

### 大小、对齐与拥有数据

- `resources-078` [区分类型、值与引用的数据大小](index.html#resources-078)：size_of::<T>()查询Sized类型大小，size_of_val(&T)查询目标值的大小，不递归统计它拥有的分配。数组和切片数据大小等于元素数乘元素大小，str按UTF-8字节计；&view的目标是引用值，不是切片数据。 指向Sized类型的指针／引用与usize具有相同大小和对齐。指向DST的指针自身仍Sized，大小和对齐至少达到普通指针；不要把当前双字大小观测当永久ABI保证。数组对齐与元素相同。
- `layout-alignment` [大小、对齐与零大小类型](index.html#layout-alignment)：对齐n约束起始地址为n的倍数，n是至少1的二次幂。类型大小包含填充，是数组相邻元素的字节步长，大小是对齐的倍数；零仍是任意n的倍数。 repr(align(n))提高该类型对齐，不能降低已有对齐。零字段类型可以大小0、对齐8；不打印固定地址，不推所有原始数值的对齐等于大小。
- `layout-owned-data` [拥有指针值与堆数据分别测量](index.html#layout-owned-data)：Vec值与它拥有的元素缓冲区是两种对象；size_of_val(&vec)不递归统计堆容量，as_slice只覆盖已初始化元素。 size_of_val(&boxed)测Box<[T]>这个拥有指针值，size_of_val(&*boxed)测盒中切片；两者不递归统计元素另有的分配。当前Vec值字节数作为观测，不假定字段顺序。
- `layout-vec-storage` [Vec的三项状态、零大小元素与分配上限](index.html#layout-vec-storage)：Vec保存指针、长度与容量三项，不保证字段排列顺序或稳定ABI；已初始化的非零大小元素在单独的缓冲中，不做元素内嵌的小缓冲优化。不能transmute成自定义三字段结构。 容量0或元素零大小时不分配元素缓冲；指针仍须非null并对齐，不表示可读元素。ZST容量报告usize::MAX，但len仍只计初始化项。非ZST分配最多isize::MAX字节，数量与字节分开，不尝试巨量分配。
- `layout-nonzero` [NonZero的Option布局保证](index.html#layout-nonzero)：NonZeroU16与u16有相同布局，但排除全零位模式。Option<NonZeroU16>与u16大小、对齐及ABI兼容是标准库保证，不是全部Option<T>的规则。 Option可利用排除的0表示None；普通Option<u16>大小仅当前实现观测，不要求固定4。不要经裸指针或transmute把0构造成NonZeroU16。
### 类型表示与字节协议

- `modeling-064` [结构体内存布局与字节协议分别定义](index.html#modeling-064)：size_of 包含目标布局所需填充，align_of 查询该目标上的对齐。协议应单独明确字节位置和端序；to_le_bytes把u32数值编码成四个小端字节，to_be_bytes以高位字节在前编码；对应from_le_bytes/from_be_bytes按约定解码，不由主机端序决定。同端序编码再解码保持原值，不应直接转存结构体内存。 默认 Rust 表示允许编译器重排字段；字段偏移、结构体大小和填充不能作为稳定协议。保证是各字段正确对齐、非零大小字段不重叠、整体对齐至少为各字段对齐的最大值；零大小字段可能共用地址。
- `resources-056` [repr C 约束布局而不放宽值的有效性](index.html#resources-056)：#[repr(C)] 让结构体按 C 语言的规则排列字段。repr(C) 只决定布局，不会把 String、引用或 enum 转换成 C 能处理的类型。与 C 共享的结构体，字段类型必须与 C 一致。
- `modeling-077` [repr(packed) 去掉字段间填充](index.html#modeling-077)：repr(C)按声明顺序放字段，各偏移向上补齐到字段对齐，尾部补齐到整体对齐。u32对齐由目标决定；当前目标对齐4才产生len偏移4、整体大小8，不保证所有目标都这组数值。 #[repr(C, packed)] 去掉字段间及尾部填充，字段紧挨排列：tag 偏移 0、len 偏移 1，总大小 5；不能创建未对齐字段的引用，这本身是未定义行为。可按值复制字段到对齐的局部变量；确需裸指针时须使用对应unaligned读写。本例只观察布局，不执行危险访问；具体size/offset是当前目标结果，不是所有目标固定值。
- `resources-096` [transparent传递布局与ABI的条件](index.html#resources-096)：repr(transparent)允许任意多个size=0且align=1字段，除此之外至多一个其他字段。有该字段时与它同布局及ABI，无则与()相同。零大小但高对齐字段也属于其他字段；不能笼统说恰一个非零大小字段。
### 原始指针与实际访问

- `resources-051` [创建原始指针不等于允许解引用](index.html#resources-051)：本例&raw const存活局部或ptr::null在安全代码形成裸指针，不创建指向目标的引用、不给目标增加所有者。指针可以为空或日后悬垂；is_null只比较空值，不检查分配存活／访问权限／对齐／初始化。&raw操作仍要求其place表达式合法，不能概括任何无效place都可构造。 place（位置表达式）如本例value表示一个存储位置，仍需合法求值。
- `resources-050` [识别需要 unsafe 的操作而非关闭借用检查](index.html#resources-050)：原始指针解引用须显式unsafe块，调用unsafe函数等也有相应许可和调用条件。类型与普通引用的借用检查照常生效；unsafe不是关检查的总开关。
- `resources-052` [原始指针读写必须满足有效性条件](index.html#resources-052)：用原始指针读写时，要分别检查访问范围、对齐和别名限制。读取还要求相应字节已初始化，并且能表示所读取类型的有效值。向未初始化的位置写入时，应选用适合该存储状态的写入操作。对已经释放的分配或悬垂位置进行加载/存储属于未定义行为（UB），不是保证会返回Err或panic；不能据某次运行声称它必定打印某个整数。unsafe不保活分配，也不豁免这些条件；危险行为只静态审查，不运行。
- `unsafe-slice-borrow` [从借用数据构造裸指针切片](index.html#unsafe-slice-borrow)：from_raw_parts(data,len)的len计元素，要求非null且正确对齐，零长度和ZST也不例外；非空数据范围须同一分配、有效初始化、存活，并符合共享借用不修改条件（内部可变性区域除外，但仍须遵守其额外规则）。总字节不大于isizeMAX，地址加法不绕回。 返回引用寿命不由裸指针自动验证；本例输入&[i32]把返回寿命绑定到实际来源，仅取前两项。普通代码优先values.get(..2)，空切片优先&[]；null+0是违反契约的UB，不运行。
### 安全包装与实现契约

- `resources-053` [安全包装函数必须为所有安全调用维护条件](index.html#resources-053)：安全函数内部使用 unsafe 时，函数必须保证任何安全调用都满足 unsafe 操作的条件，不能要求调用者遵守签名中没有写出的规则。
- `resources-054` [Rust 2024 要显式标出 unsafe 函数体中的操作](index.html#resources-054)：unsafe fn 表示调用者必须满足函数的安全条件。在 Rust 2024 中，unsafe fn 函数体内的 unsafe 操作仍然要放进 unsafe 块，否则编译器发出 unsafe_op_in_unsafe_fn 警告。这个警告默认不会阻止编译。
- `resources-059` [unsafe trait 把不变量交给实现者](index.html#resources-059)：实现 unsafe trait 时必须写 unsafe impl，表示实现者保证 trait 要求的安全条件。编译器不会检查这个保证。调用 trait 中的方法是否需要 unsafe 块，由方法自己的声明决定。
### 内部可变性的底层边界

- `resources-094` [UnsafeCell 是内部可变性的底层原语](index.html#resources-094)：UnsafeCell<T> 是标准库唯一允许通过共享引用 &UnsafeCell<T> 修改内部值的原语，Cell、RefCell、Mutex 等内部可变性类型都建立在它之上。 UnsafeCell仅放宽共享引用下内部值的不可变要求，不放宽&mut的唯一性；单线程也不能建立冲突引用。UnsafeCell<T>本身不Sync，不提供同步或动态借用检查，跨线程冲突未同步访问仍UB，不运行。 UnsafeCell<T>与T同内存表示，不意味着Outer<T>与Outer<UnsafeCell<T>>同布局：内部可变性可使外包装的niche优化失效，不能据本机同大小随意转换。
### 初始化与析构边界

- `resources-062` [MaybeUninit 不提供已初始化值的保证](index.html#resources-062)：MaybeUninit<T> 可以保存尚未初始化的存储。write 把一个有效的 T 写入存储。只有存储中已经是有效的 T 时，才能调用 assume_init 取出这个值。zeroed 得到全零的位模式，对引用等类型来说不是有效的值。 write覆盖存储不自动析构原来可能已初始化的值；MaybeUninit不会替你追踪状态或在drop时析构内部T。本例一次完整write后一次取出，不演示无效assume_init。
- `resources-048` [ManuallyDrop 只抑制自动析构](index.html#resources-048)：ManuallyDrop<T> 包含一个有效的 T，内存布局与 T 相同，但 ManuallyDrop 离开作用域时不会自动析构 T。ManuallyDrop::into_inner 取出 T，恢复普通的自动析构。
- `resources-049` [forget对unsafe抽象的析构假设](index.html#resources-049)：std::mem::forget 取得值的所有权，但不调用 Drop::drop，并且 forget 是安全函数。因此，安全代码可以跳过析构、泄漏资源。泄漏本身不是未定义行为，unsafe 代码不能假设每个值一定会执行 Drop::drop。 非Copy值被消费后原绑定不能继续用，是否析构与是否移动不同。本例Mark只记录回调，没有外部资源分配，不能称实际文件泄漏；与09普通forget对照，这里聚焦unsafe契约。
- `resources-068` [泄漏文本的static特例与代价](index.html#resources-068)：Box::leak通用地返回&'a mut T，要求T:'a；只有T不含限制更短寿命的借用时才可选择static。本例Box<str>拥有全部字节，返回static可成立，泄漏不延长内部借用。 运行时构造的 String 是局部拥有值；直接返回它的切片会借用局部变量，变量销毁后引用悬垂，编译器拒绝。 本例特意不回收底层存储，代价是不会自动析构或释放。常规配置表应保存String／拥有容器或改借用API，不把intern当通用驻留缓存；选择static不等数据被复制到静态区。
- `resources-098` [needs_drop是保守的析构优化提示](index.html#resources-098)：needs_drop可在编译期使用，但只是一种保守优化提示：false保证丢弃该类型没有析构副作用；true不证明实际有副作用，始终返回true也是合法实现。不能用本机false结果写一般保证。 当前实现观察u32/纯整数元组/ManuallyDrop/PhantomData为false、String及拥有它的结构为true；普通程序优先正常自动析构，不为这个提示自制手工容器。
### 共享存储与位解释

- `resources-060` [union 字段共享存储但没有有效变体标签](index.html#resources-060)：union字段共享存储且没有enum式活动标签，具体位置受表示规则影响；本例repr(C)保证字段都在偏移0。直接给字段赋值是安全操作，读取字段需要unsafe且所得位模式须对字段类型有效。
- `resources-095` [transmute 的风险与安全替代](index.html#resources-095)：transmute按值做等大小的位搬移，源与结果都须在各自类型上有效，填充字节不保证保留；违反有效性属于UB，大小相同不是充分条件。这里u32/f32均四字节、位模式已初始化且f32合法，编译器提示优先from_bits，保留该教学警告。 f32::from_bits/to_bits表达位解释／取位；as通常做数值转换，TryFrom用于可失败转换，不能说它们都是本例等价位操作。不同大小transmute编译报E0512，不执行非法位模式。
### 外部调用、链接与环境

- `resources-055` [unsafe extern 声明由作者保证真实外部契约](index.html#resources-055)：Rust 2024 要求 extern 块写成 unsafe extern。声明外部函数时，作者必须保证函数名、调用约定、参数类型和返回类型与真实的外部函数一致，编译器不会检查这些内容。调用外部函数时，还必须满足这个函数对参数的要求。 本例依赖目标平台C库确实提供abs；缺少时需换可验证目标而不自造Rust函数冒充外部库。C abs(c_int::MIN)的绝对值不可表示属于UB，不是Err或保证panic，仅静态解释；跨非unwind ABI的展开也不能随意执行。
- `resources-061` [Rust 2024 的 unsafe attribute 带有链接义务](index.html#resources-061)：Rust 2024 中，no_mangle、export_name 和 link_section 必须写成 #[unsafe(...)]。这些属性要求作者保证符号和链接方面的安全条件。属性不影响函数体：函数体中的 unsafe 操作仍然需要 unsafe 块。
- `engineering-074` [Rust 2024 设置环境变量需要 unsafe](index.html#engineering-074)：Rust 2024 edition 中 std::env::set_var 和 remove_var 是 unsafe 函数；直接调用会报 E0133。 set_var/remove_var在单线程程序可满足安全条件，Windows多线程也有平台保证；其他平台多线程不应使用。实际义务是没有别的线程经环境模块以外的函数或全局变量并发读／写环境，库和DNS也可能隐式读，用你自己的互斥锁不能证明全部读取被控制。 通常仅对子进程配置环境，用Command::env（第10章）而不修改全局。当前main是自包含的单线程进程，不能复制到Tokio运行时或多线程test里再声称安全。

## 13 异步编程与Tokio（70 节）

### Future与固定

#### 构造与目标

- `supplements-001` [async fn 的调用与 Future 值](index.html#supplements-001)：调用 async fn 时，先求各个实参，再创建一个 Future 值。函数体在 Future 被 poll（推进执行）时运行；签名中的返回类型表示完成后的输出，本次调用得到的是 Future。 保存或释放 Future 都不主动推进它。当前 work 没有写返回类型，完成输出为 ()；future 本身仍是编译器生成的 Future 类型。
- `traits-099` [Pin约束目标，Unpin允许普通移动](index.html#traits-099)：Pin<Ptr>约束指针所指目标，而不是把指针句柄固定。目标!Unpin时，从固定开始直到析构前，不能移动或随意使其所在存储失效。Unpin表示类型不依赖固定保证，安全接口可提供普通&mut访问。 Pin::new安全构造要求目标Unpin，因这种类型不依赖固定地址；Box::pin可以固定!Unpin目标。PhantomPinned使本类型不自动Unpin，不表示所有内容自引用。Pin共享借读不要求Unpin，get_mut只对Unpin目标提供；栈上pin!也是安全方式，不必堆分配。
- `async-pin-handle` [转交固定目标的拥有句柄](index.html#async-pin-handle)：移动Pin<Box<T>>拥有句柄不移动堆上T；Vec保存的是句柄而非内嵌Ticket。PhantomPinned让Ticket不自动Unpin，目标固定保证继续有效。 as_ref把固定拥有指针借成Pin<&T>，get_ref取得共享引用；读取字段不移出T。普通get_mut要求T:Unpin，不能用安全接口移出该Ticket。
#### 轮询接口

- `async-future-poll` [Future的轮询、待定与唤醒契约](index.html#async-future-poll)：Future::poll接收Pin<&mut Self>与Context，返回Poll<Output>；Ready表示完成输出，Pending表示暂未完成。等待实现要在可推进时安排最新Context的Waker唤醒，poll应快速返回，不阻塞或忙轮询。 执行器推进Future，await在内部借助轮询；一个Future可以引用别的独立任务计算，所以丢弃等待对象未必取消那个任务。Ready后不应再次poll，接口不保证结果，但安全poll不能导致UB。本例只手动轮询立即ready一次，不模拟通用执行器。
### 运行时与异步调用

#### 入口、等待与捕获

- `supplements-003` [由 Tokio runtime 驱动异步入口](index.html#supplements-003)：#[tokio::main] 把 async fn main 作为入口：先创建 Tokio runtime，再由 runtime 驱动 main 的 Future。使用 Tokio 的计时器和网络功能，还需要在 Cargo.toml 中启用对应的 feature。 本课使用已有Tokio1.54.2，Cargo依赖精确版本并启用full和test-util；full包含macros/rt/rt-multi-thread/time/sync/io-util/net等本章功能，test-util用于后面的暂停计时。tokio::main是属性过程宏，把异步入口包装为普通main创建运行时并block_on。
- `supplements-002` [await 等待结果并保留当前函数的状态](index.html#supplements-002)：Future 尚未就绪时，await 可以挂起当前异步计算。挂起时保留恢复执行所需的状态。Future 就绪后，await 取得输出并继续执行。
- `supplements-005` [async move 把捕获值移入 Future](index.html#supplements-005)：async move在创建Future时按值捕获所使用变量。String等非Copy值转移所有权，不隐式clone；Copy值可复制，原绑定仍可用。函数体直到poll才执行，捕获引用不延长所指数据寿命。
#### 运行时上下文

- `supplements-064` [Tokio 计时器在创建时需要运行时上下文](index.html#supplements-064)：Tokio 的 sleep 在创建 Sleep 时需要当前运行时计时器上下文。创建并启用 Runtime 不等于已经进入这个上下文。 函数实参先于函数调用准备。block_on 会进入运行时执行 Future；async 块的正文在 Future 被轮询时执行，适合在该处创建依赖运行时的对象。
- `supplements-080` [Handle::current 在运行时外 panic，try_current 返回 Err](index.html#supplements-080)：Handle::current 要求当前线程处于 Tokio 运行时上下文；在运行时外调用会 panic（there is no reactor running）。 Handle::try_current 在无上下文时返回 Err(TryCurrentError) 而不是 panic；Runtime::block_on 期间或 rt.enter() 守卫存活期间线程处于上下文，两者都成功。 enter只建立当前上下文，不驱动Future；守卫结束恢复先前上下文，本例之前无上下文才再次Err。
### 异步trait接口

- `traits-080` [在 trait 中声明 Future 的 Send 条件](index.html#traits-080)：Send 是标准标记 trait，表示该值的类型能安全在线程间转移。Future 的 Output 是完成后的值类型；Send 要求的是 Future 本身，不由来源 S 或完成输出 u16 自动带来。 Future的初始捕获状态也计入Send判断，不是只有await保存区影响；即使来源本身Send+Sync，接口仍须单独承诺返回Future。 trait 方法返回 impl Future 时，各实现可以选择不同的隐藏 Future 类型。泛型调用只能依赖接口承诺；在返回签名加 +Send，才为所有实现的 Future 明确这项条件。稳定 Rust 从1.75支持这种返回位置impl Trait与async trait方法。 具体 Fixed 调用产生的隐藏类型可由编译器检查其自动 trait。Fixed 只含 u16，满足共享引用所需的 Sync，本例 Future 可 Send；泛型 S 不能仅从这个实现得到同样保证。Send 不延长引用寿命。 Sync 表示类型可以在线程之间安全共享引用；&T 满足 Send 需要 T:Sync。Fixed 只含 u16，满足这个条件。本例只检查这些类型条件，不启动线程；返回 Future 的保证仍由 Source 接口单独声明。 Send、Sync属于自动trait，编译器通常根据类型成员的能力判断实现；本例Fixed只有u16字段。
- `traits-098` [trait 中的 async fn 与 dyn 兼容性](index.html#traits-098)：Rust 1.75 起 trait 中可以直接写 async fn（返回位置 impl Future）；各实现可以选择不同的隐藏 Future 类型，调用方只依赖 Future 的 Output。 可动态分发的方法不能含不透明返回类型；这里async fn在trait中产生隐藏Future且没有Self:Sized限制，使Fetcher不dyn兼容。一般trait对象并非所有方法必须返回同一类型。需要动态调用可另设计返回Pin<Box<dyn Future<Output=...>+...>>的接口，不加第三方转换库。
### 任务与回收

#### 提交与类型条件

- `supplements-006` [spawn 提交由 runtime 独立调度的任务](index.html#supplements-006)：tokio::spawn 把一个 Future 提交给 runtime，作为独立的任务运行，并立即返回 JoinHandle。任务的运行不依赖调用者是否 await 这个句柄。
- `supplements-007` [spawn 的 static 约束要求任务不借用外部短命数据](index.html#supplements-007)：tokio::spawn 要求任务的 Future 和返回值都是 'static，因为任务可能在创建它的作用域结束之后才运行。把 String 的所有权移入任务可以满足 'static，借用局部变量则不满足。'static 不表示值必须存活到程序结束。
- `supplements-008` [跨 await 保存的数据决定 Future 能否 Send](index.html#supplements-008)：spawn要求Future及输出Send。初始捕获和跨await保存状态都参与：Rc在首次poll前已被按值捕获也可能使Future非Send，即使函数体不含await。当前Rc在body短块里创建并释放，只保usize过yield。current_thread不放宽spawn的静态接口条件。
- `supplements-043` [在 LocalSet 中运行持有 Rc 的子任务](index.html#supplements-043)：tokio::spawn 始终要求任务 Future 满足 Send。非 Send 的任务可用 spawn_local 提交到 LocalSet，在同一线程上运行，并通过 JoinHandle 取得结果。
#### 结果、分离与取消

- `supplements-009` [区分任务计算错误与 JoinError](index.html#supplements-009)：await 一个 JoinHandle<Result<T, E>> 得到 Result<Result<T, E>, JoinError>。外层的 Ok 表示任务正常结束，内层的 Result 是任务的返回值。外层的 Err 是 JoinError，表示任务 panic 或被取消。
- `supplements-017` [oneshot 为一次请求提供完成确认](index.html#supplements-017)：oneshot 通道的发送端只能发送一次，send 不需要 await。接收端 await 时取得发送的值；发送端没有发送就被释放时，接收端得到 Err。把确认放在状态更新之后发送，收到确认就说明更新已经发生。先释放接收端时，send 失败并交回要发送的值。本例只有单条回复失败；持续worker是否继续由循环错误处理另决定，当前没有运行worker循环。
- `supplements-010` [丢弃 JoinHandle 后任务仍可继续](index.html#supplements-010)：Drop JoinHandle只是detach，不取消任务，也不等待结束。runtime继续驱动时任务仍可推进；未完成、调度或停止运行时都不保证必然完成。当前特意放弃唯一句柄，不能再声称取得join回执；用有限许可、业务回执与资源Drop通知验证该例。
- `supplements-011` [请求 abort 后等待任务的取消回执](index.html#supplements-011)：JoinHandle::abort 请求取消任务。abort 之后需要 await 句柄，才能确认任务已经结束、任务中的值已经释放。已经完成的任务调用 abort 不会改变它的结果。 abort不抢占无让出机会的代码，也不能停止已经开始的spawn_blocking闭包。当前任务无其他阻塞点，在受控pending上取消；资源析构在观察句柄完成前结束。
- `supplements-050` [从 Tokio JoinError 区分恐慌与取消并取回载荷](index.html#supplements-050)：await JoinHandle 得到 Err(JoinError) 时，is_panic() 判断任务是否因恐慌结束，is_cancelled() 判断任务是否被取消。 JoinError::into_panic 消费错误并返回 Box<dyn Any + Send> 恐慌载荷；可用 downcast_ref 检查载荷的具体类型。 当前cancelled任务只等待pending，不能自行完成；abort后await应报告取消。一般已经完成的任务abort可能仍正常返回，不保证每次abort都得到JoinError。into_panic只对is_panic为真的错误使用。
#### 等待预算与资源

- `supplements-012` [异步计时等待让当前任务挂起](index.html#supplements-012)：tokio::time::sleep 返回计时 Future。await 时当前任务可以挂起，让当前线程推进其他就绪任务。std::thread::sleep 会阻塞当前线程，因此该线程上的任务无法在这段时间继续执行。 time::pause要求current_thread且test-util。暂停只作用Tokio时钟，在没有其他就绪工作时可自动跳到下个计时事件；不改变std::time或系统时钟。
- `supplements-013` [timeout 限制等待并丢弃所包装的 Future](index.html#supplements-013)：tokio::time::timeout 到期会返回 Err(Elapsed)。丢弃包装器会丢弃它所拥有的 Future。包装的是 &mut JoinHandle 时，丢弃的是对句柄的借用，后台任务仍可继续。不让出执行权的代码不会被计时器抢占。
### 组合多个等待

#### 全结果与提前失败

- `supplements-004` [join在当前任务收集全部结果](index.html#supplements-004)：join!在当前任务组合多个Future，全部结束才交回元组，位置与参数顺序一致；没有生成独立任务，可以借用当前局部。 并发轮询不等独立线程或物理同时运行；一分支阻塞会阻塞同线程另支，不保证每次每支都poll。
- `async-try-join` [try_join提前失败与join保留业务错误](index.html#async-try-join)：join!收集所有分支的完整结果，Err也是该支返回值。try_join!遇到首Err提前返回，释放仍未完成的等待Future。 biased按声明顺序检查；默认轮换检查次序。这里每支立即Ready，try首Err时后支body未执行；丢掉对独立任务的等待句柄并不自动取消该任务。
#### 选择与分支生命周期

- `supplements-014` [select等待一个可选结果](index.html#supplements-014)：select!选择一个完成且匹配模式的分支执行handler，释放其他本次等待Future。默认多个就绪分支没有书写顺序优先保证，biased才按书写顺序。 分支在同一任务轮询，不生成线程。若等待对象是独立任务句柄，丢弃等待不等取消任务，需另收尾。
- `async-select-evaluation` [select禁用分支仍求Future表达式](index.html#async-select-evaluation)：if条件false使分支不被poll，但Future表达式仍求值；普通函数创建Future时的动作可能已经发生。 把动作放进async块body，创建块仅生成Future，未poll不执行body；else仅在所有分支禁用时运行。
- `async-select-pattern` [select模式失败、禁用与else](index.html#async-select-pattern)：Future完成但不匹配分支模式时，本次select禁用该支；其他启用分支仍Pending则继续等待，全禁用才else。 本例poll_once只观察一轮，noopWaker不驱动任意I/O，不反复忙poll或await永久pending。
- `async-select-results` [保留完整Result并禁用已完成分支](index.html#async-select-results)：直接result接住完整Result，不因模式失败丢Err。保存后下一select用if条件禁用已经完成的Future，避免再次poll。 本例等待两支全结束按固定左右位置返回；一般保结果任务需决定取消和结束条件，不将所有select当自动等待全部。
### 任务组与局部状态

- `supplements-044` [JoinSet收集、暂未完成与取消等待](index.html#supplements-044)：JoinSet::join_next 等待一项任务结束并返回其结果，集合为空时返回 None。它可以安全地用在 select! 中，其他分支获选时，本次等待不会从集合移除任务。 try_join_next立即返回已完成结果或None，None不表示集合空；is_empty表示没有尚未回收的任务。结果按完成可取次序，不承诺spawn顺序。
- `async-joinset-drop` [释放任务组与显式任务脱离](index.html#async-joinset-drop)：JoinSetDrop请求abort仍管理的任务，不同步等待其资源析构。需要精确回收可abort_all后反复join_next直到None。 detach_all把任务移出组不取消，随后不能从组取其结果；当前受控业务许可与完成消息确认例中继续，不把消息当join返回。
- `supplements-065` [任务局部值只在指定 Future 的 scope 内生效](index.html#supplements-065)：Tokio 的 task_local! 声明任务局部键。LocalKey::scope 为所包装 Future 设置值，在该 Future 完成时移除；它不创建普通全局共享值。 tokio::spawn 创建独立任务，不自动继承父任务的任务局部值。需要给子任务设置时，显式用 scope 包装其 Future；try_with 在当前值未设置时返回 AccessError，with 会恐慌。
### 异步消息通道

#### 消息与容量

- `supplements-015` [mpsc 把消息所有权交给单一接收端](index.html#supplements-015)：Tokio 的有界 mpsc 通道可以有多个发送端，但只有一个接收端。send 取得消息的所有权，recv 返回下一条消息的所有权。发送成功不表示接收端已经处理这条消息。 这里Job含String非Copy，send后旧绑定不可用；Copy消息按值复制，不能推广所有发送都禁止原变量使用。
- `supplements-016` [有界通道背压与失败消息](index.html#supplements-016)：有界mpsc满时send等待容量，try_send立即Full并交回未发送值；接收端close后发送错误而不永久等待。try_send成功也占一槽，recv只取下一条，并不自动排空其他已发消息。
- `async-receive-batch` [recv_many追加与结束条件](index.html#async-receive-batch)：recv_many在现有Vec末尾追加消息，返回当次追加条数。limit0立即返回0不改队列和Vec，不表示结束。 limit正时0代表关闭且无消息，已有容量许可也影响结束；本例drop唯一sender后两项可排空。
- `supplements-084` [Tokio mpsc 丢弃 Permit 归还容量](index.html#supplements-084)：reserve占一份容量，不代表缓冲已有消息。当前容量1、未关闭且许可占唯一空位，try_send返回Full；一般仍可能有空闲容量或关闭错误，不能说任意Permit在手就必Full。 permit.send(value) 用已取得的许可交付消息而不再检查容量；丢弃 Permit 会把容量归还，之后 try_send 可以成功。
#### 关闭、许可与重试

- `supplements-018` [关闭接纳、排空与丢弃缓冲](index.html#supplements-018)：Receiver::close 后，普通发送会失败，但已取得的发送许可仍可使用，缓冲区中已有的消息也仍可接收。recv 在缓冲排空且已有许可全部释放后返回 None。直接 drop Receiver 会关闭通道并丢弃缓冲。SendError<T> 的 .0 保存发送失败的值。接收端 close 或 drop 后，Sender::is_closed() 返回 true。
- `async-close-permit` [关闭后已有容量许可仍可交付](index.html#async-close-permit)：close阻止新普通发送，不撤销已发Permit。缓冲空仍有许可时try_recv为Empty，已有许可可交付或释放。 全部许可用完或释放并排空缓冲后recvNone/try_recvDisconnected；is_closed不能替代排空回执。
- `async-weak-sender` [弱发送入口不维持通道开启](index.html#async-weak-sender)：downgrade得到WeakSender，不独立维持通道开启。已有强发送端时upgrade可取得强sender；所有强发送端已结束则不能复活。 弱监控入口与普通sender生命周期不同，关闭不抹已入队消息，接收端读尽后结束。
- `supplements-092` [Sender::closed不等于消息已排空](index.html#supplements-092)：closed在唯一Receiver close或Drop后完成，不要求Receiver被Drop或缓冲空；is_closed表示不再接受普通发送，已有消息仍可排空。 接收端close后继续recv，直到已入队及已有许可都处理完才None。发送端的closed回执不能代替业务排空或任务join。
- `supplements-019` [取消安全取决于等待操作的具体契约](index.html#supplements-019)：在 select! 中，recv 被取消时不会取走消息。send(value) 被取消时，传入的 value 随 Future 一起丢弃。需要保留消息时，可在 Future 外持有消息，先 reserve 取得容量许可，再用 Permit 发送。取消 reserve 会失去发送队列里的排队位置。
### 状态发布与广播

#### 最新值与版本

- `supplements-045` [用 watch 读取最新值和最后一次更新](index.html#supplements-045)：watch 保留最新值，接收端各自记录看到的版本。borrow 只借读，borrow_and_update 还会把版本标为已读。changed 在通道关闭且最新值已读时返回错误。 没有接收者时 send 返回失败并保留旧值，send_replace 仍会更新当前值。subscribe 将订阅时的当前值视为已读。 borrow 返回的 Ref 持有内部值的同步读锁。持有它等待需要写锁的发送方会形成等待环；把 Ref 留到 await 之后继续使用同样如此。需要独立值时先 clone 再结束守卫，或把守卫限制在不跨 await 的作用域内。
- `supplements-060` [send_if_modified 的返回值决定 watch 是否发布变更](index.html#supplements-060)：watch::Sender::send_if_modified 把当前值的可变引用交给同步闭包。闭包返回 true 时才发布变更、通知接收端，方法也返回 true。它不自动比较修改前后的值。 闭包修改值但返回 false 时，新值保留，通道不发布新版本；接收端 borrow 可以看到新值，has_changed 仍可能返回 false。返回 false 不会撤销写入。 borrow 只借读当前值，不将版本标记为已读。需要读值并更新已读状态时使用 borrow_and_update，或成功等待 changed。不要持有接收端读守卫再调用需要写入的发送方法。
- `supplements-091` [watch 的 send_replace 等值写入仍标记变更](index.html#supplements-091)：send_replace 无条件写入新值并返回旧值；即使新旧值相等也会递增版本，接收端的 has_changed 变成 true。 send 在没有接收端时返回 Err 并保留旧值；send_replace 不检查接收端，始终返回旧值。 borrow_and_update 或 changed().await 成功后会把当前版本标记为已读，之后再调用 changed() 只能等待新版本。
- `supplements-076` [watch::wait_for 先检查当前值并标记已见](index.html#supplements-076)：watch::Receiver::wait_for 先检查当前值是否满足谓词：匹配时立即返回 Ref 而不等待新发布，并把当前版本标记为已见。 当前值不匹配时 wait_for 等待新发布；发送端已关闭且当前值不匹配时返回 Err，当前值匹配时即使发送端已关闭仍返回 Ok。
#### 订阅与落后

- `supplements-046` [用 broadcast 向多个订阅者发送更新](index.html#supplements-046)：broadcast 为每个接收端记录独立的接收位置。超过缓冲能保留的消息时，慢接收端收到 Lagged，并可从最早保留的消息继续。没有发送端且当前接收端读尽后，recv 返回 Closed。
### 异步锁与会合

#### 锁的选择与守卫

- `supplements-020` [决定锁是否必须跨 await 持有](index.html#supplements-020)：短暂的内存更新使用 std::sync::Mutex，并且在 await 之前释放 guard。需要在 await 期间持有锁时，使用 Tokio 的 Mutex，它的 lock().await 是异步等待。异步锁不能避免长临界区和循环等待。
- `supplements-068` [拥有锁守卫让任务独立持有锁](index.html#supplements-068)：Mutex::lock 返回借用锁的 MutexGuard。Arc<Mutex<T>>::lock_owned 消费一份 Arc，返回持有该 Arc 的 OwnedMutexGuard，守卫的寿命不依赖局部 Arc 绑定的借用。 tokio::spawn 仍要求 Future 和输出满足 Send 与 static 条件。拥有守卫解决锁的拥有关系，不取消内部类型的跨任务条件；本例 String 满足要求，任务结束释放守卫。
- `supplements-073` [Tokio Mutex 的排队、尝试取锁与 panic](index.html#supplements-073)：Tokio Mutex::lock 按已登记调用的先后采用 FIFO 等待；取消等待会失去队列位置。创建尚未 poll 的 Future 不等于已排队。try_lock 和 Arc 上的 try_lock_owned 不等待，取不到锁时返回 TryLockError。 Tokio Mutex 没有标准库 Mutex 的 poisoning。任务 panic 展开时守卫释放锁，后续仍可取锁，但数据可能只更新了一部分；应用必须自行维护或修复数据不变量。普通守卫借用锁，拥有守卫保存 Arc，二者 Drop 都解锁。 Tokio 的 MutexGuard 和 OwnedMutexGuard 在 T:Send 时可以 Send，在 T:Send+Sync 时可以 Sync。拥有守卫保存 Arc 不放宽这些条件；借用守卫的寿命仍受锁的引用限制，跨任务还要满足 spawn 的 static 要求。
- `supplements-083` [tokio::sync::RwLock 读写守卫与 try_write](index.html#supplements-083)：tokio::sync::RwLock 提供 async 的 read/write 守卫以及不等待的 try_read/try_write；多个读守卫可同时持有，写守卫独占。 当前没有已排写者时，持读锁的try_write失败、try_read可成功。Tokio写优先公平队列：先排写者会阻止后来读者，即使旧读守卫仍在；取消read/write等待失去排队位置。持写锁时两种try都失败。
#### 会合与初始化

- `supplements-085` [tokio::sync::Barrier 汇合与唯一领导者](index.html#supplements-085)：tokio::sync::Barrier::wait 等待指定数量的任务到达后放行本轮全部等待者，返回 BarrierWaitResult。 每一轮汇合中只有一个 wait 返回的 BarrierWaitResult::is_leader() 为 true；哪个任务成为 leader 不确定。
- `supplements-079` [Tokio OnceCell 初始化被取消后保持未初始化](index.html#supplements-079)：OnceCell共享一次成功建立的值；同一初始化尝试只有一个初始化函数在执行，其余等待，但取消／panic后可以重新尝试，闭包并非永远只调用一次。初始化完成前getNone。 初始化 future 被取消或丢弃时，单元保持未初始化，get() 仍为 None，后来者再次调用 get_or_init 会重新执行初始化。
### 名额与通知

#### 并发名额

- `supplements-047` [并发名额的拥有许可与关闭](index.html#supplements-047)：Semaphore::acquire_owned 在有名额时取得持有 Arc 的许可，许可可以交给 spawned task。许可被析构时归还名额，调用 drop(permit) 可以立即归还。close 唤醒正在等待的获取者并使获取返回错误；已发放的许可可以继续持有。
- `async-semaphore-batch` [批量许可的整批获取与归还](index.html#async-semaphore-batch)：try_acquire_many不等待，整批满足才成功，NoPermits不扣部分，Closed拒新获取。许可Drop归还整批。 等待获取用公平队列，取消失去位置；批量前项可能阻后面小请求，不能用async锁消除工作协议死锁。
- `supplements-090` [Semaphore 的 add_permits 与 available_permits](index.html#supplements-090)：available_permits 返回当前空闲名额数；try_acquire_many 名额不足时失败且不扣减任何名额。 add_permits 增加可用名额，即使信号量已经关闭也可以增加；被 drop 的许可会归还其持有的全部名额。 已关闭后add不重开，获取仍Closed；数量不得超过Semaphore::MAX_PERMITS，超出会panic，本例只小整数。
#### 通知许可与注册

- `async-notify-token` [Notify的单份通知许可](index.html#async-notify-token)：notify_one优先唤醒一个已登记等待者，无人时最多存一份许可。多次无等待通知可合并，不保存业务消息或计数。 notified创建等待Future，第一次poll或enable可登记；完成后不能再次poll同一个Notified，需要新一轮。
- `supplements-067` [Notify 区分创建前广播与未来通知许可](index.html#supplements-067)：notify_waiters 不为调用以后才创建的 Notified 保存许可。调用前已经创建的 Notified 可以收到这次广播，即使它尚未被 poll。 notify_one 无已注册等待者时最多保存一个许可。仅创建 Future 不表示已完成等待队列注册；首次 poll 或 enable 的注册与创建时点不同。 notify_one 与已登记的 notified 等待采用队列顺序交付。取消或丢弃等待的 Notified 会失去其队列位置；重新创建的等待须重新登记，不能沿用原排队位置。notify_waiters 的广播创建时点规则另行判断。 Notify::notified 返回 Notified<'_>，借用这次调用的 Notify，输出为 ()。等待 Future 仍要使用时，Notify 必须继续存活；创建 Future 没有取得一份独立拥有的 Notify。
- `supplements-072` [Notified 显式注册避免通知合并](index.html#supplements-072)：Notify::new 初始没有通知许可。notified 创建输出为 () 的 Future；对 notify_one 而言，创建不等于加入等待队列。Pin<&mut Notified>::enable 显式启用等待，返回 true 表示已取得通知、当前可就绪，false 表示已登记但仍在等待。 多个接收者检查共享条件时，应先创建并注册等待，再检查受保护条件；条件仍不满足才 await，处理后创建新一轮 Future。先检查再登记可能让两次 notify_one 合成一份许可，造成丢失唤醒。enable 不代替条件检查。 当前示例只验证通知登记／合并，不实现完整共享条件队列；这条谓词协议是使用规则，不声称已由ready布尔复现所有丢失唤醒。
### 同步边界与异步I/O

#### 阻塞桥接

- `supplements-021` [用 spawn_blocking 调用同步阻塞入口](index.html#supplements-021)：spawn_blocking 在专门的线程池中运行同步闭包，不占用 async 工作线程。闭包开始运行之后，abort 不能停止它，只能等闭包自己结束。 Tokio mpsc::Receiver::blocking_recv 从同步代码等待消息。在 Tokio 异步上下文中直接调用会 panic，即使消息已就绪。spawn_blocking 可在允许阻塞的线程执行该同步函数，异步调用方等待 JoinHandle。
- `supplements-077` [current_thread 运行时中 block_in_place 会 panic](index.html#supplements-077)：tokio::task::spawn_blocking 把闭包交给阻塞线程池，在 current_thread 和 multi_thread 运行时都可用。 block_in_place 要求 multi_thread 运行时；在 current_thread 运行时调用会 panic（can call blocking only when running on the multi-threaded runtime）。需要阻塞计算时用 spawn_blocking，或在 multi_thread 运行时使用 block_in_place。 多线程允许block_in_place不代表同任务join内其他分支可同时推进；同步函数仍须有限或合作退出，取消不抢占同步代码。
#### 流、行与回环网络

- `supplements-082` [tokio::io::duplex 有界缓冲与 shutdown EOF](index.html#supplements-082)：tokio::io::duplex(capacity) 创建一对双向异步流，写入的数据先放入容量有上限的缓冲区，读端取走后才腾出空间。 写端 shutdown 关闭写方向后，读端先把缓冲中剩余数据读完，再读到 EOF（read 返回 Ok(0)，read_to_end 返回已读内容）。
- `async-lines-cancel` [复用Lines保留被取消的半行](index.html#async-lines-cancel)：AsyncBufReadExt::lines返回保存部分行状态的Lines，next_line的取消安全保证保留已读部分；必须复用同一个Lines，不每次重建。 read_line不具该取消保证，可能丢已读数据；当前duplex写总量小于容量，选择后补后半行再关闭，循环最终EOF，不执行会无限等的变体。
- `async-tcp-basic` [异步TCP与有限请求回收](index.html#async-tcp-basic)：AsyncReadExt/AsyncWriteExt提供异步完整读写操作，TCP不保消息边界；本例固定请求四字节和响应五字节，read_exact/write_all与协议长度配合。 每次网络等待500ms仅受控回环小数据条件，timeout不能抢占无yield代码。客户Result先保存，错误先abortserver并await；正常也awaitserver再传播，服务器直接处理连接不遗弃子任务。
- `supplements-081` [TCP借用半部与拥有半部](index.html#supplements-081)：split借用原流，局部半部寿命受原流限制，当前不能转交要求static的spawn；这不是任何借用半部绝对不能spawn。当前同任务使用可成立。 into_split消费流并交回拥有半部，可分别移动至满足Send/static的任务。read/write两个结果先保存并回收写任务，再传播；外层server也有界回收，不遗弃内部spawn。
- `async-tcp-peek` [peek不消费实际读到的前缀](index.html#async-tcp-peek)：peek观察当前可读前缀但不消费，允许少于请求长度；下一次read从相同位置开始。 本例只调用peek一次，以实际n核对后续read_exact所得前缀，不用忙循环凑满；服务端固定五字节响应，500ms各等待有界并先回收。
### 异步测试与计时

- `supplements-022` [tokio test 为异步断言建立测试 runtime](index.html#supplements-022)：#[tokio::test] 为 async 测试函数创建 runtime，测试函数中的 await 由这个 runtime 驱动。测试需要 await 任务并执行断言，才能检查任务的结果。测试中创建的任务应当显式 await 并回收。
- `supplements-058` [tokio test 默认使用单线程运行时](index.html#supplements-058)：#[tokio::test] 默认创建 current_thread 运行时；设置 flavor = "multi_thread" 后使用多线程运行时。 Handle::current().runtime_flavor() 查询当前运行时，返回 RuntimeFlavor。 多线程测试需要 Tokio 的 rt-multi-thread 特性。课程 Tokio 配置和导出的清单已经启用所需特性。
- `supplements-023` [用暂停时间验证超时分支](index.html#supplements-023)：测试使用 start_paused = true 时，Tokio 的时间由虚拟时间控制，可以用 tokio::time::advance 推进时间。推进时间之后，仍然需要 await 相应的 Future，才能取得结果。虚拟时间只影响 Tokio 的计时器，不改变系统时钟。
- `supplements-088` [暂停时间下 timeout 自动推进与虚拟时间累计](index.html#supplements-088)：暂停时钟在没有其他就绪任务时可以自动推进到下一计时事件；并非所有pause程序都只按当前sleep时长前进。只改变Tokio虚拟时钟，不改系统时间。 timeout拥有普通Future，超时后释放它；虚拟时钟连续累计不自动重置，但多个计时器与调度可使精确耗时不同。本例只验下界和受控短变体，不要求每段精确相加。
- `supplements-078` [Tokio interval 首次 tick 立即完成与错过的节拍](index.html#supplements-078)：tokio::time::interval 首次 tick().await 立即完成（时刻为起点），之后每 period 产生一个节拍。 默认Burst补齐旧网格；Skip跳过错过的后续节拍并保持原网格，Delay从发现错过的当前时刻重新计周期。tick返回计划时刻，不等代码实际获得执行的墙钟时刻；Delay具体毫秒可能受粒度影响，只作观测。interval_at(start,period)显式指定共同起点，period需非零。
### 任务处理项目

- `supplements-024` [任务处理器以回执核对终态并回收全部任务](index.html#supplements-024)：调用方拥有输入工作及只读验收：传入Job含ID、Action和真实Future。processor从有界Receiver排空工作，不预制固定终态；Work装箱且固定，Send允许Run/Cancel交spawn，Output是实际业务Result。 Run通过await句柄取得业务Result，Timeout直接拥有Future并在超时后释放，Cancel先等entered再abort并await。取消请求不等完成，Drop资源回执与独立提交计数能拒绝只返回取消文本的错误。 输入协议要求有限可让出的工作：Cancel必须先发entered再等闸门，不能自行先完成；此示例不是任意用户Future的强制取消或安全沙箱。

## 14 Serde与JSON数据模型（16 节）

### JSON文本与类型读取

- `supplements-025` [把 JSON 输入反序列化为明确的 Rust 类型](index.html#supplements-025)：serde_json::from_str::<T> 按照目标类型 T 的字段类型构造 Rust 值。JSON 语法正确，但必需字段缺失或者值的类型与字段类型不一致时，反序列化仍然失败。 当前Serde1.0.230以derive生成实现，serde_json1.0.157处理JSON；沿用已安装web运行profile仅提供依赖，不表示本例运行Axum或Tokio。JSON也有数组/布尔/null等值，不是一律对象。
- `json-value` [JSON值的表示与字段读取](index.html#json-value)：serde_json::Value表示解析后的JSON值，可以是对象/数组/字符串/数字/布尔/null，不是原始JSON文本。对象按键读取，类型方法返回Option，不猜字符串数字自动转换。 ValueDisplay打印合法JSON表示，字符串带外层引号和转义；as_str仅字符串Some文本，文本Display无JSON引号。对象键次序不是数据语义，比较具体字段而不依赖无序容器打印。
- `supplements-026` [把 Rust 数据序列化为 JSON 并核对字段值](index.html#supplements-026)：serde_json::to_string 把 Rust 数据转换成 JSON 字符串。数值仍然是数值，字符串中的引号等字符会被转义。要核对序列化的结果，可以把 JSON 字符串重新解析，再比较字段的值。
- `supplements-027` [区分 JSON 语法错误与目标类型错误](index.html#supplements-027)：serde_json::Error::classify 把错误分为四类：Syntax、Data、Eof 和 Io。JSON 语法正确但字段类型不匹配属于 Data；输入在结尾处被截断属于 Eof；JSON 语法错误属于 Syntax。
- `json-struct-sequence` [派生结构体可接字段序列](index.html#json-struct-sequence)：Serde数据模型区分map与seq；派生普通结构体可由字段序列按声明顺序构造。当前serde_json接受Item的[7]，不能由JSON数组语法判断一定Data。 这种默认序列接受不等协议必须采用数组；接口应明确并实际验证需要的输入形状，字段数／类型不匹配仍失败。普通序列化结构体仍输出对象。
### 字段名、缺省与可选值

- `supplements-041` [字段改名、缺省值与显式null](index.html#supplements-041)：rename指定序列化/反序列化键名，当前没有alias时不会从原字段名读取；另设alias可接受其他键。default仅字段缺失才生成默认，显式null按实际类型解析，u32不接受null。Option<String>缺失或null可None，未知字段默认忽略。
- `json-option` [Option在JSON中保存内部值或null](index.html#json-option)：None编码null，Some(value)编码内部value而不额外包Some标签。null反序列化None，非null要先满足T才能Some(T)。 Option<结构体>也遵守内部类型条件，不表示任意对象都能变任意T；Option字段缺省可None，与显式null是否被别的类型接受不同。
- `json-unknown-fields` [未知字段忽略或拒绝的策略](index.html#json-unknown-fields)：JSON派生结构体默认忽略未知字段，deny_unknown_fields改成遇未知字段失败；不替代字段类型或必需字段检查。 严格拒未知键时不能再忽略extra；当前只一个必需字段user，不把未知键当JSON语法错误。flatten展开字段与deny_unknown_fields组合不支持，此处只说明限制，不实现新展开机制。
- `supplements-056` [serde skip_serializing_if 按条件省略字段](index.html#supplements-056)：Option<T> 字段为 None 时，serde 默认仍输出该字段，JSON 值为 null。 字段上的 #[serde(skip_serializing_if = "Option::is_none")] 在谓词返回 true 时跳过整个字段，不写入 JSON。 skip_serializing_if 只影响序列化输出；它不改变字段类型，也不改变反序列化时缺失字段的处理规则。
### 反序列化校验

- `supplements-055` [serde try_from 让反序列化经过校验](index.html#supplements-055)：#[derive(Deserialize)] 会生成直接构造字段的代码；对私有字段的新类型，它仍可在定义模块内直接构造，从而绕过 TryFrom 或私有构造函数的不变量。 #[serde(try_from = "u8")] 让反序列化先读取 u8，再调用 TryFrom<u8> 构造目标类型；越界值返回反序列化错误，不生成非法值。 错误类型须Display，u8读取还会拒绝超过255／负值；私有字段不证明同模块任意构造都满足百分比约束。 私有字段只限制外部模块直接构造，不阻止同模块 derive 生成代码；需要校验入口时必须显式让 serde 走 TryFrom。
### 枚举标签与载荷

- `json-enum-external` [外部标签为枚举保留变体身份](index.html#json-enum-external)：Serde枚举默认外部标签，先标变体名再给载荷。当前标准派生与serde_json中，有载荷是单键对象、单元变体是字符串；支持结构体、元组、单字段新类型、单元各类变体。 这个JSON表示不等Rust内存布局或repr属性。当前serialize只按Serialize实现，不要求Rust对象内存可直接复制为字节。
- `supplements-051` [内部标签的载荷形状与失败阶段](index.html#supplements-051)：#[serde(tag = "kind")] 使用内部标签：结构体变体序列化为带 kind 字段的 JSON 对象，单元变体只输出 kind 字段。 内部标签支持结构体变体、单元和含结构体／map的单字段新类型载荷。Removed(u32)是新类型变体，不是多字段tuple；整数不能与标签组成对象，当前序列化返回Err。真正多字段tuple的内部标签派生编译失败，二者阶段不同。 外部标签或相邻tag+content不把标签合进载荷，支持整数新类型和tuple；也可改命名结构体载荷。内部map载荷不要与tag键冲突。 #[serde(untagged)] 不写标签，直接序列化变体载荷：结构体变体输出对象，单元变体输出 null，新类型变体输出内部值。
- `json-enum-adjacent` [相邻标签把身份与载荷分开](index.html#json-enum-adjacent)：serde(tag="kind",content="data")把标签和载荷放在相邻键，载荷独立编码，整数新类型不必合并到标签对象。 相邻标签中单元变体只输出标签、没有content；新类型、元组与结构体载荷都独立编码。本例沿用三个已知变体，不改变Rust内存布局。
- `modeling-071` [serde(other) 用单元变体接住未知标签](index.html#modeling-071)：other只用于内部／相邻标签枚举的unit变体，接未知标签，当前最后列Unknown。它不接住已知标签缺字段或错类型，不把任何反序列化错误都变Unknown。 #[serde(other)] 不能用于带字段变体，也不能用于 #[serde(untagged)] 枚举，否则派生宏展开编译失败。
- `supplements-059` [untagged 按声明顺序选择首个成功反序列化的变体](index.html#supplements-059)：#[serde(untagged)] 不用标签辨别枚举变体，按声明顺序尝试反序列化，返回首个成功的变体；所有变体都失败时返回错误。 Serde 派生结构体或结构体形式的变体默认忽略未知字段。本例 Brief 只要求 name，输入里的额外 age 不会阻止其成功；因此它与 Detailed 可以同时接受该输入。 变体可以接受相同数据时，声明顺序会影响选择结果。可将更具体的变体放在前面，或设计可区分的数据格式；需要拒绝未知字段时核对 deny_unknown_fields 的适用限制。
### 非有限数值与信息损失

- `supplements-061` [serde_json 把非有限 f64 写成 null](index.html#supplements-061)：本课固定的 serde_json 1.0.157 把有限 f64 写成 JSON 数字，把 NaN、正负无穷写成 null。这些非有限值本身不会触发序列化失败。 null丢失NaN与无穷的区别，需要明确状态建模或序列化前校验；不承诺JSON可以往返恢复非有限f64。当前只运行serde_json，原AxumJson响应应用保留第15章。

## 15 HTTP与有状态Axum服务（40 节）

### HTTP消息与头字段

- `supplements-028` [从 HTTP 请求和响应识别接口契约](index.html#supplements-028)：HTTP请求包含方法、目标URI、头部和正文；响应包含状态码、头部和正文。Content-Type说明正文媒体类型，方法/路径与业务状态分别判断，收到响应不代表业务成功。 Axum Router把请求路由给handler（处理函数），post注册POST方法。tower::ServiceExt::oneshot消费一份Router并用Request直接调用服务，返回Future，await取Response；不监听端口、不经过TCP。固定请求builder的unwrap只用于本例已知合法值。
- `supplements-066` [请求头名称与头值采用不同的大小写规则](index.html#supplements-066)：HeaderName 的比较和哈希不区分 ASCII 大小写；合法名称可以用不同大小写查同一条记录。from_bytes 校验并规范化字段名，失败时返回错误。 HeaderValue 保存原始值字节，不按字段名规则把内容转为小写。to_str 返回可显示文本或错误；本例静态值都是合法 ASCII。
- `supplements-069` [HeaderName 动态构造与静态构造前提不同](index.html#supplements-069)：HeaderName::from_bytes 和 from_str 检查动态输入并返回 Result；合法名字可以包含大写字母，保存时规范化为小写。非法字符例如空格会返回 Err。 HeaderName::from_static 直接返回 HeaderName，要求输入为合法的小写静态字符串。大写或非法输入会 panic；在 const 求值中会成为常量求值错误。名字构造前提与 HeaderMap 的不区分大小写查找分别判断。
- `supplements-070` [HeaderValue 合法字节不一定可转为文本](index.html#supplements-070)：按本课程 http 1.6.0，HeaderValue::from_str 与 from_static 接受可见 ASCII 和水平制表符 HTAB。动态字符串非法时返回 Err；静态字符串非法时 panic。不要套用旧版允许非 ASCII 字符串的行为。 from_bytes 还允许 128–255 的 opaque 字节；CR、LF、其他非法控制字节和 DEL 不合法。as_bytes 借用保存的原始字节，to_str 返回 Result<&str, ToStrError>，含 opaque 字节时不能成为它要求的文本视图。
- `supplements-071` [HeaderMap 返回值分别表示旧值与已有键](index.html#supplements-071)：append 保留已有值并追加一个值，返回 bool 表示这个键原来是否已存在；false 也可以表示一次成功的新键插入。insert 替换该键的全部旧值，只以 Option<T> 返回原先的首值。 get 返回 Option<&T>，多值键只取首值。get_all 返回 GetAll 借用视图，不是 Option；缺键时视图的迭代为空。多值按添加顺序取得。
### 路由匹配与方法分派

- `supplements-029` [路径、方法与两级fallback](index.html#supplements-029)：Axum 的 Router 先匹配路径，再选 HTTP 方法。路径未注册由 Router 的 fallback 处理，默认 404。路径存在但方法未注册由 MethodRouter 处理，默认 405，可用对应方法路由的 fallback 自定义正文。
- `web-merge-methods` [合并同路径的不同方法](index.html#web-merge-methods)：Router.merge可以把同路径不同方法组合；同路径同方法冲突会在构造时panic，而非请求404。各自fallback冲突是另一条件，不能因路径不冲突就认合并必成功。
- `web-nested-router` [子路由范围与处理时URI](index.html#web-nested-router)：nest按路径段边界转交子路由，去挂载前缀但保查询串；Uri是处理时地址，OriginalUri是原收到地址。 子路由未自定fallback可继承外层，已自定则负责树下未匹配；/stockroom不在/stock子树。
- `web-static-route` [固定路径优先与尾随斜线](index.html#web-static-route)：静态与捕获路径都匹配时静态优先，不依声明先后；捕获语法{id}只选路径，参数类型转换后课说明。 尾随斜线属于路径，未登记/tasks/new/则404，不自动归一化或重定向。
- `supplements-075` [两个都设置 fallback 的 Router 不能 merge](index.html#supplements-075)：Router::merge 合并两个 Router 时，若两边都设置了自定义 fallback，会在构造阶段触发 panic；即使两边注册的路径互不重叠也一样。 只有一边有 fallback 时可以合并，合并后的 Router 用那一个 fallback 处理未匹配路径。需要为不同子树保留各自的缺省响应时，用 nest 划分子路由范围。
### 请求提取

#### 路径、查询与表单

- `supplements-030` [Path类型提取不证明记录存在](index.html#supplements-030)：Path<T> 从路径中取出捕获的部分，并转换成类型 T。路径中的百分号编码先被解码。捕获的部分不能转换成 T 时，请求被拒绝。Path<u64> 解析成功只说明 ID 的格式正确，记录是否存在需要另外查询。
- `web-path-shape` [路径的多参数、编码与通配边界](index.html#web-path-shape)：Path元组按捕获位置填，结构体按捕获名填；类型转换失败400，不冒存在性。 先按URI实际路径段匹配再解码捕获，%2F可在单段内成为slash，非UTF8捕获400。{*path}要求非空尾部，保内部slash；解码路径绝不可无校验直接作文件系统路径。
- `supplements-031` [用 Query 和 Form 提取查询参数与表单](index.html#supplements-031)：Query<T> 把 URL 的查询字符串转换成类型 T。字段类型决定参数是否必需、如何转换。Option<u32> 字段可以不提供；提供了值时，这个值必须能转换成 u32。空字符串不能转换成 u32。 Query 总是读取 URL 查询串。Form 在 GET 或 HEAD 时读取查询串，使用其他方法时读取 application/x-www-form-urlencoded 正文。POST 的正文媒体类型不符合要求时，Form 返回 415。
- `supplements-054` [Axum Query 遇到重复查询键返回 400](index.html#supplements-054)：axum::extract::Query 基于 serde_urlencoded 反序列化；同一键出现多次时，String 字段会因 duplicate field 报错，Query 提取在进入 handler 前返回 400。 把字段改成 Vec<String> 也不会自动收集重复键；serde_urlencoded 不支持把查询值反序列化为序列，单值和重复键请求都会返回 400。 多值查询需选择明确支持重复键的接口或手动设计解析，官方参考指出axum_extra的可选方案；本课不新增依赖。
- `supplements-052` [Path 保留加号而 Query 把加号解码为空格](index.html#supplements-052)：Axum Path 提取器对路径段做百分号解码，但不把 + 当作空格；/report/a+b 的 name 是 a+b。 Query 提取器按表单编码解析查询串，未编码的 + 解码为空格；%2B 才解码为字面 +。 两个位置都支持 %XX 百分号解码；区别在未编码的 + 的含义。
#### 正文与类型拒绝

- `web-body-kind` [String与Bytes提取不同正文](index.html#web-body-kind)：String要求正文UTF8，默认不要求text/plain；Bytes给出原始字节不检查UTF8。两个都消费正文，放最后且只能一个，其他不消费提取器按参数顺序执行。 拒绝在handler之前产生，正文限制与文本有效性独立。响应正文是流，into_body消费响应，to_bytes(body,limit)有限收集后才能按UTF8读取。
- `web-body-limit` [正文限制按字节而非字符](index.html#web-body-limit)：DefaultBodyLimit对基于Bytes的String/Json等提取器限制请求正文字节，超过则413，未超仍需满足UTF8/JSON要求。它不是所有任意自制Body读取的全局安全上限。 é的UTF8两字节，éé正好4，追加x为5；本例固定有效输入，超限和invalid分开。不直接执行不受控大输入。
- `supplements-032` [Json 提取失败与业务校验失败分开处理](index.html#supplements-032)：Json<T> 读取请求正文，把 JSON 转换成类型 T。媒体类型不是 JSON、JSON 语法错误或者字段类型不匹配时，Json 提取失败，handler 不执行。Json 提取成功后，handler 中的代码再检查业务规则。Axum 0.8.9 的 Option<Json<T>> 只在没有 Content-Type 时给出 None。有请求头就验证媒体类型，兼容媒体类型进入 JSON 解析。 Json是消耗正文的最后一个提取器；其他FromRequestParts先执行，单个Body不能被两个提取器消费。
### 应用状态与请求上下文

- `supplements-033` [State克隆与跨请求共享更新](index.html#supplements-033)：with_state提供应用状态，State<App>提取App克隆，不给handler一个可写Router内部&mut App。App逐字段Clone；Arc增加同一数据的拥有者，普通Vec/String克隆是独立数据，不表示所有字段共享。 共享更新在Arc<Mutex<T>>临界区内，guard块末实际Drop再await。Router克隆可以访问同一数据；当前有限计数不需要跨await持锁。
- `web-substate` [待提供状态与FromRef子状态](index.html#web-substate)：Router<App>表示还需要提供App；与不使用状态的健康路由组合时可以统一待提供状态类型，with_state后得到可服务的Router<()>。 FromRef<App>为子状态实现从&App得到SiteInfo，当前clone所需字段。State子类型与完整App不同，不需在每handler使用全部状态。
- `web-request-extension` [请求扩展的必需与可选值](index.html#web-request-extension)：请求Extensions按类型保存该请求的值，Extension<T>缺失在handler前500，OptionExtension缺失None可由handler默认处理。 State是应用级提供状态，Extension是本次请求数据；没有头就不代表必须存在同类型扩展，按入口协议判断。
- `supplements-062` [Result 包装 Json 提取器把拒绝交给处理函数](index.html#supplements-062)：普通Json<T>提取失败时由框架返回拒绝，处理函数不执行。Result<Json<T>,JsonRejection>把失败放入Err交给处理函数，处理函数可以自己选择状态和正文。 输入提取Result与处理函数返回的业务Result处在不同阶段。普通Json遇JSON语法错误返回400；语法合法但字段类型不符时返回422。Result包装可捕获这两类拒绝，本例在Err分支自己返回422。
- `supplements-086` [自定义 FromRequestParts 提取器与 Rejection](index.html#supplements-086)：实现 FromRequestParts 的类型可以作为处理函数提取器；from_request_parts 返回 Err(Rejection) 时，Axum 直接返回该 Rejection 对应的 HTTP 响应，不调用处理函数。 Rejection 的状态码决定客户端收到的失败响应；成功时提取器返回的值作为参数传给处理函数。 RequestLabel只读取可文本x-token，不校验身份、签名或权限，401仅教学拒绝选择，不把任意abc当已认证；FromRequestParts不消费Body，Rejection须能IntoResponse。
### 响应状态与表示

#### 业务错误与JSON

- `supplements-034` [IntoResponse 把业务错误映射到明确状态码](index.html#supplements-034)：业务错误类型实现 IntoResponse 后，可以作为 handler 返回的 Result 的错误类型。IntoResponse 决定每种错误对应的状态码和正文。提取器的拒绝响应由框架决定，不会自动使用这个实现。 (StatusCode, R) 先将 R 转成响应，再把最终状态设为外层的 StatusCode。R 是 Result 时，外层状态同样覆盖 Err 生成的响应。需要根据成功或失败使用不同状态时，把各状态分别放在 Ok 与 Err 的值里。
- `supplements-035` [Json响应的状态、媒体与字段值](index.html#supplements-035)：(StatusCode, Json<T>) 把状态码和 JSON 正文组合成一个响应。Json 自动把 Content-Type 设为 application/json。创建成功返回 201，查询成功返回 200。 Json序列化失败会产生错误响应，外层StatusCode仍会覆盖该响应状态；复合键后节独立演示，不能把201本身当编码成功保证。
- `web-json-key-error` [复合对象键失败与外层状态覆盖](index.html#web-json-key-error)：JSON对象键是字符串表示，数字键可以按规则编码，不是一切非String都失败；当前结构体Group复合键无法编码，空表没有键故不会发现问题。 裸Json失败500加文本正文，(StatusCodeCREATED,Json)仍可最终201且文本错误，状态不证明成功JSON；保错误状态需先检查响应成功才改状态。将复合键转数组字段可保信息。
- `web-json-nonfinite` [Json响应保留非有限编码的信息损失](index.html#web-json-nonfinite)：本课固定的 serde_json 1.0.157 把有限 f64 写成 JSON 数字，把 NaN、正负无穷写成 null。这些非有限值本身不会触发序列化失败。 承接第14章serde_json非有限编码规则，Json生成正常200/applicationjson，但两个null不能恢复原始非有限类别；状态正确不说明所有业务信息保真。
#### 媒体类型与HEAD

- `supplements-042` [Axum 的 JSON 与文本响应设置不同媒体类型](index.html#supplements-042)：Axum 的 (StatusCode, R) 使用指定的状态码，由 R 生成正文和响应头。Json<T> 把 Content-Type 设为 application/json，&str 把 Content-Type 设为 text/plain; charset=utf-8。状态码不影响正文的媒体类型。
- `supplements-063` [响应元组头部可覆盖 Json 的默认媒体类型](index.html#supplements-063)：响应元组末项先生成响应；前面的头部部分随后应用到响应，可以替换同名头部。Json 设置的默认 Content-Type 因此也可以被覆盖。 头部修改不会把 Rust 值重新编码成另一种正文。Json 仍执行 JSON 序列化，状态和正文需与媒体类型分别核对。
- `supplements-074` [Html 响应设置 HTML 媒体类型且不转义正文](index.html#supplements-074)：Axum 的 Html<T> 响应把 Content-Type 设为 text/html; charset=utf-8，并把 T 的内容作为正文；它不会对正文中的 <、>、& 自动做 HTML 转义。 本例只讲HTML文本节点：先转&再< >能安全显示文本。属性值、URL协议、JavaScript与事件属性都有各自上下文条件，不能套文本转义作通用防XSS；避免把不可信字符串拼入脚本。固定b标签不运行脚本，Html不做自动转义。
- `web-head-route` [HEAD可省正文，不一定省业务处理](index.html#web-head-route)：仅GEThandler时HEAD调用GEThandler，框架清空正文；专用head可避免渲染正文。 Content-Length表示GET资源的长度，HEAD实际正文空；不能以body0证明handler未执行，当前调用日志分别核。
### 中间件与正文流

#### 包裹顺序与请求传递

- `supplements-036` [进程内验证中间件范围与多值头](index.html#supplements-036)：tower::ServiceExt::oneshot 把一个 Request 直接交给 Router，返回响应。请求经过路由和提取，但不经过网络和监听端口。BodyExt::collect 可以收集响应正文。 Router::layer 给已注册的路由和路由器的 fallback 加中间件。Router::route_layer 给已注册的路由加中间件，请求路径未匹配时由原 fallback 处理。两种方法都须放在想处理的路由登记之后。后登记的路由不会继承这一层。 HeaderMap::insert 替换同名字段已有的值。append 在同名字段的末尾添加一个独立值，保留已有值。get_all 返回该字段的所有值，可以按添加顺序迭代。Set-Cookie 每条 cookie 单独保存。
- `supplements-049` [多层 layer 按后登记者包在外层](index.html#supplements-049)：对同一个 Router 依次调用 layer(a) 再 layer(b)，后登记的 b 包在 a 外层。 请求按外层到内层经过 b、a 再到 handler；响应按内层到外层经过 a、b 返回。 中间件在调用 next.run(req).await 之前记录进入，之后记录离开；await 返回后才拿到内层响应。
- `supplements-048` [用 MatchedPath 记录路由模板](index.html#supplements-048)：Axum 匹配路由后，可从请求扩展读取 MatchedPath。它保存路由模板，例如 /reports/{id}。原始 URI 则包含实际 ID，可包含查询串。 nest子路由/{id}挂reports后模板包含完整/reports/{id}；请求实际ID或查询串不进入模板。 未匹配路由的请求可能没有 MatchedPath。中间件仍可把请求交给后续处理，并在扩展缺失时省略标签。
- `supplements-053` [Axum 中间件读取正文后必须重建请求](index.html#supplements-053)：axum::body::to_bytes 读取并消耗请求 Body，返回字节；读取后原请求不能再直接交给后续提取器。 中间件可用 Request::into_parts 拆出头部与正文，再用 Request::from_parts 和 Body::from(bytes) 重建请求，交给 next.run。 若用 Body::empty() 重建请求，后续 Json 提取器收到空正文，返回 400，处理函数不会执行。 请求Body来自输入边界，读取超限返回413，其他流错误返回400，不panic或调用next。原parts和bytes重建成功后才继续，to_bytes读取的是请求体，不用响应状态代替成功。
#### 响应体消费

- `web-stream-error` [响应头先返回，正文仍可能失败](index.html#web-stream-error)：Body::from_stream把数据/错误流包装为响应体，响应状态头可先取得，正文由消费方逐帧poll。 200不代表后续流不会失败，既有响应状态不能自动变500；需观察数据帧/错误/结束。固定两帧流不读真实外部文件，不生成无限服务。
### 真实HTTP与服务关闭

- `supplements-037` [端口零的真实 HTTP 请求补齐监听路径验证](index.html#supplements-037)：TcpListener 绑定 127.0.0.1:0 时，系统分配一个空闲端口，local_addr() 返回实际的地址。客户端通过这个地址发送真实的 HTTP 请求，请求经过网络连接和 HTTP 传输。 graceful自身无固定时限。本例有限测试先完成/取消HTTP等待，释放client，再等server；500ms是进入超时收尾的条件，不是硬实时。abortouter等待只确认外层任务，不可推广已回收任意内部连接handler；任意长业务需自有任务结束协议，当前没有这种工作。
- `supplements-038` [发出关闭信号后等待服务任务退出](index.html#supplements-038)：axum::serve(...).with_graceful_shutdown 等待一个 Future 完成，然后开始关闭服务：不再接收新的连接，并等待已经接收的请求处理结束。发送关闭信号之后，仍然需要 await 服务任务，才能确认服务已经结束。 graceful本身无截止时间，当前测试增加500ms外层回收预算，超时收尾不称优雅完成或任意内部子任务全回收。
### 内存任务服务项目

- `supplements-039` [任务服务以请求序列核对内存记录的变化](index.html#supplements-039)：任务服务提供 /tasks 和 /tasks/{id} 两组路径，支持 GET、POST、PATCH、DELETE。验收代码按顺序发送创建、查询、修改、删除请求，核对同一个 ID 的记录怎样变化。数据保存在内存中，进程退出后丢失。 Update的Option字段缺失或null都None，当前表示不改原字段，不能表达把某字段清成null。先校验所有候选字段再写共享状态，响应错误不自动回滚。内存ID按checked_add前进，耗尽错误不改表，当前有限小样本。
- `supplements-040` [任务服务用双路径测试验证错误不破坏状态](index.html#supplements-040)：本节用两种方式测试任务服务：Router 测试直接把请求交给 Router，真实 HTTP 测试通过端口发送请求。两种测试都检查错误请求得到约定的响应，并且失败的修改不改变记录。 Update的Option字段缺失或null都None，当前表示不改原字段，不能表达把某字段清成null。先校验所有候选字段再写共享状态，响应错误不自动回滚。内存ID按checked_add前进，耗尽错误不改表，当前有限小样本。

