# 语言基础补充示例

用独立程序说明语言规则。默认按 C++23 编译，源码标明最低标准。

| 示例 | 主题 | 最低标准 |
|---|---|---|
| [custom_input_stream.cpp](custom_input_stream.cpp) | 自定义 `operator>>`、链式读取、布尔转换与失败状态 | C++17 |
| [explicit_distance.cpp](explicit_distance.cpp) | 有无 `explicit` 时的对象初始化和函数传参 | C++11 |
| [new_initialization.cpp](new_initialization.cpp) | new 创建单个对象、动态数组及空列表初始化 | C++11 |
| [increment_operators.cpp](increment_operators.cpp) | 前置与后置 operator++ 的返回值和状态变化 | C++11 |
| [root-samples-module](root-samples-module/README.md) | 03_01 的模块接口、实现单元与调用端对照 | C++23 |

## 自定义输入流

`>>` 是运算符。整数操作数通常表示右移；流对象可以重载它，把它用于读取。
`SimpleInputStream` 拥有一段输入字符串，按空白分隔读取词，支持字符串和十进制整数。

| 声明 | 作用 |
|---|---|
| `SimpleInputStream& operator>>(std::string& value)` | 读取一个词，写入调用方的字符串 |
| `SimpleInputStream& operator>>(int& value)` | 读取一个词，要求它整体可转换为可表示的十进制整数 |
| `explicit operator bool() const` | 在 `while`、`if` 等条件中返回是否尚未失败 |

返回 `*this` 的引用，使 `input >> action >> x >> y` 可以连续操作同一个流。
接收参数引用，是为了把读取结果写回调用方的变量。
`operator bool()` 返回 `!failed_`，因此 `while (input >> action)` 检查的是读取后的状态。

### 编译与运行

在仓库根目录执行：

```bash
cd examples/language-basics
mkdir -p .agents/custom-input-stream/build
clang++ -std=c++23 -Wall -Wextra -Wpedantic -Wshadow -Werror \
  custom_input_stream.cpp \
  -o .agents/custom-input-stream/build/demo
./.agents/custom-input-stream/build/demo
```

实际输出：

```text
action = up
action = right
action = stop
after loop: failed = true
command = move, x = 3, y = 4
invalid input: failed = true, value = 42
```

### 状态与边界

读取最后一个词成功后，流仍为真。下一次读取没有新词时，才设置失败状态。
整数读取使用 `std::from_chars`，接受可表示的十进制整数和负号；前导 `+`、部分数字词或越界值会失败。
失败后保留目标变量原值，后续读取保持失败，不再消费输入。

这个教学类只有一个失败标志，并按整个词解析整数。
标准输入流还有 `eofbit`、`failbit`、`badbit`、locale 和恢复状态等规则；例如标准整数读取可能只消费一个词的数字前缀。
本示例的契约用于说明运算符返回值和条件转换，不代替标准流的完整行为。

验证：C++17、C++23 严格警告编译运行，另检查空输入、纯空白、读取末尾、整数边界、部分数字和失败后的读取。

## explicit 与距离类型

`explicit_distance.cpp` 保留两个相同结构的类，只有 `Distance` 的构造函数加上 `explicit`。
它阻止通过该构造函数进行隐式转换，直接构造 `Distance{10}`、`Distance(10)` 仍可使用。
`constexpr` 则允许满足条件的构造在编译期完成，与隐式转换限制分别起作用。

在仓库根目录执行：

```bash
cd examples/language-basics
mkdir -p .agents/explicit-distance/build
clang++ -std=c++23 -Wall -Wextra -Wpedantic -Wshadow -Werror \
  explicit_distance.cpp -o .agents/explicit-distance/build/demo
./.agents/explicit-distance/build/demo
```

实际输出：

```text
implicit objects = 10 20
explicit objects = 10 20
implicit argument = 30 m
explicit argument = 30 m
```

| 调用形式 | 无 explicit | 有 explicit |
|---|---|---|
| `Type value(10)` | 可以 | 可以 |
| `Type value{10}` | 可以 | 可以 |
| `Type value = 10` | 可以 | 编译错误 |
| `Type value = {10}` | 可以 | 编译错误 |
| `consume(10)`，参数类型为 `Type` | 可以 | 编译错误 |
| `consume(Type{10})` | 可以 | 可以 |

源码末尾的三种错误写法保持注释状态，已分别补齐上下文验证编译器拒绝。
有效示例按 C++11、C++23 严格警告编译运行。

## new 初始化单个对象与数组

`new_initialization.cpp` 使用 `double` 展示单个对象和数组的区别，并在每次演示后释放资源。

| 写法 | 创建内容 | 初值 | 释放方式 |
|---|---|---|---|
| `new double{3.5}` | 一个 double 对象 | `3.5` | `delete` |
| `new double{}` | 一个 double 对象 | `0.0` | `delete` |
| `new double[n]{}` | n 个 double 组成的数组 | 各元素为 `0.0` | `delete[]` |
| `new double[4]{1.5, 2.5}` | 四元素数组 | `1.5, 2.5, 0.0, 0.0` | `delete[]` |

在仓库根目录执行：

```bash
cd examples/language-basics
mkdir -p .agents/new-initialization/build
clang++ -std=c++23 -Wall -Wextra -Wpedantic -Wshadow -Werror \
  new_initialization.cpp -o .agents/new-initialization/build/demo
./.agents/new-initialization/build/demo
```

实际输出：

```text
one = 3.5
zero = 0
array = 0 0 0
partial = 1.5 2.5 0 0
```

数组形式返回指向第一个元素的 `double*`，通过下标访问元素。
`new[]` 与 `delete[]` 配套，单个对象的 `new` 与 `delete` 配套；混用会导致未定义行为。
释放后不能继续通过原指针访问对象。

`new double` 和 `new double[n]` 没有给 double 提供确定初值，必须先赋值再读取。
本示例不读取这种未初始化对象。
数组长度应先检查有效范围；把负整数转换为 unsigned 会得到很大的无符号数，不构成有效性检查。
这里用已知为正的长度，保留对应原例中的转换写法。

实际管理资源时，可以使用 `std::unique_ptr` 或 `std::vector<double>` 负责释放。
本示例为说明 new 的语法，显式展示匹配的释放方式。
有效示例已按 C++11、C++23 严格警告编译运行。

## 前置与后置自增

`increment_operators.cpp` 定义一个只保存整数的 `Counter`。
示例使用小整数，要求自增结果仍可由 int 表示。

| 表达式 | 对应的成员函数调用 | 常规返回方式 |
|---|---|---|
| `++counter` | `counter.operator++()` | 自增后的原对象引用 |
| `counter++` | `counter.operator++(0)` | 自增前的对象副本 |

后置重载中的 `int` 是区分两种形式的占位参数，不是步长。
正常的后置表达式传入 0，函数无需使用它。
语言允许其他返回类型；这里采用与内置整数和常见迭代器一致的接口约定。

在仓库根目录执行：

```bash
cd examples/language-basics
mkdir -p .agents/increment-operators/build
clang++ -std=c++23 -Wall -Wextra -Wpedantic -Wshadow -Werror \
  increment_operators.cpp -o .agents/increment-operators/build/demo
./.agents/increment-operators/build/demo
```

实际输出：

```text
prefix = 6, counter = 6
postfix = 6, counter = 7
prefix now = 7
```

前置结果是引用，后续修改仍能通过它观察到。
后置结果是副本，保存旧值；实现中不能返回局部 old 的引用，否则会悬空。
不需要旧值时，可以优先使用前置形式；实际开销还取决于类型和编译器优化。
有效示例已按 C++11、C++23 严格警告编译运行，并验证两种返回类型及对象身份。
