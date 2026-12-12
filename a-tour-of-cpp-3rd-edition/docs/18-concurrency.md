# 第 18 章 并发（Concurrency）

> 尽可能保持简洁，同时保留必要的完整性。——原书题辞，A. Einstein。

依据《A Tour of C++》第 3 版，2022 年出版，2023 年版权。
正文沿用原书的 C++20 语境，并明确标注后续变化。
完整模块示例按 C++23 编译运行；不含模块导入的版本另标最低标准。

示例保留原书的 `import std;` 入口，采用官方标准库模块。
头文件兼容构建由 CMake 显式启用，不替换正式代码。

在教程根目录运行命令，二进制及日志保存在被忽略的 `.agents/`。

本章只核对确定结果，不对耗时、线程次序或加速比作断言。
协程示例是真实 C++20 协程，并显式管理帧的生命周期。

## 18.1 引言（Introduction）

原书第 237—238 页；PDF 第 250—251 页。

并发（concurrency）让多个任务同时推进。
它可利用多个处理器提高吞吐量，也可改善响应性。
等待外部响应时，其他任务仍能继续工作。

标准库提供可移植、类型安全的系统级并发接口。
高层并发模型可由库在这些接口之上构建。
原书指出，相似机制此前已在 C++ 中使用二十多年。

线程共享地址空间，内存模型规定各线程访问对象时的关系。
避免数据竞争后，多数程序员无需直接推理机器架构。
原子操作支持无锁编程，但不保证每个原子类型都无锁。

本章覆盖线程、互斥量、锁、任务包装和结果传递。
这些接口建立在操作系统机制上，并不必然增加性能开销，
也不意味着它们比操作系统接口更快。

顺序代码有时更短、执行更快，跨线程传递信息也有成本。
可先考虑并行算法，再考虑显式组织线程。
协程则保存函数状态，并不自动创建线程。

示例：[引言示例](../examples/18_concurrency/18_01_isolated_tasks_and_future_results.cpp)。完整模块补充：C++23；不含模块导入：C++11。

```cpp
// 对应《A Tour of C++》第 3 版 §18.1（Introduction）；原书第 237 页。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11；默认按 C++23 验证。

#include <cassert>
import std;

int main()
{
    const std::vector<int> values{1, 2, 3, 4};
    // 值捕获隔离任务输入；显式 async 要求另一个线程执行。
    auto squares = std::async(std::launch::async, [values] {
        int total = 0;
        for (int value : values) total += value * value;
        return total;
    });
    const int sum = std::accumulate(values.begin(), values.end(), 0);
    const int square_sum = squares.get(); // get 等待并读取结果，也会传播任务异常。
    assert(sum == 10 && square_sum == 30);
    std::cout << "sum=" << sum << " squares=" << square_sum << '\n';
}
```

实际输出（C++23；最低标准结果一致）：

```text
sum=10 squares=30
```

运行方式：

```bash
cmake -B build
cmake --build build --target 18_01_isolated_tasks_and_future_results
ctest --test-dir build --output-on-failure -R "^(18_01_isolated_tasks_and_future_results)$"
```

## 18.2 任务与线程（Tasks and threads）

原书第 238—239 页；PDF 第 251—252 页。

**原书两种启动方式（第 238—239 页）：**f 为函数，F 为函数对象。

```cpp
import std;
using namespace std;
void f();
struct F { void operator()(); };
void explicit_join()
{
    thread t1{f};
    thread t2{F{}};
    t1.join();
    t2.join();
}
void raii_join()
{
    jthread t1{f};
    jthread t2{F{}};
}
```

原书随后令 f 写 `Hello `，F 写 `Parallel World!\n`。
字符交错是可能结果，不是应当复现或断言的固定输出。
下方将两个结果合并后输出，是该场景的确定性对照。

任务（task）是可能与其他计算并发执行的计算。
线程（thread）在系统中承载任务的执行。
构造 `std::thread` 或 `std::jthread` 可启动任务。

任务可为函数，也可为带 `operator()` 的函数对象。
`join()` 等待线程结束，并同步该线程的结果。
销毁仍可连接的 `thread` 会调用 `std::terminate()`。

`jthread` 自 C++20 提供 RAII 管理。
它在析构时先请求停止，再等待结束；任务需主动响应停止请求。
局部线程按逆构造顺序析构，这不规定任务执行顺序。

线程共享对象；进程通常不直接共享地址空间。
共享可变数据需要同步。独立任务应有明确输入和结果。
可选择进程隔离，但本章不提供进程管理接口。

原书两个任务同时输出 `Hello ` 与 `Parallel World!`。
默认保持同步的标准流可避免流内部的数据竞争，但字符仍可能交错。
可集中输出，或用 C++20 `osyncstream` 保持一段输出完整。

示例：[任务与线程示例](../examples/18_concurrency/18_02_thread_callables_and_raii_joining.cpp)。完整模块补充：C++23；不含模块导入：C++20。

```cpp
// 对应《A Tour of C++》第 3 版 §18.2（Tasks and threads）；原书第 238 页。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20；默认按 C++23 验证。

#include <cassert>
import std;

void greet(std::string& text) { text = "Hello "; }
struct Greeting {
    std::string& text; // 借用结果对象；线程结束前对象必须存活。
    void operator()() const { text = "Parallel World!"; }
};
int main()
{
    std::string first;
    std::string second;
    // thread 启动函数；这里只有一个 thread，立即 join。
    std::thread first_worker{greet, std::ref(first)};
    first_worker.join();
    {
        // jthread 启动函数对象，析构时请求停止并等待结束。
        std::jthread second_worker{Greeting{second}};
    }
    assert(first == "Hello " && second == "Parallel World!");
    // 汇合后统一输出，不依赖线程调度次序。
    std::cout << first << second << '\n';
}
```

实际输出（C++23；最低标准结果一致）：

```text
Hello Parallel World!
```

运行方式：

```bash
cmake -B build
cmake --build build --target 18_02_thread_callables_and_raii_joining
ctest --test-dir build --output-on-failure -R "^(18_02_thread_callables_and_raii_joining)$"
```

### 18.2.1 传递参数（Passing Arguments）

原书第 239—240 页；PDF 第 252—253 页。

**原书参数与数据（第 240 页）：**f 和 F::operator() 的具体算法未给出。

```cpp
import std;
using namespace std;
void f(vector<double>& v);
struct F {
    vector<double>& v;
    F(vector<double>& vv) : v{vv} {}
    void operator()();
};
void user()
{
    vector<double> some_vec{1, 2, 3, 4, 5, 6, 7, 8, 9};
    vector<double> vec2{10, 11, 12, 13, 14};
    jthread t1{f, ref(some_vec)};
    jthread t2{F{vec2}};
}
```

两个任务借用不同向量，向量在线程对象之前构造。
下方 int 的倍增与加一是用来补充具体行为的另一个例子；原书未指定这些修改或结果。

线程构造函数可接受任意数量的参数，并检查可调用性。
构造函数默认保存参数的衰减副本；`std::ref` 可保留引用语义。
需要只读引用时，用 `std::cref`。

函数对象也能在成员中保存引用。
这两种方式都会将可调用对象及参数交给线程执行。
引用不拥有对象，使用时必须保证对象的寿命，并同步冲突访问。

按值传递容器时，任务操作自己的副本。
这种方式可减少共享风险，也会带来复制成本。
下例按引用传递，但两条线程分别写不同容器。

原书说漏掉 ref 会按值传递，但还需考虑函数形参的类型。
此处 `f(vector&)` 漏掉 ref 后无法调用，不会自动改为修改副本。
若函数接收 `vector` 值形参，才可直接传递容器副本。

示例：[传递参数示例](../examples/18_concurrency/18_02_01_reference_arguments_and_function_objects.cpp)。完整模块补充：C++23；不含模块导入：C++20。

```cpp
// 对应《A Tour of C++》第 3 版 §18.2.1（Passing Arguments）；原书第 239 页。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20；默认按 C++23 验证。

#include <cassert>
import std;

void double_values(std::vector<int>& values)
{
    for (int& value : values) value *= 2;
}
struct Increment {
    std::vector<int>& values;
    void operator()() const { for (int& value : values) ++value; }
};
int main()
{
    std::vector<int> first{1, 2, 3};
    std::vector<int> second{10, 11};
    {
        // 线程参数默认保存副本；ref 明确借用 first。
        std::jthread worker1{double_values, std::ref(first)};
        std::jthread worker2{Increment{second}};
        // 两个任务写不同容器；容器在线程之前构造。
    }
    assert((first == std::vector<int>{2, 4, 6}));
    assert((second == std::vector<int>{11, 12}));
    std::cout << "first:";
    for (int value : first) std::cout << ' ' << value;
    std::cout << "\nsecond:";
    for (int value : second) std::cout << ' ' << value;
    std::cout << '\n';
}
```

实际输出（C++23；最低标准结果一致）：

```text
first: 2 4 6
second: 11 12
```

运行方式：

```bash
cmake -B build
cmake --build build --target 18_02_01_reference_arguments_and_function_objects
ctest --test-dir build --output-on-failure -R "^(18_02_01_reference_arguments_and_function_objects)$"
```

编译错误示例（已用 C++23 验证拒绝编译）：

```cpp
// 编译错误：线程保存衰减参数，不能把存储后的参数绑定到 vector&。
#include <thread>
#include <vector>
void modify(std::vector<int>& values) { values.push_back(1); }
int main()
{
    std::vector<int> values;
    std::jthread worker{modify, values};
}
```

### 18.2.2 返回结果（Returning Results）

原书第 240—241 页；PDF 第 253—254 页。

**原书结果槽（第 240—241 页）：**f、F 和 g 计算 double 结果，具体算法未给出。

```cpp
import std;
using namespace std;
void f(const vector<double>& v, double* res);
class F {
public:
    F(const vector<double>& vv, double* p) : v{vv}, res{p} {}
    void operator()();
private:
    const vector<double>& v;
    double* res;
};
double g(const vector<double>&);
void user(vector<double>& vec1, vector<double> vec2, vector<double> vec3)
{
    double res1;
    double res2;
    double res3;
    thread t1{f, cref(vec1), &res1};
    thread t2{F{vec2, &res2}};
    thread t3{[&] { res3 = g(vec3); }};
    t1.join();
    t2.join();
    t3.join();
    cout << res1 << ' ' << res2 << ' ' << res3 << '\n';
}
```

每个任务必须写入自己的结果，之后才允许主线程读取。
下方整数求和、零初始化和 jthread 是安全补充；原书 double 与显式 join 的机制在此保留。

非 `const` 引用可用于修改输入，也可间接返回结果。
原书将只读输入与结果地址分开，以明确数据流向。
函数、函数对象和引用捕获的 lambda 都可采用此方式。

主线程应先等待任务结束，再读结果。
结果槽及被借用的输入必须在任务结束前始终存活。
§18.5 将用 `future` 返回结果，减少手工维护结果地址。

示例：[返回结果示例](../examples/18_concurrency/18_02_02_const_inputs_and_joined_result_slots.cpp)。完整模块补充：C++23；不含模块导入：C++20。

```cpp
// 对应《A Tour of C++》第 3 版 §18.2.2（Returning Results）；原书第 240 页。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20；默认按 C++23 验证。

#include <cassert>
import std;

void sum_values(const std::vector<int>& values, int* result)
{
    *result = std::accumulate(values.begin(), values.end(), 0);
}
class SumValues {
public:
    SumValues(const std::vector<int>& values, int* result)
        : values_{values}, result_{result} {}
    void operator()() const { sum_values(values_, result_); }
private:
    const std::vector<int>& values_;
    int* result_;
};
int main()
{
    const std::vector<int> first{1, 2, 3};
    const std::vector<int> second{4, 5};
    const std::vector<int> third{6, 7};
    int result1 = 0;
    int result2 = 0;
    int result3 = 0;
    {
        // const 输入与独立结果槽分别表示输入和输出。
        std::jthread worker1{sum_values, std::cref(first), &result1};
        std::jthread worker2{SumValues{second, &result2}};
        std::jthread worker3{[&] { sum_values(third, &result3); }};
    } // 等待全部结束后才能读取结果槽。
    assert(result1 == 6 && result2 == 9 && result3 == 13);
    std::cout << result1 << ' ' << result2 << ' ' << result3 << '\n';
}
```

实际输出（C++23；最低标准结果一致）：

```text
6 9 13
```

运行方式：

```bash
cmake -B build
cmake --build build --target 18_02_02_const_inputs_and_joined_result_slots
ctest --test-dir build --output-on-failure -R "^(18_02_02_const_inputs_and_joined_result_slots)$"
```

## 18.3 共享数据（Sharing Data）

原书第 241—241 页；PDF 第 254—254 页。

任务有时必须共享数据，此时要同步冲突访问。
最直接的策略是一次只允许一个任务访问受保护对象。
多个任务同时读取不再变化的数据，则通常无需互斥。

锁与数据之间的对应关系由程序约定，语言不会自动建立。
可把它们放在同一个类中，通过成员函数执行受保护操作。
下例中的读取操作也遵守同一加锁约定。

示例：[共享数据示例](../examples/18_concurrency/18_03_shared_record_and_mutex_invariant.cpp)。完整模块补充：C++23；不含模块导入：C++20。

```cpp
// 对应《A Tour of C++》第 3 版 §18.3（Sharing Data）；原书第 241 页。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20；默认按 C++23 验证。

#include <cassert>
import std;

class Record {
public:
    void add(int amount)
    {
        std::scoped_lock lock{mutex_};
        total_ += amount; // 对共享数据的全部访问都由同一把锁保护。
    }
    int read() const
    {
        std::scoped_lock lock{mutex_};
        return total_;
    }
private:
    mutable std::mutex mutex_;
    int total_ = 0;
};
int main()
{
    Record record;
    {
        std::jthread first{[&] { for (int i = 0; i < 100; ++i) record.add(1); }};
        std::jthread second{[&] { for (int i = 0; i < 100; ++i) record.add(2); }};
    }
    const int total = record.read();
    assert(total == 300);
    std::cout << "total=" << total << '\n';
}
```

实际输出（C++23；最低标准结果一致）：

```text
total=300
```

运行方式：

```bash
cmake -B build
cmake --build build --target 18_03_shared_record_and_mutex_invariant
ctest --test-dir build --output-on-failure -R "^(18_03_shared_record_and_mutex_invariant)$"
```

### 18.3.1 互斥量与锁（mutexes and Locks）

原书第 241—243 页；PDF 第 254—256 页。

**原书锁与数据（第 241—243 页）：**首先保护共享整数，再展示多锁与读写锁。

```cpp
import std;
using namespace std;
mutex m;
int sh;
void f()
{
    scoped_lock lck{m};
    sh += 7;
}
mutex mutex1, mutex2, mutex3;
void all_resources()
{
    scoped_lock lck{mutex1, mutex2, mutex3};
}
shared_mutex mx;
void reader() { shared_lock lck{mx}; }
void writer() { unique_lock lck{mx}; }
```

原书 Record 将 rm 与待保护字段放在同一类中，仍要求调用者遵守约定。
下方账户转账与 Catalog 是具体补充，不把它们称为原书对象。

互斥量（mutex）控制多个线程对共享数据的访问。常用的加锁构造会获取互斥量；析构时，锁对象释放仍拥有的锁。
默认构造或使用 `defer_lock` 等方式时，并不会立即加锁。`scoped_lock` 的模板实参可由构造参数推导。

| 机制 | 行为及条件 |
|---|---|
| `scoped_lock` | C++17；退出作用域时自动释放锁。 |
| 多参数 `scoped_lock` | 用避免死锁的算法获取多把不同的锁。 |
| `shared_mutex` | C++17；允许多个读者共享访问，或一个写者独占访问。 |
| `shared_lock` | C++14；以共享方式获取支持共享的互斥量。 |
| `unique_lock` | C++11；独占锁，支持移动、手工释放及重新获取。 |

两个线程以相反顺序逐一获取锁，可能各自等待对方。
多参数 `scoped_lock` 避免这种加锁顺序死锁。
它不保证整个程序不存在其他死锁，也不保证公平唤醒。

原书说多锁获取不会持有一把锁而阻塞。
这应理解为避免死锁的策略，并非标准规定的具体调度过程。
锁和数据最好一起声明，且全部访问遵守同一个约定。

共享状态还需表示工作是否完成，通常比函数调用与返回复杂。
共享大型输入可能减少复制，但加锁也有成本。
紧凑容器的复制可能很快，应在测量后再选择实现方式。

示例：[互斥量与锁示例](../examples/18_concurrency/18_03_01_multi_mutex_transfer_and_shared_reading.cpp)。完整模块补充：C++23；不含模块导入：C++20。

```cpp
// 对应《A Tour of C++》第 3 版 §18.3.1（mutexes and Locks）；原书第 241 页。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20；默认按 C++23 验证。

#include <cassert>
import std;

struct Account {
    std::mutex mutex;
    int balance;
};
void transfer(Account& source, Account& destination, int amount)
{
    assert(&source != &destination); // 同一互斥量不能重复传入 scoped_lock。
    std::scoped_lock lock{source.mutex, destination.mutex};
    source.balance -= amount;
    destination.balance += amount;
}
class Catalog {
public:
    void set(int value) { std::unique_lock lock{mutex_}; value_ = value; }
    int read() const { std::shared_lock lock{mutex_}; return value_; }
private:
    mutable std::shared_mutex mutex_;
    int value_ = 0;
};
int main()
{
    Account first{{}, 100};
    Account second{{}, 100};
    {
        // 交叉转账共同使用多锁算法，避免相反加锁顺序导致死锁。
        std::jthread worker1{[&] { transfer(first, second, 10); }};
        std::jthread worker2{[&] { transfer(second, first, 20); }};
    }
    Catalog catalog;
    catalog.set(42);
    int result1 = 0;
    int result2 = 0;
    {
        std::jthread reader1{[&] { result1 = catalog.read(); }};
        std::jthread reader2{[&] { result2 = catalog.read(); }};
    }
    assert(first.balance == 110 && second.balance == 90);
    assert(result1 == 42 && result2 == 42);
    std::cout << "balances=" << first.balance << ',' << second.balance
              << " readers=" << result1 << ',' << result2 << '\n';
}
```

实际输出（C++23；最低标准结果一致）：

```text
balances=110,90 readers=42,42
```

运行方式：

```bash
cmake -B build
cmake --build build --target 18_03_01_multi_mutex_transfer_and_shared_reading
ctest --test-dir build --output-on-failure -R "^(18_03_01_multi_mutex_transfer_and_shared_reading)$"
```

### 18.3.2 原子操作（atomics）

原书第 243—243 页；PDF 第 256—256 页。

**原书双重检查（第 243 页）：**默认 atomic 操作是顺序一致，不是 relaxed。

```cpp
import std;
using namespace std;
struct X { int value = 0; };
mutex mut;
atomic<bool> init_x; // C++20 起默认初始化为 false
X x;
void user()
{
    if (!init_x) {
        lock_guard lck{mut};
        if (!init_x) {
            x.value = 42; // 补齐原书省略的非平凡初始化位置
            init_x = true;
        }
    }
    // 此后只读 x，不再无锁修改它
}
```

下方 release/acquire 是同一发布场景的内存顺序对照。
不能只把 init_x 改为普通 bool，也不能任意去掉发布与读取之间的同步。

原子变量（atomic）为少量共享状态提供不可分割的操作。
互斥量可保护任意大小的临界区；原子操作不能替代它的一切用途。
原书用双重检查初始化说明原子标记的作用。

第一次检查避免每次都加锁，第二次检查防止重复初始化。
若标记是普通 `bool`，并发读写该标记会产生数据竞争。
即使将标记设为原子变量，也不能任意选择内存顺序。

原书采用默认顺序一致操作，能发布初始化结果。
下例用 release/acquire 明确表达发布与读取关系。
锁内的第二次检查已有互斥量提供同步，因此可用 relaxed。

标记发布后，实际数据保持只读。
若只需一次初始化，局部静态对象或 `call_once` 往往更合适。
原子是否无锁由类型和实现决定；无锁算法需要专门论证。

示例：[原子操作示例](../examples/18_concurrency/18_03_02_atomic_publication_and_double_checked_initialization.cpp)。完整模块补充：C++23；不含模块导入：C++20。

```cpp
// 对应《A Tour of C++》第 3 版 §18.3.2（atomics）；原书第 243 页。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20；默认按 C++23 验证。

#include <cassert>
import std;

class PublishedValue {
public:
    int get()
    {
        // acquire 读取发布标记，使初始化写入对当前线程可见。
        if (!ready_.load(std::memory_order_acquire)) {
            std::lock_guard lock{mutex_};
            if (!ready_.load(std::memory_order_relaxed)) {
                value_ = 42;
                ++initializations_;
                ready_.store(true, std::memory_order_release);
            }
        }
        return value_; // 发布后保持只读，不能在这里继续无锁修改。
    }
    int initializations() const { return initializations_; }
private:
    std::mutex mutex_;
    std::atomic<bool> ready_{false};
    int value_ = 0;
    int initializations_ = 0;
};
int main()
{
    PublishedValue published;
    int first = 0;
    int second = 0;
    {
        std::jthread worker1{[&] { first = published.get(); }};
        std::jthread worker2{[&] { second = published.get(); }};
    }
    const int count = published.initializations(); // join 后才能读这个普通计数器。
    assert(first == 42 && second == 42 && count == 1);
    std::cout << "values=" << first << ',' << second << " initializations=" << count << '\n';
}
```

实际输出（C++23；最低标准结果一致）：

```text
values=42,42 initializations=1
```

运行方式：

```bash
cmake -B build
cmake --build build --target 18_03_02_atomic_publication_and_double_checked_initialization
ctest --test-dir build --output-on-failure -R "^(18_03_02_atomic_publication_and_double_checked_initialization)$"
```

## 18.4 等待事件（Waiting for Events）

原书第 243—245 页；PDF 第 256—258 页。

**原书消息协议（第 244—245 页）：**Message 的字段与处理函数由应用定义。

```cpp
import std;
using namespace std;
struct Message { int value = 0; };
queue<Message> mqueue;
condition_variable mcond;
mutex mmutex;
void process(Message);
void consumer()
{
    while (true) {
        unique_lock lck{mmutex};
        mcond.wait(lck, [] { return !mqueue.empty(); });
        auto m = mqueue.front();
        mqueue.pop();
        lck.unlock();
        process(m);
    }
}
void producer()
{
    while (true) {
        Message m; // 补入消息内容
        scoped_lock lck{mmutex};
        mqueue.push(m);
        mcond.notify_one();
    }
}
```

这是原书持续服务的协议片段，不作为有限教程程序直接运行。
下方 closed 标记提供结束协议，并把通知放在解锁后；原例在锁内通知也合法。

线程可等待任务完成、外部事件或一段时间。
`this_thread` 指当前线程，单线程程序也可使用它。
`sleep_for` 接受时长；实际返回时刻受调度影响。

原书用 `high_resolution_clock::now()` 在等待前后计时。
`duration_cast<nanoseconds>(t1-t0)` 转换输出单位。
时钟是否单调取决于实现，测量间隔更适合 `steady_clock`。

条件变量（condition variable）让线程等待共享条件成立。
队列、条件谓词和关闭标记都由同一互斥量保护。
`wait` 释放锁并等待，返回前重新获取锁。

谓词处理虚假唤醒，也处理消息已被其他消费者取走的情况。
通知本身不保存消息；可观察的状态由队列保存，并通过谓词检查。
下例增加关闭协议：生产结束后先排空队列，再结束消费者任务。

原书使用无限生产与消费循环，本示例需要正常退出。
取出消息后先解锁，再处理消息，缩短临界区。
`notify_one` 唤醒等待者，不保证其立即执行。

`condition_variable::wait` 需要 `unique_lock<mutex>&`。
这是因为等待操作需要释放并重新获取互斥量，无需复制锁对象。
`unique_lock` 可移动但不可复制，且一次管理一把锁。

示例：[等待事件示例](../examples/18_concurrency/18_04_condition_variable_queue_and_close_protocol.cpp)。完整模块补充：C++23；不含模块导入：C++20。

```cpp
// 对应《A Tour of C++》第 3 版 §18.4（Waiting for Events）；原书第 243 页。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20；默认按 C++23 验证。

#include <cassert>
import std;

int main()
{
    std::queue<int> messages;
    std::mutex mutex;
    std::condition_variable ready;
    bool closed = false;
    std::vector<int> processed;
    {
        std::jthread consumer{[&] {
            for (;;) {
                std::unique_lock lock{mutex};
                // 谓词处理虚假唤醒；关闭后仍先处理队列中的消息。
                ready.wait(lock, [&] { return closed || !messages.empty(); });
                if (messages.empty()) break;
                const int message = messages.front();
                messages.pop();
                lock.unlock(); // 处理消息不占用队列锁。
                processed.push_back(message * 2);
            }
        }};
        std::jthread producer{[&] {
            for (int message : {1, 2, 3}) {
                { std::scoped_lock lock{mutex}; messages.push(message); }
                ready.notify_one(); // 通知可以在锁外进行；状态受同一把锁保护。
            }
            { std::scoped_lock lock{mutex}; closed = true; }
            ready.notify_one();
        }};
    }
    assert((processed == std::vector<int>{2, 4, 6}));
    // sleep_for 表达等待时长；实际耗时受调度影响，不能用于正确性断言。
    const std::chrono::milliseconds pause{20};
    const auto before = std::chrono::steady_clock::now();
    std::this_thread::sleep_for(pause);
    const auto after = std::chrono::steady_clock::now();
    const auto elapsed = std::chrono::duration_cast<std::chrono::nanoseconds>(after - before);
    std::cout << "elapsed_ns=" << elapsed.count() << " requested_pause_ms=" << pause.count() << " processed:";
    for (int value : processed) std::cout << ' ' << value;
    std::cout << '\n';
}
```

实际输出（C++23；耗时是本次运行快照，每次可能不同）：

```text
elapsed_ns=25014083 requested_pause_ms=20 processed: 2 4 6
```

运行方式：

```bash
cmake -B build
cmake --build build --target 18_04_condition_variable_queue_and_close_protocol
ctest --test-dir build --output-on-failure -R "^(18_04_condition_variable_queue_and_close_protocol)$"
```

## 18.5 任务通信（Communicating Tasks）

原书第 245—245 页；PDF 第 258—258 页。

`<future>` 支持按任务和结果组织程序。
这些接口可减少用户直接操作线程和锁的需要。

| 设施 | 职责 |
|---|---|
| `promise` / `future` | 写入结果或异常，并在另一端读取。 |
| `packaged_task` | 包装可调用对象，把返回值或异常写入共享状态。 |
| `async` | 启动可能异步执行的任务，并返回 future。 |

使用任务抽象，并不意味着每个对象都会自行启动线程。
包装任务可以在调用线程执行，也可以移交给工作线程。
下面分别展示这三个层次的结果传递。

示例：[任务通信示例](../examples/18_concurrency/18_05_task_abstractions_and_value_channels.cpp)。完整模块补充：C++23；不含模块导入：C++11。

```cpp
// 对应《A Tour of C++》第 3 版 §18.5（Communicating Tasks）；原书第 245 页。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11；默认按 C++23 验证。

#include <cassert>
import std;

int main()
{
    std::promise<int> promise;
    auto promised = promise.get_future();
    promise.set_value(10); // promise 写入共享状态，future 读取它。
    std::packaged_task<int()> packaged{[] { return 20; }};
    auto wrapped = packaged.get_future();
    packaged(); // 包装器也可以在当前线程执行，并不自行创建线程。
    auto launched = std::async(std::launch::async, [] { return 30; });
    const int first = promised.get();
    const int second = wrapped.get();
    const int third = launched.get();
    assert(first == 10 && second == 20 && third == 30);
    std::cout << "promise=" << first << " packaged=" << second << " async=" << third << '\n';
}
```

实际输出（C++23；最低标准结果一致）：

```text
promise=10 packaged=20 async=30
```

运行方式：

```bash
cmake -B build
cmake --build build --target 18_05_task_abstractions_and_value_channels
ctest --test-dir build --output-on-failure -R "^(18_05_task_abstractions_and_value_channels)$"
```

### 18.5.1 future 与 promise（future and promise）

原书第 245—247 页；PDF 第 258—260 页。

`promise` 的写入端与 `future` 的读取端共享一个状态。
任务可调用 `set_value`，或调用 `set_exception`。
`get` 等待状态就绪，返回值或重新抛出异常。

| 原书图中的关系 | 数据流 |
|---|---|
| 任务 2 → promise | `set_value()` 或 `set_exception()`。 |
| promise → 共享状态 → future | 实现负责传递结果并建立同步关系。 |
| future → 任务 1 | `get()` 消费结果；尚未就绪时阻塞。 |

因此，用户无需显式加锁来传递这一个结果。
`current_exception()` 在 catch 内取得当前异常。
接收者可在调用 `get()` 时处理异常，也可继续向调用者传播。

普通 `future` 的结果只能读取一次，调用 `get()` 后不再有效。`std::shared_future` 则允许重复调用 `get()`。
任务不能让异常逃出线程入口；此处在 catch 中将异常写入共享状态。原书指出，这些术语是历史命名，并非作者创造。

示例：[future 与 promise示例](../examples/18_concurrency/18_05_01_promise_value_and_exception_transfer.cpp)。完整模块补充：C++23；不含模块导入：C++20。

```cpp
// 对应《A Tour of C++》第 3 版 §18.5.1（future and promise）；原书第 245 页。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20；默认按 C++23 验证。

#include <cassert>
import std;

void compute(std::promise<int>& result, bool fail)
{
    try {
        if (fail) throw std::runtime_error{"calculation failed"};
        result.set_value(42);
    } catch (...) {
        // current_exception 保留被捕获的异常，get 在接收线程重抛。
        result.set_exception(std::current_exception());
    }
}
int main()
{
    std::promise<int> good_promise;
    std::promise<int> bad_promise;
    auto good = good_promise.get_future();
    auto bad = bad_promise.get_future();
    std::jthread worker1{compute, std::ref(good_promise), false};
    std::jthread worker2{compute, std::ref(bad_promise), true};
    const int value = good.get();
    std::string error;
    try { static_cast<void>(bad.get()); }
    catch (const std::runtime_error& exception) { error = exception.what(); }
    assert(value == 42 && error == "calculation failed");
    assert(!good.valid() && !bad.valid()); // 普通 future 的 get 消费其共享状态。
    std::cout << "value=" << value << " error=" << error << '\n';
}
```

实际输出（C++23；最低标准结果一致）：

```text
value=42 error=calculation failed
```

运行方式：

```bash
cmake -B build
cmake --build build --target 18_05_01_promise_value_and_exception_transfer
ctest --test-dir build --output-on-failure -R "^(18_05_01_promise_value_and_exception_transfer)$"
```

### 18.5.2 包装任务（packaged_task）

原书第 247—247 页；PDF 第 260—260 页。

**原书包装任务（第 247 页）：**以下保留其类型不一致和资源边界，不能运行。

```cpp
// 未定义行为：&*end 解引用尾后迭代器；类型不一致还使 comp2 无法编译。
double accum(vector<double>::iterator beg, vector<double>::iterator end, double init)
{
    return accumulate(&*beg, &*end, init);
}
double comp2(vector<double>& v)
{
    packaged_task pt0{accum};
    packaged_task pt1{accum};
    future<double> f0{pt0.get_future()};
    future<double> f1{pt1.get_future()};
    double* first = &v[0];
    thread t1{move(pt0), first, first + v.size()/2, 0};
    thread t2{move(pt1), first + v.size()/2, first + v.size(), 0};
    return f0.get() + f1.get();
}
```

即使修好签名，空 v 的 v[0] 仍不合法，且未 join 的 thread 在析构时会调用 terminate。
原教学目标是两半 double 求和与 future 收集；应直接传递迭代器并确保两条线程结束。
下方 int 验证是同一分割策略的补充，不把整数数据当作原参数类型。

`packaged_task` 将函数返回值或异常送入其共享状态。
`get_future()` 获得对应的读取端。
模板实参指定函数签名，构造参数传入实际的可调用对象。

包装任务拥有共享状态，不可复制，但可移动。
移动给线程后，用户只需从 future 收集结果。
这种机制也适合表达外部服务请求及其响应。

原书把向量分为两半，并调用 `accumulate`。
这里保留分割策略，直接传递迭代器，并增加空范围验证。
使用整数验证确定结果，不以浮点精确相等判断正确性。

**原书修正：**印出的函数解引用尾迭代器，且调用参数类型不一致。
原例还销毁了尚未 join 的 `thread`；即使 future 已取得结果，也会终止程序。
此处统一迭代器签名，并用 `jthread` 确保等待线程结束。

示例：[包装任务示例](../examples/18_concurrency/18_05_02_packaged_task_split_ranges_and_join.cpp)。完整模块补充：C++23；不含模块导入：C++20。

```cpp
// 对应《A Tour of C++》第 3 版 §18.5.2（packaged_task）；原书第 247 页。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20；默认按 C++23 验证。

#include <cassert>
import std;

using Iterator = std::vector<int>::const_iterator;
int sum_range(Iterator first, Iterator last, int initial)
{
    // 直接传递迭代器；last 可以是 end，但不能解引用尾后迭代器。
    return std::accumulate(first, last, initial);
}
int split_sum(const std::vector<int>& values)
{
    const auto middle = values.begin() + static_cast<std::ptrdiff_t>(values.size() / 2);
    std::packaged_task<int(Iterator, Iterator, int)> first_task{sum_range};
    std::packaged_task<int(Iterator, Iterator, int)> second_task{sum_range};
    auto first = first_task.get_future();
    auto second = second_task.get_future();
    // 包装任务不可复制；移动后由线程拥有。jthread 保证异常路径也等待结束。
    std::jthread worker1{std::move(first_task), values.begin(), middle, 0};
    std::jthread worker2{std::move(second_task), middle, values.end(), 0};
    return first.get() + second.get();
}
int main()
{
    const int total = split_sum({1, 2, 3, 4, 5});
    const int empty = split_sum({});
    assert(total == 15 && empty == 0);
    std::cout << "sum=" << total << " empty=" << empty << '\n';
}
```

实际输出（C++23；最低标准结果一致）：

```text
sum=15 empty=0
```

运行方式：

```bash
cmake -B build
cmake --build build --target 18_05_02_packaged_task_split_ranges_and_join
ctest --test-dir build --output-on-failure -R "^(18_05_02_packaged_task_split_ranges_and_join)$"
```

### 18.5.3 异步调用（async()）

原书第 247—248 页；PDF 第 260—261 页。

**原书四分区（第 248 页）：**保留默认 async 策略与 10,000 项阈值。
accum 应接受实际传入的指针或改为全程使用迭代器。

```cpp
import std;
using namespace std;
double accum(const double* beg, const double* end, double init)
{
    return accumulate(beg, end, init);
}
double comp4(vector<double>& v)
{
    if (v.size() < 10'000) return accumulate(v.begin(), v.end(), 0.0);
    auto v0 = v.data();
    auto sz = v.size();
    auto f0 = async(accum, v0, v0 + sz/4, 0.0);
    auto f1 = async(accum, v0 + sz/4, v0 + sz/2, 0.0);
    auto f2 = async(accum, v0 + sz/2, v0 + sz*3/4, 0.0);
    auto f3 = async(accum, v0 + sz*3/4, v0 + sz, 0.0);
    return f0.get() + f1.get() + f2.get() + f3.get();
}
```

短路径不解引用 end，长路径至少有 10,000 项，data 指向真实数组。
默认策略可能选择 deferred；下方显式 launch::async 是另一个执行策略对照。

可把任务看作可能与调用者同时执行的函数。
`async` 将任务启动、实际执行和结果读取分开。
调用者可以集中组织任务，通常无需手工管理线程，也无需为结果传递加锁。

| 策略 | 标准保证 |
|---|---|
| `launch::async` | 在另一个线程执行。 |
| `launch::deferred` | 首次进行非定时等待时，在等待者的线程中执行。 |
| 默认策略 | 允许实现从 async 和 deferred 中选择。 |

普通 `future` 析构通常只释放共享状态，不要求等待任务。
若状态由采用 `launch::async` 的 `std::async` 创建，规则不同。
释放最后一个引用时，可能等待尚未完成的后台任务。

采用 `deferred` 的状态无需等待这类后台线程。

原书描述实现可依据空闲处理器决定执行方式。
这是一种可能的实现策略；标准不保证检测处理器，也不保证使用线程池。
`async` 可以配合锁，但共享资源会削弱此节的独立任务模型。

原书以 10,000 个元素为启动阈值，并分四段求和。
阈值只是未经性能证明的估计，不能作为通用调优规则。
对标准算法，可优先研究并行算法的适用条件。

`async` 也可执行输入或外部信息请求，以保持主程序响应。
下例验证短路径、四分区路径和 deferred 策略。
它不测量加速比，也不保证任务运行次序。

示例：[异步调用示例](../examples/18_concurrency/18_05_03_async_partitioning_and_launch_policies.cpp)。完整模块补充：C++23；不含模块导入：C++14。

```cpp
// 对应《A Tour of C++》第 3 版 §18.5.3（async()）；原书第 247 页。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++14；默认按 C++23 验证。

#include <cassert>
import std;

using Iterator = std::vector<int>::const_iterator;
int sum_range(Iterator first, Iterator last)
{
    return std::accumulate(first, last, 0);
}
int partition_sum(const std::vector<int>& values)
{
    if (values.size() < 10'000) return sum_range(values.begin(), values.end());
    const auto size = static_cast<std::ptrdiff_t>(values.size());
    const auto first = values.begin();
    // 明确要求异步执行；四个任务只读各自范围，不访问共享可变状态。
    auto part1 = std::async(std::launch::async, sum_range, first, first + size / 4);
    auto part2 = std::async(std::launch::async, sum_range, first + size / 4, first + size / 2);
    auto part3 = std::async(std::launch::async, sum_range, first + size / 2, first + size * 3 / 4);
    auto part4 = std::async(std::launch::async, sum_range, first + size * 3 / 4, values.end());
    return part1.get() + part2.get() + part3.get() + part4.get();
}
int main()
{
    const int small = partition_sum({1, 2, 3});
    const int large = partition_sum(std::vector<int>(10'003, 1));
    // 调用 get 时，deferred 策略在调用线程执行任务；默认策略不保证并行。
    auto deferred = std::async(std::launch::deferred, [] { return 7; });
    const bool pending = deferred.wait_for(std::chrono::seconds{0}) == std::future_status::deferred;
    const int later = deferred.get();
    assert(small == 6 && large == 10'003 && pending && later == 7);
    std::cout << "small=" << small << " large=" << large << " deferred=" << later << '\n';
}
```

实际输出（C++23；最低标准结果一致）：

```text
small=6 large=10003 deferred=7
```

运行方式：

```bash
cmake -B build
cmake --build build --target 18_05_03_async_partitioning_and_launch_policies
ctest --test-dir build --output-on-failure -R "^(18_05_03_async_partitioning_and_launch_policies)$"
```

### 18.5.4 停止线程（Stopping a thread）

原书第 248—250 页；PDF 第 261—263 页。

**原书停止协议（第 249 页）：**先保留搜索器的全局原子下标与两个独立 stop source。

```cpp
import std;
using namespace std;
using namespace std::chrono_literals;
atomic<int> result = -1;
template<class T> struct Range { T* first; T* last; };
bool match(const string&, const string&);
void find(stop_token tok, const string* base, const Range<string> r, const string target)
{
    for (string* p = r.first; p != r.last && !tok.stop_requested(); ++p) {
        if (match(*p, target)) {
            result = static_cast<int>(p - base); // 原例直接窄化，要求下标可由 int 表示
            return;
        }
    }
}
void find_all(vector<string>& vs, const string& key)
{
    int mid = static_cast<int>(vs.size()/2);
    string* pvs = &vs[0]; // 前提：vs 非空
    stop_source ss1{};
    jthread t1(::find, ss1.get_token(), pvs, Range{pvs, pvs + mid}, key);
    stop_source ss2{};
    jthread t2(::find, ss2.get_token(), pvs, Range{pvs + mid, pvs + vs.size()}, key);
    while (result == -1) this_thread::sleep_for(10ms);
    ss1.request_stop();
    ss2.request_stop();
}
```

原页在线程构造处直接写 find；引入 std 名称后会与 std::find 的重载集合冲突，无法推导可调用参数。
这里用 `::find` 指定原全局搜索函数。
这个片段不作为一般教程入口运行：未命中时永久等待；全局 result 未重置也妨碍重复调用。
两个命中线程可覆盖彼此的下标，原子赋值只消除数据竞争，不选择首个或最小结果。
下方改用每次调用的局部原子、共享停止状态和 join，明确支持空输入与未命中。

强行终止线程可能遗留锁、子线程或数据库连接。
收到停止请求后，任务应自行清理资源并正常退出。
`stop_source` 创建停止状态，`stop_token` 观察该状态。

任务在循环中检查 `stop_requested()`。
请求不会强制中断任务，也不保证其立即返回。
`jthread` 可自动把自己的 token 传给相应入口函数。

原书的搜索器分成两段，用原子下标传回命中位置。
调用者每 10 ms 轮询，再向两个 stop source 请求停止。
若没有命中，原书循环永远不退出；空输入也不能取 `&v[0]`。

下例共享停止状态，命中者请求停止其他搜索器。
调用者等待各任务完成有限范围的搜索，因此没有结果时也能退出。
原子结果只接受第一个发布者的结果，不保证返回最小匹配下标。

`stop_callback` 注册停止回调；第一次请求停止会执行它。
重复请求不重复执行同一回调。
示例用唯一匹配，避免对调度结果作断言。

示例：[停止线程示例](../examples/18_concurrency/18_05_04_cooperative_search_stop_and_no_match.cpp)。完整模块补充：C++23；不含模块导入：C++20。

```cpp
// 对应《A Tour of C++》第 3 版 §18.5.4（Stopping a thread）；原书第 248 页。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20；默认按 C++23 验证。

#include <cassert>
import std;

int find_any(const std::vector<std::string>& values, const std::string& target)
{
    std::atomic<int> result{-1};
    std::stop_source stop;
    auto search = [&](std::stop_token token, std::size_t first, std::size_t last) {
        for (auto index = first; index != last && !token.stop_requested(); ++index) {
            if (values[index] == target) {
                int expected = -1;
                // 只发布第一个结果；多个匹配时结果下标不保证最小。
                result.compare_exchange_strong(expected, static_cast<int>(index));
                stop.request_stop(); // 所有工作线程共享同一个停止状态。
                return;
            }
        }
    };
    const auto middle = values.size() / 2;
    std::jthread worker1{search, stop.get_token(), std::size_t{0}, middle};
    std::jthread worker2{search, stop.get_token(), middle, values.size()};
    worker1.join();
    worker2.join(); // 未命中也会走完范围，正常结束，无需无限轮询。
    return result.load();
}
int main()
{
    const std::vector<std::string> values{"red", "green", "blue", "white"};
    const int found = find_any(values, "blue");
    const int missing = find_any(values, "black");
    const int empty = find_any({}, "blue");
    assert(found == 2 && missing == -1 && empty == -1);
    std::stop_source source;
    int callbacks = 0;
    std::stop_callback callback{source.get_token(), [&] { ++callbacks; }};
    const bool first_request = source.request_stop();
    const bool second_request = source.request_stop();
    assert(first_request && !second_request && callbacks == 1);
    std::cout << "found=" << found << " missing=" << missing << " empty=" << empty
              << " callbacks=" << callbacks << '\n';
}
```

实际输出（C++23；最低标准结果一致）：

```text
found=2 missing=-1 empty=-1 callbacks=1
```

运行方式：

```bash
cmake -B build
cmake --build build --target 18_05_04_cooperative_search_stop_and_no_match
ctest --test-dir build --output-on-failure -R "^(18_05_04_cooperative_search_stop_and_no_match)$"
```

## 18.6 协程（Coroutines）

原书第 250—251 页；PDF 第 263—264 页。

**原书 Fibonacci（第 250 页）：**generator 是当时未标准化、未给出实现的库类型。
这里保留出版时的伪接口，不假定它就是 C++23 std::generator。

```cpp
// 逻辑错误：第一次恢复后 a==b==1，while(a<b) 结束，不能产生书中后续序列。
generator<long long> fib()
{
    long long a = 0;
    long long b = 1;
    while (a < b) {
        auto next = a + b;
        co_yield next;
        a = b;
        b = next;
    }
    co_return 0;
}
void user(int max)
{
    for (int i = 0; i++ < max;) cout << fib() << ' ';
}
```

再次调用 fib 会创建新协程，不是恢复同一个保存的对象。
原 generator 还未指定 co_return 0 与流输出协议，不能据此要求标准 std::generator 支持它们。
修正后的 C++23 用法是持有一个 `std::generator<long long>`，通过 range-for 消费它；结束使用 `co_return;`。

协程（coroutine）在挂起与恢复之间保存函数状态。
局部变量和控制位置由协程帧保存，而非手工写入函数对象成员。
`co_yield` 产生值并挂起，`co_return` 结束协程。

原书用 Fibonacci 序列生成 1、2、3、5、8、13。
必须保存同一个生成器对象，再重复恢复它。
每次重新调用创建函数会得到新状态，不能推进原来的序列。

协程可以同步使用，也可由异步机制在结果就绪后恢复。
协程自身不保证并发，也不等同于线程。
优化器可能内联或展开同步协程，但标准不保证进行这些优化。

| 接口 | 本例含义 |
|---|---|
| `get_return_object` | 建立拥有帧的返回对象。 |
| `initial_suspend` | 创建后先挂起，由 `next()` 启动。 |
| `yield_value` | 保存产出的值并挂起。 |
| `final_suspend` | 结束后保留帧，等待拥有者释放。 |
| `unhandled_exception` | 保存异常，恢复方重新抛出。 |
| `destroy` | 析构时释放协程帧及其局部对象。 |

原书指出 C++20 只有底层框架，未提供标准 generator。
C++23 已加入 `std::generator`，但本地两套标准库均未实现它。
下面的 `Generator` 是基于标准协程接口的教学类型。

这个类型并非 `std::generator`，也不是完整的生产库。
它只支持本例按值生成整数，并以唯一所有权管理协程帧。
实际项目应优先采用支持条件明确的协程库，如原书列出的 CppCoro。

**原书修正：**原例先产出 1，恢复后 `a`、`b` 都为 1。
此时 `a<b` 为假，循环立即结束，无法生成后续各项。

本例改为持续生成，并在每次加法前检查溢出边界。
这项检查保护修正后的循环，不是原例提前结束的原因。
`co_return;` 与本例的 `return_void` 协议一致。

本例不承诺协程帧大小或优化后的机器指令。

示例：[协程示例](../examples/18_concurrency/18_06_coroutine_generator_state_and_frame_ownership.cpp)。完整模块补充：C++23；不含模块导入：C++20。

```cpp
// 对应《A Tour of C++》第 3 版 §18.6（Coroutines）；原书第 250 页。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20；默认按 C++23 验证。

#include <cassert>
import std;

template<class T>
class Generator {
public:
    struct Promise;
    using promise_type = Promise; // 编译器规定的接口名称。
    using Handle = std::coroutine_handle<Promise>;
    struct Promise {
        T value{};
        std::exception_ptr error;
        Generator get_return_object() { return Generator{Handle::from_promise(*this)}; }
        std::suspend_always initial_suspend() noexcept { return {}; }
        std::suspend_always final_suspend() noexcept { return {}; }
        std::suspend_always yield_value(T next) noexcept { value = next; return {}; }
        void return_void() noexcept {}
        void unhandled_exception() noexcept { error = std::current_exception(); }
    };
    explicit Generator(Handle handle) : handle_{handle} {}
    Generator(const Generator&) = delete;
    Generator& operator=(const Generator&) = delete;
    Generator(Generator&& other) noexcept : handle_{std::exchange(other.handle_, {})} {}
    Generator& operator=(Generator&&) = delete;
    ~Generator() { if (handle_) handle_.destroy(); } // 唯一所有者释放协程帧。
    bool next()
    {
        if (!handle_ || handle_.done()) return false;
        handle_.resume();
        if (handle_.promise().error) std::rethrow_exception(handle_.promise().error);
        return !handle_.done();
    }
    T value() const { return handle_.promise().value; } // 前提：刚调用的 next 返回成功。
private:
    Handle handle_;
};
Generator<long long> fibonacci()
{
    long long first = 0;
    long long second = 1;
    for (;;) {
        // 在相加前检查边界，不能先溢出再用比较判断结束。
        if (first > std::numeric_limits<long long>::max() - second) co_return;
        const auto next = first + second;
        co_yield next;
        first = second;
        second = next;
    }
}
int main()
{
    auto sequence = fibonacci(); // 保留同一个返回对象，下次恢复时继续使用已有状态。
    const std::vector<long long> expected{1, 2, 3, 5, 8, 13};
    for (auto value : expected) {
        const bool available = sequence.next();
        assert(available && sequence.value() == value);
        std::cout << sequence.value() << ' ';
    }
    std::cout << '\n';
    // 把剩余序列读完，验证协程可以在整数边界前正常结束。
    while (sequence.next()) {}
    const bool after_end = sequence.next();
    assert(!after_end);
}
```

实际输出（C++23；最低标准结果一致）：

```text
1 2 3 5 8 13 
```

运行方式：

```bash
cmake -B build
cmake --build build --target 18_06_coroutine_generator_state_and_frame_ownership
ctest --test-dir build --output-on-failure -R "^(18_06_coroutine_generator_state_and_frame_ownership)$"
```

**C++23 标准接口对照：**
[18_06_cpp23_standard_generator.cpp](../examples/18_concurrency/18_06_cpp23_standard_generator.cpp)
保留真实 `std::generator<long long>`，不使用同名替代实现。
功能宏 `__cpp_lib_generator >= 202207L` 表示该组件可用；需要包含 `<generator>`。

```cpp
// 最低标准：C++23（标准库模块）。
// 对应《A Tour of C++》第 3 版 §18.6（Coroutines）；原书第 250 页。
// C++23 对照：使用真实 std::generator；还需要标准库提供该组件。
#include <cassert>
#include <version>
import std;
#if defined(__cpp_lib_generator) && __cpp_lib_generator >= 202207L

std::generator<long long> fib()
{
    long long a = 0;
    long long b = 1;
    for (;;) {
        if (a > std::numeric_limits<long long>::max() - b) co_return;
        const auto next = a + b;
        co_yield next;
        a = b;
        b = next;
    }
}
#endif

int main()
{
#if defined(__cpp_lib_generator) && __cpp_lib_generator >= 202207L
    auto sequence = fib(); // 只创建一次，迭代时恢复同一协程。
    const long long expected[]{1, 2, 3, 5, 8, 13};
    int index = 0;
    for (long long value : sequence) {
        assert(value == expected[index]);
        std::cout << value << ' ';
        if (++index == 6) break;
    }
    assert(index == 6);
    std::cout << '\n';
#else
    std::cout << "std::generator unavailable; standard branch not executed\n";
#endif
}
```

当前 libc++ 未提供此组件，仅执行了提示分支：

```text
std::generator unavailable; standard branch not executed
```

支持时，标准分支消费同一生成器并核对原书意图的六项序列。
标准分支在当前环境未编译执行；C++20 教学类型的运行结果不能替它作证。

### 18.6.1 协作式多任务（Cooperative Multitasking）

原书第 251—253 页；PDF 第 264—266 页。

**原书事件与动作（第 251—253 页）：**事件包装器保存名称与动作，调用动作时不输出名称。

```cpp
import std;
using namespace std;
struct Event_base {
    virtual void operator()() = 0;
    virtual ~Event_base() {}
};
template<class Act>
struct Event : Event_base {
    Event(const string n, Act a) : name{n}, act{move(a)} {}
    string name;
    Act act;
    void operator()() override { act(); }
};
```

原调度数据为 `vector order{0,1,1,0,1,0,1,0,0}`。
它依次调用 sequencer(10) 五次、char_seq('a') 四次；动作各自写 `value: ...`。
原书先 new 两个 Event，再逐个 delete；异常安全补全应使用 unique_ptr。

原 task 的核心协议如下，缺少帧的所有权处理：

```cpp
// 资源泄漏：task 不销毁 coroutine_handle 指向的帧，复制也未受限制。
struct task {
    void operator()() { coro.resume(); }
    struct promise_type {
        suspend_always initial_suspend() { return {}; }
        suspend_always final_suspend() noexcept { return {}; }
        suspend_always yield_value(int) { return {}; }
        auto get_return_object() { return task{handle_type::from_promise(*this)}; }
        void return_void() {}
        void unhandled_exception() { exit(1); }
    };
    using handle_type = coroutine_handle<promise_type>;
    task(handle_type h) : coro(h) {}
    handle_type coro;
};
```

两个动作的原循环都是无限循环，分别在 co_yield 0 后递增。
调用者只恢复有限次；整数接近溢出时还需停止。下方限制五次与四次，保留原调度结果。

协作式多任务由任务主动交还控制权。
英文术语为 cooperative multitasking。

原书借鉴 Simula 的思路，组织事件驱动的模拟系统。
Knuth 也指出，协程往往在复杂系统中更能体现价值。

系统可由许多小任务构成：生成请求、计算结果和输出。
请求源可以是随机数，也可以是真实数据。
作者倾向通过消息队列连接这些任务。

任务完成一次工作后，进入事件队列，等待下一次恢复。
调度器从队列中选出待运行的任务，无需因此创建操作系统线程。
此例按预定索引顺序调度两个协程。

| 原书设计要素 | 示例实现 |
|---|---|
| 多个保存状态的任务 | 整数序列与字符序列各自保存局部变量。 |
| 统一调用不同类型 | `EventBase` 虚接口与 `Event<Act>`。 |
| 调度器选择任务 | `order` 指定下一次恢复哪个事件。 |
| 事件的附加信息 | 名称随动作一起保存。 |

原书给出线程栈约一至二 MB、协程约数十字节的量级估计。
这些数值和切换成本均依赖实现，不是标准保证。
大量小任务可能节省空间，但必须根据真实负载测量。

`Task` 的 promise 类型规定挂起、恢复和异常处理协议。
`coroutine_handle` 引用协程帧，本身不会自动释放帧。
原书只展示实现提示，并建议普通用户采用协程库。

**原书修正：**原 `task` 没有销毁帧，也未限制复制。
此处禁止复制、允许移动，并在析构时调用 `destroy()`。
事件以 `unique_ptr` 管理，异常路径也不会漏掉事件对象。

原书两个生成函数实际都返回 `task`。
本例保留两个 Event<Task>，由虚接口提供统一调度；不另加与原例无关的闭包类型。
序列限制生成次数，避免无限递增最终导致溢出。

本例每次调用都执行一次恢复，不抢占正在运行的协程。
两个事件分别拥有动作对象，事件销毁时也销毁相应协程帧。

示例：[协作式多任务示例](../examples/18_concurrency/18_06_01_cooperative_events_and_coroutine_scheduler.cpp)。完整模块补充：C++23；不含模块导入：C++20。

```cpp
// 对应《A Tour of C++》第 3 版 §18.6.1（Cooperative Multitasking）；原书第 251 页。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20；默认按 C++23 验证。

#include <cassert>
import std;

class Task {
public:
    struct Promise;
    using promise_type = Promise;
    using Handle = std::coroutine_handle<Promise>;
    struct Promise {
        std::exception_ptr error;
        Task get_return_object() { return Task{Handle::from_promise(*this)}; }
        std::suspend_always initial_suspend() noexcept { return {}; }
        std::suspend_always final_suspend() noexcept { return {}; }
        std::suspend_always yield_value(int) noexcept { return {}; }
        void return_void() noexcept {}
        void unhandled_exception() noexcept { error = std::current_exception(); }
    };
    explicit Task(Handle handle) : handle_{handle} {}
    Task(const Task&) = delete;
    Task& operator=(const Task&) = delete;
    Task(Task&& other) noexcept : handle_{std::exchange(other.handle_, {})} {}
    Task& operator=(Task&&) = delete;
    ~Task() { if (handle_) handle_.destroy(); }
    void operator()()
    {
        if (!handle_ || handle_.done()) return;
        handle_.resume();
        if (handle_.promise().error) std::rethrow_exception(handle_.promise().error);
    }
private:
    Handle handle_;
};
struct EventBase {
    virtual void operator()() = 0;
    virtual ~EventBase() = default;
};
template<class Act>
class Event : public EventBase {
public:
    Event(std::string name, Act action) : name_{std::move(name)}, action_{std::move(action)} {}
    void operator()() override { action_(); } // 原书事件保存名称，但输出由动作负责。
private:
    std::string name_;
    Act action_;
};
Task sequencer(int start, int step = 1)
{
    for (int value = start; value < start + step * 5; value += step) {
        std::cout << "value: " << value << '\n';
        co_yield 0; // 交还控制权；下一次恢复时继续此处之后的操作。
    }
}
Task char_seq(char start)
{
    for (char value = start; value < start + 4; ++value) {
        std::cout << "value: " << value << '\n';
        co_yield 0;
    }
}
int main()
{
    std::vector<std::unique_ptr<EventBase>> events;
    events.push_back(std::make_unique<Event<Task>>("integers ", sequencer(10)));
    // 原书两个动作都返回 Task；分别拥有各自保存的协程状态。
    events.push_back(std::make_unique<Event<Task>>("chars   ", char_seq('a')));
    const std::vector<int> order{0, 1, 1, 0, 1, 0, 1, 0, 0};
    int calls = 0;
    for (int index : order) {
        (*events[static_cast<std::size_t>(index)])();
        ++calls;
    }
    assert(calls == 9);
    events.clear(); // 销毁两个事件，也释放它们各自拥有的协程帧。
    // Event 和 Task 的所有者在退出时销毁对象和协程帧，释放 new 分配的资源。
}
```

实际输出（C++23；最低标准结果一致）：

```text
value: 10
value: a
value: b
value: 11
value: c
value: 12
value: d
value: 13
value: 14
```

运行方式：

```bash
cmake -B build
cmake --build build --target 18_06_01_cooperative_events_and_coroutine_scheduler
ctest --test-dir build --output-on-failure -R "^(18_06_01_cooperative_events_and_coroutine_scheduler)$"
```

## 18.7 建议（Advice）

原书第 253—254 页；PDF 第 266—267 页。

以下保留原书 36 条建议及次序，并按标准接口修正锁复制的表述。
有关无锁操作、协程帧大小和性能的建议，
仍需满足正文说明的条件。

| 序号 | 原书内容与必要修正 |
|---|---|
| 1 | 并发用于改善响应性或吞吐量；§18.1。 |
| 2 | 在成本可承受的范围内，使用最高层抽象；§18.1。 |
| 3 | 考虑进程作为线程的替代；§18.1。 |
| 4 | 标准库并发接口具有类型安全性；§18.1。 |
| 5 | 内存模型使多数程序员无需直接处理机器架构；§18.1。 |
| 6 | 遵守内存模型后，内存访问行为接近通常预期；§18.1。 |
| 7 | 原子操作支持无锁编程，但具体类型未必无锁；§18.1。 |
| 8 | 把无锁编程交给专家；§18.1。 |
| 9 | 顺序方案有时更短、更快；§18.1。 |
| 10 | 避免数据竞争；§18.1、§18.2。 |
| 11 | 优先考虑并行算法，再直接使用并发机制；§18.1、§18.5.3。 |
| 12 | thread 是系统线程的类型安全接口；§18.2。 |
| 13 | 用 join 等待线程结束；§18.2。 |
| 14 | 优先 jthread，而非 thread；§18.2。 |
| 15 | 尽可能避免显式共享数据；§18.2。 |
| 16 | 用 RAII，而非手工 lock/unlock；§18.3；CG CP.20。 |
| 17 | 用 scoped_lock 管理互斥量；§18.3。 |
| 18 | 用 scoped_lock 获取多把锁；§18.3；CG CP.21。 |
| 19 | 用 shared_lock 实现读写锁的读者侧；§18.3。 |
| 20 | 把互斥量与受保护数据一起定义；§18.3；CG CP.50。 |
| 21 | 只需共享极少量状态时，用原子操作；§18.3.2。 |
| 22 | 用条件变量管理线程通信；§18.4。 |
| 23 | 需要移动锁或低层控制时用 unique_lock；原书误写 copy，它不可复制；§18.4。 |
| 24 | 条件变量配合 unique_lock，而非 scoped_lock；§18.4。 |
| 25 | 等待必须带有条件谓词；§18.4；CG CP.42。 |
| 26 | 缩短临界区；§18.4；CG CP.43。 |
| 27 | 从并发任务的角度思考，减少直接操作线程；§18.5。 |
| 28 | 保持设计简洁；§18.5。 |
| 29 | 优先包装任务与 future，而非直接组织线程与锁；§18.5。 |
| 30 | promise 返回结果，future 取得结果；§18.5.1；CG CP.60。 |
| 31 | 用 packaged_task 处理任务异常；§18.5.2。 |
| 32 | 用 packaged_task 与 future 表达外部服务请求及等待响应；§18.5.2。 |
| 33 | 用 async 启动独立小任务；§18.5.3；CG CP.61。 |
| 34 | 用 stop_token 实现协作终止；§18.5.4。 |
| 35 | 协程可能比线程小得多，大小取决于实现；§18.6。 |
| 36 | 优先协程支持库，而非手写底层框架；§18.6。 |

示例：[建议示例](../examples/18_concurrency/18_07_isolated_results_and_scoped_shared_update.cpp)。完整模块补充：C++23；不含模块导入：C++20。

```cpp
// 对应《A Tour of C++》第 3 版 §18.7（Advice）；原书第 253 页。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20；默认按 C++23 验证。

#include <cassert>
import std;

int main()
{
    auto result = std::async(std::launch::async, [] { return 42; });
    const int value = result.get(); // 独立任务先返回值，再进行必要的共享更新。
    std::mutex mutex;
    int total = 0;
    {
        std::jthread worker{[&] {
            std::scoped_lock lock{mutex};
            total += value;
        }};
    }
    assert(total == 42);
    std::stop_source source;
    const bool requested = source.request_stop();
    const bool observed = source.get_token().stop_requested();
    assert(requested && observed);
    std::cout << "total=" << total << " stop=" << std::boolalpha << observed << '\n';
}
```

实际输出（C++23；最低标准结果一致）：

```text
total=42 stop=true
```

运行方式：

```bash
cmake -B build
cmake --build build --target 18_07_isolated_results_and_scoped_shared_update
ctest --test-dir build --output-on-failure -R "^(18_07_isolated_results_and_scoped_shared_update)$"
```

编译错误示例（已用 C++23 验证拒绝编译）：

```cpp
// 编译错误：unique_lock 不能复制，只能移动。
#include <mutex>
int main()
{
    std::mutex mutex;
    std::unique_lock<std::mutex> first{mutex};
    auto second = first;
}
```

