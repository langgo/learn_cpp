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

错误处理涉及语言机制，也涉及编程方法、工具和约定。
应先用类型系统减少程序能表达的错误状态。
用户定义类型和算法比裸整数、条件语句更能表达任务的含义。

例如，字符串、映射和线程分别表达不同的对象。
排序、查找和绘图算法也应接受与任务匹配的类型。
这些抽象降低误用机会，并让编译器发现更多错误。

例如，类型约束可以阻止把对话框传给树遍历算法。

运行时错误的检测位置常与恢复位置不同。
程序变大或大量使用库时，需要一致的错误处理策略。
应在设计初期明确错误分类和处理边界。

下面用 `SeatCount` 拒绝负值，调用边界负责恢复。
需要席位数量的函数以这个类型为参数，就不能直接接受任意整数。

示例最低标准：C++11。

源码：[04_01_domain_types_and_error_boundaries.cpp](../examples/04_error_handling/04_01_domain_types_and_error_boundaries.cpp)。

```cpp
// 对应《A Tour of C++》第三版 §4.1；书内第 43 页。
// 教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11。。
#include <cassert>
import std;

class SeatCount {
public:
    explicit SeatCount(int value) : value_{value} {
        if (value < 0) throw std::invalid_argument{"negative seat count"};
    }
    int value() const noexcept { return value_; }
private:
    int value_;
};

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
用输出观察已经构造的对象如何逆序析构。

库实现者能检测越界，却不知道应用希望怎样恢复。
调用者也难以在每个访问点可靠预防错误。
异常把检测点与处理点分开。

下标访问先检查有效区间，失败时抛出 `std::out_of_range`。它来自 `<stdexcept>`，标准容器的部分检查接口也使用它。
本例的下标操作会自行检查范围；这不意味着标准 `vector::operator[]` 也会自动检查。

`throw` 把控制权转交给匹配异常类型的处理器。
处理器位于直接或间接调用者中的 `catch` 子句。
`try` 块只包围需要在该位置处理异常的操作。

示例最低标准：C++11。

源码：[04_02_range_exceptions_and_stack_unwinding.cpp](../examples/04_error_handling/04_02_range_exceptions_and_stack_unwinding.cpp)。

```cpp
// 对应《A Tour of C++》第三版 §4.2；书内第 44 页。
// 教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11。。
#include <cassert>
import std;

class Samples {
public:
    explicit Samples(std::vector<double> values) : values_{std::move(values)} {}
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
    explicit ScopeNotice(const char* name) : name_{name} { std::cout << "enter " << name_ << '\n'; }
    ~ScopeNotice() { std::cout << "leave " << name_ << '\n'; }
    ScopeNotice(const ScopeNotice&) = delete;
    ScopeNotice& operator=(const ScopeNotice&) = delete;
private:
    const char* name_;
};

void compute(Samples& samples) {
    ScopeNotice scope{"compute"};
    samples[3] = 99;
    std::cout << "unreachable\n";
}
void forward(Samples& samples) {
    ScopeNotice scope{"forward"};
    compute(samples); // 不能恢复的中间函数不设置 catch。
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

按 `const` 引用捕获异常，避免复制和对象切片。
`what()` 返回检测点提供的诊断消息。

只捕获当前层次能够处理的异常。
无法恢复的中间函数让异常继续传播即可。

RAII 用构造函数取得资源，用析构函数释放资源。
它让正常路径和异常路径采用相同的资源管理方式。
不需要为了释放资源而在每层加入 `try` 块。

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
它以注入代替实际十亿元素分配，补充零长度与自定义异常。

前置条件（precondition）规定函数调用前必须满足的条件。
下标的前置条件是 `0 <= index && index < size`。
区间 `[a,b)` 包含左端点，排除右端点。

类不变式（invariant）是对象处于有效状态时必须满足的条件。
例如，缓冲区大小非负，元素存储与记录的大小一致。
只在注释中描述这些条件，并不能保证它们成立。

构造函数负责建立不变式。
成员函数正常退出时，要保持对象的不变式。

成员函数异常退出后，仍存活对象的状态也需符合异常安全契约。
`class` 语法不会自动保证不变式或异常安全。
这些保证需要由类型及其成员函数的实现来建立。

基本异常保证要求对象仍满足不变式，且不泄漏资源。
对象有效不等于保持调用前的值。
强异常保证则要求失败时保持原状态。

函数设计也应明确前置条件，并考虑哪些需要检查。
对多数应用而言，检查成本低的不变式有助于及时发现错误。

示例最低标准：C++11。

源码：[04_03_constructor_invariants_and_rethrow.cpp](../examples/04_error_handling/04_03_constructor_invariants_and_rethrow.cpp)。

```cpp
// 对应《A Tour of C++》第三版 §4.3；书内第 45 页。
// 教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11。。
#include <cassert>
import std;

class Buffer {
public:
    explicit Buffer(int count) : values_(checked_size(count)) {}
    std::size_t size() const noexcept { return values_.size(); }
private:
    static std::size_t checked_size(int count) {
        if (count < 0) throw std::length_error{"Buffer: negative size"};
        return static_cast<std::size_t>(count); // 检查后转换，防止负值变成巨大的无符号数。
    }
    std::vector<double> values_;
};

struct AllocationFailure { int requested; }; // 异常类型不必继承 std::exception。

void construct(int count) {
    try {
        const Buffer buffer{count};
        std::cout << "buffer size=" << buffer.size() << '\n';
    } catch (const std::length_error&) {
        std::cout << "local length error\n";
        throw; // 保留正在处理的异常类型与对象。
    }
}

int main() {
    try { construct(-27); }
    catch (const std::length_error& error) { std::cout << "outer " << error.what() << '\n'; }
    construct(0);
    construct(10);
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

自定义异常可以携带请求大小等信息。
它不必继承标准库异常层次，也不应只抛一个含糊的整数。

在当前层记录失败后，`throw;` 重新抛出正在处理的异常。
这与 `throw error;` 不同，后者会抛出一个新异常。

原书对无法处理的内存耗尽调用 `std::terminate()`。
这是特定应用的决策，不是所有库都应采用的默认策略。
清理优先由 RAII 完成，减少显式的异常处理块。

明确不变式能让设计更具体，也有助于判断实现是否正确。
构造、析构和资源管理都以这些条件为基础。

## 4.4 错误处理方式的选择（Error-Handling Alternatives）

来源：书内第 47—48 页；PDF 第 60—61 页。

函数无法在本地恢复时，必须把失败传给调用者，或结束执行。
C++ 异常用于报告任务无法完成，不用于普通结果返回。
异常与构造、析构共同组成错误处理和资源管理机制。

| 报告方式 | 典型含义 |
|---|---|
| 抛出异常 | 当前任务不能完成，恢复可能在上层 |
| 返回错误指示 | 直接调用者按接口检查并处理失败 |
| 终止程序 | 无法恢复，或系统约定依靠重启恢复 |

返回一个普通值通常比抛出同一个值便宜。
但完整错误策略的成本，还包括传播和恢复方式。
不能只比较孤立的 `throw` 与 `return` 操作。

下例用 C++23 的 `std::expected` 补充展示错误码接口。
原书本节讨论错误处理策略，没有使用此类型。
`std::expected` 将结果或错误保存在同一个返回对象中。

示例最低标准：C++23。

源码：[04_04_expected_results_and_exception_propagation_cpp23.cpp](../examples/04_error_handling/04_04_expected_results_and_exception_propagation_cpp23.cpp)。

```cpp
// 对应《A Tour of C++》第三版 §4.4；书内第 47 页。
// 教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++23。。
#include <cassert>
import std;

enum class ParseError { invalid, out_of_range };
std::expected<int, ParseError> parse_count(std::string_view input) {
    int result = 0;
    const auto parsed = std::from_chars(input.data(), input.data() + input.size(), result);
    if (parsed.ec == std::errc::result_out_of_range) return std::unexpected(ParseError::out_of_range);
    if (parsed.ec != std::errc{} || parsed.ptr != input.data() + input.size()) {
        return std::unexpected(ParseError::invalid); // 将可预期的输入失败交给直接调用者处理。
    }
    return result;
}

int load_required_count(std::string_view input) {
    const auto result = parse_count(input);
    if (!result) throw std::runtime_error{"required count unavailable"};
    return *result; // 上层任务无法完成时，由前面的检查抛出异常，交给更上层处理。
}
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
| 系统内存极少 | 异常运行时支持会占用必要功能所需空间 |

原书列出以下异常适用条件。

| 条件 | 例子或原因 |
|---|---|
| 错误罕见，容易漏查 | 如忽略 `printf` 的失败返回值 |
| 直接调用者无法恢复 | 分配失败或网络中断需要跨多层传播 |
| 下层新增错误类型 | 改用远程资源或多线程，上层尚不了解新错误 |
| 没有合适的错误码通道 | 构造函数没有普通返回值，运算符也难附加状态 |
| 返回路径变复杂或昂贵 | 结果加错误状态可能导致输出参数或全局状态 |
| 恢复依赖多次调用结果 | 需要保存状态并组织跨步骤的撤销 |
| 错误来自回调 | 直接调用者可能不知道实际执行了哪一个函数 |
| 错误要求撤销操作 | 用作用域资源管理完成对应清理 |

原书列出以下终止适用条件。

| 条件 | 例子或原因 |
|---|---|
| 无法恢复 | 部分系统无法从内存耗尽恢复 |
| 恢复策略就是重启 | 遇到较大失败后重启线程、进程或计算机 |

`terminate`、`exit`、`abort` 的语义并不相同。
它们都不能当作普通栈展开的替代品。

异常逃出 `noexcept` 边界会调用 `std::terminate()`。
这一点在 §4.5.3 用单独进程验证。

有些应用不能接受无条件终止。
通用库应把恢复决策交给调用者。
不能因为某错误难处理，就随意给库函数加 `noexcept`。

这些条件并非完全互斥，还会随程序演进而改变。
原书建议：无法明确选择时，优先异常。
异常适合跨层传播，也能减少沿途重复检查和返回错误码的代码。

错误码和异常都有适用场景。
正确处理复杂错误时，异常不一定比重复检查错误码慢。
RAII 是可维护异常处理的基础，`try` 块不应遍布每一层。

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

错误码须为表内命名值。原书调用形式是
`expect([i,this] { return 0<=i && i<size(); }, Error_code::range_error);`，
随后才返回 `elem[i]`。
下面是补充：采用项目类型名、专用异常 `ExpectError` 和可计数条件。
它改变异常载荷与日志渠道，不能视为原策略的逐字实现。

测试时可能需要大量运行时检查，部署时则可能减少这些检查。
C++23 没有统一的标准契约断言机制来管理这些条件。
原书用编译期策略选择断言失败后的动作。

| 策略 | 条件失败后的动作 |
|---|---|
| `ignore` | 不求值条件，不执行失败动作 |
| `throwing` | 抛出异常，交给上层处理 |
| `terminating` | 调用 `std::terminate()` |
| `logging` | 记录错误，继续返回 |

`expect` 接收一个延迟执行的条件函数。
lambda 可以捕获下标和当前对象以检查边界。
`if constexpr` 在编译期只保留选定策略的分支。

示例最低标准：C++17。

源码：[04_05_compile_time_assertion_policies.cpp](../examples/04_error_handling/04_05_compile_time_assertion_policies.cpp)。

```cpp
// 对应《A Tour of C++》第三版 §4.5；书内第 48 页。
// 教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++17。。
#include <cassert>
import std;

enum class ErrorAction { ignore, throwing, terminating, logging };
enum class ErrorCode { range_error, length_error };
constexpr ErrorAction kDefaultAction = ErrorAction::throwing;

const char* error_name(ErrorCode error) {
    return error == ErrorCode::range_error ? "range error" : "length error";
}
class ExpectError : public std::runtime_error {
public:
    explicit ExpectError(ErrorCode code) : std::runtime_error{error_name(code)}, code_{code} {}
    ErrorCode code() const noexcept { return code_; }
private:
    ErrorCode code_;
};

template<ErrorAction action = kDefaultAction, class Condition>
void expect(Condition condition, ErrorCode code) {
    if constexpr (action != ErrorAction::ignore) {
        // 条件延迟执行；ignore 策略连条件本身都不求值。
        if (!condition()) {
            if constexpr (action == ErrorAction::throwing) throw ExpectError{code};
            if constexpr (action == ErrorAction::terminating) std::terminate();
            if constexpr (action == ErrorAction::logging) std::cout << "logged " << static_cast<int>(code) << ' ' << error_name(code) << '\n';
        }
    }
}

int main() {
    int evaluations = 0;
    const auto false_condition = [&evaluations] { ++evaluations; return false; };
    expect<ErrorAction::ignore>(false_condition, ErrorCode::range_error);
    assert(evaluations == 0);
    std::cout << "ignored evaluations=" << evaluations << '\n';
    expect<ErrorAction::logging>(false_condition, ErrorCode::range_error);
    try { expect(false_condition, ErrorCode::length_error); }
    catch (const ExpectError& error) {
        assert(error.code() == ErrorCode::length_error);
        std::cout << "thrown " << error.what() << '\n';
    }
    expect<ErrorAction::terminating>([] { return true; }, ErrorCode::range_error);
    assert(evaluations == 2);
    std::cout << "evaluations=" << evaluations << '\n';
    std::array<int, 2> values{4, 9};
    int index = 1;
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

这种策略只适合程序能够继续履行约定的检查点。
不要用它替代不可省略的外部输入验证。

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

下面的补充程序加入字符串长度操作和无论是否启用断言都必须执行的递增。

`assert` 是 `<cassert>` 提供的调试宏。
条件为假时，程序输出诊断并调用终止机制。
是否启用由 `NDEBUG` 宏决定，与构建名称本身无关。

在包含 `<cassert>` 时定义 `NDEBUG`，检查就会被移除。
条件表达式也不求值。
因此，程序必须执行的动作不能只写在 `assert` 中。

示例最低标准：C++11。

源码：[04_05_01_debug_assertions_without_required_side_effects.cpp](../examples/04_error_handling/04_05_01_debug_assertions_without_required_side_effects.cpp)。

```cpp
// 对应《A Tour of C++》第三版 §4.5.1；书内第 49 页。
// 教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11。。
#include <cassert>
import std;

std::size_t checked_length(const char* text) {
    assert(text != nullptr); // 这是调用者必须满足的前置条件；NDEBUG 会移除检查。
    return std::strlen(text);
}

int main() {
    int increments = 0;
    ++increments; // 必要动作放在断言之外，发布构建中也会执行。
    assert(increments == 1);
    const auto length = checked_length("C++");
    if (length != 3 || increments != 1) return 1; // 显式校验也用于 NDEBUG 验证。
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

`assert` 适合检查内部假设，但处理策略比较简单。
外部输入可能失败时，要提供实际的错误处理路径。
取消断言不会放宽被调用函数的前置条件。

### 4.5.2 静态断言（Static Assertions）

来源：书内第 50—50 页；PDF 第 63—63 页。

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
| `static_assert(condition, "message");` | 条件须为常量表达式，失败诊断含消息 |
| `static_assert(condition);` | C++17 起允许省略消息 |
| 检查运行时参数 | 参数不是常量表达式，不能作为检查条件 |

类型系统和接口约束已经能发现许多编译期错误。
静态断言可进一步检查类型大小、常量关系和泛型条件。

示例最低标准：C++20。

源码：[04_05_02_static_assertions_and_generic_type_requirements.cpp](../examples/04_error_handling/04_05_02_static_assertions_and_generic_type_requirements.cpp)。

```cpp
// 对应《A Tour of C++》第三版 §4.5.2；书内第 50 页。
// 教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20。。
import std;

constexpr double kLightSpeed = 299792.458; // 单位 km/s。
constexpr double kLocalLimit = 160.0 / (60 * 60);
static_assert(kLocalLimit < kLightSpeed, "local limit exceeds light speed");
static_assert(sizeof(int) >= 4, "integers are too small"); // 这是程序的要求，并非所有 C++ 实现都保证满足。
static_assert(std::numeric_limits<unsigned>::digits >= 16); // C++17 可省略消息。

template<class T>
constexpr T twice(T value) {
    static_assert(std::integral<T>, "twice requires an integral type");
    return value + value; // 这里只验证传入的 21，不承诺任意输入都不溢出。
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

concepts 是 C++20 的编译期谓词，也可以用于静态断言。
它们检查所表达的语法和类型性质。
满足约束，不等于证明任意运行时数值都不会溢出。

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

`noexcept` 从 C++11 起表达异常不得逃出函数的约定。
函数内部仍可调用抛异常的操作，也可以捕获并恢复。
只有异常越过该函数边界时，才调用 `std::terminate()`。

`noexcept(expression)` 在编译期判断完整表达式是否可能抛出异常。
检查涵盖函数调用，也涵盖实参构造、转换和临时对象析构。
仅查看函数是否声明 `noexcept`，不足以判断整个表达式是否可能抛出异常。

这项查询不会执行表达式，也不能证明实现绝对不会产生异常。

示例最低标准：C++17。

源码：[04_05_03_noexcept_boundaries_and_safe_iota_ranges.cpp](../examples/04_error_handling/04_05_03_noexcept_boundaries_and_safe_iota_ranges.cpp)。

```cpp
// 对应《A Tour of C++》第三版 §4.5.3；书内第 50 页。
// 教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++17。。
#include <cassert>
import std;

int safe_size(const std::vector<int>& values) noexcept { return static_cast<int>(values.size()); }
void fail_task() { throw std::runtime_error{"task failed"}; }
void fatal_boundary() noexcept { fail_task(); } // 异常逃出 noexcept 函数会触发 terminate。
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
这样既保留连续填充的教学意图，也避免访问尾后位置。

为验证真正的边界行为，单独运行终止分支。
示例安装自定义处理器，输出消息后以状态码 72 结束进程。
这不是普通返回，也不承诺终止前完成整个栈的析构。

```bash
build/modules/bin/04_05_03_noexcept_boundaries_and_safe_iota_ranges --terminate
```

实际标准错误输出：

```text
terminate handler
```

退出状态：72。

随意添加 `noexcept` 会把可恢复异常变成致命错误。
不允许传播异常时，也需要明确本地恢复或错误码策略。
这种设计的成本可能更高，必须结合 §4.4 的条件选择。

## 4.6 建议（Advice）

来源：书内第 51—52 页；PDF 第 64—65 页。

| 原序号 | 建议 | 原书关联 |
|---|---|---|
| 1 | 无法完成分配给函数的任务时，抛出异常。 | §4.4；CG: E.2 |
| 2 | 异常只用于错误处理，不作为普通结果通道。 | §4.4；CG: E.3 |
| 3 | 打开文件失败或迭代结束可能是正常预期事件。 | §4.4 |
| 4 | 直接调用者能够处理失败时，使用错误码。 | §4.4 |
| 5 | 错误需要跨多层调用传播时，抛出异常。 | §4.4 |
| 6 | 无法明确选择错误码或异常时，优先异常。 | §4.4 |
| 7 | 在设计初期明确错误处理策略。 | §4.4；CG: E.12 |
| 8 | 使用专门设计的用户定义异常类型，避免内建类型。 | §4.2 |
| 9 | 不要在每个函数中捕获每一种异常。 | §4.4；CG: E.7 |
| 10 | 异常类型不必继承标准库异常类。 | §4.3 |
| 11 | 资源清理优先用 RAII，减少显式 try 块。 | §4.2、§4.3；CG: E.6 |
| 12 | 构造函数建立不变式；无法建立就抛出异常。 | §4.3；CG: E.5 |
| 13 | 围绕不变式设计错误处理策略。 | §4.3；CG: E.4 |
| 14 | 可在编译期检查的条件，通常在编译期检查。 | §4.5.2；CG: P.4、P.5 |
| 15 | 使用能集中控制断言失败处理方式的机制。 | §4.5 |
| 16 | concepts 是编译期谓词，可用于断言。 | §4.5.2 |
| 17 | 函数要求异常不得逃出时，声明 noexcept。 | §4.4；CG: E.12 |
| 18 | 不要未经分析就添加 noexcept。 | §4.5.3 |

下例把资源所有权交给 RAII 对象，只在可处理的边界捕获异常。

示例最低标准：C++14。

源码：[04_06_invariants_and_raii_at_exception_boundaries.cpp](../examples/04_error_handling/04_06_invariants_and_raii_at_exception_boundaries.cpp)。

```cpp
// 对应《A Tour of C++》第三版 §4.6；书内第 51 页。
// 教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++14。。
#include <cassert>
import std;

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

void work() {
    auto job = std::make_unique<Job>(2); // 所有权由对象管理，无需在 catch 中手写 delete。
    assert(job->units() == 2);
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
