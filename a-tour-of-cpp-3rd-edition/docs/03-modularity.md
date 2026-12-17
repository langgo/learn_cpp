# 第 3 章 模块化（Modularity）

> 原书题辞：“管好自己的事。”——传统格言。

| 资料 | 范围 |
|---|---|
| 原书 | A Tour of C++，第三版，2022 出版、2023 版权 |
| 原章 | 第 3 章；书内第 29—42 页 |
| PDF | 第 42—55 页 |
| 背景 | C++20，加原书提及的部分后续标准内容 |
| 验证 | LLVM 20 标准库模块；C++23；不含模块导入的版本另标最低标准 |

运行补充保留原书的 `import std;`，使用 C++23 标准库模块。
后续标准的补充内容和对原例的修正，均在对应小节说明。
以下命令从 `a-tour-of-cpp-3rd-edition` 项目根目录运行。

```bash
cmake -B build
cmake --build build --target 03_01_class_interfaces_and_out_of_class_definitions
ctest --test-dir build --output-on-failure -R "^03_01_class_interfaces_and_out_of_class_definitions$"
```

## 3.1 引言（Introduction）

来源：书内第 29—30 页；PDF 第 42—43 页。

原书的接口是动态数组 `Vector`，而不是固定长度的 `RootSamples`：

```cpp
class Vector {
public:
    Vector(int s);
    double& operator[](int i);
    int size();
private:
    double* elem;
    int sz;
};

Vector::Vector(int s) : elem{new double[s]}, sz{s} {}
double& Vector::operator[](int i) { return elem[i]; }
int Vector::size() { return sz; }
```

这版没有析构函数删除数组，所以只检查能否编译，不创建会漏掉数组的对象。
原书还以 `double sqrt(double);` 对照同签名的函数定义，
算法体省略，因为实现已由标准库提供。

下面是补充示例：用固定数组 `RootSamples` 展示类外定义与平方根调用。
它只保存固定三个元素；原书怎样管理不同长度的数组、谁负责删除，仍看上面的 `Vector`。

程序包含函数、类、继承关系和模板。
不同人可以分别写这些部分，但要先约定怎样调用、传什么参数、得到什么结果。
这些约定组成接口，完成工作的函数体和数据则是实现；区分两者后再分源文件。

| 形式 | 含义 |
|---|---|
| 声明（declaration） | 告诉编译器名字指什么、函数接收和返回什么 |
| 定义（definition） | 写出函数怎样工作；类定义列出成员，编译器据此确定对象大小 |
| 类外成员定义 | 用 `类名::成员名` 指明这段函数体属于哪个类 |
| 标准库函数 | 接口由标准头文件声明，实现由库提供 |

函数体可以放在另一个文件里，调用者先看到声明就能检查调用。
私有成员仍列在具体类的定义中，编译器知道成员类型和对象大小，只是外部不能直接访问。
如果连内部数据结构也要与调用者分开，需要第 5 章的其他设计。

原例的 `Vector` 先声明构造函数、下标操作和大小查询接口，
再定义这些函数的函数体。

下例使用固定数量的平方根数据展示同一关系。
`std::sqrt` 和自己写的函数一样，调用前也要让编译器看到声明。

示例最低标准：C++11。

源码：[03_01_class_interfaces_and_out_of_class_definitions.cpp](../examples/03_modularity/03_01_class_interfaces_and_out_of_class_definitions.cpp)。

```cpp
/*
文件：examples/03_modularity/03_01_class_interfaces_and_out_of_class_definitions.cpp
示例：类内接口声明与类外成员定义
作用：先声明 RootSamples 的成员函数，再在类外实现它们，计算 4、9、16 的平方根之和。
知识点：
  - 类定义列出成员及其类型，成员函数体可以在类外用类名限定。
  - const 下标函数只让调用者读元素，返回的引用仍指向对象内部。
  - array 直接存放三个元素，at 会拒绝越界下标。
背景与标准：
  对应《A Tour of C++》第三版 §3.1；书内第 29 页。
  教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11。
*/

#include <cassert>

import std;

// 类定义列出有哪些成员，函数声明说明怎样调用，函数体在类外给出具体实现。
class RootSamples {
public:
    explicit RootSamples(std::array<double, 3> samples);

    // 返回原元素的只读引用，调用者使用期间对象必须仍然存活；index 超出三项数组就抛出 out_of_range。
    const double& operator[](std::size_t index) const;

    std::size_t size() const noexcept;

private:
    std::array<double, 3> samples_;
};

// 类名限定把这个定义关联到 RootSamples，冒号后的列表直接给私有成员赋初值。
RootSamples::RootSamples(std::array<double, 3> samples) : samples_{samples} {}

const double& RootSamples::operator[](std::size_t index) const {
    return samples_.at(index);
}

std::size_t RootSamples::size() const noexcept { return samples_.size(); }

int main() {
    const RootSamples samples{{{4, 9, 16}}};
    double total = 0;
    for (std::size_t i = 0; i < samples.size(); ++i) {
        total += std::sqrt(samples[i]); // <cmath> 提供声明，标准库提供实现。
    }

    assert(std::abs(total - 9.0) < 1e-12);

    std::cout << "samples=" << samples.size() << " root_sum=" << total << '\n';
}
```

实际输出：

```text
samples=3 root_sum=9
```

同一函数可以重复声明。
同一个普通非 `inline` 函数不能在程序中重复定义。真正调用它时需要提供定义；只声明而不使用的函数可以没有定义。

类、模板和 `inline` 函数等可以按特定条件在多个翻译单元中出现定义。
例如，各处定义要符合相同内容和名称查找等要求；这些限制合称单一定义规则（ODR）。

示例把元素放在标准容器成员里，不必另写 `delete`。
这样仍能比较声明和定义，也不会像简化的裸指针版本那样漏掉数组。

## 3.2 分离编译（Separate Compilation）

来源：书内第 30—31 页；PDF 第 43—44 页。

调用者只读接口声明，另一个源文件实现函数，各自编译后再由链接器拼成程序。
这叫分离编译（separate compilation），不要求把所有函数体塞进一个文件。

| 方式 | 如何取得接口 | 编译关系 |
|---|---|---|
| 头文件 | `#include` 文本包含 | 每个使用者处理包含的内容 |
| 命名模块，C++20 | `import` 已编译模块 | 使用显式导出的声明 |

先按用途把代码分组，再写清每组需要调用哪些接口。
不需要彼此了解的实现就可以分开修改，减少相互影响。
库通常把一组函数、类型等代码集中起来，其中许多部分可以分别编译。

头文件沿用 C 早期的组织方式，仍广泛使用。
模块提供直接的语言支持，见 §3.2.2。
模块能带来多少好处，要看各文件的依赖和构建方式，不是换成 `import` 就一定更快。

下面的基础示例把声明放在调用之前，把定义放在调用之后。
§3.2.1 进一步展示两个翻译单元分别编译的过程。

示例最低标准：C++11。

源码：[03_02_declarations_definitions_and_linked_calls.cpp](../examples/03_modularity/03_02_declarations_definitions_and_linked_calls.cpp)。

```cpp
/*
文件：examples/03_modularity/03_02_declarations_definitions_and_linked_calls.cpp
示例：重复声明、调用点与唯一函数定义
作用：在函数体出现前声明并调用 accumulated_score，把 18 和 24 相加得到 42。
知识点：
  - 调用前先有函数声明，编译器就能检查参数和返回类型。
  - 同一声明可以重复，普通非 inline 函数在程序中只能有一个定义。
  - 这里的声明、调用和定义都在同一文件；header_units 演示分别编译再链接。
背景与标准：
  对应《A Tour of C++》第三版 §3.2；书内第 30 页。
  教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11。
*/

#include <cassert>

import std;

// 同一声明可以重复出现；同一个普通非 inline 函数不能重复定义。
// 本例会调用 accumulated_score，因此需要定义；只声明而不使用时可以没有定义。
int accumulated_score(int first, int second);
int accumulated_score(int first, int second);

int main() {
    // 前面的声明让编译器检查这次调用，后面的函数体负责真正相加。
    const int score = accumulated_score(18, 24);

    assert(score == 42);

    std::cout << "linked score=" << score << '\n';
}

// 返回两个分数的和，结果不能超出 int 的范围。
// 单文件基础示例展示调用关系；本节的 header_units 示例再展示分离编译。
int accumulated_score(int first, int second) {
  return first + second;
}
```

实际输出：

```text
linked score=42
```

### 3.2.1 头文件（Header Files）

来源：书内第 31—33 页；PDF 第 44—46 页。

原书分别使用 `Vector.h`、`Vector.cpp`、`user.cpp`：

```cpp
// Vector.h 的接口，完整类定义见 §3.1。
// Vector.cpp 必须 #include "Vector.h" 后再定义成员。
// user.cpp：
#include "Vector.h"
#include <cmath>

double sqrt_sum(const Vector& v)
{
    double sum = 0;
    for (int i = 0; i != v.size(); ++i)
        sum += std::sqrt(v[i]);
    return sum;
}
```

**编译边界：**若 `Vector.h` 完全照 §3.1 的非 `const` 接口，
这段代码用 `const Vector&` 调用非 `const` 成员，编译器会拒绝。
修正版需补 `int size() const;` 和 `const double& operator[](int) const;`，
实现也要加对应限定符。

下面的 `Samples` 及 `header_units` 文件是固定数组的补充演示。
它们分别编译再链接，检查只读成员和头文件保护；名称及固定数组仍明确是补充程序的选择。

把函数声明和类定义集中到一个头文件，文件名写清用途。
调用者和实现文件都包含它，编译器就能检查两边使用的签名是否一致。

一个 `.cpp` 经过预处理，连同包含进来的头文件内容，形成编译器一次处理的代码。
这叫翻译单元（translation unit），可以单独编译；大型程序可能有数千个。

下面按原图的组织方式列出文件依赖关系。

| 文件 | 依赖与职责 |
|---|---|
| `samples.hpp` | 声明 `Samples` 类和 `root_sum` |
| `samples.cpp` | 包含 `samples.hpp`，定义成员与求和函数 |
| `user.cpp` | 包含 `samples.hpp`，构造对象并调用接口 |

原例的 `sqrt_sum(const Vector&)` 需要只读成员接口。
原书类中的 `size()` 和下标接口却没有 `const` 限定。
这里补上 `const` 版本的成员函数，并让容器成员在销毁时自动清理存储。

示例最低标准：C++11。

源码：[03_02_01_header_interface_and_const_access.cpp](../examples/03_modularity/03_02_01_header_interface_and_const_access.cpp)。

```cpp
/*
文件：examples/03_modularity/03_02_01_header_interface_and_const_access.cpp
示例：头文件式类接口与 const 下标重载
作用：把可放进头文件的声明和实现放在一起演示，将最后一项改成 25，再通过只读接口求平方根和。
知识点：
  - 调用者靠声明使用函数，实现文件提供函数体，两边的签名必须一致。
  - 可写对象和 const 对象会选择不同的下标函数，返回的引用分别允许写和只允许读。
  - root_sum 用 const 引用读取原 Samples，不复制或修改输入对象。
背景与标准：
  对应《A Tour of C++》第三版 §3.2.1；书内第 31 页。
  教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11。
*/

#include <cassert>

import std;

// 这些成员声明可放进头文件，内部 array 自己保存元素。
class Samples {
public:
    explicit Samples(std::array<double, 3> values);

    // 两个下标函数都检查范围并返回原元素的引用，对象销毁后引用不能再用。
    double& operator[](std::size_t index);

    const double& operator[](std::size_t index) const;

    std::size_t size() const noexcept;

private:
    std::array<double, 3> values_;
};

// 实现文件也包含同一个接口头文件，让编译器检查定义和声明是否一致。
Samples::Samples(std::array<double, 3> values) : values_{values} {}

double& Samples::operator[](std::size_t index) { return values_.at(index); }

const double& Samples::operator[](std::size_t index) const { return values_.at(index); }

std::size_t Samples::size() const noexcept { return values_.size(); }

// const 参数会选只读下标函数，元素仍放在调用者的原 Samples 中。
double root_sum(const Samples& samples) {
    double result = 0;
    for (std::size_t i = 0; i < samples.size(); ++i) result += std::sqrt(samples[i]);
    return result;
}

int main() {
    Samples samples{{{4, 9, 16}}};
    samples[2] = 25; // 可写和只读访问使用不同重载。
    const double result = root_sum(samples);

    assert(std::abs(result - 10.0) < 1e-12);

    std::cout << "header root_sum=" << result << '\n';
}
```

实际输出：

```text
header root_sum=10
```

头文件包含的主要限制如下。

| 限制 | 原因与后果 |
|---|---|
| 重复处理 | 101 个翻译单元包含同一头文件，就处理 101 次 |
| 顺序依赖 | 先包含的声明或宏可能改变后续头文件的含义 |
| 接口不一致 | 手写声明、条件宏或不同定义可能让各编译单元看到不同内容，违反 ODR |
| 传递包含 | 头文件包含的其他头文件，也一起进入调用者的编译单元 |

调用者可能碰巧通过别的头文件拿到一个声明，后来别人删掉该包含，调用者就编译失败。
所以，自己用了哪个标准库接口，就直接包含对应头文件。
头文件也要包含自己需要的声明，不能要求调用者先按特殊顺序准备好。

头文件中的普通函数定义可能导致重复定义。
有意跨翻译单元重复定义时，按规则使用 `inline` 或模板。

保护宏只阻止一个编译单元重复读入同一头文件。
两个源文件各读一次仍是两份定义，是否允许要按单一定义规则判断。

头文件的组织方式已使用数十年，但仍有长期维护成本。
迁移大型旧程序也需要成本，因此头文件会继续与模块共存。


以下三个文件构成真实的分离编译示例。

源码：[samples.hpp](../examples/03_modularity/header_units/samples.hpp)。

```cpp
/*
文件：examples/03_modularity/header_units/samples.hpp
示例：可重复包含的 Samples 公共头文件
作用：给 samples.cpp 和 user.cpp 提供 Samples 的成员声明及 root_sum 声明，函数体在 samples.cpp 中。
知识点：
  - 保护宏阻止同一翻译单元重复读取类定义，不解决不同文件间的重复函数定义。
  - 头文件自己包含 array 和 size_t 所需声明，不要求调用者事先包含其他头文件。
  - 调用者能看到成员类型和函数签名，const 下标只允许读元素。
背景与标准：
  对应《A Tour of C++》第三版 §3.2、§3.2.1；书内第 30—33 页。
  教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
  最低所需标准：C++11；头文件自给自足并防止同一翻译单元重复定义。
*/

// 保护宏只对同一翻译单元生效；其他翻译单元仍各包含自己的一份。
#ifndef TOUR_THIRD_SAMPLES_HPP
#define TOUR_THIRD_SAMPLES_HPP
#include <array>
#include <cstddef>

class Samples {
public:
    explicit Samples(std::array<double, 3> values);

    // 下标函数返回原元素的引用，越界抛出 out_of_range。
    double& operator[](std::size_t index);

    // const 版本只让调用者读元素；返回的引用不拥有元素，用引用时 Samples 必须还在。
    const double& operator[](std::size_t index) const;

    std::size_t size() const noexcept;

private:
    std::array<double, 3> values_;
};

// 读取原 Samples，不改样本，返回各元素的平方根之和。
double root_sum(const Samples& samples);
#endif
```

源码：[samples.cpp](../examples/03_modularity/header_units/samples.cpp)。

```cpp
// 对应《A Tour of C++》第三版 §3.2.1；书内第 31—33 页。
// 教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
// 最低所需标准：C++11；与用户翻译单元共享同一接口声明。
#include "samples.hpp"
#include <cmath>

Samples::Samples(std::array<double, 3> values) : values_{values} {}
double& Samples::operator[](std::size_t index) { return values_.at(index); }
const double& Samples::operator[](std::size_t index) const { return values_.at(index); }
std::size_t Samples::size() const noexcept { return values_.size(); }

double root_sum(const Samples& samples) {
    double result = 0;
    for (std::size_t i = 0; i < samples.size(); ++i) result += std::sqrt(samples[i]);
    return result;
}
```

源码：[user.cpp](../examples/03_modularity/header_units/user.cpp)。

```cpp
/*
文件：examples/03_modularity/header_units/user.cpp
示例：普通头文件接口的分离编译调用端
作用：重复包含 samples.hpp，把最后一个样本改成 25，再调用 samples.cpp 中的函数，得到平方根和 10。
知识点：
  - 本文件读声明，链接时再把另一个源文件中的函数实现接进程序。
  - 重复包含由保护宏处理，调用者不应直接包含 samples.cpp。
  - 这里使用普通 include，没有导入标准头单元。
背景与标准：
  对应《A Tour of C++》第三版 §3.2.1；书内第 31—33 页。
  教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
  最低所需标准：C++11；用户只包含接口，不包含实现源文件。
*/

#include "samples.hpp"
#include "samples.hpp" // 重复包含由 include guard 处理。
#include <cassert>
#include <cmath>
#include <iostream>

int main() {
    Samples samples{{{4, 9, 16}}};

    // 这个下标函数实现在 samples.cpp 中，链接时必须把它一起加进来。
    samples[2] = 25;
    const double result = root_sum(samples);

    assert(std::abs(result - 10.0) < 1e-12);

    std::cout << "separate root_sum=" << result << '\n';
}
```

从第三版项目根目录分别编译，再链接。

```bash
mkdir -p .agents/third-edition/build/group_2
clang++ -std=c++23 -Wall -Wextra -Wpedantic -Wshadow -Werror -UNDEBUG -pthread -c examples/03_modularity/header_units/samples.cpp -o .agents/third-edition/build/group_2/samples-c++23.o
clang++ -std=c++23 -Wall -Wextra -Wpedantic -Wshadow -Werror -UNDEBUG -pthread -c examples/03_modularity/header_units/user.cpp -o .agents/third-edition/build/group_2/user-c++23.o
clang++ -std=c++23 -Wall -Wextra -Wpedantic -Wshadow -Werror -UNDEBUG -pthread .agents/third-edition/build/group_2/samples-c++23.o .agents/third-edition/build/group_2/user-c++23.o -o .agents/third-edition/build/group_2/headers-c++23
.agents/third-edition/build/group_2/headers-c++23
```

实际输出：

```text
separate root_sum=10
```

### 3.2.2 模块（Modules）

来源：书内第 33—35 页；PDF 第 46—48 页。

原书命名模块直接导出 `Vector` 和逐元素相等操作。
下面保留模块名、类名和 `sqrt_sum` 链路；补入析构、只读重载，禁用尚未实现的复制：

```cpp
export module Vector;

export class Vector {
public:
    Vector(int s) : elem{new double[s]{}}, sz{s} {}
    ~Vector() { delete[] elem; }
    Vector(const Vector&) = delete;
    Vector& operator=(const Vector&) = delete;
    double& operator[](int i) { return elem[i]; }
    const double& operator[](int i) const { return elem[i]; }
    int size() const { return sz; }
private:
    double* elem;
    int sz;
};

export bool operator==(const Vector& v1, const Vector& v2)
{
    if (v1.size() != v2.size())
        return false;
    for (int i = 0; i < v1.size(); ++i)
        if (v1[i] != v2[i])
            return false;
    return true;
}
```

```cpp
// 另一翻译单元；原书特意混用 import 与 #include。
import Vector;
#include <cmath>

double sqrt_sum(Vector& v)
{
    double sum = 0;
    for (int i = 0; i != v.size(); ++i)
        sum += std::sqrt(v[i]);
    return sum;
}
```

原书另定义 `vector_printer`，仅导出打印模板。
此版本使用原书的局部 `using namespace std`，打印格式保持逐行形式：

```cpp
export module vector_printer;
import std;
using namespace std;

export template<typename T>
void print(vector<T>& v)
{
    cout << "{\n";
    for (const T& val : v)
        cout << "  " << val << '\n';
    cout << '}';
}
```

原书在 §3.2.2 的初版模板混用了 `cout` 与 `std::cout`；
上面采用 §3.3 已引入 `std` 名字的版本。
下面的 `tour_samples` 是另一个补充模块，它改用了固定数组，也使用不同的类名、打印参数和输出格式。

C++20 可以把一组接口放到有名字的模块中，这叫命名模块（named module）。
export module tour_samples; 声明这个文件提供模块接口。
export 标出供外部使用的声明，调用者用 import 导入后才能直接使用这些名字。

先看可单独编译的接口示例。
它把类和操作放在同一个文件中，便于先比较结果；随后再给出真正的命名模块版本。

示例最低标准：C++11。

源码：[03_02_02_module_interface_values_with_header_baseline.cpp](../examples/03_modularity/03_02_02_module_interface_values_with_header_baseline.cpp)。

```cpp
/*
文件：examples/03_modularity/03_02_02_module_interface_values_with_header_baseline.cpp
示例：模块接口主题的单文件值类型基线
作用：在一个文件中比较三组样本并求平方根和；named_module 子目录另有真正导入和导出模块的版本。
知识点：
  - 此处只把类和运算放在同一个源文件，未定义命名模块。
  - operator== 通过公开下标逐项比较，不直接读取私有数组。
  - 比较函数只读两个原对象，返回一个独立的 bool 结果。
背景与标准：
  对应《A Tour of C++》第三版 §3.2.2；书内第 33 页。
  教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11。
*/

#include <cassert>

import std;

// 这个接口示例可单独运行；named_module 子目录中提供真正使用 export/import 的版本。
class Samples {
public:
    explicit Samples(std::array<double, 3> values) : values_{values} {}

    const double& operator[](std::size_t index) const { return values_.at(index); }

    std::size_t size() const noexcept { return values_.size(); }

private:
    std::array<double, 3> values_;
};

// 只读比较各对应元素，采用 double 的精确相等，不使用容差判定。
bool operator==(const Samples& left, const Samples& right) {
    if (left.size() != right.size()) return false;
    for (std::size_t i = 0; i < left.size(); ++i) {
        if (left[i] != right[i]) return false;
    }

    return true;
}

int main() {
    const Samples samples{{{4, 9, 16}}};
    const Samples same{{{4, 9, 16}}};

    // 每个 Samples 对象都有自己的数组；different 的取值不同，不会影响另外两个对象。
    const Samples different{{{4, 9, 25}}};

    assert(samples == same);
    assert(!(samples == different));

    double result = 0;
    for (std::size_t i = 0; i < samples.size(); ++i) result += std::sqrt(samples[i]);

    assert(std::abs(result - 9.0) < 1e-12);

    std::cout << "interface equal=" << std::boolalpha << (samples == same)
              << " root_sum=" << result << '\n';
}
```

实际输出：

```text
interface equal=true root_sum=9
```

真实模块导出 `Samples`、相等操作和打印模板。
帮助函数只在模块内部使用，外部不能直接用它的名字调用。
打印模板用 `T` 代表元素类型，编译器据此生成对应类型的打印函数。

| 头文件与模块的差异 | 规则或条件 |
|---|---|
| 编译 | 模块接口按构建配置编译，使用者读取编译后的接口 |
| 顺序 | 命名模块不会像文本宏那样由导入顺序改变含义 |
| 依赖 | 模块自己 import 的其他模块，不会因此把那些名字全部再给调用者 |
| 显式再导出 | `export import` 可有意提供依赖的导出接口 |
| 源文件组织 | 接口与定义可以同文件，也可分开组织 |
| 接口生成 | 编译器根据 `export` 生成接口信息 |

导出的声明可以用到其他类型。
编译器要能取得理解这些类型所需的信息，构建也要先准备依赖，但不必把依赖中的所有名字都导出。
模块控制外部能直接使用哪些声明，不负责保密对象的内存布局。

本例把标准头文件放在全局模块片段 `module;` 后。
它们在命名模块声明之前处理。

`import` 与 `#include <cmath>` 可以在用户文件中共存。
这种混用支持逐步迁移已有程序。

原书之后的例子假定使用 `import std;`。
原书同时说明：模块 `std` 不属于 C++20。

后来的 C++23 标准规定了 `std` 和 `std.compat`。
实际使用仍需要编译器、标准库和构建方式共同支持。

本教程保留相同的 `import std;` 入口，附录 A 说明模块与兼容构建。

原书曾测得，模块版 Hello World 的编译速度快约十倍。
该模块包含整个标准库，接口信息量超过 `<iostream>` 的十倍。
这是作者当时测到的结果，不代表所有工具链都快十倍，标准也不保证这个比例。

调用者读取编译后的模块信息，可以少做重复处理头文件的工作。
模块也可以把一组相关接口放在一起，不必为使用它们记住许多头文件名。


下面两个文件真正使用 C++20 命名模块。

源码：[tour_samples.cppm](../examples/03_modularity/named_module/tour_samples.cppm)。

```cpp
/*
文件：examples/03_modularity/named_module/tour_samples.cppm
示例：Samples 命名模块接口与非导出实现细节
作用：把 Samples、相等运算和打印模板导出给 user.cpp，逐项比较的帮助函数留在模块内。
知识点：
  - module; 后先包含传统头文件，随后声明命名模块，二者的声明归属不同。
  - export 让导入者能按名字使用接口，未导出的帮助函数不能这样直接使用。
  - 导入者可用模板定义生成具体类型的打印函数，函数中的 using 不改变导入者的查找范围。
背景与标准：
  对应《A Tour of C++》第三版 §3.2.2；书内第 33—35 页。
  教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
  最低所需标准：C++20；需要编译器的命名模块支持。
*/

// 全局模块片段：这里先按传统方式包含头文件，它们的声明不属于后面定义的 tour_samples 模块。
module;
#include <array>
#include <cstddef>
#include <ostream>
#include <vector>

export module tour_samples;

// export 让导入者能直接使用 Samples。
export class Samples {
public:
    explicit Samples(std::array<double, 3> values) : values_{values} {}

    const double& operator[](std::size_t index) const { return values_.at(index); }

    std::size_t size() const noexcept { return values_.size(); }

private:
    std::array<double, 3> values_;
};

// 这个函数只供模块内部比较元素，未导出，导入者不能直接按名字调用。
bool equal_elements(const Samples& left, const Samples& right) {
    if (left.size() != right.size()) return false;
    for (std::size_t i = 0; i < left.size(); ++i) if (left[i] != right[i]) return false;
    return true;
}

export bool operator==(const Samples& left, const Samples& right) {
    return equal_elements(left, right);
}

// 读取原 values 并写入 output；T 要能用于流的 <<，输出抛异常时交给调用者。
// 导入者要根据这段模板定义生成对应 T 的打印函数。
export template<class T>
void print_values(const std::vector<T>& values, std::ostream& output) {
    using namespace std; // 这个 using 只影响函数内部，不让导入者自动获得 std 名字。

    output << '{';

    bool first = true;
    for (const T& value : values) {
        if (!first) output << ',';
        output << value;
        first = false;
    }

    output << "}\n";
}
```

源码：[user.cpp](../examples/03_modularity/named_module/user.cpp)。

```cpp
/*
文件：examples/03_modularity/named_module/user.cpp
示例：命名模块的导入与导出模板调用
作用：导入 tour_samples，比较两组样本并求平方根和，再让导出的模板打印整数 vector。
知识点：
  - 先构建模块接口信息，调用端才可导入它；程序还要链接模块实现。
  - 调用者直接使用导出的名称，模块内未导出的帮助函数不在这个接口中。
  - import 可以与普通标准头文件共存，模板从 vector<int> 判断元素类型。
背景与标准：
  对应《A Tour of C++》第三版 §3.2.2；书内第 33—35 页。
  教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
  最低所需标准：C++20；import 与普通标准头文件可以共存。
*/

#include <cassert>
#include <cmath>
#include <iostream>
#include <vector>
// 导入后本文件才能使用导出的名称，构建时先编译模块接口。
import tour_samples;

int main() {
    const Samples samples{{{4, 9, 16}}};
    const Samples same{{{4, 9, 16}}};

    assert(samples == same);

    double total = 0;
    for (std::size_t i = 0; i < samples.size(); ++i)
      total += std::sqrt(samples[i]);

    assert(std::abs(total - 9.0) < 1e-12);

    std::cout << "module equal=" << std::boolalpha << (samples == same) << " root_sum=" << total << '\n';

    // 这个临时 vector 一直活到调用结束，打印函数只读它，不负责保存或释放它。
    print_values(std::vector<int>{1, 2, 3}, std::cout);
}
```

以下命令已在 Apple Clang 21 上按 C++23 执行。
`-fcxx-modules` 启用该工具链的命名模块支持。
BMI 是编译后的模块接口信息；它的文件格式和编译参数由工具链决定，C++ 标准没有统一这些细节。

```bash
mkdir -p .agents/third-edition/build/group_2
clang++ -std=c++23 -fcxx-modules -Wall -Wextra -Wpedantic -Wshadow -Werror -UNDEBUG -pthread --precompile examples/03_modularity/named_module/tour_samples.cppm -o .agents/third-edition/build/group_2/tour_samples-c++23.pcm
clang++ -std=c++23 -fcxx-modules -Wall -Wextra -Wpedantic -Wshadow -Werror -pthread -c .agents/third-edition/build/group_2/tour_samples-c++23.pcm -o .agents/third-edition/build/group_2/tour_samples-c++23.o
clang++ -std=c++23 -fcxx-modules -Wall -Wextra -Wpedantic -Wshadow -Werror -UNDEBUG -pthread -fmodule-file=tour_samples=.agents/third-edition/build/group_2/tour_samples-c++23.pcm examples/03_modularity/named_module/user.cpp .agents/third-edition/build/group_2/tour_samples-c++23.o -o .agents/third-edition/build/group_2/module-c++23
.agents/third-edition/build/group_2/module-c++23
```

实际输出：

```text
module equal=true root_sum=9
{1,2,3}
```

模块与其使用者也已按 C++20 编译运行。
另行编译验证了两项限制：使用者不能直接使用未导出的帮助函数，
也不能依赖模块内的 using 指令查找名字。

## 3.3 命名空间（Namespaces）

来源：书内第 35—37 页；PDF 第 48—50 页。

原书用 `My_code` 包住自定义复数和工作入口，
全局入口再调用它。`complex` 的构造、访问和 `sqrt` 算法需另行实现：

```cpp
// 片段：已 import std;；complex 与 sqrt 的实现由实验代码提供。
namespace My_code {
    class complex; // 完整类需支持双标量构造、real()、imag()。
    complex sqrt(complex);
    int main();
}

int My_code::main()
{
    complex z{1, 2};
    auto z2 = sqrt(z);
    std::cout << '{' << z2.real() << ',' << z2.imag() << "}\n";
    return 0; // 原书省略返回；普通命名空间函数没有全局 main 的隐式返回规则。
}

int main() { return My_code::main(); }
```

`my_code(vector<int>& x, vector<int>& y)` 的原片段在局部写
`using std::swap; swap(x,y); other::swap(x,y);`。
`other::swap` 是另一库提供的函数，显式限定让选择清楚。

下面是补充：`measurement::run` 做实部相加，`alternate::swap` 交换整数。
它没有实现原书所述的复数平方根，也不提供该算法的预期输出。

命名空间（namespace）把相关类型和函数的名字放在一起。
不同库可以各有自己的同名函数，调用时用空间名区分。
例如，自己的复数类型和 `std::complex` 可以放在不同命名空间中。

| 写法 | 作用 |
|---|---|
| `measurement::run()` | 通过限定名指定所属命名空间 |
| `using std::swap;` | 在当前作用域引入单个名称 |
| `using namespace std;` | 这里不写 std:: 时，也会到 std 中查找匹配名字 |

全局 `main()` 是程序入口。
命名空间中的工作函数由全局入口调用。
命名空间主要用于库等较大的程序部件。

示例最低标准：C++11。

源码：[03_03_qualified_names_and_local_using.cpp](../examples/03_modularity/03_03_qualified_names_and_local_using.cpp)。

```cpp
/*
文件：examples/03_modularity/03_03_qualified_names_and_local_using.cpp
示例：命名空间限定与局部名称引入
作用：先用 std::swap 交换两个整数，再用 alternate::swap 交换回来，并调用 measurement 中的函数。
知识点：
  - 命名空间把相关名称放在一起，限定名明确选中哪个空间中的函数。
  - using 声明引入指定名字，using 指令扩大当前作用域能查找的名字范围。
  - 局部 using 不会影响整个文件，程序入口 main 必须在全局命名空间。
背景与标准：
  对应《A Tour of C++》第三版 §3.3；书内第 35 页。
  教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11。
*/

#include <cassert>

import std;

namespace measurement {
struct Complex { double real; double imag; };

// 复制传入的复数，只增加副本的实部，调用者的原对象不变。
Complex add_real(Complex value, double amount) { return {value.real + amount, value.imag}; }

int run();
}

int measurement::run() {
    const Complex value = add_real({1, 2}, 2); // 在命名空间内使用本空间的名称，无需重复限定。

    std::cout << "measurement={" << value.real << ',' << value.imag << "}\n";

    return 0;
}

namespace alternate {
void swap(int& left, int& right) { const int old = left; left = right; right = old; }
}

// 程序入口必须位于全局命名空间。
int main() {
    int first = 1;
    int second = 2;
    using std::swap; // using 声明只引入一个名字，作用域限制在本函数。
    swap(first, second);

    // 显式写出 alternate::swap，选中另一个函数，再交换一次，把两数恢复到原顺序。
    alternate::swap(first, second);

    assert(first == 1 && second == 2);

    {
        using namespace std; // using 指令仅在这个局部作用域生效。
        cout << "restored=" << first << ',' << second << '\n';
    }

    return measurement::run();
}
```

实际输出：

```text
restored=1,2
measurement={3,2}
```

using 声明只引入指定的名字，例如 swap。
using namespace 指令让查找范围变大；多个空间都有同名项时，编译器可能不知道该选哪个。
优先写清空间名，或者只在小范围内使用 using。

迁移旧代码或使用整个应用都会用到的基础库时，可以使用指令。
不要在公共头文件中放 `using namespace`。

头文件会把指令带入每个包含者的作用域。
模块内部的指令属于实现细节，不自动影响导入者。

## 3.4 函数实参与返回值（Function Arguments and Return Values）

来源：书内第 37—38 页；PDF 第 50—51 页。

不同部分之间优先通过函数传数据：参数给出要处理的内容，返回值带回结果。
函数签名还要说明是否复制输入、是否允许修改原对象，让调用者一眼看到使用方式。

下面向求和函数传入只读容器引用，返回独立的整数值。
示例中的元素和每一步累加结果都不能超出 int 的范围。

示例最低标准：C++17。

源码：[03_04_const_reference_input_and_value_result.cpp](../examples/03_modularity/03_04_const_reference_input_and_value_result.cpp)。

```cpp
/*
文件：examples/03_modularity/03_04_const_reference_input_and_value_result.cpp
示例：只读引用输入与独立求和结果
作用：让 sum 读取七项 Fibonacci 整数，返回总和 53，输入容器仍有原来的七项。
知识点：
  - const 引用让函数读原容器，不复制容器，也不允许通过这个参数修改元素。
  - 循环每次复制一个 int 到 value，最后返回独立的整数结果。
  - C++17 根据列表中的整数推导 vector 的元素类型。
背景与标准：
  对应《A Tour of C++》第三版 §3.4；书内第 37 页。
  教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++17。
*/

#include <cassert>

import std;

// 只读原容器并返回一个整数和，每一步累加都不能超出 int 的范围。
int sum(const std::vector<int>& values) {
    int result = 0;
    for (const int value : values) result += value;
    return result;
}

int main() {
    // C++17 的类模板实参推导在这里得到 vector<int>，不必显式写元素类型。
    const std::vector fibonacci{1, 2, 3, 5, 8, 13, 21};
    const int result = sum(fibonacci);

    assert(result == 53 && fibonacci.size() == 7);

    std::cout << "sum=" << result << " input_size=" << fibonacci.size() << '\n';
}
```

实际输出：

```text
sum=53 input_size=7
```

选择接口时，先回答三个问题。

| 问题 | 接口要写清什么 |
|---|---|
| 复制还是共享 | 值参数通常得到独立对象，引用直接访问原对象 |
| 共享对象可否修改 | `const` 引用表达只读访问 |
| 是否转移资源 | 移动可能让另一个对象接手管理资源，原对象状态看类型规定，见第 6 章 |

值参数通常复制输入，也可能移动输入，或直接构造在参数位置而省掉一次构造。
移动后原对象会是什么状态，要看类型的规则，不能一律当成空对象。
原书的“留下空对象”只解释了它的资源管理示例。

用可变全局变量传数据时，签名看不出函数读取或改了什么，容易相互影响。
需要多次操作同一状态时，通常把数据和相关成员函数放进同一个类。

### 3.4.1 实参传递（Argument Passing）

来源：书内第 38—39 页；PDF 第 51—52 页。

原书用完整的 Fibonacci 序列，同一对象同时传值与传引用：

```cpp
// 片段：已 import std;，并使用 using namespace std;。
void test(vector<int> v, vector<int>& rv)
{
    v[1] = 99;
    rv[2] = 66;
}

int main()
{
    vector fib = {1, 2, 3, 5, 8, 13, 21};
    test(fib, fib);
    cout << fib[1] << ' ' << fib[2] << '\n';
}
```

```text
2 66
```

序列的类型推导需要 C++17。下面保留同一序列，
补充输出局部副本及默认进制参数的实现。
原书声明 `print(int value, int base = 10)` 后列出 `16`、`60`、默认 `10` 三种调用，
没有指定数字编码的输出格式。

值参数得到容器副本，引用参数访问原容器。
即使两次都传同一个变量，修改值参数只改副本，修改引用参数会改到原容器。

下面还比较省略进制参数时的十进制输出，
以及显式指定十六进制和六十进制时的输出。
每个数位用十进制整数表示，以支持任意示例基数。

示例最低标准：C++11。

源码：[03_04_01_value_reference_and_default_arguments.cpp](../examples/03_modularity/03_04_01_value_reference_and_default_arguments.cpp)。

```cpp
/*
文件：examples/03_modularity/03_04_01_value_reference_and_default_arguments.cpp
示例：值参数、可写引用参数与默认实参
作用：把同一个 vector 分别作为副本和引用传入，比较写入结果，再按 16、60 和默认 10 进制输出 125。
知识点：
  - 值参数复制容器，修改它只影响副本；引用参数修改调用者的原容器。
  - 省略 base 时，调用点补上默认值 10，不会生成另一个重载。
  - 数位算法要求 value 非负且 base 至少为 2；关闭 assert 后这些要求仍成立。
背景与标准：
  对应《A Tour of C++》第三版 §3.4.1；书内第 38 页。
  教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11。
*/

#include <cassert>

import std;

// 改副本的第二项和原容器的第三项；容器没有那一项时 at 抛出 out_of_range。
void change(std::vector<int> copy, std::vector<int>& shared) {
    copy.at(1) = 99; // 这里只改复制来的容器，调用者的第二项不变。
    shared.at(2) = 66; // 这里直接改原容器的第三项，调用者能看到这个变化。

    std::cout << "local=" << copy.at(1) << '\n';
}

// 按 base 指定的进制输出 value 的各个数位，value 要非负、base 至少为 2；默认用十进制。
// assert 只在调试时检查，定义 NDEBUG 后调用者也要满足这些要求。
void print(int value, int base = 10) {
    // 用商和余数求出任意进制下的各个数位；base=60 无需自定义字符表。
    assert(value >= 0 && base >= 2);

    std::cout << value << " base " << base << " digits=";

    std::vector<int> digits;
    do { digits.push_back(value % base); value /= base; } while (value != 0);
    for (auto i = digits.rbegin(); i != digits.rend(); ++i) {
        if (i != digits.rbegin()) std::cout << ':';
        std::cout << *i;
    }

    std::cout << '\n';
}

int main() {
    std::vector<int> values{1, 2, 3, 5, 8, 13, 21};

    // 第一个参数复制整个容器，第二个参数直接访问原容器，两次写入改的是不同对象。
    change(values, values);

    assert(values.at(1) == 2 && values.at(2) == 66);

    std::cout << "caller=" << values.at(1) << ',' << values.at(2) << '\n';

    print(125, 16);
    print(125, 60);
    print(125); // 默认实参在调用点补足，只需一个函数定义。
}
```

实际输出：

```text
local=99
caller=2,66
125 base 16 digits=7:13
125 base 60 digits=2:5
125 base 10 digits=1:2:5
```

复制便宜的小对象通常按值传递。
较大的只读对象通常按 `const` 引用传递。
确实需要修改调用者对象时，使用非 `const` 引用。

原书用“两三个指针大小”作为小对象的经验范围。
实际成本取决于类型、机器和调用方式。
如果参数传递影响性能，应测量后再决定。

默认参数让调用者少写一个实参，也可以少写只负责转发的重载。
编译器根据调用点看到的声明补上默认值，不是在运行时再挑一个值。

也可用一个单参数重载转发到双参数函数。
不同参数类型需要不同实现时，重载更合适。

### 3.4.2 值返回（Value Return）

来源：书内第 39—40 页；PDF 第 52—53 页。

原书的推荐接口是按值返回 `Matrix` 的 `operator+`：

```cpp
// 片段：Matrix 的表示、默认构造及元素访问由矩阵类型提供。
Matrix operator+(const Matrix& x, const Matrix& y)
{
    Matrix res;
    // 对每个合法的 i,j：res[i,j] = x[i,j] + y[i,j]。
    return res;
}
```

原书以 `Matrix m3 = m1 + m2;` 使用结果。
逗号下标只是原文的算法说明；本章片段不声称 C++20 内置矩阵接口。
下面的补充程序把一维整数数据装入 `Matrix`，仍通过 `operator+` 返回值。

旧式对照由 `Matrix* add(const Matrix&, const Matrix&)` 执行 `new Matrix`，
返回指针后要求调用者 `delete m3`。
这样要求调用者记住删除返回对象；裸指针自己不会帮忙释放。

```cpp
// 编译错误（C++23）：返回中的局部 x 按隐式移动规则成为右值，不能绑定 int&。
// C++20 原书背景下可编译，但访问返回的悬垂引用是未定义行为；不执行。
int& bad()
{
    int x;
    return x;
}
```

原书的 C++20 案例通常会得到返回局部引用的警告。
C++23 的隐式移动规则使这个具体 `return x` 按右值处理，
无法绑定返回类型 `int&`，本次 Clang 21 因而拒绝编译。
两个标准已分别验证；不能把该错误归结为编译器总能识别全部悬垂引用。

计算新结果时优先按值返回，让结果对象自己保存数据。
引用只适合直接访问还在的原对象或成员，例如返回容器元素；函数内局部对象不能这样返回。

下面返回一个自己保存数据的新矩阵，再用引用直接修改其中一个元素。
返回值和输入对象相互独立。

示例最低标准：C++11。

源码：[03_04_02_owned_value_returns_and_borrowed_elements.cpp](../examples/03_modularity/03_04_02_owned_value_returns_and_borrowed_elements.cpp)。

```cpp
/*
文件：examples/03_modularity/03_04_02_owned_value_returns_and_borrowed_elements.cpp
示例：拥有数据的返回值与借用元素引用
作用：把两组整数逐项相加得到新 Matrix，再通过元素引用把第二项改为 70，原输入保持不变。
知识点：
  - Matrix 的 vector 成员负责保存和释放数据，复制和移动由成员处理。
  - 函数按值返回新矩阵，编译器可直接构造结果或移动它，不能返回局部对象的引用。
  - 下标引用指向矩阵内部元素；矩阵销毁或相关存储失效后不能继续使用。
背景与标准：
  对应《A Tour of C++》第三版 §3.4.2；书内第 39 页。
  教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11。
*/

#include <cassert>

import std;

// vector 成员负责保存和释放数据，Matrix 的复制和移动交给这个成员处理。
class Matrix {
public:
    // values 参数已经是一个独立容器，移动到成员后由成员负责释放它的存储。
    explicit Matrix(std::vector<int> values) : values_{std::move(values)} {}

    // 返回原元素的引用，越界就抛出异常；对象销毁或元素存储失效后不能再用引用。
    int& operator[](std::size_t index) { return values_.at(index); }

    const int& operator[](std::size_t index) const { return values_.at(index); }

    std::size_t size() const noexcept { return values_.size(); }

private:
    std::vector<int> values_;
};

// 逐项相加并返回新矩阵，不改两个输入；长度不同就抛出 invalid_argument。
// 每项相加的结果不能超出 int 的范围。
Matrix operator+(const Matrix& left, const Matrix& right) {
    if (left.size() != right.size())
        throw std::invalid_argument{"matrix size"};

    std::vector<int> values(left.size());
    for (std::size_t i = 0; i < left.size(); ++i)
        values.at(i) = left[i] + right[i];
    Matrix result{std::move(values)};

    return result; // 编译器可把 result 直接做成返回结果（NRVO），否则可移动它；这里没有返回局部引用。
}

int main() {
    const Matrix left{{1, 2, 3}};
    const Matrix right{{4, 5, 6}};
    Matrix result = left + right;
    int& element = result[1]; // element 直接访问 result 的第二项，使用时 result 必须还在。

    // result 还在且元素存储没有失效，通过 element 写入就会改变 result 的第二项。
    element = 70;

    assert(result[0] == 5 && result[1] == 70 && result[2] == 9);
    assert(left[1] == 2);

    std::cout << "owned result=" << result[0] << ',' << result[1] << ',' << result[2] << '\n';
}
```

实际输出：

```text
owned result=5,70,9
```

局部对象在函数返回时销毁，返回它的地址或引用会指向已经不存在的对象，这叫悬垂。
明显的情况通常会有编译警告，但不能靠警告找出所有悬垂问题。

| 返回大对象的方式 | 生命周期与成本 |
|---|---|
| 返回对象值 | 可消除构造，或通过移动转移内部存储 |
| 返回 `new` 得到的裸指针 | 调用者必须记住释放，异常路径更难处理 |
| 返回成员引用 | 直接使用原元素，不负责释放；要写清原对象何时销毁、引用何时失效 |

`return result;` 可以让编译器把局部 `result` 直接做成调用者的结果，省去一次构造，这叫 NRVO。
标准不保证每次都采用 NRVO；没有采用时，这个类型可以改用移动构造。

直接返回同类型的纯右值，例如 `return Matrix{...};`，C++17 起会直接构造目标结果，不先做临时副本。
不要为了大对象返回值而倒退到手写 `new` 和 `delete`。

无法完成计算时，可抛出异常，见第 4 章。
这避免用含糊的返回值或大量错误码检查掩盖主逻辑。

### 3.4.3 返回类型推导（Return Type Deduction）

来源：书内第 40 页；PDF 第 53 页。

原书最小例为：

```cpp
auto mul(int i, double d) { return i * d; }
```

下面的补充程序保留这类 `double` 推导，并展示引用丢失的独立问题。

C++14 可以从 `return` 表达式推导函数返回类型。
例如，整数和 `double` 相乘，结果类型是 `double`。
这种写法常用于泛型函数和 lambda。

这样也让返回类型跟着函数体中的表达式走。
改表达式可能连返回类型一起改掉；外部需要稳定的接口时，最好把返回类型写清楚。

示例最低标准：C++14。

源码：[03_04_03_deduced_return_types_and_reference_loss.cpp](../examples/03_modularity/03_04_03_deduced_return_types_and_reference_loss.cpp)。

```cpp
/*
文件：examples/03_modularity/03_04_03_deduced_return_types_and_reference_loss.cpp
示例：auto 返回推导与 decltype(auto) 引用保留
作用：在编译时检查三种返回类型，再比较修改整数副本与通过引用修改原整数的结果。
知识点：
  - 普通 auto 返回独立的值，不把表达式的引用类型带到结果中。
  - decltype(auto) 按 decltype 检查表达式；本例的 (value) 是左值，得到 int&。
  - 返回 int& 只是访问原整数，使用这个引用时原整数必须还在。
背景与标准：
  对应《A Tour of C++》第三版 §3.4.3；书内第 40 页。
  教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++14。
*/

#include <cassert>

import std;

auto multiply(int value, double factor) { return value * factor; }

// auto 在这里返回整数副本，不把参数的引用带到返回类型中。
auto copy_value(int &value) { return value; }

// 返回原整数的引用，可以直接修改它；使用引用时原整数必须还在。
// decltype 看的是 (value) 这个左值表达式，所以结果是 int&。
decltype(auto) borrow_value(int &value) { return (value); }

int main() {
  static_assert(std::is_same<decltype(multiply(3, 2.5)), double>::value,
                "deduced double");
  static_assert(
      std::is_same<decltype(copy_value(std::declval<int &>())), int>::value,
      "value");
  static_assert(
      std::is_same<decltype(borrow_value(std::declval<int &>())), int &>::value,
      "reference");

  int value = 4;
  auto copy = copy_value(value);
  copy = 9;
  borrow_value(value) = 12;

  assert(copy == 9 && value == 12);

  std::cout << "multiply=" << multiply(3, 2.5)
            << " copy=" << copy
            << " borrowed=" << value
            << '\n';
}
```

实际输出：

```text
multiply=7.5 copy=9 borrowed=12
```

普通 auto 通常返回独立值，不保留引用和对象自身的 const。
decltype(auto) 按 decltype 规则判断具体表达式，结果可以是引用。
即使保留了引用，也不会让原对象活得更久。

推导返回类型的函数一般需要先看到定义，再调用。
同一函数的多条返回语句必须推导出一致类型。

仅声明 `auto multiply(int, double);`，并不能提供结果类型。
本章已验证“先调用后定义”和“返回类型不一致”都会产生编译错误。

### 3.4.4 后置返回类型（Suffix Return Type）

来源：书内第 40—41 页；PDF 第 53—54 页。

原书将 §1.3 的三个声明改写为后置形式：

```cpp
struct Elem;
auto next_elem() -> Elem*;
auto exit(int) -> void;
auto sqrt(double) -> double;

auto mul(int i, double d) -> double { return i * d; }
```

这些只是声明，不调用没有定义的函数。
下面的补充程序用 `Element`、`next_element`、`show` 及模板说明相同语法。

把返回类型写在参数后的箭头右边，叫后置返回类型（trailing return type）。
这里的 auto 只是说明类型写在后面，不是让函数体自动推导。
C++11 开始支持这种写法。

返回类型放在前面是 Fortran、C、Simula 等语言的历史习惯。
但后置写法能在类型表达式中使用已经声明的形参。
它也适用于 lambda、命名空间查找和 concepts 相关接口。

示例最低标准：C++11。

源码：[03_04_04_explicit_trailing_return_types.cpp](../examples/03_modularity/03_04_04_explicit_trailing_return_types.cpp)。

```cpp
/*
文件：examples/03_modularity/03_04_04_explicit_trailing_return_types.cpp
示例：后置返回类型与依赖实参的模板结果
作用：把返回类型写在参数列表后，声明乘法、泛型加法、元素指针和输出函数，并检查加法结果类型。
知识点：
  - 箭头后已经给出返回类型，前面的 auto 不让函数体另行推导它。
  - 形参名已在箭头前声明，decltype(left + right) 可以用它们判断加法结果类型。
  - next_element 返回已有元素的地址，不创建或释放元素，原元素必须继续存活。
背景与标准：
  对应《A Tour of C++》第三版 §3.4.4；书内第 40 页。
  教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11。
*/

#include <cassert>

import std;

auto multiply(int value, double factor) -> double { return value * factor; }

// left 和 right 已在前面声明，箭头后的 decltype 可以用它们判断加法结果类型。
template<class Left, class Right>
auto add(Left left, Right right) -> decltype(left + right) { return left + right; }

struct Element { int value; };

// 返回原元素的地址，不创建或删除对象；用指针时 element 必须还在。
auto next_element(Element& element) -> Element* { return &element; }

auto show(int value) -> void { std::cout << "element=" << value << '\n'; }

int main() {
    static_assert(std::is_same<decltype(add(2, 0.5)), double>::value, "result type");

    Element element{8};

    assert(next_element(element) == &element);

    std::cout << "multiply=" << multiply(3, 2.5) << " generic=" << add(2, 0.5) << '\n';

    show(next_element(element)->value);
}
```

实际输出：

```text
multiply=7.5 generic=2.5
element=8
```

| 前置写法 | 后置写法 |
|---|---|
| `Element* next_element(Element&);` | `auto next_element(Element&) -> Element*;` |
| `void show(int);` | `auto show(int) -> void;` |
| `double multiply(int, double);` | `auto multiply(int, double) -> double;` |

两种形式都可表达明确的返回类型。
采用后置形式，返回类型不同的函数也便于按函数名纵向对齐。
原书偏好后置形式，但多数示例沿用广泛使用的前置形式。

### 3.4.5 结构化绑定（Structured Binding）

来源：书内第 41—42 页；PDF 第 54—55 页。

原书用公开成员 `Entry` 返回两个值：

```cpp
// 片段：已 import std;，并使用 using namespace std;。
struct Entry { string name; int value; };

Entry read_entry(istream& is)
{
    string s;
    int i;
    if (!(is >> s >> i)) // 原书没有检查；补齐后才读取 i。
        throw runtime_error{"entry input"};
    return {s, i};
}
```

调用者可用 `auto e = read_entry(cin)` 后读取 `e.name`、`e.value`，
或用 `auto [n,v] = read_entry(is)` 直接绑定。
原书两种输出均为 `"{ "`、名字、`" , "`、值、`" }\n"`。

`map` 的原例先用 `for (const auto [key,value] : m)` 输出键值，
再在 `incr(map<string,int>& m)` 中用 `auto& [key,value]` 递增 `value`。
前者有隐藏副本，后者直接修改映射值。

```cpp
// 编译错误：C++23 标准 complex 不提供 tuple 协议；z + 2 另有模板匹配问题。
// 片段：已 import std;，并使用 using namespace std;。
complex<double> z = {1, 2};
auto [re, im] = z + 2;
```

原书意图是得到 `re=3`、`im=2`；下面以 `real/imag` 与 `pair` 补齐同一结果。
这不是对 C++23 标准复数直接分解能力的声明。

函数一次返回一个对象，但对象可以同时保存名称和数值等多个成员。
调用者可以保留整个记录，也可以用一组局部名字分别访问成员，这叫结构化绑定（structured binding）。
C++17 开始支持它。

下面将输入读入 `Entry`，同时检查读取是否失败。
原书读入函数未检查流状态；这里避免使用未初始化字段。

示例最低标准：C++17。

源码：[03_04_05_structured_bindings_and_named_records.cpp](../examples/03_modularity/03_04_05_structured_bindings_and_named_records.cpp)。

```cpp
/*
文件：examples/03_modularity/03_04_05_structured_bindings_and_named_records.cpp
示例：命名记录返回与结构化绑定的复制或借用
作用：读取一条 Entry，比较复制和直接引用成员的绑定，遍历 map，再拆分 pair、tuple 和数组。
知识点：
  - 结构化绑定为成员起名字；用已有左值做 auto 绑定会复制对象，auto& 使用原对象。返回的临时结果也可直接创建绑定所用对象。
  - 通过引用绑定赋值会改到原成员，map 的键仍然不能修改。
  - C++23 complex 不能直接这样拆分，本例先转成 pair；数组的绑定数必须等于元素数。
背景与标准：
  对应《A Tour of C++》第三版 §3.4.5；书内第 41 页。
  教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++17。
*/

#include <cassert>

import std;

struct Entry { std::string name; int value; };

// 读取名称和整数，返回新的 Entry；读失败就抛出异常，不退回已读取的输入。
Entry read_entry(std::istream& input) {
    Entry entry{};
    if (!(input >> entry.name >> entry.value)) throw std::runtime_error{"entry input"};
    return entry;
}

int main() {
    std::istringstream input{"alpha 7"};
    auto [name, value] = read_entry(input); // 为返回对象的字段绑定局部名称。

    assert(name == "alpha" && value == 7);

    std::cout << "entry={" << name << ',' << value << "}\n";

    Entry entry{"beta", 10};
    auto [copy_name, copy_value] = entry; // 省略 & 时，先初始化一个隐藏副本。

    // 这里不复制 entry，两个名字直接指向原记录的成员。
    auto& [shared_name, shared_value] = entry;
    copy_value = 20;
    shared_value = 30;

    assert(entry.value == 30 && copy_value == 20 && shared_name == copy_name);

    std::cout << "copy=" << copy_value << " original=" << entry.value << '\n';

    std::map<std::string, int> counts{{"alpha", 1}, {"beta", 2}};
    for (auto& [key, count] : counts) ++count; // 键保持 const，仅值可修改。

    for (const auto& [key, count] : counts) std::cout << key << '=' << count << '\n';

    const std::complex<double> number{1, 2};
    const auto shifted = number + 2.0;

    // C++23 的 complex 没有标准 tuple 协议；显式转成 pair 后再拆分。
    const auto [real, imag] = std::pair{shifted.real(), shifted.imag()};

    std::cout << "complex={" << real << ',' << imag << "}\n";

    const auto [first, second] = std::tuple{4, 5}; // tuple 协议也适用。
    const int values[]{6, 7};

    // 两个名字只读访问原数组的元素，没有复制数组。
    const auto& [third, fourth] = values; // 数组元素数必须与绑定数一致。

    assert(first + second + third + fourth == 22);
}
```

实际输出：

```text
entry={alpha,7}
copy=20 original=30
alpha=2
beta=3
complex={3,2}
```

| 写法 | 对象关系 |
|---|---|
| `auto [name, value] = entry;` | 先复制 entry，两个名字访问副本成员 |
| `auto& [name, value] = entry;` | 两个名字直接访问原 entry，赋值会改原成员 |
| `const auto& [name, value] = entry;` | 直接读原 entry 的成员，不允许通过这些名字修改 |

绑定名的数量必须与可分解元素数量一致。
结构化绑定可分解数组、符合 tuple 协议的类型，以及符合规则的类成员。
在 `map` 中，键仍是只读的，引用绑定不会解除这个限制。

结构化绑定不是一定复制结构体。
写 auto 还是 auto&，以及右边传来什么对象，都会影响是否复制。

返回的纯右值也可以直接构造在目标位置。
这种语法主要改善表达方式，不承诺额外性能收益。

原书把 `std::complex<double>` 直接拆成实部和虚部。
C++23 的标准复数类型没有该 tuple 协议。

这里先调用 `real()`、`imag()`，再构造 `pair` 进行拆分。
按公开成员拆分也不能绕过 private，直接读取标准库类型藏起来的成员。

原书的 `z + 2` 还可能产生模板实参类型不一致。
这里写 `z + 2.0`，使标量与复数元素类型一致。
这两个问题已分别通过编译验证，不能混为同一个错误。

`Entry` 这样的名字已经说明结果是什么，保留整个对象往往更容易看懂。
不必每次都把记录拆成几个局部变量。

## 3.5 建议（Advice）

来源：书内第 42 页；PDF 第 55 页。

| 原序号 | 建议 | 原书关联 |
|---|---|---|
| 1 | 先分清怎样调用的声明和实际工作的定义。 | §3.1 |
| 2 | 工具链支持时，优先选择模块。 | §3.2.2 |
| 3 | 把相关接口放进头文件，让文件划分反映代码用途。 | §3.2；CG: SF.3 |
| 4 | 实现文件也包含声明其函数的头文件。 | §3.2；CG: SF.5 |
| 5 | 避免在头文件中定义普通非 inline 函数。 | §3.2；CG: SF.2 |
| 6 | 把同一用途的类型和函数放在一个命名空间中。 | §3.3；CG: SF.20 |
| 7 | using 指令用于迁移、基础库或局部作用域。 | §3.3；CG: SF.6、SF.7 |
| 8 | 不要在头文件中放 using 指令。 | §3.3；CG: SF.7 |
| 9 | 小值按值传递，大对象按引用传递。 | §3.4.1；CG: F.16 |
| 10 | 只读输入优先用 const 引用，避免非 const 引用。 | §3.4.1；CG: F.17 |
| 11 | 用返回值带回结果，少用需要函数写入的输出参数。 | §3.4.2；CG: F.20、F.21 |
| 12 | 需要稳定或容易看懂的接口时，把返回类型写清楚，不要都交给 auto 推导。 | §3.4.3；原书标为 §3.4.2 |
| 13 | 不要过度使用结构化绑定；有名称的结果类型往往更清楚。 | §3.4.5 |

下面综合使用命名空间、只读输入和有名称的结果类型。

示例最低标准：C++11。

源码：[03_05_named_results_and_local_namespace_use.cpp](../examples/03_modularity/03_05_named_results_and_local_namespace_use.cpp)。

```cpp
/*
文件：examples/03_modularity/03_05_named_results_and_local_namespace_use.cpp
示例：命名空间中的记录结果与局部 using
作用：对 18 和 24 求和，返回带标签的 Summary，main 只引入需要的 summarize 名称并打印结果。
知识点：
  - Summary 把标签和总分放进一个返回对象，调用者能按成员名读取。
  - 函数只读输入，返回对象自己保存字符串，不依赖输入容器继续存活。
  - 局部 using 只引入函数名，类型仍用 scores::Summary 写清出处。
背景与标准：
  对应《A Tour of C++》第三版 §3.5；书内第 42 页。
  教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11。
*/

#include <cassert>

import std;

namespace scores {
// Summary 自己保存标签和总分，输入容器销毁后结果仍能使用。
struct Summary { std::string label; int total; };

// 读取原容器并返回有标签的结果，不改输入；每一步累加都不能超出 int 的范围。
Summary summarize(const std::vector<int>& values) {
    int total = 0;
    for (int value : values) total += value;
    return {"exam", total};
}
}

int main() {
    using scores::summarize; // 只引入所需名称，不污染公共接口。
    const std::vector<int> values{18, 24};

    // summary 是独立对象，summarize 返回后仍能读取它的标签和总分。
    const scores::Summary summary = summarize(values);

    assert(summary.total == 42);

    std::cout << summary.label << " total=" << summary.total << '\n';
}
```

实际输出：

```text
exam total=42
```

本章完整示例均以常见警告及 `-Werror` 编译运行。
错误片段已补齐上下文并验证编译失败；未执行未定义行为。
