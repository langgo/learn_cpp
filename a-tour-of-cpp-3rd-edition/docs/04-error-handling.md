# 第 4 章 错误处理（Error Handling）

> 原书题辞：“我打断你时，别打断我。”——Winston S. Churchill。

| 资料 | 范围 |
|---|---|
| 原书 | A Tour of C++，第三版，2022 出版、2023 版权 |
| 原章 | 第 4 章；书内第 43—52 页 |
| PDF | 第 56—65 页 |
| 背景 | C++20，加原书提及的部分后续标准内容 |
| 验证 | LLVM 20 标准库模块；C++23；不含模块导入的版本另标最低标准 |

运行补充保留原书的 `import std;`，使用 C++23 标准库模块。
后续标准的补充内容和对原例的修正，均在对应小节说明。
以下命令从 `a-tour-of-cpp-3rd-edition` 项目根目录运行。

```bash
cmake -B build
cmake --build build --target 04_01_domain_types_and_error_boundaries
ctest --test-dir build --output-on-failure -R "^04_01_domain_types_and_error_boundaries$"
```

## 4.1 引言（Introduction）

来源：书内第 43—44 页；PDF 第 56—57 页。

处理错误不只是写 try 和 catch，还要先决定哪些输入和状态应该被拒绝。
用合适的类型区分数据，编译器就能提前挡住一部分错误。
例如，SeatCount 比一个不说明用途的整数更能写清参数含义。

字符串、映射和线程分别表达不同的对象。
排序、查找和绘图算法也应接受与任务匹配的类型。
类型和函数把用途写清楚后，调用者更不容易传错数据，编译器也能检查更多问题。

类型约束可以阻止把对话框传给树遍历算法。

发现错误的函数不一定知道怎样补救，补救往往要由调用者决定。
程序很大或用了许多库时，各部分要采用一致的做法。
设计时就要写清哪些错误返回、哪些抛出、由哪个调用层处理。

下面的 `SeatCount` 在创建时拒绝负数，`main` 捕获后打印错误并继续。
排数函数只接收 `SeatCount`，调用者不能直接把任意整数当成座位数传入。

示例最低标准：C++11。

源码：[04_01_domain_types_and_error_boundaries.cpp](../examples/04_error_handling/04_01_domain_types_and_error_boundaries.cpp)。

```cpp
/*
文件：examples/04_error_handling/04_01_domain_types_and_error_boundaries.cpp
示例：座位数领域类型与调用边界错误处理
作用：把九个座位按每排四个计算成三排，再尝试创建负座位数，在 main 中捕获并打印错误。
知识点：
  - SeatCount 创建成功后总是非负，负输入在构造时被拒绝。
  - explicit 要求调用者明确写出 SeatCount，不能直接把任意整数传给排数函数。
  - 构造函数发现错误，main 决定怎样报告错误并继续执行。
背景与标准：
  对应《A Tour of C++》第三版 §4.1；书内第 43 页。
  教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11。
*/

#include <cassert>

import std;

// SeatCount 创建成功后一定非负，排数函数可以依赖这个条件。
class SeatCount {
public:
    // value 为负时抛出 invalid_argument，调用者拿不到 SeatCount。
    explicit SeatCount(int value) : value_{value} {
        if (value < 0) throw std::invalid_argument{"negative seat count"};
    }

    int value() const noexcept { return value_; }

private:
    int value_;
};

// 余数非零就补足一排；避免先加 3 再除的写法，大整数下会溢出。
int required_rows(SeatCount seats) { return seats.value() / 4 + (seats.value() % 4 != 0); }

int main() {
    const int rows = required_rows(SeatCount{9});

    assert(rows == 3);

    std::cout << "rows=" << rows << '\n';

    try {
        const SeatCount invalid{-1}; // 检测点在类型中，处理点在调用边界。
        std::cout << invalid.value() << '\n';
    } catch (const std::invalid_argument& error) {
        std::cout << "rejected=" << error.what() << '\n';
    }
}
```

实际输出：

```text
rows=3
rejected=negative seat count
```

## 4.2 异常（Exceptions）

来源：书内第 44—45 页；PDF 第 57—58 页。

原书保留 `Vector` 的下标检查与诊断文本：

```cpp
// 片段：Vector 定义了 elem、size()；标准异常来自 import std;。
double& Vector::operator[](int i)
{
    if (!(0 <= i && i < size()))
        throw std::out_of_range{"Vector::operator[]"};
    return elem[i];
}
```

处理端 `f(Vector& v)` 的 `try` 依次调用 `compute1(v)`、
`Vector v2 = compute2(v)`、`compute3(v2)`，
以 `catch (const out_of_range& err)` 捕获，再由 `cerr << err.what()` 输出。
这些 compute 函数只是代表复杂调用，原书未给出算法。

下面的 `Samples`／`ScopeNotice` 是补充的可运行调用链，
通过输出看清：异常离开调用链时，已经创建的局部对象怎样按相反顺序销毁。

库能发现下标越界，却不知道应用要重试、报告还是退出。
调用者也很难保证每次访问前都检查正确。
所以，库先抛出异常，知道怎样处理的调用者再用 catch 接住。

下标访问先检查有效区间，失败时抛出 `std::out_of_range`。它来自 `<stdexcept>`，标准容器的部分检查接口也使用它。
本例的下标操作会自行检查范围；这不意味着标准 `vector::operator[]` 也会自动检查。

执行 throw 后，函数不继续执行后面的普通语句，而是寻找能处理该异常类型的 catch。
catch 可以在直接调用者中，也可以在更上层。
只把需要在当前层处理异常的调用放进 try 块。

示例最低标准：C++11。

源码：[04_02_range_exceptions_and_stack_unwinding.cpp](../examples/04_error_handling/04_02_range_exceptions_and_stack_unwinding.cpp)。

```cpp
/*
文件：examples/04_error_handling/04_02_range_exceptions_and_stack_unwinding.cpp
示例：下标异常传播与局部对象的栈展开
作用：访问三项 Samples 的下标 3，让异常经过 compute 和 forward 到达 main，并观察两个局部对象的析构顺序。
知识点：
  - 先查下标再访问数组，越界时抛出异常，不修改任何元素。
  - 异常会跳过后续语句，继续寻找调用者中能处理它的 catch。
  - 离开每层调用时，已经创建的局部对象会析构，这个过程称为栈展开。
背景与标准：
  对应《A Tour of C++》第三版 §4.2；书内第 44 页。
  教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11。
*/

#include <cassert>

import std;

class Samples {
public:
    explicit Samples(std::vector<double> values) : values_{std::move(values)} {}

    // 返回原元素的引用，Samples 销毁后不能再用；越界时抛出异常，元素不变。
    double& operator[](int index) {
        if (index < 0 || static_cast<std::size_t>(index) >= values_.size()) {
            throw std::out_of_range{"Samples::operator[]"}; // 检测失败后不访问存储。
        }

        return values_[static_cast<std::size_t>(index)];
    }

private:
    std::vector<double> values_;
};

class ScopeNotice {
public:
    // 保存原名称的地址，不复制字符串；直到对象析构并输出名称时，字符串都必须还在。
    explicit ScopeNotice(const char* name) : name_{name} { std::cout << "enter " << name_ << '\n'; }

    // 作用域正常结束或因异常退出，都会在析构时输出离开通知。
    ~ScopeNotice() { std::cout << "leave " << name_ << '\n'; }

    ScopeNotice(const ScopeNotice&) = delete;
    ScopeNotice& operator=(const ScopeNotice&) = delete;

private:
    // 不复制或释放原字符串。
    const char* name_;
};

// 尝试写入下标 3；不足四项时抛出异常，失败的下标访问不改变样本。
void compute(Samples& samples) {
    ScopeNotice scope{"compute"};
    samples[3] = 99;

    // 本例只有三项，下标检查抛出异常，因此不会到达这条输出。
    std::cout << "unreachable\n";
}

// 这个函数无法恢复错误，不写 catch，让调用者处理异常。
void forward(Samples& samples) {
    ScopeNotice scope{"forward"};

    // 异常离开调用时，先析构 compute 的局部对象，再析构这里的局部对象。
    compute(samples);
}

int main() {
    Samples samples{{4, 9, 16}};
    try { forward(samples); }
    catch (const std::out_of_range& error) {
        std::cout << "caught " << error.what() << '\n';
    }

    assert(samples[1] > 8.9 && samples[1] < 9.1);

    std::cout << "continued\n";
}
```

实际输出：

```text
enter forward
enter compute
leave compute
leave forward
caught Samples::operator[]
continued
```

输出中的 `leave compute` 先于 `leave forward`，
对应这条调用链退出作用域时的析构顺序。
异常到达处理器前，已经构造完成的局部对象会析构。

用 `const` 引用接住原异常，既不复制，也不会因为按基类值接收而丢掉派生部分；后者叫对象切片。
`what()` 返回抛出异常时提供的错误消息。

当前函数能处理的错误才写 catch。
中间函数如果无能为力，就让异常继续交给调用者，不必抓住后再原样抛出。

让一个对象负责资源：创建时取得资源，销毁时释放资源，这叫 RAII。
局部对象正常退出或因异常退出都会析构，所以两条路径都能清理。
不必为了删除资源在每一层都加 try 和 catch。

## 4.3 不变式（Invariants）

来源：书内第 45—47 页；PDF 第 58—60 页。

原书在构造函数申请数组前检查负数：

```cpp
// 片段：Vector 有 double* elem、int sz；import std; 提供异常声明。
Vector::Vector(int s)
{
    if (s < 0)
        throw std::length_error{"Vector constructor: negative size"};
    elem = new double[s];
    sz = s;
}
```

`test(int n)` 分别捕获 `std::length_error&` 与 `std::bad_alloc&`。
`run()` 的原请求为 `test(-27)`、`test(1'000'000'000)`、`test(10)`。
第二次仅可能失败，不是确定抛出 `bad_alloc` 的测试。
带重新抛出的另一个 `test` 在长度错误分支写
`cerr << "test failed: length error\n"; throw;`，
在不能恢复的内存不足分支调用 `std::terminate()`。

下面的 `Buffer` 是使用标准容器的补充实现，故诊断文本不同。
它主动抛出 `std::bad_alloc` 来检查捕获，不真的申请十亿个元素，并补充零长度和自定义异常的情况。

调用下标函数时，`index` 必须不小于零且小于 `size`，写成 `0 <= index && index < size`。
这种调用前必须满足的要求叫前置条件（precondition）。
[a,b) 表示包括 a、不包括 b 的区间。

一个有效缓冲区的长度不能为负，记录的长度要与实际能访问的元素数一致。
对象有效时必须一直成立的条件叫类不变式（invariant）。
把条件写在注释里还不够，构造和修改对象的代码也必须保证它。

构造函数先把成员设置正确，条件不满足就拒绝创建对象。
成员函数改完对象正常返回时，也要让这些条件继续成立。

成员函数抛出异常后，对象可能还在，调用者需要知道它还能怎样使用。
只是写成 class 不会自动保证对象有效或失败后恢复。
必须检查实现，并说明失败后对象能保持什么状态。

失败后对象仍有效、资源没有泄漏，叫基本异常保证；对象中的值可能已变。
失败后连对象原值都不变，才叫强异常保证。
两种保证不能混为一谈。

设计函数时写清调用要求，再决定哪些要求要由函数检查。
容易检查的对象条件通常值得检查，能在出错处及时发现问题。

示例最低标准：C++11。

源码：[04_03_constructor_invariants_and_rethrow.cpp](../examples/04_error_handling/04_03_constructor_invariants_and_rethrow.cpp)。

```cpp
/*
文件：examples/04_error_handling/04_03_constructor_invariants_and_rethrow.cpp
示例：构造前的长度检查、异常重抛与自定义异常
作用：拒绝负 Buffer 长度并在两层处理同一个异常，再创建零和正长度，最后主动抛出两种异常检查捕获结果。
知识点：
  - 先检查 count 再转成无符号数，vector 负责保存和释放元素。
  - catch 中的 throw; 继续抛出当前异常，不重新创建另一种异常对象。
  - 异常可以是自定义结构体，主动抛出 bad_alloc 不代表真的耗尽了内存。
背景与标准：
  对应《A Tour of C++》第三版 §4.3；书内第 45 页。
  教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11。
*/

#include <cassert>

import std;

class Buffer {
public:
    // count 可以为零；负值抛出 length_error，分配失败时调用者也拿不到 Buffer。
    // 创建 vector 成员之前先执行 checked_size，通过后才分配元素。
    explicit Buffer(int count) : values_(checked_size(count)) {}

    std::size_t size() const noexcept { return values_.size(); }

private:
    static std::size_t checked_size(int count) {
        if (count < 0) throw std::length_error{"Buffer: negative size"};
        return static_cast<std::size_t>(count); // 检查后转换，防止负值变成巨大的无符号数。
    }

    std::vector<double> values_;
};

// 自定义异常记录请求量，不必继承 std::exception。
struct AllocationFailure { int requested; };

// 创建 Buffer 并输出长度；遇到长度异常先打印再继续抛出，其他异常直接交给调用者。
void construct(int count) {
    try {
        const Buffer buffer{count};
        std::cout << "buffer size=" << buffer.size() << '\n';
    } catch (const std::length_error&) {
        std::cout << "local length error\n";
        throw; // 继续抛出刚捕获的那个异常，不创建新的异常对象。
    }
}

int main() {
    try { construct(-27); }
    catch (const std::length_error& error) { std::cout << "outer " << error.what() << '\n'; }
    construct(0);
    construct(10);

    // 这里没有实际耗尽内存，也未模拟某次具体分配；只检查 bad_alloc 的捕获行为。
    try { throw std::bad_alloc{}; } // 注入分配失败来验证捕获行为，避免为耗尽内存而申请巨量存储。
    catch (const std::bad_alloc&) { std::cout << "injected bad_alloc\n"; }
    try { throw AllocationFailure{12}; }
    catch (const AllocationFailure& error) {
        assert(error.requested == 12);
        std::cout << "custom requested=" << error.requested << '\n';
    }
}
```

实际输出：

```text
local length error
outer Buffer: negative size
buffer size=0
buffer size=10
injected bad_alloc
custom requested=12
```

本例在转换为无符号数或申请内存之前，就拒绝负大小。
原书使用 `std::length_error` 表示大小不合要求。

无法分配存储时，分配操作可能抛出 `std::bad_alloc`。
两者属于不同失败条件，不能混为一类。

原书尝试十亿个元素以说明可能的内存耗尽。
本示例显式注入分配失败，以验证捕获类型，没有真正耗尽内存。

过量申请内存时，即使尚未抛出异常，程序也可能因虚拟内存而严重变慢。
不要把一次成功分配解释为物理内存足够。

自己的异常类型可以保存请求大小等具体信息，不一定要继承标准库异常类。
单独抛一个整数很难看出错误含义，优先用有名字、字段清楚的类型。

catch 打印消息后，throw; 把刚捕获的那个异常继续交给调用者。
throw error; 则按 error 的静态类型创建新异常，还可能丢掉原异常的派生部分。

原书对无法处理的内存耗尽调用 `std::terminate()`。
这是该应用选择结束执行，不代表通用库遇到分配失败都应该退出。
资源清理由负责管理资源的对象完成，少写只为了清理而存在的 catch。

先写清对象必须满足的条件，再检查每个构造、修改和清理操作是否遵守它们。
这样能具体判断实现对不对，而不只是笼统说对象安全。

## 4.4 错误处理方式的选择（Error-Handling Alternatives）

来源：书内第 47—48 页；PDF 第 60—61 页。

函数做不完任务又无法补救时，要告诉调用者失败，或者按应用规定结束执行。
异常用于报告这样的错误，不用于返回普通成功结果。
异常负责带出错误，构造和析构负责把资源管好。

| 报告方式 | 典型含义 |
|---|---|
| 抛出异常 | 函数做不完任务，让知道怎样补救的上层处理 |
| 返回错误指示 | 调用者检查返回结果，立即决定下一步 |
| 终止程序 | 无法恢复，或系统约定依靠重启恢复 |

返回一个普通值通常比抛出同一个值便宜。
但处理一次失败还包括怎样把错误传到上层、怎样清理和恢复。
只比较一次 throw 与 return 的耗时，不能说明整套处理方式哪种更快。

下例用 C++23 的 `std::expected` 补充展示错误码接口。
原书本节讨论错误处理策略，没有使用此类型。
`std::expected` 一次保存成功结果或错误中的一种，调用者先检查是否成功再读取。

示例最低标准：C++23。

源码：[04_04_expected_results_and_exception_propagation_cpp23.cpp](../examples/04_error_handling/04_04_expected_results_and_exception_propagation_cpp23.cpp)。

```cpp
/*
文件：examples/04_error_handling/04_04_expected_results_and_exception_propagation_cpp23.cpp
示例：expected 输入解析与上层异常边界
作用：把 42 和 many 解析成整数或 ParseError；必须拿到整数的上层任务在失败时改为抛出异常。
知识点：
  - C++23 expected 保存成功值或错误，读取前要先检查当前是哪一种。
  - from_chars 用错误码报告解析失败，结束指针说明读到了哪里。
  - 解析函数返回错误，上层函数无法继续时抛出异常，main 再处理这个异常。
背景与标准：
  对应《A Tour of C++》第三版 §4.4；书内第 47 页。
  教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++23。
*/

#include <cassert>

import std;

enum class ParseError { invalid, out_of_range };

// 解析完整的十进制 int，负数也可接受；用 expected 返回成功值、格式错误或超范围错误。
std::expected<int, ParseError> parse_count(std::string_view input) {
    int result = 0;
    const auto parsed = std::from_chars(input.data(), input.data() + input.size(), result);
    if (parsed.ec == std::errc::result_out_of_range) return std::unexpected(ParseError::out_of_range);

    // 即使已有数字前缀也要求消耗全部字符，避免把尾随文本静默当成成功。
    if (parsed.ec != std::errc{} || parsed.ptr != input.data() + input.size()) {
        return std::unexpected(ParseError::invalid);
    }

    return result;
}

// 这个函数必须拿到整数，解析失败就抛出 runtime_error，由调用者处理。
int load_required_count(std::string_view input) {
    const auto result = parse_count(input);
    if (!result) throw std::runtime_error{"required count unavailable"};

    // 只有保存成功值时才能用 *result，上面的检查已排除失败情况。
    return *result;
}

// 这里不处理解析失败，load_required_count 抛出的异常继续交给调用者。
int plan_work(std::string_view input) { return load_required_count(input); }

int main() {
    const auto good = parse_count("42");
    const auto bad = parse_count("many");

    assert(good && *good == 42 && !bad);

    std::cout << "value=" << *good << " invalid=" << std::boolalpha
              << (bad.error() == ParseError::invalid) << '\n';

    try { std::cout << plan_work("many") << '\n'; }
    catch (const std::runtime_error& error) { std::cout << "task " << error.what() << '\n'; }
}
```

实际输出：

```text
value=42 invalid=true
task required count unavailable
```

原书列出以下错误码适用条件。

| 条件 | 例子或原因 |
|---|---|
| 失败属于正常预期 | 文件不存在或权限不足，打开可能失败 |
| 直接调用者能处理 | 调用后立即采用备用路径 |
| 并行任务需辨认失败者 | 返回带任务身份的失败结果 |
| 系统内存极少 | 支持异常也需要空间，可能挤占系统必需功能的存储 |

原书列出以下异常适用条件。

| 条件 | 例子或原因 |
|---|---|
| 错误罕见，容易漏查 | 如忽略 `printf` 的失败返回值 |
| 直接调用者无法恢复 | 分配失败或网络中断要交给更上层处理 |
| 下层新增错误类型 | 改用远程资源或多线程，上层尚不了解新错误 |
| 没有合适的错误码通道 | 构造函数不能返回错误码，运算符也不便另外返回状态 |
| 返回路径变复杂或昂贵 | 结果加错误状态可能导致输出参数或全局状态 |
| 恢复依赖多次调用结果 | 上层要记住之前做了什么，再按顺序撤销 |
| 错误来自回调 | 直接调用者可能不知道实际执行了哪一个函数 |
| 错误要求撤销操作 | 利用对象退出作用域时的析构，完成对应清理 |

原书列出以下终止适用条件。

| 条件 | 例子或原因 |
|---|---|
| 无法恢复 | 部分系统无法从内存耗尽恢复 |
| 恢复策略就是重启 | 遇到较大失败后重启线程、进程或计算机 |

`terminate`、`exit`、`abort` 结束程序的方式和清理规则不同。
不能把它们当成正常异常展开，也不能假定它们都会析构局部对象。

异常逃出 `noexcept` 边界会调用 `std::terminate()`。
这一点在 §4.5.3 用单独进程验证。

有些应用不能接受无条件终止。
通用库应把恢复决策交给调用者。
不能因为某错误难处理，就随意给库函数加 `noexcept`。

同一个错误可能同时符合几项条件，程序改动后合适的处理方式也会变。
原书建议：无法明确选择时，优先异常。
它能把错误交给较远的调用者，沿途不必每层都重复检查并返回错误码。

错误码和异常都有适用场景。
正确处理复杂错误时，异常不一定比重复检查错误码慢。
让对象自动清理资源，异常处理才容易维护；不必在每个调用层都包一层 try。

## 4.5 断言（Assertions）

来源：书内第 48—49 页；PDF 第 61—62 页。

原书策略直接抛枚举错误码，日志输出到 `cerr`：

```cpp
// 片段：已 import std;，并使用 using namespace std;。
enum class Error_action { ignore, throwing, terminating, logging };
constexpr Error_action default_Error_action = Error_action::throwing;
enum class Error_code { range_error, length_error };
string error_code_name[]{"range error", "length error"};

template<Error_action action = default_Error_action, class C>
constexpr void expect(C cond, Error_code x)
{
    if constexpr (action == Error_action::logging)
        if (!cond())
            std::cerr << "expect() failure: " << int(x) << ' '
                      << error_code_name[int(x)] << '\n';
    if constexpr (action == Error_action::throwing)
        if (!cond()) throw x;
    if constexpr (action == Error_action::terminating)
        if (!cond()) terminate();
}
```

错误码要使用表中列出的枚举项，不能传任意整数转换来的值。原书调用形式是
`expect([i,this] { return 0<=i && i<size(); }, Error_code::range_error);`，
随后才返回 `elem[i]`。
下面是补充：采用项目类型名、专用异常 `ExpectError` 和可计数条件。
它把直接抛枚举改成抛 ExpectError，也改了日志输出位置，因此不是原策略的逐字版本。

测试时想多检查，部署时可能想减少一部分检查。
C++23 还没有统一的标准契约断言写法来集中管理这些要求。
原书把处理方式作为编译时参数，让不同版本在检查失败后采取不同动作。

| 策略 | 条件失败后的动作 |
|---|---|
| `ignore` | 不调用传入的条件函数，也不执行失败动作 |
| `throwing` | 抛出异常，交给上层处理 |
| `terminating` | 调用 `std::terminate()` |
| `logging` | 记录错误，继续返回 |

先理解一次普通调用：`expect(条件函数, 错误码)`。
它执行条件函数；结果为 `true` 就正常返回，结果为 `false` 就默认抛异常。
在数组示例中，条件是“下标非负，并且小于数组大小”。检查通过后，才读取元素。

再看 `<...>`：`expect<ErrorAction::logging>(条件函数, 错误码)` 改为打印错误。
这里的 `action` 是模板参数，编译时确定；不是程序运行时传入的普通参数。
`if constexpr` 根据这个参数选择代码。条件是否成立，通常仍要运行时调用 lambda 才知道。
因此，这里的“编译期选择”不同于 `static_assert` 的“编译期检查条件”。

为什么传 lambda，而不是直接传 `bool`？直接传比较结果，会在进入函数前完成比较。
传 lambda 可以把比较推迟到 `condition()` 时执行，让 `ignore` 连比较也省掉。
准备实参和初始化参数仍会发生；不要把必要操作放进可以被省掉的条件函数中。

建议按以下顺序阅读完整代码：

1. 看 `main` 最后的数组例子，理解“先检查，再访问”。
2. 看 `expect`，理解条件为 `false` 时如何选择处理动作。
3. 看 `main` 前半部分的计数演示；辅助异常类可以最后再看。

下面的 `assert` 只用于核对示例结果；自定义检查函数是 `expect`，两者各自独立。

示例使用 C++23 的 `import std`；模板与 lambda 部分最低需要 C++17。

源码：[04_05_compile_time_assertion_policies.cpp](../examples/04_error_handling/04_05_compile_time_assertion_policies.cpp)。

```cpp
// 文件：examples/04_error_handling/04_05_compile_time_assertion_policies.cpp
// 主题：检查条件不成立时，选择如何处理。
// 四种处理方式：ignore 不检查；logging 打印后返回；throwing 抛异常；terminating 终止程序。
// “编译期选择”指处理方式在编译时确定；条件本身通常在运行时检查。
//
// 建议阅读顺序：
// 1. 先看 main 最后的数组下标检查：检查通过，才读取元素。
// 2. 再看 expect：调用条件函数，条件为 false 时执行所选动作。
// 3. 最后看 main 前半部分：比较不同动作，并统计条件函数调用了几次。
// error_name 和 ExpectError 只负责提供错误信息，可以稍后再看。
//
// 对应《A Tour of C++》第三版 §4.5；书内第 48 页。
// 教程运行补充：保留原书的检查意图，增加异常类、调用计数及运行输出。
// 原书片段与补充差异见 docs/04-error-handling.md。
// 最低标准：C++23（import std）；不含模块导入时的运行补充最低标准为 C++17。

#include <cassert>

import std;

// action 回答“检查失败怎么办”；code 回答“发生了什么错误”。
enum class ErrorAction { ignore, throwing, terminating, logging };

enum class ErrorCode { range_error, length_error };

// 调用 expect(...) 时不写 <...>，默认选择抛异常。
constexpr ErrorAction kDefaultAction = ErrorAction::throwing;

// 辅助函数：把本例的两个错误码转换成可打印的文字。
const char* error_name(ErrorCode error) {
    return error == ErrorCode::range_error ? "range error" : "length error";
}

// 辅助异常类：what() 提供文字说明，code() 提供错误码。
// 这部分是教程补充；原书直接抛出枚举错误码。
class ExpectError : public std::runtime_error {
public:
    explicit ExpectError(ErrorCode code) : std::runtime_error{error_name(code)}, code_{code} {}

    ErrorCode code() const noexcept { return code_; }

private:
    ErrorCode code_;
};

// expect 接收两个参数：condition 是一个可调用的检查函数，code 是失败时的错误码。
// 传入函数而非已经算好的 bool，才能让 ignore 连条件计算也省掉。
// 模板参数 action 用 <...> 指定；Condition 类型由传入的 lambda 自动推导。
// 例如 expect<ErrorAction::logging>(条件函数, 错误码) 选择打印日志。
template<ErrorAction action = kDefaultAction, class Condition>
void expect(Condition condition, ErrorCode code) {
    if constexpr (action != ErrorAction::ignore) {
        // if constexpr（C++17）按模板参数选择代码；ignore 版本不调用 condition。
        // 注意：构造和传递 condition 参数仍会发生，只省掉函数体的执行。
        // condition() 在这里执行检查：true 正常返回，false 才处理失败。
        if (!condition()) {
            // 下面三个 if constexpr 根据 action 选择一种动作。
            // 抛异常会离开函数；terminate 会终止程序；打印日志后正常返回。
            if constexpr (action == ErrorAction::throwing) throw ExpectError{code};
            if constexpr (action == ErrorAction::terminating) std::terminate();
            if constexpr (action == ErrorAction::logging) std::cout << "logged " << static_cast<int>(code) << ' ' << error_name(code) << '\n';
        }
    }
}

int main() {
    int evaluations = 0;

    // 以下计数只是为了展示“有没有执行条件函数”，不是实际业务检查。
    // [&evaluations] 借用计数变量；每次调用 lambda 加一，然后返回 false。
    // 创建或复制这个 lambda 不会执行它的函数体。
    const auto false_condition = [&evaluations] { ++evaluations; return false; };
    // 第一次：选择 ignore，不调用 false_condition，所以计数仍为 0。
    expect<ErrorAction::ignore>(false_condition, ErrorCode::range_error);

    assert(evaluations == 0);

    std::cout << "ignored evaluations=" << evaluations << '\n';

    // 第二次：选择 logging，调用条件后得到 false，打印错误；计数变为 1。
    expect<ErrorAction::logging>(false_condition, ErrorCode::range_error);

    // 第三次：省略 <...>，使用默认 throwing；计数变为 2，异常由 catch 接住。
    try { expect(false_condition, ErrorCode::length_error); }
    catch (const ExpectError& error) {
        assert(error.code() == ErrorCode::length_error);
        std::cout << "thrown " << error.what() << '\n';
    }

    // 第四次：选择 terminating，但条件返回 true，检查通过，所以不会终止程序。
    // 这个 lambda 没有修改 evaluations；计数仍为 2。
    expect<ErrorAction::terminating>([] { return true; }, ErrorCode::range_error);

    assert(evaluations == 2);

    std::cout << "evaluations=" << evaluations << '\n';

    // 实际用途：读取数组元素之前，先检查下标范围。
    std::array<int, 2> values{4, 9};
    int index = 1;

    // [index, &values] 复制下标、借用数组；lambda 调用时才计算范围条件。
    // && 先检查 index >= 0；满足后才转成 size_t，与数组大小比较。
    // 当前 index 为 1，检查通过，下面读取 values[1] 得到 9。
    // 若下标无效，默认 throwing 会抛异常，阻止后面的读取（这里没有 catch）。
    // 若改成 logging 或 ignore，失败后仍会继续读取，不能保证下标安全。
    expect([index, &values] { return index >= 0 && static_cast<std::size_t>(index) < values.size(); }, ErrorCode::range_error);

    std::cout << "checked element=" << values[static_cast<std::size_t>(index)] << '\n';
}
```

实际输出：

```text
ignored evaluations=0
logged 0 range error
thrown length error
evaluations=2
checked element=9
```

这里以专用异常类携带错误码，替代原例直接抛枚举。
名称映射区分范围错误和长度错误。
日志写到标准输出，便于与相邻输出逐项核对。

原书写 `[i,this] { return 0<=i && i<size(); }`。
`this` 捕获提供当前对象，`i` 捕获提供待检查下标。

每次调用最多对条件求值一次；默认策略由一个常量控制。
本例的计数验证了忽略策略不会调用条件函数。

把策略切换为日志或忽略，不会使越界访问变得安全。
若失败后仍继续执行下标访问，可能触发未定义行为。

只有关闭检查后程序仍能满足后续操作要求，才适合使用可忽略的检查。
用户输入等可能真的失败的检查不能这样省略。

集中控制检查行为，便于切换部署策略，无需逐处搜索散落的 `if`。
还可用 C++20 的 `std::source_location` 改善位置诊断。
本节只保留原方案所需的错误名称与动作。

### 4.5.1 运行时断言 assert()（assert()）

来源：书内第 49—50 页；PDF 第 62—63 页。

原书的最小断言片段是：

```cpp
#include <cassert> // assert 是宏，标准库命名模块不导出该宏。
void f(const char* p)
{
    assert(p != nullptr);
    // 只有调用者保证 p 有效，后续使用才成立。
}
```

下面用一次计数加一演示核心规则：**先执行必须做的动作，再用 assert 检查结果。**
定义 `NDEBUG` 后，`assert` 的条件也不再执行，所以不能把加一动作藏在 `assert` 中。
字符串长度是另一个检查对象：无论是否开启断言，合法字符串 "C++" 的长度都应为 3。

`assert` 是 `<cassert>` 提供的调试宏。
条件为假时，程序输出错误诊断并终止执行。
是否启用由 `NDEBUG` 宏决定，与构建名称本身无关。

在包含 `<cassert>` 时定义 `NDEBUG`，检查就会被移除。
条件表达式也不求值。
因此，程序必须执行的动作不能只写在 `assert` 中。

示例最低标准：C++11。

源码：[04_05_01_debug_assertions_without_required_side_effects.cpp](../examples/04_error_handling/04_05_01_debug_assertions_without_required_side_effects.cpp)。

```cpp
// 对应《A Tour of C++》第三版 §4.5.1，书内第 49 页。
// 教程运行补充：原书断言片段见对应文档，这里用计数演示关闭断言后的行为。
// 本例要点：先完成程序必须做的动作，再用 assert 检查结果。
// 定义 NDEBUG 后，assert(...) 连括号内的表达式都不执行。
// 因此不能把 ++increments 这类必须执行的动作只写在 assert 里。
// 最低标准：C++23（import std）；不含模块导入时的运行补充最低标准为 C++11。

#include <cassert>

import std;

// text 可以指向空字符串 ""，但不能是 nullptr，且必须指向有效的、以 '\0' 结尾的字符串。
// strlen 计算 '\0' 之前的字节数；"C++" 的长度是 3，空字符串的长度是 0。
std::size_t checked_length(const char* text) {
    // 开启断言时检查指针是否为 nullptr；失败会终止程序，不是抛出异常。
    // 定义 NDEBUG 后，这个检查完全不执行，后面的 strlen 仍会执行。
    // 因此调用者仍需保证 text 有效；断言也不能判断一个非空指针是否指向合法字符串。
    assert(text != nullptr);

    return std::strlen(text);
}

int main() {
    int increments = 0;
    // 用计数加一模拟程序必须完成的动作：无论是否定义 NDEBUG，都要执行。
    ++increments;

    // 只检查已经得到的结果；即使删掉断言，前面的加一也已完成。
    // 不写 assert(++increments == 1)，否则关闭断言时连加一动作也会消失。
    assert(increments == 1);

    const auto length = checked_length("C++");
    // 这是普通 if，不受 NDEBUG 控制；用它确认两种模式下都得到 length=3、increments=1。
    if (length != 3 || increments != 1)
        return 1;
#ifdef NDEBUG
    std::cout << "assert enabled=false\n";
#else
    std::cout << "assert enabled=true\n";
#endif

    std::cout << "length=" << length << " increments=" << increments << '\n';
}
```

实际输出：

```text
assert enabled=true
length=3 increments=1
```

同一源文件还以 `-DNDEBUG` 编译并运行。
输出如下，必要的递增操作仍然执行。

```text
assert enabled=false
length=3 increments=1
```

### 为什么不写 assert(++increments == 1)

下面是独立的错误写法对照。它能编译，但会因为是否定义 `NDEBUG` 而改变计数结果：

```cpp
// 逻辑错误：必须执行的递增藏在 assert 中，关闭断言后不再加一。
// 独立补充程序；最低标准 C++98。
#include <cassert>
#include <iostream>

int main()
{
    int increments = 0;
    assert(++increments == 1);
    std::cout << "increments=" << increments << '\n';
}
```

| 构建方式 | 输出 | 原因 |
|---|---|---|
| 没有定义 NDEBUG | `increments=1` | 计算断言条件时执行了 ++increments |
| 定义 NDEBUG | `increments=0` | 整个断言不执行，计数没有增加 |

正式示例把这两件事分开：`++increments` 完成动作，`assert(increments == 1)` 只检查结果。
所以正式示例在两种模式下都输出 `increments=1`。
“副作用”在这里就是修改计数；同样不能把必须执行的读取、保存等操作只放进断言。

`assert` 适合检查内部假设，但处理策略比较简单。
外部输入可能失败时，要提供实际的错误处理路径。
即使关闭 assert，调用者仍要满足函数要求，例如传入有效的零结尾字符串。
空字符串 "" 可以传入；nullptr 或指向无效内存的指针不是合法字符串。
assert 只判断指针是否为 nullptr，不会验证其他内存是否合法。

### 4.5.2 静态断言（Static Assertions）

来源：书内第 50 页；PDF 第 63 页。

原书先写 `static_assert(4<=sizeof(int), "integers are too small")`，
再用两个速度对照编译期与运行期条件：

```cpp
// 编译错误：speed 是运行时形参，不能用于 static_assert 条件。
constexpr double C = 299792.458; // km/s。
void f(double speed)
{
    constexpr double local_max = 160.0 / (60 * 60);
    static_assert(speed < C, "can't go that fast");
    static_assert(local_max < C, "can't go that fast");
}
```

去掉第一条断言后，第二条可合法编译。
下面补充泛型的 integral 条件；这个模板不是原书原例。

能够在编译期发现的问题，通常应尽早检查。
`static_assert` 从 C++11 起检查常量表达式。
条件为假时，程序不通过编译，并产生诊断消息。

| 写法 | 规则 |
|---|---|
| `static_assert(condition, "message");` | 条件要能在编译时算出，失败时显示消息 |
| `static_assert(condition);` | C++17 起允许省略消息 |
| 检查运行时参数 | 参数不是常量表达式，不能作为检查条件 |

类型系统和接口约束已经能发现许多编译期错误。
静态断言可进一步检查类型大小、常量关系和泛型条件。

示例最低标准：C++20。

源码：[04_05_02_static_assertions_and_generic_type_requirements.cpp](../examples/04_error_handling/04_05_02_static_assertions_and_generic_type_requirements.cpp)。

```cpp
/*
文件：examples/04_error_handling/04_05_02_static_assertions_and_generic_type_requirements.cpp
示例：编译期断言与模板整数类型要求
作用：在编译时检查速度关系、整数范围和 twice 的参数类型，再计算 21 的两倍。
知识点：
  - static_assert 的条件必须能在编译时算出，条件为假就编译失败。
  - 这里要求特定整数宽度，不代表所有 C++ 实现都用相同大小的整数。
  - std::integral 检查是否为整数类型，不检查某个输入相加会不会超出范围。
背景与标准：
  对应《A Tour of C++》第三版 §4.5.2；书内第 50 页。
  教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20。
*/

import std;

constexpr double kLightSpeed = 299792.458; // 单位 km/s。
constexpr double kLocalLimit = 160.0 / (60 * 60);

static_assert(kLocalLimit < kLightSpeed, "local limit exceeds light speed");
static_assert(sizeof(int) >= 4, "integers are too small"); // 这是程序的要求，并非所有 C++ 实现都保证满足。
static_assert(std::numeric_limits<unsigned>::digits >= 16); // C++17 可省略消息。

// T 必须是整数类型，有符号加法不能超出结果类型的范围；本例只检查输入 21。
template<class T>
constexpr T twice(T value) {
    // 编译器实例化这个函数模板后才检查此处；它不是参与重载决议的 requires。
    static_assert(std::integral<T>, "twice requires an integral type");

    return value + value;
}

int main() {
    static_assert(twice(21) == 42);

    std::cout << "static checks passed; twice=" << twice(21) << '\n';
}
```

实际输出：

```text
static checks passed; twice=42
```

示例的速度单位均为 `km/s`。
`160 km/h` 换算为 `160.0/(60*60) km/s`。
两个量都是常量，可以在编译期比较。

`sizeof(int) >= 4` 是示例程序的要求。
C++ 标准并不保证每种实现的 `int` 至少四字节。
不符合要求的实现会得到消息 `integers are too small`。

concepts 是 C++20 用来检查类型和表达式是否符合要求的编译期条件，也可放进 static_assert。
例如，integral 检查参数是否为整数类型，不检查某个整数值有多大。
类型通过检查，不代表任意运行时输入相加都不会超出范围。

```cpp
// 编译错误：运行时形参不能作为 static_assert 的常量条件。
void test_speed(double speed) {
    static_assert(speed < 299792.458, "speed is runtime");
}
```

该片段已补齐上下文，并验证编译失败。
常量条件为假的错误也已验证。

绑定数量不匹配的错误同样经过验证，见 §3.4.5。
危险访问仅作说明，没有执行。

### 4.5.3 noexcept（noexcept）

来源：书内第 50—51 页；PDF 第 63—64 页。

原书的函数与填充区间原样为：

```cpp
// 边界错误：带检查的 Vector::operator[] 会拒绝 v[sz]；异常逃出时终止。
// 片段：Vector 与 iota 已声明；不执行越界／终止路径。
void user(int sz) noexcept
{
    Vector v(sz);
    iota(&v[0], &v[sz], 1);
}
```

若改用未经检查的元素访问，构造尾后引用也不能作为通用合法写法。
下面的补充程序用标准容器起止迭代器保持 `1,2,3,...` 填充意图。

C++11 的 `noexcept` 声明要求函数不能把未处理的异常带给调用者。
函数内部仍可以执行会抛异常的操作，只要在内部处理好。
如果异常没有被处理就离开函数，会调用 `std::terminate()`。

`noexcept(expression)` 在编译时检查整个表达式有没有可能抛出异常。
不仅检查被调用的函数，还检查参数构造、转换和临时对象析构。
所以，一个函数声明了 `noexcept`，不代表构造参数并调用它的整个表达式也满足 `noexcept`。

这项查询不会执行表达式，也不能证明实现绝对不会产生异常。

示例最低标准：C++17。

源码：[04_05_03_noexcept_boundaries_and_safe_iota_ranges.cpp](../examples/04_error_handling/04_05_03_noexcept_boundaries_and_safe_iota_ranges.cpp)。

```cpp
/*
文件：examples/04_error_handling/04_05_03_noexcept_boundaries_and_safe_iota_ranges.cpp
示例：noexcept 传播边界与尾后迭代器
作用：把三项容器填成 1、2、3，检查 noexcept 并演示内部 catch；传入 --terminate 时观察进程以状态 72 结束。
知识点：
  - noexcept 函数内部可以抛异常，但异常没处理就离开函数时会调用 terminate。
  - noexcept 表达式只在编译时检查可能抛异常的情况，不执行被查询的调用。
  - iota 用 begin 和 end 指定要写的范围；_Exit 结束进程，不做正常退出清理。
背景与标准：
  对应《A Tour of C++》第三版 §4.5.3；书内第 50 页。
  教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++17。
*/

#include <cassert>

import std;

// 本例的长度只有 3；noexcept 不检查数值范围，不能保证任意长度都能装进 int。
int safe_size(const std::vector<int>& values) noexcept { return static_cast<int>(values.size()); }

void fail_task() { throw std::runtime_error{"task failed"}; }

// 不处理 fail_task 的异常；它离开 noexcept 函数时会调用 terminate，函数不会正常返回。
void fatal_boundary() noexcept { fail_task(); }

// 在函数内处理这次 runtime_error；仍有异常没处理就离开函数时会调用 terminate。
void recovered_boundary() noexcept {
    try { fail_task(); }
    catch (const std::runtime_error&) { std::cout << "handled inside noexcept\n"; }
}

int main(int argc, char* argv[]) {
    if (argc == 2 && std::string_view{argv[1]} == "--terminate") {
        std::set_terminate([] {
            std::cerr << "terminate handler\n";
            std::_Exit(72); // 用单独进程验证终止边界；这里不保证展开整个栈。
        });

        // 此调用不会返回到 main 的普通路径；处理器选择以状态 72 结束整个进程。
        fatal_boundary();
    }

    std::vector<int> values(3);
    std::iota(values.begin(), values.end(), 1); // 迭代器提供尾后位置，不访问 values[size()]。

    static_assert(noexcept(safe_size(values)));
    static_assert(!noexcept(fail_task()));
    assert(safe_size(values) == 3 && values.at(2) == 3);

    std::cout << "noexcept size=" << std::boolalpha << noexcept(safe_size(values)) << '\n';
    std::cout << "iota=" << values.at(0) << ',' << values.at(1) << ',' << values.at(2) << '\n';

    recovered_boundary();
}
```

实际输出：

```text
noexcept size=true
iota=1,2,3
handled inside noexcept
```

原书用 `iota(&v[0], &v[sz], 1)` 说明填入连续整数。
若下标操作会检查范围，`v[sz]` 本身就会抛出异常。

取地址并不会绕过调用下标函数的过程。
空容器中的 `v[0]` 也不能作为合法元素使用。

示例使用 `begin()`、`end()` 表达半开区间。
尾后迭代器可以作结束标记，不能解引用。
这样仍然填入连续整数，但不把 end 指向的位置当成实际元素访问。

为验证真正的边界行为，单独运行终止分支。
示例安装自定义处理器，输出消息后以状态码 72 结束进程。
这会结束进程，不能按普通函数返回理解，也不保证结束前把所有局部对象析构完。

```bash
build/modules/bin/04_05_03_noexcept_boundaries_and_safe_iota_ranges --terminate
```

实际标准错误输出：

```text
terminate handler
```

退出状态：72。

随意添加 `noexcept` 会把可恢复异常变成致命错误。
如果异常不能交给调用者，就要说明在函数内怎样处理，或者怎样用错误码报告失败。
这种设计的成本可能更高，必须结合 §4.4 的条件选择。

## 4.6 建议（Advice）

来源：书内第 51—52 页；PDF 第 64—65 页。

| 原序号 | 建议 | 原书关联 |
|---|---|---|
| 1 | 无法完成分配给函数的任务时，抛出异常。 | §4.4；CG: E.2 |
| 2 | 用异常报告失败，用返回值带回正常结果。 | §4.4；CG: E.3 |
| 3 | 打开文件失败或迭代结束可能是正常预期事件。 | §4.4 |
| 4 | 直接调用者能够处理失败时，使用错误码。 | §4.4 |
| 5 | 错误要交给多层调用之外的上层处理时，抛出异常。 | §4.4 |
| 6 | 无法明确选择错误码或异常时，优先异常。 | §4.4 |
| 7 | 在设计初期明确错误处理策略。 | §4.4；CG: E.12 |
| 8 | 用有名字、能保存错误信息的异常类型，避免只抛整数等内置值。 | §4.2 |
| 9 | 不要在每个函数中捕获每一种异常。 | §4.4；CG: E.7 |
| 10 | 异常类型不必继承标准库异常类。 | §4.3 |
| 11 | 让管理资源的对象在析构时清理，少写只为了删除资源的 try 块。 | §4.2、§4.3；CG: E.6 |
| 12 | 构造函数设置正确的成员状态，达不到对象要求就抛出异常。 | §4.3；CG: E.5 |
| 13 | 先写清有效对象必须满足的条件，再决定失败后怎样保持这些条件。 | §4.3；CG: E.4 |
| 14 | 可在编译期检查的条件，通常在编译期检查。 | §4.5.2；CG: P.4、P.5 |
| 15 | 集中选择断言失败后记录、抛出还是终止，不在每处重复决定。 | §4.5 |
| 16 | concepts 在编译时检查类型和表达式，也可以放进静态断言。 | §4.5.2 |
| 17 | 函数要求异常不得逃出时，声明 noexcept。 | §4.4；CG: E.12 |
| 18 | 不要未经分析就添加 noexcept。 | §4.5.3 |

下例由 `unique_ptr` 负责删除 `Job`，`main` 知道怎样报告失败，所以只在 `main` 中捕获异常。

示例最低标准：C++14。

源码：[04_06_invariants_and_raii_at_exception_boundaries.cpp](../examples/04_error_handling/04_06_invariants_and_raii_at_exception_boundaries.cpp)。

```cpp
/*
文件：examples/04_error_handling/04_06_invariants_and_raii_at_exception_boundaries.cpp
示例：任务不变式与异常边界的自动资源释放
作用：让 unique_ptr 创建工作量为 2 的 Job，再主动抛出工作失败，观察 Job 先释放、main 后捕获。
知识点：
  - Job 只接受正工作量，否则创建失败并抛出异常。
  - unique_ptr 离开作用域时负责删除 Job，异常导致退出也一样。
  - 发现错误、释放资源、处理错误可以由不同函数分别完成。
背景与标准：
  对应《A Tour of C++》第三版 §4.6；书内第 51 页。
  教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++14。
*/

#include <cassert>

import std;

// Job 创建成功后工作量一定大于零；units 非正就抛出 invalid_argument。
class Job {
public:
    explicit Job(int units) : units_{units} {
        if (units <= 0) throw std::invalid_argument{"nonpositive job size"};
        std::cout << "acquire job\n";
    }

    ~Job() { std::cout << "release job\n"; }

    Job(const Job&) = delete;
    Job& operator=(const Job&) = delete;

    int units() const noexcept { return units_; }

private:
    int units_;
};

// 创建一个 Job 并由本地 unique_ptr 管理，随后抛出工作失败；退出函数时先删除 Job。
void work() {
    auto job = std::make_unique<Job>(2); // unique_ptr 负责删除 Job，不用在 catch 中再写 delete。

    assert(job->units() == 2);

    // 因异常退出时先析构 unique_ptr，它删除 Job，之后 main 才进入 catch。
    throw std::runtime_error{"work incomplete"};
}

int main() {
    try { work(); }
    catch (const std::runtime_error& error) { std::cout << "boundary " << error.what() << '\n'; }
}
```

实际输出：

```text
acquire job
release job
boundary work incomplete
```

本章完整示例均以常见警告及 `-Werror` 编译运行。
错误片段已补齐上下文并验证编译失败；未执行未定义行为。
分配失败使用注入，没有申请巨量内存；终止分支单独验证。
