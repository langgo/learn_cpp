# Go 互动教程目录

启动课程后可直接打开下列课节。

## 1 程序、声明与作用域

### 1 程序结构

- [1 从 main 输出一行](http://127.0.0.1:8768/#hello)
- [2 行注释](http://127.0.0.1:8768/#line-comment)
- [3 块注释](http://127.0.0.1:8768/#block-comment)
- [4 自动插入分号](http://127.0.0.1:8768/#automatic-semicolons)
- [5 Unicode 标识符](http://127.0.0.1:8768/#unicode-identifier)
- [6 多行字面量的尾随逗号](http://127.0.0.1:8768/#trailing-comma)
- [7 导入与限定名](http://127.0.0.1:8768/#import-qualified)
- [8 导入别名](http://127.0.0.1:8768/#import-alias)
- [9 包级初始化的先后](http://127.0.0.1:8768/#package-init)

### 2 声明、赋值与作用域

- [1 常量、短变量声明和赋值](http://127.0.0.1:8768/#variables)
- [2 显式 var 声明](http://127.0.0.1:8768/#var-explicit)
- [3 var 的类型推断](http://127.0.0.1:8768/#var-infer)
- [4 零值](http://127.0.0.1:8768/#zero-values)
- [5 短声明里的重声明](http://127.0.0.1:8768/#short-redeclare)
- [6 区分局部声明和外层赋值](http://127.0.0.1:8768/#scope)
- [7 局部变量作用域的起点](http://127.0.0.1:8768/#scope-start)
- [8 空白标识符](http://127.0.0.1:8768/#blank-identifier)
- [9 未使用的变量与常量](http://127.0.0.1:8768/#unused-declarations)
- [10 遮蔽预声明标识符](http://127.0.0.1:8768/#shadow-predeclared)
- [11 多重赋值交换](http://127.0.0.1:8768/#swap-assignment)
- [12 多重赋值的下标求值](http://127.0.0.1:8768/#assignment-evaluation)
- [13 复合赋值左侧只求值一次](http://127.0.0.1:8768/#compound-assignment)
- [14 类型定义与底层类型](http://127.0.0.1:8768/#type-definition)
- [15 类型别名](http://127.0.0.1:8768/#type-alias)
- [16 有类型与无类型常量](http://127.0.0.1:8768/#typed-constant)
- [17 常量的默认类型](http://127.0.0.1:8768/#constant-default)
- [18 常量的可表示性](http://127.0.0.1:8768/#constant-overflow)
- [19 常量组与 iota](http://127.0.0.1:8768/#iota-enum)

## 2 控制流

### 1 条件与 switch

- [1 if、else 与布尔条件](http://127.0.0.1:8768/#branches)
- [2 用 switch 匹配一个状态](http://127.0.0.1:8768/#switch)
- [3 if 的初始化语句](http://127.0.0.1:8768/#if-init)
- [4 if 初始化变量的作用域](http://127.0.0.1:8768/#if-init-scope)
- [5 省略 switch 表达式](http://127.0.0.1:8768/#expressionless-switch)
- [6 switch 的第一个匹配](http://127.0.0.1:8768/#switch-first)
- [7 case 结束后退出 switch](http://127.0.0.1:8768/#switch-exit)
- [8 fallthrough 的作用](http://127.0.0.1:8768/#switch-fallthrough)

### 2 循环与跳转

- [1 for 的三个组成部分](http://127.0.0.1:8768/#loops)
- [2 只含条件的 for](http://127.0.0.1:8768/#condition-for)
- [3 break 退出循环](http://127.0.0.1:8768/#loop-break)
- [4 continue 跳过本轮剩余语句](http://127.0.0.1:8768/#loop-continue)
- [5 带标签的 break](http://127.0.0.1:8768/#label-break)
- [6 带标签的 continue](http://127.0.0.1:8768/#label-continue)
- [7 goto 与标签](http://127.0.0.1:8768/#goto-label)
- [8 goto 的跳转限制](http://127.0.0.1:8768/#goto-scope)
- [9 对整数使用 range](http://127.0.0.1:8768/#range-integer)
- [10 每轮循环的变量](http://127.0.0.1:8768/#loop-variable)
- [11 三段式 for 的迭代变量](http://127.0.0.1:8768/#for-clause-variables)

## 3 基本类型与表达式

### 1 数值、字面量与运算

- [1 区分整数除法与浮点除法](http://127.0.0.1:8768/#numbers)
- [2 常量求和与浮点逐值舍入](http://127.0.0.1:8768/#constant-rounding)
- [3 整数余数的符号](http://127.0.0.1:8768/#integer-remainder)
- [4 整数字面量的进制](http://127.0.0.1:8768/#integer-literal)
- [5 十六进制浮点字面量](http://127.0.0.1:8768/#hex-float)
- [6 复数字面量与分量](http://127.0.0.1:8768/#complex-values)
- [7 构造复数时的结果类型](http://127.0.0.1:8768/#complex-build)
- [8 无符号整数溢出](http://127.0.0.1:8768/#unsigned-overflow)
- [9 有符号整数溢出](http://127.0.0.1:8768/#signed-overflow)
- [10 最小有符号整数除以负一](http://127.0.0.1:8768/#signed-min-division)
- [11 整数转换截断高位](http://127.0.0.1:8768/#int-conversion)
- [12 浮点转整数](http://127.0.0.1:8768/#float-to-integer)
- [13 舍入到最近整数时的中点](http://127.0.0.1:8768/#float-round-ties)
- [14 按位清除运算符](http://127.0.0.1:8768/#bit-clear)
- [15 按位与、或和异或](http://127.0.0.1:8768/#bit-operations)
- [16 一元 ^ 的逐位取反](http://127.0.0.1:8768/#bit-complement)
- [17 移位结果的类型](http://127.0.0.1:8768/#shift-width)
- [18 非常量移位中的左操作数类型](http://127.0.0.1:8768/#shift-untyped)
- [19 右移如何补高位](http://127.0.0.1:8768/#shift-right)
- [20 短路求值](http://127.0.0.1:8768/#short-circuit)
- [21 命名布尔值参与运算](http://127.0.0.1:8768/#bool-results)
- [22 运算符的优先级](http://127.0.0.1:8768/#precedence)
- [23 自增是语句](http://127.0.0.1:8768/#increment-statement)
- [24 内建 min 与 max](http://127.0.0.1:8768/#builtin-minmax)
- [25 NaN 的比较](http://127.0.0.1:8768/#nan-comparison)
- [26 编译期长度](http://127.0.0.1:8768/#constant-len)
- [27 函数调用求值顺序](http://127.0.0.1:8768/#evaluation-order)

### 2 字符串与字符

- [1 字符串的字节、rune 与 range](http://127.0.0.1:8768/#strings)
- [2 解释型字符串](http://127.0.0.1:8768/#string-escapes)
- [3 原始字符串](http://127.0.0.1:8768/#raw-string)
- [4 rune 字面量](http://127.0.0.1:8768/#rune-literal)
- [5 字符串的下标与切片](http://127.0.0.1:8768/#byte-index)
- [6 range 遍历无效 UTF-8](http://127.0.0.1:8768/#invalid-utf8)
- [7 字符串转 []byte](http://127.0.0.1:8768/#text-to-bytes)
- [8 字符串逐字节比较](http://127.0.0.1:8768/#string-compare)
- [9 字符串转 []rune](http://127.0.0.1:8768/#text-to-runes)
- [10 整数转字符串的码点语义](http://127.0.0.1:8768/#int-to-text)

## 4 函数与错误

### 1 参数和返回值

- [1 把计算写成有参数和返回值的函数](http://127.0.0.1:8768/#functions)
- [2 多个返回值](http://127.0.0.1:8768/#multi-results)
- [3 把多个结果作为全部实参](http://127.0.0.1:8768/#forward-results)
- [4 命名结果参数](http://127.0.0.1:8768/#named-results)
- [5 函数结果全命名或全不命名](http://127.0.0.1:8768/#result-signature)
- [6 空 return 与结果遮蔽](http://127.0.0.1:8768/#shadow-named-result)
- [7 有返回值函数的结束路径](http://127.0.0.1:8768/#return-paths)
- [8 递归调用与终止条件](http://127.0.0.1:8768/#recursion)
- [9 函数类型的变量](http://127.0.0.1:8768/#function-value)
- [10 调用语句与未使用的结果](http://127.0.0.1:8768/#call-statement)
- [11 闭包捕获变量](http://127.0.0.1:8768/#closure-capture)
- [12 闭包实例与共享的捕获变量](http://127.0.0.1:8768/#closure-instances)
- [13 参数按值传递](http://127.0.0.1:8768/#parameter-copy)
- [14 可变参数](http://127.0.0.1:8768/#variadic-params)
- [15 将切片展开为可变参数](http://127.0.0.1:8768/#variadic-expand)

### 2 defer、error 与 panic

- [1 用多返回值表示失败](http://127.0.0.1:8768/#errors)
- [2 包装错误并保留可判断的原因](http://127.0.0.1:8768/#error-wrap)
- [3 安排函数退出时的清理](http://127.0.0.1:8768/#defer)
- [4 defer 的实参求值](http://127.0.0.1:8768/#defer-argument)
- [5 defer 修改命名结果](http://127.0.0.1:8768/#defer-result)
- [6 循环中的 defer](http://127.0.0.1:8768/#defer-loop)
- [7 按类型提取包装错误](http://127.0.0.1:8768/#error-as)
- [8 用 errors.Join 合并错误](http://127.0.0.1:8768/#error-join)
- [9 用 defer 直接 recover](http://127.0.0.1:8768/#panic-recover)
- [10 recover 的直接调用条件](http://127.0.0.1:8768/#recover-indirect)

## 5 集合

### 1 数组

- [1 数组长度与值复制](http://127.0.0.1:8768/#arrays)
- [2 由字面量决定数组长度](http://127.0.0.1:8768/#array-inferred)
- [3 数组字面量的索引键](http://127.0.0.1:8768/#array-keys)
- [4 数组逐元素比较](http://127.0.0.1:8768/#array-comparison)
- [5 range 遍历数组值](http://127.0.0.1:8768/#array-range-copy)

### 2 切片

- [1 用 append 和 range 处理可变数量](http://127.0.0.1:8768/#slices)
- [2 从数组切片时共享元素](http://127.0.0.1:8768/#array-slice-share)
- [3 判断切片是否共享底层数组](http://127.0.0.1:8768/#slice-alias)
- [4 浅复制二维切片](http://127.0.0.1:8768/#slice-clone-nested)
- [5 逐项转换切片元素](http://127.0.0.1:8768/#slice-element-conversion)
- [6 nil 切片与空切片](http://127.0.0.1:8768/#slice-zero)
- [7 用 make 指定长度与容量](http://127.0.0.1:8768/#slice-make)
- [8 重切片的容量边界](http://127.0.0.1:8768/#slice-reslice)
- [9 三下标切片](http://127.0.0.1:8768/#slice-full)
- [10 向 nil 切片追加](http://127.0.0.1:8768/#append-nil)
- [11 容量不足时 append 分配](http://127.0.0.1:8768/#append-copy)
- [12 把字符串展开为字节](http://127.0.0.1:8768/#append-string)
- [13 copy 支持重叠区间](http://127.0.0.1:8768/#copy-overlap)
- [14 clear 清零切片元素](http://127.0.0.1:8768/#slice-clear)
- [15 切片转数组值](http://127.0.0.1:8768/#slice-to-array)
- [16 切片转数组指针](http://127.0.0.1:8768/#slice-to-array-pointer)
- [17 range 的元素值副本](http://127.0.0.1:8768/#range-copy-value)
- [18 用已有变量接收 range 结果](http://127.0.0.1:8768/#range-assign-existing)
- [19 删除元素后的切片长度](http://127.0.0.1:8768/#slices-delete)
- [20 Compact 仅合并相邻的重复值](http://127.0.0.1:8768/#slices-compact)
- [21 稳定排序中相等项的顺序](http://127.0.0.1:8768/#slice-stable-sort)
- [22 二分查找的命中与插入位置](http://127.0.0.1:8768/#slice-search-insert)
- [23 区分第零项和未找到](http://127.0.0.1:8768/#slice-index-sentinel)
- [24 按次数重复切片元素](http://127.0.0.1:8768/#slice-repeat)
- [25 按字典序比较切片](http://127.0.0.1:8768/#slice-lexicographic)

### 3 map

- [1 区分 map 缺失键和零值](http://127.0.0.1:8768/#maps)
- [2 map 字面量和键类型](http://127.0.0.1:8768/#map-literal)
- [3 nil map 的访问](http://127.0.0.1:8768/#map-nil)
- [4 delete 删除键](http://127.0.0.1:8768/#map-delete)
- [5 clear 清空 map](http://127.0.0.1:8768/#map-clear)
- [6 浮点映射键按相等规则匹配](http://127.0.0.1:8768/#map-nan-key)
- [7 比较映射中的切片值](http://127.0.0.1:8768/#map-equal-values)
- [8 复制映射时值按赋值复制](http://127.0.0.1:8768/#map-clone-shallow)
- [9 排序后输出分组结果](http://127.0.0.1:8768/#map-order)

## 6 自定义类型与接口

### 1 结构体和字段

- [1 结构体字面量与字段访问](http://127.0.0.1:8768/#structs)
- [2 结构体字面量的两种写法](http://127.0.0.1:8768/#struct-literal-form)
- [3 字段标签参与类型同一性](http://127.0.0.1:8768/#struct-tags-type)
- [4 结构体的可比较性](http://127.0.0.1:8768/#struct-comparable)
- [5 在控制语句中括起复合字面量](http://127.0.0.1:8768/#composite-literal-control)
- [6 结构体转换忽略标签](http://127.0.0.1:8768/#struct-convert-tags)
- [7 嵌入字段](http://127.0.0.1:8768/#embedded-field)
- [8 选择器优先最浅的字段](http://127.0.0.1:8768/#selector-depth)
- [9 同层字段提升歧义](http://127.0.0.1:8768/#selector-ambiguous)
- [10 在字面量中初始化提升字段](http://127.0.0.1:8768/#promoted-field-literal)

### 2 指针与方法

- [1 取地址与指针参数](http://127.0.0.1:8768/#pointers)
- [2 仅用数组索引可跳过表达式求值](http://127.0.0.1:8768/#array-range-index)
- [3 数组指针与切片指针的 range](http://127.0.0.1:8768/#range-pointer-operand)
- [4 new 用表达式初始化](http://127.0.0.1:8768/#new-value)
- [5 nil 指针的解引用](http://127.0.0.1:8768/#pointer-nil)
- [6 选择值接收者和指针接收者](http://127.0.0.1:8768/#methods)
- [7 嵌入字段的方法提升](http://127.0.0.1:8768/#promoted-method)
- [8 同名提升方法的歧义](http://127.0.0.1:8768/#promoted-method-conflict)
- [9 方法表达式显式传接收者](http://127.0.0.1:8768/#method-expression)
- [10 方法值保存接收者](http://127.0.0.1:8768/#method-capture)
- [11 map 元素不可寻址](http://127.0.0.1:8768/#map-element-addressability)

### 3 接口与断言

- [1 用方法集合约定调用能力](http://127.0.0.1:8768/#interfaces)
- [2 嵌入接口有同名方法](http://127.0.0.1:8768/#interface-embedding)
- [3 嵌入接口与接口指针](http://127.0.0.1:8768/#embedded-interface-pointer)
- [4 any 与动态类型](http://127.0.0.1:8768/#any-interface)
- [5 调用接口的动态方法](http://127.0.0.1:8768/#dynamic-dispatch)
- [6 区分 nil 指针和 nil 接口](http://127.0.0.1:8768/#typed-nil)
- [7 接口比较检查动态值类型](http://127.0.0.1:8768/#interface-comparison)
- [8 接口键的动态类型与哈希](http://127.0.0.1:8768/#map-interface-key)
- [9 逗号 ok 的类型断言](http://127.0.0.1:8768/#type-assertion)
- [10 断言到另一个接口](http://127.0.0.1:8768/#interface-assertion)
- [11 类型 switch](http://127.0.0.1:8768/#type-switch)
- [12 类型 switch 的重叠分支](http://127.0.0.1:8768/#type-switch-first-match)
- [13 静态检查接口实现](http://127.0.0.1:8768/#assert-interface-static)
- [14 给定义的函数类型声明方法](http://127.0.0.1:8768/#function-type-method)

## 7 泛型与迭代器

### 1 类型参数与约束

- [1 用类型参数复用同一算法](http://127.0.0.1:8768/#generics)
- [2 泛型函数的显式实例化](http://127.0.0.1:8768/#explicit-instantiation)
- [3 从值实参推断类型](http://127.0.0.1:8768/#infer-type-argument)
- [4 从带类型的 nil 推断切片元素](http://127.0.0.1:8768/#generic-untyped-nil)
- [5 省略末尾的类型实参](http://127.0.0.1:8768/#partial-type-argument)
- [6 泛型调用的返回类型不能反推类型实参](http://127.0.0.1:8768/#generic-call-result)
- [7 泛型结构体](http://127.0.0.1:8768/#generic-struct)
- [8 泛型类型别名](http://127.0.0.1:8768/#generic-alias)
- [9 用 ~T 匹配底层类型](http://127.0.0.1:8768/#approximation-constraint)
- [10 联合类型项约束](http://127.0.0.1:8768/#union-constraint)
- [11 按约束允许的运算](http://127.0.0.1:8768/#constraint-operators)
- [12 泛型索引的元素类型](http://127.0.0.1:8768/#generic-index)
- [13 指向类型参数的指针不继承约束方法](http://127.0.0.1:8768/#pointer-type-parameter)
- [14 对类型参数值做类型断言](http://127.0.0.1:8768/#type-argument-assertion)
- [15 约束排除切片类型](http://127.0.0.1:8768/#comparable-constraint)
- [16 类型集接口仅用作约束](http://127.0.0.1:8768/#constraint-interface-only)
- [17 泛型类型的方法接收者](http://127.0.0.1:8768/#generic-receiver)
- [18 方法自身声明类型参数](http://127.0.0.1:8768/#generic-method)
- [19 从目标函数类型推断](http://127.0.0.1:8768/#generic-function-context)

### 2 迭代函数

- [1 用 range 遍历迭代函数](http://127.0.0.1:8768/#range-function)
- [2 切片迭代器的索引与值](http://127.0.0.1:8768/#slice-iterators)
- [3 反向遍历切片下标和值](http://127.0.0.1:8768/#slice-backward)
- [4 循环提前结束时 yield 返回 false](http://127.0.0.1:8768/#iterator-early-stop)
- [5 用 next 和 stop 驱动迭代](http://127.0.0.1:8768/#iter-pull)
- [6 收集迭代器与复用状态](http://127.0.0.1:8768/#iterator-collect)
- [7 按上限分批遍历切片](http://127.0.0.1:8768/#slice-chunk)

## 8 并发

### 1 goroutine 与通道

- [1 用 channel 等到 goroutine 的结果](http://127.0.0.1:8768/#channels)
- [2 go 调用的实参求值](http://127.0.0.1:8768/#go-arguments)
- [3 通道的长度和容量](http://127.0.0.1:8768/#channel-buffer)
- [4 单向通道参数](http://127.0.0.1:8768/#channel-directions)
- [5 读完缓冲中的值再结束接收](http://127.0.0.1:8768/#channel-close)
- [6 关闭通知多个接收者](http://127.0.0.1:8768/#close-broadcast)
- [7 range 接收直到通道关闭](http://127.0.0.1:8768/#range-channel)
- [8 向关闭的通道发送](http://127.0.0.1:8768/#send-closed)
- [9 关闭 nil 通道](http://127.0.0.1:8768/#close-nil)

### 2 select 与同步

- [1 default 实现非阻塞选择](http://127.0.0.1:8768/#select-default)
- [2 nil 通道分支不可就绪](http://127.0.0.1:8768/#select-nil)
- [3 进入 select 时的操作数求值](http://127.0.0.1:8768/#select-evaluation)
- [4 select 先接收再求值左侧](http://127.0.0.1:8768/#select-receive-assignment)
- [5 多路就绪时只选一路](http://127.0.0.1:8768/#select-ready)
- [6 用 WaitGroup 等待 goroutine](http://127.0.0.1:8768/#waitgroup-go)
- [7 WaitGroup 的 Add 和 Done 计数](http://127.0.0.1:8768/#waitgroup-counter)
- [8 用 Mutex 保护共享更新](http://127.0.0.1:8768/#mutex-protection)
- [9 尝试取得 Mutex](http://127.0.0.1:8768/#mutex-try-lock)
- [10 并发映射中读取或存入值](http://127.0.0.1:8768/#sync-map-load-or-store)
- [11 条件等待会释放并重新取得锁](http://127.0.0.1:8768/#cond-wait)
- [12 读锁与写锁的非阻塞尝试](http://127.0.0.1:8768/#rwmutex-try)
- [13 sync.Once 只执行一次](http://127.0.0.1:8768/#sync-once)
- [14 OnceFunc 重新触发首次 panic](http://127.0.0.1:8768/#once-func-panic)
- [15 缓存一次计算结果](http://127.0.0.1:8768/#once-value)
- [16 原子读改写](http://127.0.0.1:8768/#atomic-add)
- [17 原子比较交换和直接交换](http://127.0.0.1:8768/#atomic-cas)
- [18 atomic.Value 的具体类型](http://127.0.0.1:8768/#atomic-value-type)
- [19 原子指针的零值与存取](http://127.0.0.1:8768/#atomic-pointer)
- [20 通过通道同步读取](http://127.0.0.1:8768/#happens-before-channel)

### 3 取消与退出

- [1 用 context 和 select 让任务退出](http://127.0.0.1:8768/#cancel)
- [2 保留首次取消的原因](http://127.0.0.1:8768/#context-cancel-cause)
- [3 派生时保留值并解除取消传播](http://127.0.0.1:8768/#context-without-cancel)
- [4 上下文按最近的键取值](http://127.0.0.1:8768/#context-value-scope)
- [5 取消时运行回调](http://127.0.0.1:8768/#context-after-func)
- [6 过期截止时间](http://127.0.0.1:8768/#context-deadline)
- [7 重置已到期的计时器](http://127.0.0.1:8768/#timer-reset)
- [8 发送时同时等待取消](http://127.0.0.1:8768/#cancelable-send)
- [9 让一个 goroutine 独占可变汇总](http://127.0.0.1:8768/#ownership)

## 9 输入输出与测试

### 1 格式化与文本读写

- [1 Printf 格式动词](http://127.0.0.1:8768/#format-verbs)
- [2 自定义值的字符串格式](http://127.0.0.1:8768/#format-stringer)
- [3 用 %q 显示字符串边界](http://127.0.0.1:8768/#quoted-text)
- [4 Print 与 Println 插入空格的规则](http://127.0.0.1:8768/#print-spacing)
- [5 Sprintf 返回字符串](http://127.0.0.1:8768/#format-string)
- [6 在十进制文本和整数之间转换](http://127.0.0.1:8768/#parse-int)
- [7 整数解析的位宽限制](http://127.0.0.1:8768/#parse-int-width)
- [8 按固定拼法解析布尔值](http://127.0.0.1:8768/#parse-bool)
- [9 十六进制解码的部分结果](http://127.0.0.1:8768/#hex-decode-result)
- [10 Base64 的填充约定](http://127.0.0.1:8768/#base64-padding)
- [11 从标准输入读取并检查整数](http://127.0.0.1:8768/#scan)
- [12 Fscanln 的换行边界](http://127.0.0.1:8768/#scan-line-boundary)
- [13 格式扫描中的 %c 与 %s](http://127.0.0.1:8768/#scan-format-whitespace)
- [14 区分逐行扫描结束和读取错误](http://127.0.0.1:8768/#scanner)
- [15 Scanner 逐行保留的字节](http://127.0.0.1:8768/#scanner-line-bytes)
- [16 Reader 的读取字节数](http://127.0.0.1:8768/#io-reader)
- [17 读取器的剩余长度与原始长度](http://127.0.0.1:8768/#strings-reader-size)
- [18 检查 io.EOF](http://127.0.0.1:8768/#io-eof)
- [19 顺序拼接多个输入流](http://127.0.0.1:8768/#multi-reader)
- [20 用 io.ReadFull 填满缓冲区](http://127.0.0.1:8768/#read-full)
- [21 限制读取字节数](http://127.0.0.1:8768/#read-limit)
- [22 按偏移读不移动顺序位置](http://127.0.0.1:8768/#read-at)
- [23 在局部读取区间中定位](http://127.0.0.1:8768/#section-reader-seek)
- [24 ReadString 保留分隔符与末行](http://127.0.0.1:8768/#read-string-delimiter)
- [25 预览字节不前进读位置](http://127.0.0.1:8768/#peek-byte)
- [26 丢弃字节后的读取位置](http://127.0.0.1:8768/#discard-bytes)
- [27 退回刚读过的一个字节](http://127.0.0.1:8768/#unread-byte)
- [28 按首个分隔符切分字符串](http://127.0.0.1:8768/#strings-cut)
- [29 删除完整后缀与按字符裁剪](http://127.0.0.1:8768/#strings-cut-suffix)
- [30 字符串替换的匹配顺序](http://127.0.0.1:8768/#strings-replace-order)
- [31 用 Map 替换或删除码点](http://127.0.0.1:8768/#strings-map)
- [32 按空白或字面分隔符切分](http://127.0.0.1:8768/#strings-fields)
- [33 按行迭代并保留换行](http://127.0.0.1:8768/#strings-lines)
- [34 查找子串或完整字段](http://127.0.0.1:8768/#contains-text-field)
- [35 Join 和 Split 的空项边界](http://127.0.0.1:8768/#join-split-empty)
- [36 先处理首尾空白再解析整数](http://127.0.0.1:8768/#parse-trim-space)
- [37 用正则表达式匹配字符串](http://127.0.0.1:8768/#regexp-match)
- [38 空捕获和未参与匹配的捕获组](http://127.0.0.1:8768/#regexp-empty-group)
- [39 正则替换中的捕获组引用](http://127.0.0.1:8768/#regexp-replacement-group)
- [40 Writer 与内存缓冲区](http://127.0.0.1:8768/#io-writer)
- [41 复制指定数量的字节](http://127.0.0.1:8768/#io-copy-n)
- [42 缓冲区字节视图会共享存储](http://127.0.0.1:8768/#buffer-view)
- [43 重置字符串构建器](http://127.0.0.1:8768/#string-builder)
- [44 读取时同步复制字节](http://127.0.0.1:8768/#tee-reader)
- [45 多路写入遇到错误时停止](http://127.0.0.1:8768/#writer-fan-out)
- [46 缓冲写入与 Flush](http://127.0.0.1:8768/#buffer-flush)
- [47 从 CSV 读取带引号的字段](http://127.0.0.1:8768/#csv)
- [48 按分隔符引用 CSV 字段](http://127.0.0.1:8768/#csv-write-quote)
- [49 字段数不符时的 CSV 记录](http://127.0.0.1:8768/#csv-record-width)
- [50 阶段练习 · 读取整数并累计乘积](http://127.0.0.1:8768/#input-fold)

### 2 JSON 与 HTTP

- [1 将 JSON 字段读入结构体](http://127.0.0.1:8768/#json)
- [2 限制输入为一个完整 JSON 值](http://127.0.0.1:8768/#json-strict)
- [3 把 JSON 数字解码到 any](http://127.0.0.1:8768/#json-number)
- [4 JSON 字段用字符串表示数字](http://127.0.0.1:8768/#json-string-tag)
- [5 重复 JSON 名字遇到映射字段](http://127.0.0.1:8768/#json-map-merge)
- [6 让空切片编码成 JSON 数组](http://127.0.0.1:8768/#json-output)
- [7 Go 字面量与 JSON 的字符串转义](http://127.0.0.1:8768/#json-string-escape)
- [8 字节切片的 JSON 特殊编码](http://127.0.0.1:8768/#json-byte-encoding)
- [9 JSON 字段标签 omitempty](http://127.0.0.1:8768/#json-omit-empty)
- [10 观察 HTTP 状态、响应头和响应体](http://127.0.0.1:8768/#http)
- [11 从路由取路径变量和查询参数](http://127.0.0.1:8768/#http-route)
- [12 HTTP 请求头的追加与替换](http://127.0.0.1:8768/#http-header-values)
- [13 读取表单正文和查询参数](http://127.0.0.1:8768/#http-form-values)
- [14 区分查询空值和缺键](http://127.0.0.1:8768/#url-query-presence)
- [15 查询值与路径段的 URL 转义](http://127.0.0.1:8768/#url-escape)
- [16 用基准 URL 解析相对路径](http://127.0.0.1:8768/#url-relative-path)
- [17 取路径的最后一段](http://127.0.0.1:8768/#path-base)
- [18 比较不同偏移表示的同一时刻](http://127.0.0.1:8768/#time-equal-offset)
- [19 把整数换算为时间间隔](http://127.0.0.1:8768/#time-duration-units)
- [20 阶段练习 · 解码 JSON 并返回 HTTP 响应](http://127.0.0.1:8768/#endpoint)

### 3 测试

- [1 用 go test 验证函数的可观察结果](http://127.0.0.1:8768/#testing)
- [2 测试函数的签名](http://127.0.0.1:8768/#test-names)
