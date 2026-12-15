# C++ 的可选值、结果和多类型数据

`std::optional`、`std::expected`、`std::variant` 都能表达不同状态，但解决的问题不同。
先确定数据的含义，再选择类型。

本文是独立专题。默认按 C++23 验证，完整程序分别标明最低标准。
每个完整程序可独立保存为 `.cpp` 编译；片段说明依赖和上下文。
异常的传播与资源释放见 [异常处理专题](exception-handling.md)。

## 1. 先按需求选择

| 需求 | 常见类型 | 具体场景 | 引入版本 |
|---|---|---|---|
| 有一个值，或者没有值 | `std::optional<T>` | 缓存未命中、字段未设置、查找无结果 | C++17 |
| 成功得到值，失败得到错误 | `std::expected<T, E>` | 解析输入、校验参数、打开资源 | C++23 |
| 当前是几种已知类型之一 | `std::variant<A, B, C>` | 不同消息类型、固定种类的配置值 | C++17 |
| 类型集合开放，运行时检查类型 | `std::any` | 必须接收未预先列举的可复制对象 | C++17 |
| 同时保存多个相关值 | 具名 `struct`、`pair`、`tuple` | 用户编号与名字、范围起点与终点 | struct/pair：C++98 已支持；tuple：C++11 |
| 借用一个已有对象 | `T&`、`T*`、`reference_wrapper<T>` | 访问或修改外部对象，避免复制 | 引用/指针：C++98 已支持；reference_wrapper：C++11 |
| 借用连续范围或字符序列 | `span<T>`、`string_view` | 读取数组、字符串片段 | span：C++20；string_view：C++17 |
| 独占或共享资源所有权 | `unique_ptr<T>`、`shared_ptr<T>` | 对象需要跨作用域生存 | C++11 |
| 观察共享对象而不延长其寿命 | `weak_ptr<T>` | 回调观察者、打破共享所有权环 | C++11 |
| 结果在之后准备好 | `future<T>`、`shared_future<T>` | 等待异步任务或共享状态结果 | C++11 |
| 返回零到多个值 | `vector<T>` 等容器 | 查询列表，空集合表示零条结果 | vector：C++98 已支持 |

空集合、空字符串、数值零都可能是正常值。
不要为了表示错误而随意占用一个合法值；没有结果与操作失败也应分别建模。

## 2. optional：值存在，或者不存在

`std::optional<T>` 管理一个可有可无的 `T` 对象。
无值通常是正常结果；它不保存“为什么没有值”的错误信息。

下面模拟缓存：键 1 命中，缓存值为 0；其他键未命中。

```cpp
// 完整程序；最低标准 C++17。
#include <iostream>
#include <optional>

[[nodiscard]] std::optional<int> cached_count(int key)
{
    if (key == 1) {
        return 0;
    }
    return std::nullopt;
}

int main()
{
    const auto hit = cached_count(1);
    if (hit) {
        std::cout << "cached = " << *hit << '\n';
    }
    const auto miss = cached_count(2);
    std::cout << std::boolalpha << "miss has value = " << miss.has_value() << '\n';
    std::cout << "fallback = " << miss.value_or(3) << '\n';
}
```

实际输出：

```text
cached = 0
miss has value = false
fallback = 3
```

| 操作 | 含义 |
|---|---|
| `std::nullopt` | 构造或设置无值状态 |
| `if (value)`、`has_value()` | 检查是否存在值 |
| `*value`、`value->member` | 在已确认有值后访问对象 |
| `value.value()` | 访问值；无值时抛出 `bad_optional_access` |
| `value.value_or(default_value)` | 有值时取值，无值时使用指定默认值 |
| `reset()` | 销毁包含的对象，变为无值 |

空 optional 的解引用不满足前提，C++23 下不能把它当作安全返回默认值的操作。
需要默认值时用 `value_or`；需要失败原因时考虑 `expected`。

### optional<bool> 的条件检查不是内部布尔值

```cpp
// 完整程序；最低标准 C++17。
#include <iostream>
#include <optional>

int main()
{
    const std::optional<bool> enabled{false};
    std::cout << std::boolalpha << "present = " << static_cast<bool>(enabled)
              << ", value = " << *enabled << '\n';
}
```

实际输出：

```text
present = true, value = false
```

这可以表示“配置明确关闭”，区别于“配置没有设置”。
推荐用于正常的缺省或未命中，不用它吞掉应当说明原因的失败。

## 3. expected：成功值，或者错误

`std::expected<T, E>` 保存成功的 `T` 或失败的 `E`，并记录成功、失败状态。
错误不一定是异常对象，可以是枚举或含有字段的业务类型。
即使 T 与 E 是同一类型，例如 `expected<string, string>`，也能通过成功值构造或 unexpected 构造区分角色。

下面的解析函数要求整个输入是可表示的十进制整数。
格式错误和数值超出范围分别返回不同错误。

```cpp
// 完整程序；最低标准 C++23，需要 <expected>。
#include <charconv>
#include <expected>
#include <iostream>
#include <limits>
#include <string>
#include <string_view>
#include <system_error>

enum class ParseError { invalid, out_of_range };

[[nodiscard]] std::expected<int, ParseError> parse_integer(std::string_view text)
{
    if (text.empty()) {
        return std::unexpected{ParseError::invalid};
    }
    int value{0};
    const char* end{text.data() + text.size()};
    const auto result{std::from_chars(text.data(), end, value)};
    if (result.ec == std::errc::result_out_of_range) {
        return std::unexpected{ParseError::out_of_range};
    }
    if (result.ec != std::errc{} || result.ptr != end) {
        return std::unexpected{ParseError::invalid};
    }
    return value;
}

void show_result(std::string_view text)
{
    const auto result = parse_integer(text);
    if (result) {
        std::cout << "value = " << *result << '\n';
    } else if (result.error() == ParseError::out_of_range) {
        std::cout << "out of range\n";
    } else {
        std::cout << "invalid input\n";
    }
}

int main()
{
    show_result("42");
    show_result("42x");
    show_result(std::to_string(std::numeric_limits<int>::max()) + "0");
}
```

实际输出：

```text
value = 42
invalid input
out of range
```

| 操作 | 含义 |
|---|---|
| 返回 `T` | 构造成功结果 |
| 返回 `std::unexpected{error}` | 构造错误结果；不执行 throw |
| `if (result)`、`has_value()` | 检查成功状态 |
| `*result`、`result->member` | 在成功状态下访问值 |
| `result.error()` | 在错误状态下访问 E |
| `result.value()` | 成功时访问值，失败时抛出 `bad_expected_access` |

无值时解引用、成功时调用 `error()` 都不满足相应前提。
`expected` 不会自动把函数内所有异常转换成 E，也不保证整个函数不抛异常。
需要按接口契约主动返回错误，或在适当位置转换异常。

推荐用于调用方需要明确处理原因的失败，例如解析、验证和资源获取。
公共接口的 E 通常采用枚举或具名错误类型；字符串适合小示例，程序判断不应依赖解析错误文本。
关键结果函数可加 `[[nodiscard]]` 提醒调用方不要忽略结果，但它不代替错误处理。

### 成功没有数据：expected<void, E>

```cpp
// 完整程序；最低标准 C++23。
#include <expected>
#include <iostream>
#include <string_view>

enum class NameError { empty };

std::expected<void, NameError> validate_name(std::string_view name)
{
    if (name.empty()) {
        return std::unexpected{NameError::empty};
    }
    return {};
}

int main()
{
    const auto accepted = validate_name("Alice");
    const auto rejected = validate_name("");
    std::cout << std::boolalpha << "accepted = " << accepted.has_value() << '\n';
    if (!rejected) {
        std::cout << "empty name\n";
    }
}
```

实际输出：

```text
accepted = true
empty name
```

`expected<void, E>` 的成功状态没有 T 对象，适合只需要报告操作是否完成的接口。

## 4. variant：几种已知类型中选一种

`std::variant<A, B, C>` 的备选类型在编译期确定，运行时记录当前活动类型。
它不限于成功与失败；更适合表达不同种类的业务数据。

例如，一条消息可以是登录请求，也可以是付款请求。

```cpp
// 完整程序；最低标准 C++17。
#include <iostream>
#include <variant>

struct Login { int user_id; };
struct Payment { int cents; };
using Message = std::variant<Login, Payment>;

struct Printer {
    void operator()(const Login& value) const
    {
        std::cout << "login user = " << value.user_id << '\n';
    }
    void operator()(const Payment& value) const
    {
        std::cout << "payment cents = " << value.cents << '\n';
    }
};

int main()
{
    Message message{Login{7}};
    std::visit(Printer{}, message);
    message = Payment{1200};
    std::visit(Printer{}, message);
}
```

实际输出：

```text
login user = 7
payment cents = 1200
```

`std::visit` 根据活动类型调用访问器；访问器必须能处理每种备选类型，并满足返回类型等规则。
这里通过两个 `operator()` 重载分别处理两种消息。
也可用 `get_if<T>(&value)` 判断并取指针，或在确定类型后使用 `get<T>(value)`。
错误的 `get` 会抛出 `bad_variant_access`，不匹配的 `get_if` 返回空指针。

推荐使用具名备选类型，例如 Login、Payment，明确各分支的业务含义。
重复类型的 variant 可以按索引访问，但按类型 get 要求该类型只出现一次；通常用具名包装类型更清楚。
切换活动类型后，不能继续使用之前取得的引用或指针。

### monostate：显式增加一个空状态

variant 默认构造会尝试构造第一个备选类型，不会自动添加“没有值”的业务状态。
可把 `std::monostate` 放在第一项：

```cpp
// 完整程序；最低标准 C++17。
#include <iostream>
#include <string>
#include <variant>

int main()
{
    std::variant<std::monostate, int, std::string> state;
    std::cout << std::boolalpha << "empty state = "
              << std::holds_alternative<std::monostate>(state) << '\n';
    state = 42;
    std::cout << "value = " << std::get<int>(state) << '\n';
}
```

实际输出：

```text
empty state = true
value = 42
```

`monostate` 是主动建模的空分支。
`valueless_by_exception()` 则表示某些异常操作后没有活动对象，两者不是同一状态。

### 和 union 的区别

| 项目 | union | variant |
|---|---|---|
| 当前活动类型 | 通常由程序自行记录和保证 | 自动记录并提供查询接口 |
| 非平凡对象的生命周期 | 需正确安排构造、析构和切换 | 管理备选对象的构造与销毁 |
| 读取错误成员 | 通常是未定义行为 | get 抛异常，get_if 返回空指针 |
| 典型用途 | 受控的底层存储表示 | 日常的固定备选类型数据 |

## 5. any：类型集合开放，运行时检查

`std::any` 可以保存未预先列举的可复制对象。
接收接口的静态类型只有 any，使用时通过 `any_cast` 检查或取得具体类型。

```cpp
// 完整程序；最低标准 C++17。
#include <any>
#include <iostream>
#include <string>

int main()
{
    std::any value = 42;
    std::cout << std::any_cast<int>(value) << '\n';
    value = std::string{"server"};
    if (const auto* text = std::any_cast<std::string>(&value)) {
        std::cout << *text << '\n';
    }
    try {
        (void)std::any_cast<int>(value);
    } catch (const std::bad_any_cast&) {
        std::cout << "wrong type\n";
    }
}
```

实际输出：

```text
42
server
wrong type
```

指针形式的 any_cast 不匹配时返回 nullptr；值或引用形式不匹配时抛出 bad_any_cast。
any 管理装入对象的生命周期，存储可能采用小对象优化或动态分配，具体由实现决定。
被保存的类型必须可复制，因此不能直接保存 unique_ptr：

```cpp
// 编译错误：unique_ptr 不可复制，不满足 any 保存对象的要求。
// 函数体内片段，需 <any>、<memory>；最低标准 C++17。
std::any value{std::make_unique<int>(42)};
```

只有接口确实需要开放类型集合，并有明确的类型约定时才选择 any。
类型集合能列举时，优先 variant；普通业务对象有固定字段时，优先具名 struct 或 class。

## 6. struct、pair、tuple：多个值同时存在

这些类型组合多个成员，而不是在几种状态中选一种。

```cpp
// 完整程序；最低标准 C++17（结构化绑定）。
#include <iostream>
#include <string>
#include <tuple>
#include <utility>

struct User {
    int id;
    std::string name;
};

int main()
{
    const User user{7, "Alice"};
    const std::pair<int, std::string> pair{7, "Alice"};
    const std::tuple<int, int, int> dimensions{2, 3, 4};
    const auto& [width, height, depth] = dimensions;
    std::cout << user.id << ' ' << user.name << '\n';
    std::cout << pair.first << ' ' << pair.second << '\n';
    std::cout << width << ' ' << height << ' ' << depth << '\n';
}
```

实际输出：

```text
7 Alice
7 Alice
2 3 4
```

公共业务接口优先用具名成员，让调用者直接看到含义。
pair 适合局部的两个值，tuple 适合泛型组合或局部解构。
若多个字段总是一起存在，不应为了容纳它们而选择 variant。

## 7. 引用、指针与视图：借用已有数据

`optional<T>` 包含 T 值，不等于借用一个外部 T。
如果只是查找并修改已有对象，可以返回指针，或用可选的 reference_wrapper 表达借用。

```cpp
// 完整程序；最低标准 C++17。
#include <functional>
#include <iostream>
#include <optional>

int main()
{
    int original{10};
    std::optional<int> copy{original};
    std::optional<std::reference_wrapper<int>> borrowed{std::ref(original)};
    *copy = 99;
    borrowed->get() = 20;
    std::cout << "copy = " << *copy << ", original = " << original << '\n';
}
```

实际输出：

```text
copy = 99, original = 20
```

reference_wrapper 可复制，但复制的是借用关系，不复制所指对象。
C++23 的 optional 不支持引用类型：

```cpp
// 编译错误：C++23 optional 不支持 T 为引用类型。
#include <optional>
std::optional<int&> value;
```

| 需求 | 常见表达 |
|---|---|
| 对象必须存在，借用一个对象 | `T&`、`const T&` |
| 查找可能未命中，借用已有对象 | `T*`、`const T*`，未命中返回 nullptr |
| 可选借用，需要值式容器接口 | `optional<reference_wrapper<T>>` |
| 借用连续范围 | `span<T>`、`span<const T>` |
| 借用字符片段 | `string_view` |

```cpp
// 声明片段：放在命名空间作用域；最低标准 C++20。
#include <span>
#include <string_view>

void examine(std::span<const int> values);
void print_text(std::string_view text);
```

视图携带范围信息，不拥有底层对象；空范围也可能是正常输入，不等于失败。
所有借用都要求原对象在使用期间仍然有效。C++ 不会像 Rust 那样统一由借用检查器保证生命周期。
容器扩容、对象销毁等操作可能使原有借用失效，具体取决于相应类型的规则。

## 8. 智能指针：解决所有权，不是结果分类

unique_ptr 表示独占所有权，shared_ptr 表示共享所有权。
weak_ptr 观察 shared_ptr 管理的对象，不延长其寿命。

```cpp
// 完整程序；最低标准 C++14（make_unique）。
#include <iostream>
#include <memory>
#include <utility>

int main()
{
    auto single = std::make_unique<int>(42);
    auto moved = std::move(single);
    std::cout << std::boolalpha << "source present = " << static_cast<bool>(single)
              << ", moved value = " << *moved << '\n';

    std::weak_ptr<int> observer;
    {
        auto first = std::make_shared<int>(7);
        auto second = first;
        observer = first;
        std::cout << "shared owners = " << first.use_count() << '\n';
        if (auto locked = observer.lock()) {
            std::cout << "observed = " << *locked << '\n';
        }
    }
    std::cout << "expired = " << observer.expired() << '\n';
}
```

实际输出：

```text
source present = false, moved value = 42
shared owners = 2
observed = 7
expired = true
```

默认优先独占所有权，需要多个拥有者共享寿命时再使用 shared_ptr。
共享所有权不自动使对象的读写线程安全。
使用 weak_ptr 时通过 lock 取得临时拥有者；单独检查 expired 不能保证之后对象仍然存在。

unique_ptr 本身可以为空，通常不需要再套 optional。
只有“未产生结果”和“已产生空指针”确实是两个不同业务状态时，才考虑双层状态。
成功返回资源、失败返回原因，可以使用 `expected<unique_ptr<T>, E>`。

## 9. future：结果在之后准备好

future 表示关联的共享状态，可在结果准备好后读取。
它与“结果是否存在”和“结果类型是哪一种”是不同维度。
下面用 promise 演示先取得句柄，再准备结果，不启动线程：

```cpp
// 完整程序；最低标准 C++11。
#include <future>
#include <iostream>

int main()
{
    std::promise<int> producer;
    std::future<int> result = producer.get_future();
    std::cout << std::boolalpha << "before: valid = " << result.valid() << '\n';
    producer.set_value(42);
    std::cout << "value = " << result.get() << '\n';
    std::cout << "after: valid = " << result.valid() << '\n';
}
```

实际输出：

```text
before: valid = true
value = 42
after: valid = false
```

valid 表示仍有关联状态，不表示结果已经准备好。
get 可能等待结果，并使普通 future 失去关联状态；不要再对无效 future 调用 get。
共享读取完成结果可用 shared_future。结果中若保存异常，get 会重新抛出它。
std::async 也可能采用延迟执行策略，不能把 future 一概理解为后台线程已经开始运行。

异步成功或失败可组合为 `future<expected<T, E>>`：外层表示何时取得结果，内层表示成功或失败。

## 10. 组合：查询成功但没有用户，与查询失败

如果未找到用户是正常结果，而存储访问失败需要报告原因，两者应区分。
可以使用 `expected<optional<User>, QueryError>`：

| 状态 | 含义 |
|---|---|
| expected 成功，optional 有值 | 找到用户 |
| expected 成功，optional 无值 | 查询完成，没有这个用户 |
| expected 失败 | 查询未正常完成，携带错误 |

```cpp
// 完整程序；最低标准 C++23。
#include <expected>
#include <iostream>
#include <optional>
#include <string>

struct User { int id; std::string name; };
enum class QueryError { unavailable };
using QueryResult = std::expected<std::optional<User>, QueryError>;

QueryResult find_user(int id, bool storage_ok)
{
    if (!storage_ok) {
        return std::unexpected{QueryError::unavailable};
    }
    if (id == 7) {
        return std::optional<User>{User{7, "Alice"}};
    }
    return std::optional<User>{};
}

void show_result(const QueryResult& result)
{
    if (!result) {
        std::cout << "query failed\n";
    } else if (!*result) {
        std::cout << "not found\n";
    } else {
        std::cout << "found " << (*result)->id << ' ' << (*result)->name << '\n';
    }
}

int main()
{
    show_result(find_user(7, true));
    show_result(find_user(9, true));
    show_result(find_user(7, false));
}
```

实际输出：

```text
found 7 Alice
not found
query failed
```

这里用 storage_ok 模拟存储访问结果，没有执行真实数据库查询。
嵌套类型应对应真实且独立的状态，不为统一写法而层层包裹。
列表查询若零条记录本来就正常，通常直接返回 vector；若可能失败，可用 `expected<vector<T>, E>`。

## 11. C++23 的 transform 与 and_then

optional 的 transform 只在有值时处理；expected 的 transform 只在成功时处理。
and_then 用于下一步本身也返回包装结果的操作。
失败或无值时，跳过回调并传播相应状态。

```cpp
// 完整程序；最低标准 C++23，需要相应标准库接口。
#include <expected>
#include <iostream>
#include <optional>

int main()
{
    // 这里只统计 advance 回调的调用次数。
    int calls{0};
    const auto advance = [&calls](int value) {
        ++calls;
        return value + 1;
    };
    const std::optional<int> present{3};
    const std::optional<int> absent;
    const auto value = present.transform(advance);
    const auto missing = absent.transform(advance);
    const std::expected<int, int> failed = std::unexpected{7};
    const auto propagated = failed.transform(advance);
    const auto next = present.and_then([](int item) {
        return std::optional<int>{item + 1};
    });
    std::cout << std::boolalpha << "calls = " << calls << ", value = " << *value
              << ", missing = " << missing.has_value() << '\n';
    std::cout << "error = " << propagated.error() << ", next = " << *next << '\n';
}
```

实际输出：

```text
calls = 1, value = 4, missing = false
error = 7, next = 4
```

处理链很短时普通 if 更直接；多步同类处理时可以使用这些接口。
相关回调需要满足返回类型要求，处理错误可用 expected 的 transform_error、or_else。

## 12. 与 Rust 的关系

下面按用途近似对应，不表示内存布局、生命周期检查或执行模型完全相同。

| C++ | Rust 中的近似概念 | 说明 |
|---|---|---|
| `optional<T>` | `Option<T>` | 有值或无值 |
| `expected<T, E>` | `Result<T, E>` | 成功值或错误 |
| `expected<void, E>` | `Result<(), E>` | 成功无数据 |
| `variant<A, B, C>` | 带数据的自定义 enum | 固定的多个分支；Rust 的分支具有名字 |
| `struct`、`pair`、`tuple` | struct、元组 | 多个值同时存在 |
| `optional<reference_wrapper<T>>` | `Option<&T>` 等借用形式 | C++ 需自行保证生命周期与访问约束 |
| `span<const T>`、`span<T>` | `&[T]`、`&mut [T]` | C++ 没有相同的独占借用检查 |
| `string_view` | 字符/字节切片借用 | Rust 的 str 保证 UTF-8；C++ string_view 不保证 |
| 非空的 `unique_ptr<T>` | `Box<T>` | C++ 指针还可为空；整体可近似理解为 `Option<Box<T>>` |
| `shared_ptr<T>` | Rc、Arc 一类共享所有权 | 线程约束和类型规则不能直接等同 |
| `any` | `Box<dyn Any>` 一类类型擦除 | C++ any 要求保存类型可复制，限制不同 |

Rust 的 Future 通常表达可轮询计算，C++ future 关联一个结果状态，不能直接当作相同执行模型。
Rust 常用 match 匹配数据分支，C++ variant 常用 visit 或 get_if。

## 13. 推荐场景与常见误选

| 场景 | 推荐选择 | 需要说明的契约 |
|---|---|---|
| 未设置重试次数，默认值由调用方决定 | `optional<int>` | 0 是否是有效配置；无值如何取默认 |
| 查找不存在的缓存项属于正常情况 | `optional<T>` 或借用指针 | 返回副本还是借用已有对象 |
| 解析失败需要区分格式与范围问题 | `expected<T, Error>` | 错误类别和处理方式 |
| 初始化成功没有额外结果 | `expected<void, Error>` | 成功或失败即可 |
| 一条消息有几种不同结构 | `variant<具名类型...>` | 每个分支的业务含义 |
| 接口必须接受无法预先列举的类型 | `any` | 谁规定实际类型、如何检查不匹配 |
| 用户编号和名字都需要返回 | 具名 struct | 成员名与数据含义 |
| 数据由其他对象持有，仅在调用期间访问 | 引用、指针或视图 | 生命周期与修改规则 |
| 资源只有一个拥有者 | `unique_ptr<T>` | 所有权转移与可空状态 |
| 多个对象确实共同持有资源 | `shared_ptr<T>` | 是否需要 weak_ptr 避免所有权环 |
| 结果需要在以后获取 | future，可与 expected 组合 | 等待、执行策略、异常传播 |
| 查询可能失败，成功还可能没有记录 | `expected<optional<T>, Error>` | 三种状态是否确实有不同含义 |

### 空状态与构造标记不是同一类概念

| 名称 | 作用 |
|---|---|
| `nullopt` | optional 的无值标记 |
| `monostate` | 可放入 variant 的显式空类型 |
| `unexpected<E>` | expected 的错误包装 |
| `nullptr` | 空指针值 |
| `in_place`、`in_place_type<T>`、`in_place_index<I>` | 指定在容器内如何直接构造对象，不表示错误 |

optional 的 bool 判断表示“有值”，expected 表示“成功”，智能指针表示“非空”。
variant 没有统一的 bool 转换，应检查活动类型；any 使用 has_value 检查是否保存对象。
不要把包装对象的状态判断等同于内部布尔值。

optional、expected、variant 管理包含对象的生命周期，但不自动延长其内部指针或视图所指对象的寿命。
返回值需要携带失败原因时，不应只用空 optional；需要同时存在的多个字段，不应使用 variant。
成功和失败是两种固定角色时，C++23 通常优先 expected；多个并列业务分支则使用 variant。
若项目标准或标准库尚不支持 expected，应采用明确的具名结果类型、既有错误码约定或异常接口，不伪装成已有标准实现。

## 14. 编译与验证

把 optional 缓存示例保存为 `demo.cpp`，在该文件所在目录执行：

```bash
mkdir -p .agents/value-models/build
clang++ -std=c++23 -Wall -Wextra -Wpedantic -Wshadow -Werror -pthread \
  demo.cpp -o .agents/value-models/build/demo
./.agents/value-models/build/demo
```

其他完整程序各自独立编译，不需要第三方库。
验证日期：2026-12-07。示例按 C++23 和标注的最低标准编译运行，输出逐项核对。
编译错误片段补齐上下文验证；借用生命周期违规、空状态非法访问等危险行为不执行。
expected、optional 的 C++23 处理接口在本机标准库中实际编译运行。

## 参考资料

- [std::optional](https://en.cppreference.com/w/cpp/utility/optional.html)
- [std::expected](https://en.cppreference.com/w/cpp/utility/expected.html)
- [std::variant](https://en.cppreference.com/w/cpp/utility/variant.html)
- [std::any](https://en.cppreference.com/w/cpp/utility/any.html)
- [std::tuple](https://en.cppreference.com/w/cpp/utility/tuple.html)
- [std::reference_wrapper](https://en.cppreference.com/w/cpp/utility/functional/reference_wrapper.html)
- [std::unique_ptr](https://en.cppreference.com/w/cpp/memory/unique_ptr.html)
- [std::future](https://en.cppreference.com/w/cpp/thread/future.html)
- [Rust Option](https://doc.rust-lang.org/std/option/enum.Option.html)
- [Rust Result](https://doc.rust-lang.org/std/result/enum.Result.html)
