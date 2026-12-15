# C++ 按值传参为什么能接收右值

先记住一个区别：**按值形参要创建一个对象；引用形参要绑定一个对象。**
创建对象时，可以复制，也可以移动，取决于用什么表达式初始化它。

本文围绕 [04_02 中的 Samples](../a-tour-of-cpp-3rd-edition/examples/04_error_handling/04_02_range_exceptions_and_stack_unwinding.cpp) 讲解：

```cpp
// Samples 类内的构造函数；成员 values_ 为 std::vector<double>。
explicit Samples(std::vector<double> values)
    : values_{std::move(values)}
{
}
```

这篇文档先按调用过程展开，不需要先掌握完整的移动构造规则。
示例默认按 C++23 验证，核心写法从 C++11 起可用。

## 1. 先分清三个名字

```cpp
// 函数体内片段：Samples 按原例定义，需 <vector>、<utility>。
std::vector<double> data{4, 9, 16};
Samples samples{std::move(data)};
```

| 名字 | 在哪里 | 是什么 |
|---|---|---|
| `data` | 调用方 | 已存在的 vector 对象 |
| `values` | 构造函数参数列表 | 新建的 vector 形参对象 |
| `values_` | Samples 类中 | vector 成员对象 |

它们是不同对象。移动转移的是 vector 管理的元素存储，不是把几个对象合成一个。
成员名后的下划线只是命名习惯，没有语言上的移动含义。

## 2. 为什么 values 不是 &&，也能接收 std::move(data)

把构造函数简写成声明，可以看到这个参数按值接收：

```cpp
// Samples 类内声明片段，需 <vector>；最低标准 C++11。
explicit Samples(std::vector<double> values);
```

它的要求是“建立一个 std::vector<double> 对象”，不是“实参必须是左值”。
vector 同时提供复制构造和移动构造，编译器按初始化表达式选择。

这个步骤可以概念性地写成：

```cpp
// 说明形参初始化过程，data 已存在；不要在原调用前额外执行这一行。
// 函数体内片段，需 <vector>、<utility>。
std::vector<double> values = std::move(data);
```

`std::move(data)` 是右值表达式，因此这里可以调用 vector 的移动构造函数。
普通对象变量也可以通过移动构造创建，不要求变量声明为 vector&&。

## 3. 为什么成员初始化时又要写一次 std::move(values)

形参创建完成后，`values` 是一个有名字的 vector 对象。
**使用变量名 values 时，这个表达式是左值。**

| 成员初始化写法 | 选择的操作 |
|---|---|
| `values_{values}` | 从形参复制构造成员 |
| `values_{std::move(values)}` | 从形参移动构造成员 |

因此当前构造函数的过程是：

```text
实参 std::move(data)
    ↓ 移动构造
形参 values
    ↓ std::move(values)，再移动构造
成员 values_
```

两次移动都发生在 vector 对象之间，调用的是 vector 的移动构造函数。
这并不要求你手写一个 Samples(Samples&&)。

std::move 本身只是转换表达式的值类别。
实际接管存储的是之后被选择的移动构造函数。
此处使用默认分配器 vector 的普通移动构造，不逐个复制这些 double 元素。

## 4. 三种调用，分别发生什么

### 4.1 传普通变量：复制形参，再移动成员

```cpp
// 函数体内片段：Samples 按原例定义，需 <vector>。
std::vector<double> data{4, 9, 16};
Samples samples{data};
```

```text
data → values：复制
values → values_：移动
```

data 保留自己的元素存储。
形参先得到一份独立存储，随后这份存储交给成员。
因此成员里的 std::move 不会自动把调用方 data 的存储拿走。

### 4.2 传 std::move(data)：移动形参，再移动成员

```cpp
// 函数体内片段：Samples 按原例定义，需 <vector>、<utility>。
std::vector<double> data{4, 9, 16};
Samples samples{std::move(data)};
```

```text
data → values：移动
values → values_：移动
```

调用方明确允许从 data 移动。
它仍是有效对象，可以销毁或重新赋值，但不应依赖原来的内容。
“移动后通常为空”是常见实现结果，不在本例中当作一般标准保证。

### 4.3 原例的初值列表：直接构造形参，再移动成员

原文件的 main 写的是：

```cpp
// 函数体内片段：Samples 按原例定义。
Samples samples{{4, 9, 16}};
```

```text
{4, 9, 16} → values：用初值列表构造 vector
values → values_：移动
```

这里没有先创建一个命名的 data，再把整个 vector 复制到形参。
内层初值列表直接用于构造形参 values。
列表里的 double 初值需要写入新 vector 的元素存储，但没有整个 vector 的拷贝构造。

### 汇总

| 调用 | 形参怎样创建 | 成员怎样创建 |
|---|---|---|
| `Samples{data}` | 复制构造 | 移动构造 |
| `Samples{std::move(data)}` | 移动构造 | 移动构造 |
| `Samples{{4, 9, 16}}` | 初值列表构造 | 移动构造 |

这些是此构造函数的语义步骤，不是在估算运行耗时。
常规 vector 移动主要接管存储，不能把“两次移动”理解为复制两次数组元素。

## 5. 一个完整可运行的对照

下面保留原构造函数，补充 data、size 两个只读观察接口。
只打印存储是否相同，不打印可能变化的具体地址。

```cpp
// 完整程序；最低标准 C++11。
#include <cstddef>
#include <iostream>
#include <utility>
#include <vector>

class Samples {
public:
    explicit Samples(std::vector<double> values)
        : values_{std::move(values)}
    {
    }
    const double* data() const noexcept { return values_.data(); }
    std::size_t size() const noexcept { return values_.size(); }

private:
    std::vector<double> values_;
};

int main()
{
    std::cout << std::boolalpha;

    std::vector<double> source{4, 9, 16};
    Samples copied{source};
    std::cout << "source size = " << source.size() << '\n';
    std::cout << "copy storage different = " << (copied.data() != source.data()) << '\n';

    std::vector<double> movable{4, 9, 16};
    const double* original_storage{movable.data()};
    Samples moved{std::move(movable)};
    std::cout << "move storage reused = " << (moved.data() == original_storage) << '\n';

    Samples direct{{4, 9, 16}};
    std::cout << "list size = " << direct.size() << '\n';
}
```

输出：

```text
source size = 3
copy storage different = true
move storage reused = true
list size = 3
```

复制路径保留调用方容器，并得到独立存储。
移动路径让成员接管原存储；原存储指针在这里指向 moved 管理的元素。
这个指针也只在元素仍存在时有效，不能在 moved 销毁后继续访问。

## 6. 按值形参与引用形参有什么区别

以下对比针对已有的 std::vector<double> 实参：

| 形参声明 | 主要含义 |
|---|---|
| `std::vector<double> values` | 创建形参对象；可从左值复制，也可从右值移动 |
| `std::vector<double>& values` | 借用可修改的左值对象，不接受这种右值 |
| `const std::vector<double>& values` | 只读借用，可以绑定左值或右值 |
| `std::vector<double>&& values` | 绑定右值，不新建 vector 形参对象 |

`&&` 是引用类型的组成部分，不是“只有这样才允许移动”的开关。
右值引用形参也有名字，使用它的名字时仍是左值表达式。
因此，如果把接口改为 vector&&，初始化成员时通常仍需要 std::move(values)。

std::move 不能去掉 const。对 const vector 使用 std::move，通常仍只能复制，不能匹配普通的非 const 右值移动构造。

## 7. 需要另外写 Samples 的移动构造函数吗

要分清“从 vector 创建 Samples”与“从 Samples 创建 Samples”：

| 构造函数形状 | 用途 |
|---|---|
| `Samples(std::vector<double> values)` | 从 vector 创建 Samples，形参按值 |
| `Samples(std::vector<double>&& values)` | 从右值 vector 创建 Samples，形参为引用 |
| `Samples(Samples&& other)` | 移动一个已有的 Samples 对象 |

原例的按值构造函数已经足以处理 `Samples{std::move(data)}`。
当前这个类没有自定义拷贝、移动或析构操作，编译器也能生成 Samples 自身的移动构造函数。
相关自动生成规则还可参看[函数声明完整参考](function-suffixes-reference.md)。

不要在现有按值构造函数旁直接叠加一个 vector&& 构造函数：

```cpp
// 编译错误：右值调用同时匹配按值与右值引用两个重载，产生歧义。
// 完整错误示例；最低标准 C++11。
#include <utility>
#include <vector>

class Samples {
public:
    explicit Samples(std::vector<double>);
    explicit Samples(std::vector<double>&&);
};

int main()
{
    std::vector<double> data{4, 9, 16};
    Samples samples{std::move(data)};
}
```

若确实要减少一次 vector 对象的中转移动，可以把原接口换成 const vector& 与 vector&& 两个重载。
那是另一种接口设计，不是当前调用必须做的修改，也不意味着性能一定更好。

## 8. 编译、验证与要点

把第 5 节完整程序保存为 `demo.cpp`，在该文件所在目录执行：

```bash
mkdir -p .agents/value-parameters-and-move/build
clang++ -std=c++23 -Wall -Wextra -Wpedantic -Wshadow -Werror \
  demo.cpp -o .agents/value-parameters-and-move/build/demo
./.agents/value-parameters-and-move/build/demo
```

- 按值形参创建对象，引用形参绑定对象。
- 按值形参可从右值移动构造，不要求形参声明为 &&。
- 命名形参 values 是左值表达式，移动到成员时再次使用 std::move。
- std::move 只做表达式转换；复制、移动或引用绑定由具体接口决定。
- 原例的初值列表直接构造形参；传命名变量与传初值列表不是同一条构造路径。

验证日期：2026-12-08。完整程序与补齐上下文的片段按 C++11、C++23 验证。
检查普通变量复制、右值移动、列表构造、存储接管和重载歧义；不依赖移动后的容器为空。
原书示例仍保留 import std 入口；本文的独立程序使用标准头文件说明相同的语言规则。

## 参考资料

- [std::move](https://en.cppreference.com/w/cpp/utility/move.html)
- [移动构造函数](https://en.cppreference.com/w/cpp/language/move_constructor.html)
- [函数参数](https://en.cppreference.com/w/cpp/language/function.html)
- [vector 构造函数](https://en.cppreference.com/w/cpp/container/vector/vector.html)
