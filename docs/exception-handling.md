# C++ 异常处理：try、catch、throw 与标准异常

异常（exception）用于把失败从发生位置传递到能够处理它的位置。
抛出异常后，当前执行路径中断；编译器沿调用链寻找匹配的处理器。

本文是独立专题。默认按 C++23 验证，各程序标明最低标准。
完整程序可以分别保存为 `.cpp` 编译，标为片段的代码需补齐所述上下文。
相关章节见 [第三版第 4 章：错误处理](../a-tour-of-cpp-3rd-edition/docs/04-error-handling.md)。

## 1. 最小用法

```cpp
// 完整程序；最低标准 C++11。
#include <exception>
#include <iostream>
#include <stdexcept>

int load_value(bool available)
{
    if (!available) {
        throw std::runtime_error{"read failed"};
    }
    return 42;
}

int main()
{
    try {
        std::cout << "before\n";
        std::cout << load_value(false) << '\n';
        std::cout << "after\n";
    } catch (const std::exception& error) {
        std::cout << "caught: " << error.what() << '\n';
    }
    std::cout << "continue\n";
}
```

实际输出：

```text
before
caught: read failed
continue
```

| 写法 | 作用 |
|---|---|
| `try { ... }` | 在此处为块内及其调用的函数提供异常处理器 |
| `throw 对象` | 用表达式初始化异常对象，中断当前执行路径 |
| `catch (类型 参数)` | 捕获匹配的异常并执行处理代码 |
| `error.what()` | 取得异常的说明文本，返回 `const char*` |

`load_value(false)` 抛出异常，后面的 `after` 不执行。
匹配的 `catch` 正常结束后，继续执行整个 `try/catch` 之后的代码。
本例用 `available` 模拟读取失败，异常由程序显式抛出。

## 2. throw 抛出的是对象，不是普通返回值

推荐直接抛出具有明确含义的异常对象：

```cpp
// 函数体内片段，需 <stdexcept>；最低标准 C++11。
throw std::runtime_error{"read failed"};
```

创建一个错误对象与抛出它是两件事：

```cpp
// 函数体内片段，需 <stdexcept>；最低标准 C++11。
std::runtime_error error{"read failed"}; // 先创建对象。
throw error;                            // 再把它作为异常抛出。
```

`throw` 不要求调用者逐层检查返回值。
异常可以穿过没有处理器的中间函数，直到遇到匹配的 `catch`。
能否处理失败决定在哪里捕获，不要求每个函数都写 `try/catch`。

### 也可以抛出其他类型

C++ 允许抛出整数、字符串指针或自定义类等对象。
`std::exception` 只匹配它及其公开派生类型，并不捕获所有 C++ 异常。

```cpp
// 完整程序；最低标准 C++11。
#include <exception>
#include <iostream>

int main()
{
    try {
        throw 42;
    } catch (const std::exception&) {
        std::cout << "standard exception\n";
    } catch (int code) {
        std::cout << "integer exception = " << code << '\n';
    }
}
```

实际输出：

```text
integer exception = 42
```

普通业务接口通常采用标准异常类或其派生类，使类型、说明文本和捕获方式一致。
抛出指针还会引入所指对象的生命周期及释放问题，不建议用指针表示异常对象。

## 3. catch 的类型、顺序与参数

处理器按书写顺序匹配，执行第一个匹配的处理器。
派生类异常可以由相应的公开基类处理器捕获。
因此，应把具体异常写在前面，通用异常写在后面。

```cpp
// 完整程序；最低标准 C++11。
#include <exception>
#include <iostream>
#include <stdexcept>
#include <vector>

int main()
{
    const std::vector<int> values{1, 2, 3};
    try {
        (void)values.at(9);
    } catch (const std::out_of_range&) {
        std::cout << "out_of_range caught\n";
    } catch (const std::logic_error&) {
        std::cout << "logic_error caught\n";
    } catch (const std::exception&) {
        std::cout << "standard exception caught\n";
    } catch (...) {
        std::cout << "other C++ exception caught\n";
    }
}
```

实际输出：

```text
out_of_range caught
```

`std::out_of_range` 派生自 `std::logic_error`，后者派生自 `std::exception`。
如果先写 `catch (const std::exception&)`，该处理器就会先捕获它。

### 对类异常通常使用 const 引用

| 写法 | 含义 |
|---|---|
| `catch (const std::runtime_error& error)` | 通过只读引用访问异常，不复制它 |
| `catch (std::runtime_error error)` | 按值建立捕获参数；捕获派生类时可能切片 |
| `catch (const std::exception& error)` | 统一读取标准异常的 `what()`，仍保留实际异常对象 |
| `catch (...)` | 匹配任何 C++ 异常，但没有具名参数可直接访问 |

对象切片（object slicing）指把派生对象按值复制成基类对象，丢失派生部分。
需要业务字段时，应捕获对应的具体异常类型。
`what()` 的具体文本可能由实现决定；不要把任意标准库异常的消息当作稳定协议。

异常声明需要明确类型，不能用 `auto` 推导：

```cpp
// 编译错误：catch 的异常声明不能使用 auto 占位类型。
// 函数体内片段，需 <stdexcept>。
try {
    throw std::runtime_error{"failed"};
} catch (const auto& error) {
    (void)error;
}
```

## 4. std::runtime_error 与常见标准异常

`std::runtime_error` 定义在 `<stdexcept>` 中，派生自 `std::exception`。
它保存构造时提供的说明文本，适合表达程序运行期间检测到的失败。
其名字不表示“所有运行时错误的共同基类”。

`std::logic_error` 也是 `std::exception` 的派生类，常用于接口约束、参数和逻辑问题。
这是异常类别的划分；如何选择应结合具体 API 的契约。

### stdexcept 家族

以下类型都定义在 `<stdexcept>`，C++98 已支持。

| 类型 | 直接基类 | 常见含义或触发方式 |
|---|---|---|
| `std::runtime_error` | `std::exception` | 程序主动报告读取、计算等失败 |
| `std::logic_error` | `std::exception` | 逻辑或接口约束问题 |
| `std::invalid_argument` | `std::logic_error` | 参数不符合要求；例如 `std::stoi` 无法转换输入 |
| `std::domain_error` | `std::logic_error` | 程序检测到数学定义域等约束问题 |
| `std::length_error` | `std::logic_error` | 请求长度超过对象允许的上限 |
| `std::out_of_range` | `std::logic_error` | 范围越界；例如容器的 `at()` |
| `std::range_error` | `std::runtime_error` | 程序检测到结果范围问题 |
| `std::overflow_error` | `std::runtime_error` | 程序或库主动检测并报告溢出 |
| `std::underflow_error` | `std::runtime_error` | 程序或库主动检测并报告下溢 |

这些类型名不会自动改变内置运算的行为。
有符号整数溢出不自动抛出 `std::overflow_error`；标准数学函数也不保证用 `std::domain_error` 报告定义域问题。

### 其他常见标准异常

| 类型 | 基类关系 | 头文件 | 标准与常见触发方式 |
|---|---|---|---|
| `std::bad_alloc` | 派生自 `std::exception` | `<new>` | C++98；普通 new 的分配失败 |
| `std::bad_array_new_length` | 派生自 `std::bad_alloc` | `<new>` | C++11；某些非法数组长度 |
| `std::bad_cast` | 派生自 `std::exception` | `<typeinfo>` | C++98；引用形式的 dynamic_cast 失败 |
| `std::system_error` | 派生自 `std::runtime_error` | `<system_error>` | C++11；携带 error_code 的系统错误 |
| `std::ios_base::failure` | C++11 起派生自 `std::system_error` | `<ios>` | 流按异常掩码报告错误 |
| `std::filesystem::filesystem_error` | 派生自 `std::system_error` | `<filesystem>` | C++17；文件系统抛异常重载的失败 |
| `std::bad_optional_access` | 派生自 `std::exception` | `<optional>` | C++17；空 optional 调用 value() |
| `std::bad_variant_access` | 派生自 `std::exception` | `<variant>` | C++17；按当前未持有的类型访问 variant |

例如，`std::invalid_argument` 和 `std::bad_alloc` 都不能由 `catch (const std::runtime_error&)` 捕获。
使用对应类型，或在适当边界使用 `catch (const std::exception&)`。

### 分配失败：用注入验证捕获

```cpp
// 完整程序；最低标准 C++11。
#include <iostream>
#include <new>

int main()
{
    try {
        throw std::bad_alloc{}; // 主动模拟分配失败，不申请巨量内存。
    } catch (const std::bad_alloc&) {
        std::cout << "bad_alloc caught\n";
    }
}
```

实际输出：

```text
bad_alloc caught
```

### optional 与 variant 的访问失败

```cpp
// 完整程序；最低标准 C++17。
#include <iostream>
#include <optional>
#include <string>
#include <variant>

int main()
{
    const std::optional<int> empty;
    try {
        (void)empty.value();
    } catch (const std::bad_optional_access&) {
        std::cout << "empty optional\n";
    }

    const std::variant<int, std::string> value{7};
    try {
        (void)std::get<std::string>(value);
    } catch (const std::bad_variant_access&) {
        std::cout << "wrong variant type\n";
    }
}
```

实际输出：

```text
empty optional
wrong variant type
```

## 5. 系统错误与输入流的异常

`std::system_error` 携带 `std::error_code`，可以用错误码判断原因。
下面模拟一个错误对象，不执行真实文件操作：

```cpp
// 完整程序；最低标准 C++11。
#include <iostream>
#include <system_error>

int main()
{
    const auto code{std::make_error_code(std::errc::permission_denied)};
    try {
        throw std::system_error{code, "open failed"};
    } catch (const std::system_error& error) {
        std::cout << std::boolalpha << "permission_denied = "
                  << (error.code() == std::errc::permission_denied) << '\n';
    }
}
```

实际输出：

```text
permission_denied = true
```

输入流默认主要通过状态位报告读取失败。
可以设置异常掩码，让对应状态变化抛出 `std::ios_base::failure`：

```cpp
// 完整程序；最低标准 C++11。
#include <ios>
#include <iostream>
#include <sstream>

int main()
{
    int value{0};
    std::istringstream plain{"abc"};
    plain >> value;
    std::cout << std::boolalpha << "default fail flag = " << plain.fail() << '\n';

    std::istringstream throwing{"abc"};
    throwing.exceptions(std::ios::failbit | std::ios::badbit);
    try {
        throwing >> value;
    } catch (const std::ios_base::failure&) {
        std::cout << "stream exception caught\n";
    }
}
```

实际输出：

```text
default fail flag = true
stream exception caught
```

若流已经具有掩码指定的错误状态，设置 `exceptions(...)` 本身也可能抛异常。
示例在流尚未失败时设置掩码；实际代码应把可能失败的设置放在合适的处理边界内。

## 6. 异常传播时，资源如何释放

沿调用链离开作用域时，已经构造的自动对象会按规则析构。
这个过程称为栈展开（stack unwinding）。
RAII 把资源释放放进拥有者的析构过程，使正常退出和异常退出共用同一套释放机制。

```cpp
// 完整程序；最低标准 C++14（make_unique）。
#include <iostream>
#include <memory>
#include <stdexcept>

class Resource {
public:
    Resource() { std::cout << "resource acquired\n"; }
    ~Resource() { std::cout << "resource released\n"; }
};

void work()
{
    auto resource = std::make_unique<Resource>();
    throw std::runtime_error{"work failed"};
}

int main()
{
    try {
        work();
    } catch (const std::runtime_error& error) {
        std::cout << "caught: " << error.what() << '\n';
    }
}
```

实际输出：

```text
resource acquired
resource released
caught: work failed
```

`work()` 没有手动释放语句，`unique_ptr` 在离开作用域时释放对象。
动态数组也可用 `std::make_unique<double[]>(size)` 或 `std::vector<double>` 管理。
前面的裸指针 new 示例见 [new_initialization.cpp](../examples/language-basics/new_initialization.cpp)。

```cpp
// 资源泄漏：throw 跳过 delete[]，裸指针离开作用域不会释放数组；不执行。
// 函数片段：放在命名空间作用域，需 <stdexcept>；最低标准 C++11。
void unsafe_work()
{
    double* values = new double[3]{};
    throw std::runtime_error{"work failed"};
    delete[] values;
}
```

异常不会自动释放任意裸指针指向的内存。
应让资源拥有者参与析构，而不是依赖函数末尾的一条释放语句。

## 7. 构造失败时，谁会析构

构造函数抛出异常时，整体对象没有完成构造，不调用它自己的析构函数。
已经构造完成的基类和成员会被销毁。

```cpp
// 完整程序；最低标准 C++11。
#include <iostream>
#include <stdexcept>

struct Member {
    Member() { std::cout << "member constructed\n"; }
    ~Member() { std::cout << "member destroyed\n"; }
};

struct Object {
    Member member;
    Object() { throw std::runtime_error{"construction failed"}; }
    ~Object() { std::cout << "object destroyed\n"; }
};

int main()
{
    try {
        Object object;
    } catch (const std::runtime_error& error) {
        std::cout << "caught: " << error.what() << '\n';
    }
}
```

实际输出：

```text
member constructed
member destroyed
caught: construction failed
```

输出中没有 `object destroyed`。
在构造期间申请的资源应交给 RAII 成员管理，不能只指望整体对象的析构函数清理。

## 8. throw; 与 throw error; 的区别

在正在处理异常时，`throw;` 重新抛出当前异常，保留实际类型。
`throw error;` 用表达式重新初始化一个异常对象，取决于表达式的静态类型。
通过基类引用这样抛出时，会发生切片。

```cpp
// 完整程序；最低标准 C++11。
#include <iostream>
#include <stdexcept>

void relay(bool preserve)
{
    try {
        throw std::invalid_argument{"bad size"};
    } catch (const std::logic_error& error) {
        if (preserve) {
            throw; // 保留 invalid_argument。
        }
        throw error; // 抛出新的 logic_error，丢失派生类型。
    }
}

int main()
{
    const bool modes[]{true, false};
    for (bool preserve : modes) {
        try {
            relay(preserve);
        } catch (const std::invalid_argument&) {
            std::cout << "invalid_argument\n";
        } catch (const std::logic_error&) {
            std::cout << "logic_error\n";
        }
    }
}
```

实际输出：

```text
invalid_argument
logic_error
```

捕获后只补充日志再向上传递时，通常使用 `throw;`。
没有正在处理的异常时执行 `throw;` 会调用 `std::terminate`。
如果需要改变异常类型或补充业务字段，应显式构造新的异常，并说明转换后的契约。

## 9. 自定义异常类型

可以公开继承 `std::runtime_error`，增加业务字段。
这样既能按具体类型捕获，也能由 `std::exception` 处理器统一读取说明。

```cpp
// 完整程序；最低标准 C++11。
#include <iostream>
#include <stdexcept>
#include <string>

class ParseError : public std::runtime_error {
public:
    ParseError(int line, const std::string& message)
        : std::runtime_error{message}, line_{line}
    {
    }

    int line() const noexcept { return line_; }

private:
    int line_;
};

int main()
{
    try {
        throw ParseError{7, "invalid field"};
    } catch (const ParseError& error) {
        std::cout << "line " << error.line() << ": " << error.what() << '\n';
    }
}
```

实际输出：

```text
line 7: invalid field
```

异常对象应自行保存需要的数据，不依赖已销毁局部对象的指针或引用。
这个例子的说明文本由基类保存，行号按值保存。
不要向 `std` 命名空间添加自己的异常类。

## 10. noexcept 与无法传播的异常

`noexcept` 表示异常不能逃出这个函数边界。
函数内部仍可捕获并处理异常；若异常继续向调用方传播，就调用 `std::terminate`。
调用方的普通 `catch` 不能接住一个已经违反 noexcept 边界的异常。
noexcept 与 const、引用资格等的组合见 [函数声明尾部语法专题](function-suffixes.md)。

```cpp
// 运行时终止：异常逃出 noexcept 函数；只检查语法，不执行。
// 函数片段：放在命名空间作用域，需 <stdexcept>；最低标准 C++11。
void may_fail()
{
    throw std::runtime_error{"failed"};
}

void must_not_throw() noexcept
{
    may_fail();
}
```

析构函数通常不允许异常逃出。
尤其在栈展开期间，如果析构又让另一个异常传播，会导致终止。
释放资源的析构过程应保持可靠，把需要报告的失败放在显式操作接口中处理。

未找到匹配处理器的异常也会导致 `std::terminate`。
这种情况下，终止前是否展开栈由实现决定，不能依赖未捕获异常时一定执行所有析构。

## 11. 其他错误报告方式与 try/catch 的边界

`try/catch` 处理的是 C++ 异常，不是所有错误现象。

| 情况 | 如何报告或处理 |
|---|---|
| 编译错误 | 编译器诊断，修正代码 |
| 普通返回值、错误码 | 调用方检查结果 |
| 输入流默认读取失败或 EOF | 检查流状态，或配置异常掩码 |
| 抛出的 C++ 异常 | 匹配的 catch 处理 |
| assert 失败 | 通常终止程序，不变成标准 C++ 异常 |
| 越界、悬空访问等未定义行为 | 修复程序；不能依赖 catch 恢复 |

例如，`vector::at()` 检查范围并抛出 `std::out_of_range`，而越界的 `operator[]` 是未定义行为：

```cpp
// 未定义行为：vector 下标越界，不能用运行结果证明规则；不执行。
// 函数体内片段，需 <vector>；最低标准 C++11。
std::vector<int> values{1, 2};
(void)values[9];
```

非法内存访问可能表现为系统信号或进程终止，不保证变成可捕获的 C++ 异常。
`std::from_chars` 返回错误状态，普通调用不自动把转换失败变成 `std::invalid_argument`。

### error_code 可以作为普通结果处理

```cpp
// 完整程序；最低标准 C++11。
#include <iostream>
#include <system_error>

int main()
{
    const std::error_code error{std::make_error_code(std::errc::invalid_argument)};
    if (error) {
        std::cout << "error code present\n";
    }
}
```

实际输出：

```text
error code present
```

这只是检查一个错误码对象，没有执行 `throw`。
某些标准库接口同时提供抛异常与接收 `error_code&` 的重载，需要按接口说明选择。

### C++23 的 expected 返回成功值或错误

```cpp
// 完整程序；最低标准 C++23，需要标准库提供 <expected>。
#include <expected>
#include <iostream>
#include <string>

std::expected<int, std::string> positive_size(int value)
{
    if (value <= 0) {
        return std::unexpected{std::string{"size must be positive"}};
    }
    return value;
}

int main()
{
    auto result = positive_size(0);
    if (!result) {
        std::cout << result.error() << '\n';
    }
}
```

实际输出：

```text
size must be positive
```

调用方显式检查成功或失败，函数按普通返回流程执行。
这不表示 expected 的所有访问方式都不抛异常；无值时调用 `value()` 会抛出 `std::bad_expected_access`。

可预期的失败结果可以通过返回值、optional、expected 或错误码表达。
需要沿调用链统一处理的失败可以采用异常；使用方式应保持接口契约一致。
这些类型的选择与组合见 [optional、expected、variant 及相关类型](optional-expected-variant.md)。

## 12. 编译、验证与使用要点

把第一节完整程序保存为 `demo.cpp`，在该文件所在目录执行：

```bash
mkdir -p .agents/exception-handling/build
clang++ -std=c++23 -Wall -Wextra -Wpedantic -Wshadow -Werror \
  demo.cpp -o .agents/exception-handling/build/demo
./.agents/exception-handling/build/demo
```

各完整程序独立编译，不需要第三方库或测试框架。
使用 new 的释放方式还可对照 [语言基础补充示例](../examples/language-basics/README.md)。

- 抛出有含义的异常对象，类异常通常按 `const` 引用捕获。
- 具体处理器放在基类处理器前面，`catch (...)` 放在最后。
- 资源由 RAII 对象管理，不依赖异常可能跳过的手动释放语句。
- 重新传递当前异常使用 `throw;`，留意 `throw error;` 的静态类型与切片。
- 在确实能处理或转换错误的位置捕获，不把所有错误默默吞掉。
- `noexcept`、未捕获异常和未定义行为有各自边界，不能混为普通 catch 可恢复的错误。

验证日期：2026-12-07。普通完整程序按 C++23 及标明的最低标准编译运行。
启用 `-Wall -Wextra -Wpedantic -Wshadow -Werror`，代码与输出逐项核对。
编译错误已验证；资源泄漏、运行时终止和未定义行为示例只检查语法，不执行。
标准库内置异常的实现消息没有作为固定输出；本机 <expected> 接口实际编译运行。

## 参考资料

- [C++ throw 表达式](https://en.cppreference.com/w/cpp/language/throw.html)
- [C++ catch 处理器](https://en.cppreference.com/w/cpp/language/catch.html)
- [std::exception](https://en.cppreference.com/w/cpp/error/exception.html)
- [std::runtime_error](https://en.cppreference.com/w/cpp/error/runtime_error.html)
- [std::system_error](https://en.cppreference.com/w/cpp/error/system_error.html)
- [输入流异常掩码](https://en.cppreference.com/w/cpp/io/basic_ios/exceptions.html)
- [std::expected](https://en.cppreference.com/w/cpp/utility/expected.html)
