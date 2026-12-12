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

这版尚未补入析构；只编译核对接口，不创建泄漏对象。
原书还以 `double sqrt(double);` 对照同签名的函数定义，
算法体省略，因为实现已由标准库提供。

下面是补充示例：用固定数组 `RootSamples` 展示类外定义与平方根调用。
它不承担原书 `Vector` 的动态大小和所有权教学。

C++ 程序由函数、用户定义类型、类层次和模板组成。
这些部分可以分别开发，但必须明确相互之间的接口。
先区分接口与实现，再考虑如何组织源文件。

| 形式 | 含义 |
|---|---|
| 声明（declaration） | 提供使用名称、函数或类型所需的信息 |
| 定义（definition） | 提供函数体；类定义还给出成员与布局 |
| 类外成员定义 | 通过 `类名::成员名` 关联到类内声明 |
| 标准库函数 | 接口由标准头文件声明，实现由库提供 |

函数体可以放在别处，调用者只需要可见的声明。
具体类的私有数据仍在类定义中，布局没有完全隐藏。
完全隐藏表示需要进一步的抽象，见第 5 章。

原例的 `Vector` 先声明构造函数、下标操作和大小查询接口，
再定义这些函数的函数体。

下例使用固定数量的平方根数据展示同一关系。
标准库 `std::sqrt` 与用户函数遵循相同的语言机制。

示例最低标准：C++11。

源码：[03_01_class_interfaces_and_out_of_class_definitions.cpp](../examples/03_modularity/03_01_class_interfaces_and_out_of_class_definitions.cpp)。

```cpp
// 对应《A Tour of C++》第三版 §3.1；书内第 29 页。
// 教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11。。
#include <cassert>
import std;

// 类定义给出布局；函数声明给出接口，后续定义再提供函数体。
class RootSamples {
public:
    explicit RootSamples(std::array<double, 3> samples);
    const double& operator[](std::size_t index) const;
    std::size_t size() const noexcept;
private:
    std::array<double, 3> samples_;
};

RootSamples::RootSamples(std::array<double, 3> samples) : samples_{samples} {}
const double& RootSamples::operator[](std::size_t index) const {
    return samples_.at(index); // const 接口允许通过只读对象调用。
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
普通非 `inline` 函数在程序中需要唯一的定义。

类、模板和 `inline` 实体另有允许跨翻译单元重复定义的规则。
这些定义必须满足单一定义规则（ODR）。

示例用标准容器管理存储并自动释放资源，
既保留接口与实现的区分，也避免原书简化的裸指针示例发生泄漏。

## 3.2 分离编译（Separate Compilation）

来源：书内第 30—31 页；PDF 第 43—44 页。

分离编译（separate compilation）使调用方只需依赖接口声明。
实现可以放在另一个编译单元中，再由链接器组合成程序。

| 方式 | 如何取得接口 | 编译关系 |
|---|---|---|
| 头文件 | `#include` 文本包含 | 每个使用者处理包含的内容 |
| 命名模块，C++20 | `import` 已编译模块 | 使用显式导出的声明 |

先按逻辑划分部件，再明确依赖关系。
这样可以减少无关实现之间的耦合和出错机会。
库通常是可分别编译的函数及其他部件的集合。

头文件沿用 C 早期的组织方式，仍广泛使用。
模块提供直接的语言支持，见 §3.2.2。
收益取决于项目依赖和构建系统，不能由语法单独保证。

下面的基础示例把声明放在调用之前，把定义放在调用之后。
§3.2.1 进一步展示两个翻译单元分别编译的过程。

示例最低标准：C++11。

源码：[03_02_declarations_definitions_and_linked_calls.cpp](../examples/03_modularity/03_02_declarations_definitions_and_linked_calls.cpp)。

```cpp
// 对应《A Tour of C++》第三版 §3.2；书内第 30 页。
// 教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11。。
#include <cassert>
import std;

// 同一声明可以重复出现；普通非 inline 函数在程序中需要唯一的定义。
int accumulated_score(int first, int second);
int accumulated_score(int first, int second);

int main() {
    const int score = accumulated_score(18, 24);
    assert(score == 42);
    std::cout << "linked score=" << score << '\n';
}

// 单文件基础示例展示调用关系；本节的 header_units 示例再展示分离编译。
int accumulated_score(int first, int second) { return first + second; }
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
这段 `const Vector&` 调用不能通过编译。
修正版需补 `int size() const;` 和 `const double& operator[](int) const;`，
实现也要加对应限定符。

下面的 `Samples` 及 `header_units` 文件是固定数组的补充演示。
它们验证真实分离编译、只读重载和头文件保护，未冒充原书文件名与表示。

头文件集中保存接口，文件名应说明用途。
使用者和实现文件都包含同一个头文件。
编译器因此可以核对成员定义与接口是否一致。

一个 `.cpp` 加上它包含的头文件，形成翻译单元。
翻译单元（translation unit）可以单独编译。
大型程序可以包含数千个翻译单元。

下面按原图的组织方式列出文件依赖关系。

| 文件 | 依赖与职责 |
|---|---|
| `samples.hpp` | 声明 `Samples` 类和 `root_sum` |
| `samples.cpp` | 包含 `samples.hpp`，定义成员与求和函数 |
| `user.cpp` | 包含 `samples.hpp`，构造对象并调用接口 |

原例的 `sqrt_sum(const Vector&)` 需要只读成员接口。
原书类中的 `size()` 和下标接口却没有 `const` 限定。
这里补齐只读重载，并用 RAII 成员管理存储。

示例最低标准：C++11。

源码：[03_02_01_header_interface_and_const_access.cpp](../examples/03_modularity/03_02_01_header_interface_and_const_access.cpp)。

```cpp
// 对应《A Tour of C++》第三版 §3.2.1；书内第 31 页。
// 教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11。。
#include <cassert>
import std;

// 这部分可放入头文件；标准库成员自动管理存储。
class Samples {
public:
    explicit Samples(std::array<double, 3> values);
    double& operator[](std::size_t index);
    const double& operator[](std::size_t index) const;
    std::size_t size() const noexcept;
private:
    std::array<double, 3> values_;
};

// 实现文件也应包含接口头文件，使编译器核对定义。
Samples::Samples(std::array<double, 3> values) : values_{values} {}
double& Samples::operator[](std::size_t index) { return values_.at(index); }
const double& Samples::operator[](std::size_t index) const { return values_.at(index); }
std::size_t Samples::size() const noexcept { return values_.size(); }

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
| 接口不一致 | 手写重复声明、条件宏或不同定义可能违反 ODR |
| 传递包含 | 为表达接口而包含的依赖，也进入使用者的翻译单元 |

使用者可能意外依赖传递包含带来的实现细节。
因此，应直接包含实际使用的标准头文件。
头文件也应自给自足，避免依赖外部包含顺序。

头文件中的普通函数定义可能导致重复定义。
有意跨翻译单元重复定义时，按规则使用 `inline` 或模板。

头文件保护只避免同一翻译单元中的重复包含。
它不解决跨翻译单元的单一定义问题。

头文件的组织方式已使用数十年，但仍有长期维护成本。
迁移大型旧程序也需要成本，因此头文件会继续与模块共存。


以下三个文件构成真实的分离编译示例。

源码：[samples.hpp](../examples/03_modularity/header_units/samples.hpp)。

```cpp
// 对应《A Tour of C++》第三版 §3.2、§3.2.1；书内第 30—33 页。
// 教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
// 最低所需标准：C++11；头文件自给自足并防止同一翻译单元重复定义。
#ifndef TOUR_THIRD_SAMPLES_HPP
#define TOUR_THIRD_SAMPLES_HPP
#include <array>
#include <cstddef>

class Samples {
public:
    explicit Samples(std::array<double, 3> values);
    double& operator[](std::size_t index);
    const double& operator[](std::size_t index) const;
    std::size_t size() const noexcept;
private:
    std::array<double, 3> values_;
};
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
// 对应《A Tour of C++》第三版 §3.2.1；书内第 31—33 页。
// 教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
// 最低所需标准：C++11；用户只包含接口，不包含实现源文件。
#include "samples.hpp"
#include "samples.hpp" // 重复包含由 include guard 处理。
#include <cassert>
#include <cmath>
#include <iostream>

int main() {
    Samples samples{{{4, 9, 16}}};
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
下面的 `tour_samples` 是补充模块，改变了类名、表示、打印接口和格式。

命名模块（named module）由 C++20 引入。
`export module tour_samples;` 声明模块接口单元。
`export` 声明组成导出接口，使用者通过 `import` 取得它。

先看可单独编译的接口示例。
它使用头文件，便于对比行为；随后给出真正使用模块的版本。

示例最低标准：C++11。

源码：[03_02_02_module_interface_values_with_header_baseline.cpp](../examples/03_modularity/03_02_02_module_interface_values_with_header_baseline.cpp)。

```cpp
// 对应《A Tour of C++》第三版 §3.2.2；书内第 33 页。
// 教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11。。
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

bool operator==(const Samples& left, const Samples& right) {
    if (left.size() != right.size()) return false;
    for (std::size_t i = 0; i < left.size(); ++i) {
        if (left[i] != right[i]) return false; // 这里定义逐元素精确相等语义。
    }
    return true;
}

int main() {
    const Samples samples{{{4, 9, 16}}};
    const Samples same{{{4, 9, 16}}};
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

真实模块的接口包含 `Samples`、相等操作和打印函数模板。
模块内部帮助函数没有导出，使用者不能按名字直接查找。
通过模板形参 `T`，打印函数可以处理不同的元素类型。

| 头文件与模块的差异 | 规则或条件 |
|---|---|
| 编译 | 模块接口按构建配置编译，使用者读取编译后的接口 |
| 顺序 | 命名模块不会像文本宏那样由导入顺序改变含义 |
| 依赖 | 普通 `import` 不自动把依赖模块的名字导出给使用者 |
| 显式再导出 | `export import` 可有意提供依赖的导出接口 |
| 源文件组织 | 接口与定义可以同文件，也可分开组织 |
| 接口生成 | 编译器根据 `export` 生成接口信息 |

导出类型的声明仍可引用依赖类型。
这些依赖必须满足可达性和构建要求，但其所有名字不必都公开。
模块不是阻止查看二进制布局的保密机制。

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
这些是作者的工具链观察，不是标准或性能保证。

编译后的接口避免反复处理头文件内容，能降低相关开销。
这也便于组织较大的模块，减少记忆大量头文件名称的负担。


下面两个文件真正使用 C++20 命名模块。

源码：[tour_samples.cppm](../examples/03_modularity/named_module/tour_samples.cppm)。

```cpp
// 对应《A Tour of C++》第三版 §3.2.2；书内第 33—35 页。
// 教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
// 最低所需标准：C++20；需要编译器的命名模块支持。
module;
#include <array>
#include <cstddef>
#include <ostream>
#include <vector>

export module tour_samples;

// 仅 export 的声明进入导出接口；依赖头文件留在全局模块片段。
export class Samples {
public:
    explicit Samples(std::array<double, 3> values) : values_{values} {}
    const double& operator[](std::size_t index) const { return values_.at(index); }
    std::size_t size() const noexcept { return values_.size(); }
private:
    std::array<double, 3> values_;
};

bool equal_elements(const Samples& left, const Samples& right) {
    if (left.size() != right.size()) return false;
    for (std::size_t i = 0; i < left.size(); ++i) if (left[i] != right[i]) return false;
    return true;
}
export bool operator==(const Samples& left, const Samples& right) {
    return equal_elements(left, right); // 帮助函数没有导出，用户不能直接按名字查找。
}

export template<class T>
void print_values(const std::vector<T>& values, std::ostream& output) {
    using namespace std; // 命名空间指令属于实现，不影响导入者的名字查找。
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
// 对应《A Tour of C++》第三版 §3.2.2；书内第 33—35 页。
// 教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
// 最低所需标准：C++20；import 与普通标准头文件可以共存。
#include <cassert>
#include <cmath>
#include <iostream>
#include <vector>
import tour_samples;

int main() {
    const Samples samples{{{4, 9, 16}}};
    const Samples same{{{4, 9, 16}}};
    assert(samples == same);
    double total = 0;
    for (std::size_t i = 0; i < samples.size(); ++i) total += std::sqrt(samples[i]);
    assert(std::abs(total - 9.0) < 1e-12);
    std::cout << "module equal=" << std::boolalpha << (samples == same) << " root_sum=" << total << '\n';
    print_values(std::vector<int>{1, 2, 3}, std::cout);
}
```

以下命令已在 Apple Clang 21 上按 C++23 执行。
`-fcxx-modules` 启用该工具链的命名模块支持。
编译器参数与 BMI 格式属于实现接口，不由 C++ 标准统一。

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

命名空间（namespace）把相关声明组织在一起。
命名空间也能避免不同部件中的同名类型、函数发生冲突。
例如，自定义复数类型不应与 `std::complex` 混在一起。

| 写法 | 作用 |
|---|---|
| `measurement::run()` | 通过限定名指定所属命名空间 |
| `using std::swap;` | 在当前作用域引入单个名称 |
| `using namespace std;` | 在当前作用域启用该命名空间的非限定查找 |

全局 `main()` 是程序入口。
命名空间中的工作函数由全局入口调用。
命名空间主要用于库等较大的程序部件。

示例最低标准：C++11。

源码：[03_03_qualified_names_and_local_using.cpp](../examples/03_modularity/03_03_qualified_names_and_local_using.cpp)。

```cpp
// 对应《A Tour of C++》第三版 §3.3；书内第 35 页。
// 教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11。。
#include <cassert>
import std;

namespace measurement {
struct Complex { double real; double imag; };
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

int main() { // 程序入口必须位于全局命名空间。
    int first = 1;
    int second = 2;
    using std::swap; // using 声明只引入一个名字，作用域限制在本函数。
    swap(first, second);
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

`using` 声明只引入指定名称。
`using` 指令则扩大非限定名称查找的范围，可能带来歧义。
优先限定名称，或把 `using` 限制在局部作用域。

迁移旧代码或使用整个应用都会用到的基础库时，可以使用指令。
不要在公共头文件中放 `using namespace`。

头文件会把指令带入每个包含者的作用域。
模块内部的指令属于实现细节，不自动影响导入者。

## 3.4 函数实参与返回值（Function Arguments and Return Values）

来源：书内第 37—38 页；PDF 第 50—51 页。

部件之间首选通过函数调用传递信息。
任务所需的数据作为实参传入，结果作为返回值传出。
这样，接口就能明确表达输入、输出和修改权限。

下面向求和函数传入只读容器引用，返回独立的整数值。
示例约定各元素及总和均可由 `int` 表示。

示例最低标准：C++17。

源码：[03_04_const_reference_input_and_value_result.cpp](../examples/03_modularity/03_04_const_reference_input_and_value_result.cpp)。

```cpp
// 对应《A Tour of C++》第三版 §3.4；书内第 37 页。
// 教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++17。。
#include <cassert>
import std;

int sum(const std::vector<int>& values) {
    int result = 0;
    for (const int value : values) result += value;
    return result; // 返回独立的小值，通过引用只读访问输入。
}

int main() {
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

| 问题 | 需要明确的语义 |
|---|---|
| 复制还是共享 | 值参数通常形成独立对象，引用访问已有对象 |
| 共享对象可否修改 | `const` 引用表达只读访问 |
| 是否转移资源 | 移动把资源交给另一个对象，见第 6 章 |

值传递通常可以理解为复制，但也可能通过移动或消除构造完成。
移动后的状态由类型约定；不能笼统假定所有对象都变空。
原书的“留下空对象”是资源型示例的解释，不是通用保证。

全局可变状态会隐藏函数之间的信息通道，应避免使用。
共享状态通常限于共同实现同一抽象的成员函数。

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

值参数形成函数内的独立对象。
引用参数访问调用者已有的对象。
同一容器可以同时传给两种形参，修改结果不同。

下面还比较省略进制参数时的十进制输出，
以及显式指定十六进制和六十进制时的输出。
每个数位用十进制整数表示，以支持任意示例基数。

示例最低标准：C++11。

源码：[03_04_01_value_reference_and_default_arguments.cpp](../examples/03_modularity/03_04_01_value_reference_and_default_arguments.cpp)。

```cpp
// 对应《A Tour of C++》第三版 §3.4.1；书内第 38 页。
// 教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11。。
#include <cassert>
import std;

void change(std::vector<int> copy, std::vector<int>& shared) {
    copy.at(1) = 99; // 修改形参副本，不会写入调用者的对象。
    shared.at(2) = 66; // 非 const 引用明确允许修改调用者的对象。
    std::cout << "local=" << copy.at(1) << '\n';
}

void print(int value, int base = 10) {
    // 用商和余数求出任意基数下的各个数位；base=60 无需自定义字符表。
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

默认参数可以减少用于转发的重载，只需保留一个实现。
默认值在调用处根据可见声明补入，不是运行时自动选择。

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
这表示显式所有权负担，不意味着返回裸指针就天然拥有自动释放。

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

优先通过返回值交付计算结果。
返回引用只适合访问仍然存活的外部对象或成员。
例如，下标操作可以返回容器元素的引用。

下面返回拥有存储的矩阵值，再借用其中一个元素。
返回值和输入对象相互独立。

示例最低标准：C++11。

源码：[03_04_02_owned_value_returns_and_borrowed_elements.cpp](../examples/03_modularity/03_04_02_owned_value_returns_and_borrowed_elements.cpp)。

```cpp
// 对应《A Tour of C++》第三版 §3.4.2；书内第 39 页。
// 教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11。。
#include <cassert>
import std;

class Matrix {
public:
    explicit Matrix(std::vector<int> values) : values_{std::move(values)} {}
    int& operator[](std::size_t index) { return values_.at(index); }
    const int& operator[](std::size_t index) const { return values_.at(index); }
    std::size_t size() const noexcept { return values_.size(); }
private:
    std::vector<int> values_; // 标准容器使对象具备拷贝和移动语义。
};

Matrix operator+(const Matrix& left, const Matrix& right) {
    if (left.size() != right.size()) throw std::invalid_argument{"matrix size"};
    std::vector<int> values(left.size());
    for (std::size_t i = 0; i < left.size(); ++i) values.at(i) = left[i] + right[i];
    Matrix result{std::move(values)};
    return result; // 可以进行 NRVO；未消除构造时可移动，避免返回局部对象引用。
}

int main() {
    const Matrix left{{1, 2, 3}};
    const Matrix right{{4, 5, 6}};
    Matrix result = left + right;
    int& element = result[1]; // 引用借用 result 中的元素，要求 result 仍然存活。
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

局部对象在函数返回时结束生命周期。
返回它的地址或引用会留下悬垂引用。
明显的悬垂情况通常会触发编译器警告，但语言不保证诊断。

| 交付大对象的方式 | 生命周期与成本 |
|---|---|
| 返回对象值 | 可消除构造，或通过移动转移内部存储 |
| 返回 `new` 得到的裸指针 | 调用者必须记住释放，异常路径更难处理 |
| 返回成员引用 | 借用已有对象，必须约定对象存活与失效条件 |

返回具名局部结果 `return result;` 时，可以进行 NRVO。
NRVO 不是每次都保证发生；未发生时可使用移动构造。

直接返回同类型纯右值时，C++17 起保证消除相应构造。
不要为了大对象返回值而倒退到手写 `new` 和 `delete`。

无法完成计算时，可抛出异常，见第 4 章。
这避免用含糊的返回值或大量错误码检查掩盖主逻辑。

### 3.4.3 返回类型推导（Return Type Deduction）

来源：书内第 40—40 页；PDF 第 53—53 页。

原书最小例为：

```cpp
auto mul(int i, double d) { return i * d; }
```

下面的补充程序保留这类 `double` 推导，并展示引用丢失的独立问题。

C++14 可以从 `return` 表达式推导函数返回类型。
例如，整数和 `double` 相乘，结果类型是 `double`。
这种写法常用于泛型函数和 lambda。

它也使接口依赖实现中的表达式。
改变函数体可能改变返回类型，进而影响调用者。
公开接口需要稳定类型时，优先显式声明。

示例最低标准：C++14。

源码：[03_04_03_deduced_return_types_and_reference_loss.cpp](../examples/03_modularity/03_04_03_deduced_return_types_and_reference_loss.cpp)。

```cpp
// 对应《A Tour of C++》第三版 §3.4.3；书内第 40 页。
// 教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++14。。
#include <cassert>
import std;

auto multiply(int value, double factor) { return value * factor; }
auto copy_value(int& value) { return value; } // 普通 auto 返回类型丢弃引用。
decltype(auto) borrow_value(int& value) { return (value); }

int main() {
    static_assert(std::is_same<decltype(multiply(3, 2.5)), double>::value, "deduced double");
    static_assert(std::is_same<decltype(copy_value(std::declval<int&>())), int>::value, "value");
    static_assert(std::is_same<decltype(borrow_value(std::declval<int&>())), int&>::value, "reference");
    int value = 4;
    auto copy = copy_value(value);
    copy = 9;
    borrow_value(value) = 12;
    assert(copy == 9 && value == 12);
    std::cout << "multiply=" << multiply(3, 2.5) << " copy=" << copy << " borrowed=" << value << '\n';
}
```

实际输出：

```text
multiply=7.5 copy=9 borrowed=12
```

普通 `auto` 返回类型通常不保留引用与顶层 `const`。
`decltype(auto)` 按表达式的 `decltype` 规则保留类型。
`decltype(auto)` 不会自动解决生命周期问题。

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

后置返回类型（trailing return type）写在参数列表之后。
`auto` 此时表示返回类型将在后面给出，不必进行推导。
这种写法从 C++11 开始支持。

返回类型放在前面是 Fortran、C、Simula 等语言的历史习惯。
但后置写法能在类型表达式中使用已经声明的形参。
它也适用于 lambda、命名空间查找和 concepts 相关接口。

示例最低标准：C++11。

源码：[03_04_04_explicit_trailing_return_types.cpp](../examples/03_modularity/03_04_04_explicit_trailing_return_types.cpp)。

```cpp
// 对应《A Tour of C++》第三版 §3.4.4；书内第 40 页。
// 教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11。。
#include <cassert>
import std;

auto multiply(int value, double factor) -> double { return value * factor; }

// 形参已经进入作用域，可以在后置返回类型中引用它们。
template<class Left, class Right>
auto add(Left left, Right right) -> decltype(left + right) { return left + right; }

struct Element { int value; };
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

地图原例先用 `for (const auto [key,value] : m)` 输出键值，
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

函数只返回一个值，但该值可以包含多个成员。
先用有名称的结构体表达结果，再按需要拆分字段。
结构化绑定（structured binding）从 C++17 开始支持。

下面将输入读入 `Entry`，同时检查读取是否失败。
原书读入函数未检查流状态；这里避免使用未初始化字段。

示例最低标准：C++17。

源码：[03_04_05_structured_bindings_and_named_records.cpp](../examples/03_modularity/03_04_05_structured_bindings_and_named_records.cpp)。

```cpp
// 对应《A Tour of C++》第三版 §3.4.5；书内第 41 页。
// 教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++17。。
#include <cassert>
import std;

struct Entry { std::string name; int value; };
Entry read_entry(std::istream& input) {
    Entry entry{};
    if (!(input >> entry.name >> entry.value)) throw std::runtime_error{"entry input"};
    return entry; // 用有名称的结果类型一次返回多个字段。
}

int main() {
    std::istringstream input{"alpha 7"};
    auto [name, value] = read_entry(input); // 为返回对象的字段绑定局部名称。
    assert(name == "alpha" && value == 7);
    std::cout << "entry={" << name << ',' << value << "}\n";
    Entry entry{"beta", 10};
    auto [copy_name, copy_value] = entry; // 省略 & 时，先初始化一个隐藏副本。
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
| `auto [name, value] = entry;` | 先复制到隐藏对象，再绑定其成员 |
| `auto& [name, value] = entry;` | 直接绑定已有对象的成员 |
| `const auto& [name, value] = entry;` | 只读绑定已有对象的成员 |

绑定名的数量必须与可分解元素数量一致。
结构化绑定可分解数组、符合 tuple 协议的类型，以及符合规则的类成员。
在 `map` 中，键仍是只读的，引用绑定不会解除这个限制。

结构化绑定本身不强制复制结构体。
是否复制取决于初始化表达式及 `auto` 的引用限定。

返回的纯右值也可以直接构造在目标位置。
这种语法主要改善表达方式，不承诺额外性能收益。

原书把 `std::complex<double>` 直接拆成实部和虚部。
C++23 的标准复数类型没有该 tuple 协议。

这里先调用 `real()`、`imag()`，再构造 `pair` 进行拆分。
普通公开成员分解也不能直接访问标准库类型的私有表示。

原书的 `z + 2` 还可能产生模板实参类型不一致。
这里写 `z + 2.0`，使标量与复数元素类型一致。
这两个问题已分别通过编译验证，不能混为同一个错误。

结果类型本身有清晰的业务含义时，直接保留 `Entry` 往往更清楚。
不必把每个有名称的结果都拆成局部变量。

## 3.5 建议（Advice）

来源：书内第 42—42 页；PDF 第 55—55 页。

| 原序号 | 建议 | 原书关联 |
|---|---|---|
| 1 | 区分作为接口的声明和作为实现的定义。 | §3.1 |
| 2 | 工具链支持时，优先选择模块。 | §3.2.2 |
| 3 | 用头文件表达接口，突出程序的逻辑结构。 | §3.2；CG: SF.3 |
| 4 | 实现文件也包含声明其函数的头文件。 | §3.2；CG: SF.5 |
| 5 | 避免在头文件中定义普通非 inline 函数。 | §3.2；CG: SF.2 |
| 6 | 用命名空间表达逻辑结构。 | §3.3；CG: SF.20 |
| 7 | using 指令用于迁移、基础库或局部作用域。 | §3.3；CG: SF.6、SF.7 |
| 8 | 不要在头文件中放 using 指令。 | §3.3；CG: SF.7 |
| 9 | 小值按值传递，大对象按引用传递。 | §3.4.1；CG: F.16 |
| 10 | 只读输入优先用 const 引用，避免非 const 引用。 | §3.4.1；CG: F.17 |
| 11 | 结果通过返回值交付，避免输出参数。 | §3.4.2；CG: F.20、F.21 |
| 12 | 不要过度使用返回类型推导。 | §3.4.3；原书标为 §3.4.2 |
| 13 | 不要过度使用结构化绑定；有名称的结果类型往往更清楚。 | §3.4.5 |

下面综合使用命名空间、只读输入和有名称的结果类型。

示例最低标准：C++11。

源码：[03_05_named_results_and_local_namespace_use.cpp](../examples/03_modularity/03_05_named_results_and_local_namespace_use.cpp)。

```cpp
// 对应《A Tour of C++》第三版 §3.5；书内第 42 页。
// 教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11。。
#include <cassert>
import std;

namespace scores {
struct Summary { std::string label; int total; };
Summary summarize(const std::vector<int>& values) {
    int total = 0;
    for (int value : values) total += value;
    return {"exam", total}; // 返回有名称的结果类型，避免输出形参和含糊的字段名。
}
}

int main() {
    using scores::summarize; // 只引入所需名称，不污染公共接口。
    const std::vector<int> values{18, 24};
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
