# 第 13 章 并发（Concurrency）

> 保持简洁：尽可能简洁，但不能牺牲必要的完整性。——A. Einstein

依据《A Tour of C++》2014 年版。正文保留 C++11 语境；后续版本变化明确标注。
全部示例最低要求 C++11，按 C++11 与 C++23 编译运行。
输出来自实际运行；不验证性能或调度顺序。

## 13.1 引言（Introduction）

原书第 141—142 页；PDF 第 152—153 页。

并发（concurrency）让多个任务同时推进。它可利用多个处理器提高吞吐量，也可让等待响应时的其他工作继续运行，提高响应性。

C++11 标准库提供可移植、类型安全的系统级接口。这些机制此前已在 C++ 中使用二十多年。高层并发模型可由库在其上构建。原书认为这些机制已得到现代硬件的广泛支持。

线程共享地址空间。语言用内存模型和原子操作规定访问规则。未同步的冲突访问构成数据竞争，其中至少一次是写入。

正确同步后，可以推理读写顺序。原子操作支持无锁编程，但类型和实现未必保证无锁；算法正确性仍需单独证明。

本章介绍线程、互斥量、锁、条件变量、打包任务和 future。它们建立在操作系统能力上。

原书认为这些接口没有固有的额外性能劣势。它也不保证接口比直接调用操作系统更快；成本取决于实现和负载。

顺序方案有时更简单、更快。下例让独立任务算平方和，主线程算普通和；只验证结果，不测加速比。

示例：[13_01_async_square_sum_and_value_capture.cpp](../examples/13_concurrency/13_01_async_square_sum_and_value_capture.cpp)。最低标准：C++11。

```cpp
// 对应《A Tour of C++》§13.1（Introduction）；原书第 141 页。
// 用独立任务理解并发：输入按值传递，结果通过 future 收集。

#include <cassert>
#include <future>
#include <iostream>
#include <numeric>
#include <vector>

int main()
{
    // 输入在主线程中保持只读，普通求和可与另一个独立计算同时推进。
    const std::vector<int> values{1, 2, 3, 4};
    // launch::async 明确要求独立线程执行；默认策略还允许 deferred，不能默认一定并行。
    // [values] 保存容器副本，任务不会引用主线程容器的可变状态。
    auto squares = std::async(std::launch::async, [values] {
        // 累加器只属于这个任务，不与主线程的 sum 共享。
        int total = 0;
        for (int value : values) total += value * value;
        return total;
    });
    const int sum = std::accumulate(values.begin(), values.end(), 0);
    // get 等待结果就绪并传回值，也会重新抛出任务异常；共享状态负责同步结果传递。
    const int square_sum = squares.get();
    // 只验证两项计算的结果，不用运行时间或调度先后来推断性能收益。
    assert(sum == 10 && square_sum == 30);
    std::cout << "sum=" << sum << " squares=" << square_sum << '\n';
}
```

实际输出（C++23；C++11 结果一致）：

```text
sum=10 squares=30
```

运行方式：

```bash
clang++ -std=c++23 -Wall -Wextra -Wpedantic -Wshadow -Werror -pthread examples/13_concurrency/13_01_async_square_sum_and_value_capture.cpp -o /tmp/13_01_async_square_sum_and_value_capture
/tmp/13_01_async_square_sum_and_value_capture
```

## 13.2 任务与线程（Tasks and threads）

原书第 142—143 页；PDF 第 153—154 页。

任务（task）是一项可能与其他计算并发执行的计算。线程（thread）是任务的系统级表示。

构造 `<thread>` 中的 `std::thread` 即可启动任务。任务可以是函数，或定义了 `operator()` 的函数对象。

| 规则 | 要求 |
|---|---|
| `join()` | 等待线程结束；成功返回后可读取该线程写入的结果。 |
| 对象寿命 | 被线程借用的对象必须活到访问结束。 |
| 线程析构 | 销毁 joinable 的 `thread` 会调用 `terminate()`，即使任务已结束。 |
| 异常退出 | 示例立即建立局部守卫，保证第二条线程构造失败时仍回收第一条。 |

线程共享地址空间，可通过对象通信。进程通常不直接共享数据。共享可变状态需要锁等同步机制。

原书让两个任务直接向 `cout` 输出。字符可能交错，输出顺序不确定。

**标准澄清：**默认同步的标准流允许并发访问，不因此产生流对象的数据竞争。但整条输出语句不保证不可分割；关闭同步后不能照搬此保证。

下例让各线程写入各自的字符串，等待它们结束后统一输出。任务尽量只保留明确输入、结果和通信点，减少中间共享状态。

**原书片段与补全。** 原书先启动无参数函数 `f` 和无状态函数对象 `F`，再展示输出交错。下例保留两个任务及 `join`；依赖 `<thread>`、`<iostream>`。默认同步标准流的字符交错不是由流对象数据竞争造成，具体字符顺序不作为断言或固定输出。

```cpp
void f() { std::cout << "Hello "; }
struct F { void operator()() { std::cout << "Parallel World!\n"; } };
void user()
{
    std::thread t1{f};
    try {
        std::thread t2{F{}};
        t1.join();
        t2.join();
    } catch (...) {
        if (t1.joinable()) t1.join();
        throw;
    }
}
```

示例：[13_02_thread_callables_and_join_guards.cpp](../examples/13_concurrency/13_02_thread_callables_and_join_guards.cpp)。最低标准：C++11。

```cpp
// 对应《A Tour of C++》§13.2（Tasks and threads）；原书第 142 页。
// 函数与函数对象启动线程；用 join 和作用域守卫管理线程及引用生命周期。

#include <functional>
#include <iostream>
#include <string>
#include <thread>

// 守卫借用已有 thread 对象，必须先于它析构；异常离开作用域时也等待任务结束。
class JoinThread {
public:
    explicit JoinThread(std::thread& worker) : worker_{worker} {}
    // joinable 表示尚未连接或分离，不等于任务仍在运行；可连接的 thread 直接析构会 terminate。
    ~JoinThread() { if (worker_.joinable()) worker_.join(); }
    // 禁止复制守卫，避免多个守卫同时承担同一个线程的回收责任。
    JoinThread(const JoinThread&) = delete;
    JoinThread& operator=(const JoinThread&) = delete;
private:
    std::thread& worker_;
};

void greet(std::string& text) { text = "Hello "; }

struct Greeting {
    // 函数对象保存引用，不拥有字符串；const 调用运算符仍可修改被引用的非 const 对象。
    std::string& text;
    void operator()() const { text = "Parallel World!"; }
};

int main()
{
    // 两条线程分别写不同字符串；字符串先构造，在线程和守卫析构后才销毁。
    std::string first;
    std::string second;
    // thread 默认保存参数副本；greet 需要左值引用，因此用 std::ref 包装原字符串。
    std::thread first_worker{greet, std::ref(first)};
    // 立即建立第一个守卫：即使第二条线程构造失败，也能等待并回收第一条线程。
    JoinThread first_guard{first_worker};
    std::thread second_worker{Greeting{second}};
    JoinThread second_guard{second_worker};
    // 线程完成与成功的 join 返回同步：任务写入先行发生（happens-before）于返回后的读取。
    // 两个 join 不规定任务彼此的运行顺序，只保证读取时两项工作均已完成。
    first_worker.join();
    second_worker.join();
    // 统一在主线程输出，避免原书并发输出语句的字符交错。
    std::cout << first << second << '\n';
}
```

实际输出（C++23；C++11 结果一致）：

```text
Hello Parallel World!
```

运行方式：

```bash
clang++ -std=c++23 -Wall -Wextra -Wpedantic -Wshadow -Werror -pthread examples/13_concurrency/13_02_thread_callables_and_join_guards.cpp -o /tmp/13_02_thread_callables_and_join_guards
/tmp/13_02_thread_callables_and_join_guards
```

## 13.3 传递参数（Passing Arguments）

原书第 143—144 页；PDF 第 154—155 页。

`thread` 的变参模板构造函数接收任务及参数。它先检查任务能否用这些参数调用，再保存执行所需的对象。

| 传递方式 | 行为 |
|---|---|
| 普通实参 | 保存衰变后的值。 |
| `std::ref(x)` | 通过 `<functional>` 的包装保留 `x` 的引用。 |
| `std::cref(x)` | 保留只读引用。 |
| 函数对象引用成员 | 借用原对象，不复制其所指容器。 |

原书分别使用 `f(ref(some_vec))` 和保存 `vec2` 引用的函数对象。两种方式都将算法及输入封装成线程可以执行的对象。

借用对象必须活到任务结束。访问同一容器时，不得存在未同步的冲突操作。容器副本可减少共享风险，但复制本身也需要安全读取源对象。

下例先并发运行原书的两个引用任务，输入分别是 1—9 和 10—14。两者结束后，再以副本任务对照；复制发生在两次 `join()` 后，副本的修改不写回原向量。

**原书片段与补全。** 原书两个任务均借用不同的 `vector<double>`，并发修改互不重叠的数据。依赖 `<thread>`、`<functional>`、`<vector>`；`f` 和 `F::operator()` 由使用者定义。完整示例的副本任务是额外对照，不能替代原书引用成员。

```cpp
void f(std::vector<double>& v);
struct F {
    std::vector<double>& v;
    explicit F(std::vector<double>& vv) : v{vv} {}
    void operator()();
};
// 原书调用部分：
// vector<double> some_vec {1,2,3,4,5,6,7,8,9};
// vector<double> vec2 {10,11,12,13,14};
// thread t1 {f,ref(some_vec)};
// thread t2 {F{vec2}};
// t1.join(); t2.join();
// 完整实现需保证两条线程的异常回收和两个容器的寿命。
```

示例：[13_03_thread_arguments_by_reference_and_value.cpp](../examples/13_concurrency/13_03_thread_arguments_by_reference_and_value.cpp)。最低标准：C++11。

```cpp
// 对应《A Tour of C++》§13.3（Passing Arguments）；原书第 143 页。
// 对比线程参数的引用传递与拥有副本的函数对象。

#include <cassert>
#include <cmath>
#include <functional>
#include <iostream>
#include <thread>
#include <vector>

void double_values(std::vector<double>& values)
{
    // 元素使用非 const 引用，修改的是传入容器内的元素。
    for (double& value : values) value *= 2;
}

class JoinThread {
public:
    explicit JoinThread(std::thread& worker) : worker_{worker} {}
    ~JoinThread() { if (worker_.joinable()) worker_.join(); }
    JoinThread(const JoinThread&) = delete;
    JoinThread& operator=(const JoinThread&) = delete;
private:
    std::thread& worker_;
};

// 原书 F 保存引用：两个并发任务分别借用不同的容器。
struct DoubleReference {
    std::vector<double>& values;
    void operator()() { double_values(values); }
};

// 成员是容器本身，拥有自己的元素；它不同于保存 vector 引用的函数对象。
struct DoubleCopy {
    std::vector<double> values;
    void operator()() { double_values(values); }
};

int main()
{
    std::vector<double> original{1, 2, 3, 4, 5, 6, 7, 8, 9};
    std::vector<double> second{10, 11, 12, 13, 14};
    // std::ref 保留 original 的引用；任务期间主线程不读取或修改它。
    std::thread reference_worker{double_values, std::ref(original)};
    JoinThread reference_guard{reference_worker};
    std::thread second_worker{DoubleReference{second}};
    JoinThread second_guard{second_worker};
    // join 两个任务后再读取；任务引用的容器互不重叠。
    reference_worker.join();
    second_worker.join();
    // DoubleCopy{original} 先复制容器，线程保存这个可调用对象；只修改副本。
    // 原书两个引用任务均已等待完成，再执行副本任务，复制与写入不发生冲突。
    std::thread copy_worker{DoubleCopy{original}};
    copy_worker.join();
    // 第一条任务把元素加倍，第二条任务不写回原对象；断言检查这两个传递方式的差别。
    assert(original.size() == 9 && second.size() == 5);
    assert(std::abs(original[0] - 2.0) < 1e-12 && std::abs(original[2] - 6.0) < 1e-12);
    std::cout << "original:";
    for (double value : original) std::cout << ' ' << value;
    std::cout << '\n';
    std::cout << "second:";
    for (double value : second) std::cout << ' ' << value;
    std::cout << '\n';
}
```

实际输出（C++23；C++11 结果一致）：

```text
original: 2 4 6 8 10 12 14 16 18
second: 20 22 24 26 28
```

运行方式：

```bash
clang++ -std=c++23 -Wall -Wextra -Wpedantic -Wshadow -Werror -pthread examples/13_concurrency/13_03_thread_arguments_by_reference_and_value.cpp -o /tmp/13_03_thread_arguments_by_reference_and_value
/tmp/13_03_thread_arguments_by_reference_and_value
```

## 13.4 返回结果（Returning Results）

原书第 144—144 页；PDF 第 155—155 页。

非 `const` 引用允许修改实参，也能间接返回结果。更明确的接口把输入与输出位置分开。

原书用两个 `vector<double>`，分别将和写入 `res1`、`res2`。一个任务用函数，另一个用保存输入引用和输出指针的类。

| 部分 | 约束 |
|---|---|
| 输入 | `const` 引用；用 `std::cref()` 传给普通函数。任务期间不得被其他别名修改。 |
| 输出 | 每条线程写独立的有效位置；存储必须持续存在。 |
| 接收者 | 等两条线程都 `join()` 后再读取结果。 |

下例保留浮点容器与 `double*` 输出位置：先初始化结果，再启动两项任务，全部等待后读取。§13.7 的 future 可直接表达值返回和异常传播。

**原书片段与补全。** 保留原书将输入与输出位置分开的接口：普通函数和类都接收 `double*`。依赖 `<vector>`；定义由使用者补齐。两个结果都应初始化，全部任务结束后才读取。完整示例采用同样的浮点类型，并解释参考实现对任务启动顺序的选择。

```cpp
void f(const std::vector<double>& v, double* res);
class F {
public:
    F(const std::vector<double>& vv, double* p) : v{vv}, res{p} {}
    void operator()();
private:
    const std::vector<double>& v;
    double* res;
};
```

示例：[13_04_thread_results_via_output_parameters.cpp](../examples/13_concurrency/13_04_thread_results_via_output_parameters.cpp)。最低标准：C++11。

```cpp
// 对应《A Tour of C++》§13.4（Returning Results）；原书第 144 页。
// 把只读输入与结果位置分开；引用和指针都不自动管理所指对象。

#include <cassert>
#include <cmath>
#include <functional>
#include <iostream>
#include <numeric>
#include <thread>
#include <vector>

// result 必须指向仍存在、可写的 double；const 输入也不得被其他别名并发修改。
void sum_values(const std::vector<double>& values, double* result)
{
    // 结果写入调用方给出的存储，属于输出参数；它不会自动获得同步保护。
    *result = std::accumulate(values.begin(), values.end(), 0.0);
}

class JoinThread {
public:
    explicit JoinThread(std::thread& worker) : worker_{worker} {}
    ~JoinThread() { if (worker_.joinable()) worker_.join(); }
    JoinThread(const JoinThread&) = delete;
    JoinThread& operator=(const JoinThread&) = delete;
private:
    std::thread& worker_;
};

class Sum {
public:
    Sum(const std::vector<double>& values, double* result)
        : values_{values}, result_{result} {}
    void operator()() const { sum_values(values_, result_); }
private:
    // 函数对象只保存输入引用和输出指针，二者都必须活到任务完成。
    const std::vector<double>& values_;
    double* result_;
};

int main()
{
    const std::vector<double> first{1, 2, 3};
    const std::vector<double> second{4, 5};
    // 两个结果各自有独立存储并先初始化，任务与主线程通过等待确定访问时机。
    double first_result = 0;
    double second_result = 0;
    // cref 让 thread 保留只读引用，另一个参数传入结果地址，不复制整个输入容器。
    std::thread first_worker{sum_values, std::cref(first), &first_result};
    JoinThread first_guard{first_worker};
    // 两条任务分别读独立输入，并写独立的 double 输出位置。
    std::thread second_worker{Sum{second, &second_result}};
    JoinThread second_guard{second_worker};
    first_worker.join();
    second_worker.join();
    // 第二次 join 后两个结果均可读取；后文 future 可替代这种输出参数接口。
    assert(std::abs(first_result - 6.0) < 1e-12 && std::abs(second_result - 9.0) < 1e-12);
    std::cout << first_result << ' ' << second_result << '\n';
}
```

实际输出（C++23；C++11 结果一致）：

```text
6 9
```

运行方式：

```bash
clang++ -std=c++23 -Wall -Wextra -Wpedantic -Wshadow -Werror -pthread examples/13_concurrency/13_04_thread_results_via_output_parameters.cpp -o /tmp/13_04_thread_results_via_output_parameters
/tmp/13_04_thread_results_via_output_parameters
```

## 13.5 共享数据（Sharing Data）

原书第 144—146 页；PDF 第 155—157 页。

共享可变数据时，必须同步冲突访问。多个任务可同时读取不再变化的数据。“一次只允许一个任务访问”仅概括需互斥的情形。

| 设施 | 作用 |
|---|---|
| `mutex` | 互斥量；已被占用时，获取者等待。 |
| `unique_lock<mutex>` | 传入互斥量的常用构造会获取锁；析构时若拥有锁则释放，异常退出也会释放。 |
| `defer_lock` | 创建锁管理对象，暂不获取锁。 |
| `std::lock()` | 用避免死锁的算法获取多个锁。 |

默认构造的 `unique_lock` 不关联互斥量，也不拥有锁。
解锁后，等待者可继续尝试获取锁；不保证获取顺序。

锁与数据的对应关系由程序决定。语言不会自动知道哪把锁保护哪个对象；封装成员访问可明确这项约定。

若线程一持有 `m1` 等待 `m2`，线程二持有 `m2` 等待 `m1`，就会形成死锁。C++11 可先建立延迟锁，再用 `std::lock()` 获取它们。

**原书表述勘误：**标准不承诺持锁期间绝不阻塞，也不保证公平性。不得重复传入同一互斥量。

**C++17 补充：**`scoped_lock` 合并多锁获取与作用域管理。下例保留 C++11 写法。

通过共享数据通信时，还需记录任务进度。复制大数据和加锁都有成本，连续容器的复制则常很快。
应根据测量结果取舍，不能预设共享一定更高效。

示例同时锁住两个账户，执行反向转账。`async` 负责启动，账户锁负责共享访问；检查最终余额和总额。

**原书片段与补全。** 原书先以 `sh += 7` 演示单锁，再演示同时获取三把不同的锁。依赖 `<mutex>`；下面保留两个例子的结构，账户转账是额外的应用示例。

```cpp
std::mutex m;
int sh = 0;
void f()
{
    std::unique_lock<std::mutex> lck{m};
    sh += 7;
}
void lock_three(std::mutex& m1, std::mutex& m2, std::mutex& m3)
{
    std::unique_lock<std::mutex> lck1{m1,std::defer_lock};
    std::unique_lock<std::mutex> lck2{m2,std::defer_lock};
    std::unique_lock<std::mutex> lck3{m3,std::defer_lock};
    std::lock(lck1,lck2,lck3);
}
```

示例：[13_05_mutexes_and_deadlock_free_transfers.cpp](../examples/13_concurrency/13_05_mutexes_and_deadlock_free_transfers.cpp)。最低标准：C++11。

```cpp
// 对应《A Tour of C++》§13.5（Sharing Data）；原书第 144 页。
// 互斥量保护余额，多锁获取避免反向转账时死锁；结果不依赖调度顺序。

#include <cassert>
#include <future>
#include <iostream>
#include <mutex>

struct Account {
    explicit Account(int initial) : balance{initial} {}
    // 约定本账户的 mutex 保护 balance；所有并发读写都必须遵守这个约定。
    int balance;
    std::mutex mutex;
};

void transfer(Account& source, Account& target, int amount)
{
    // 不能把同一个账户的互斥量传给多锁算法两次；示例只接受非负转移量。
    assert(&source != &target && amount >= 0);
    // defer_lock 只建立锁管理对象，此刻尚未获取互斥量。
    std::unique_lock<std::mutex> source_lock{source.mutex, std::defer_lock};
    std::unique_lock<std::mutex> target_lock{target.mutex, std::defer_lock};
    // std::lock 用避免死锁的算法获取两个锁，不是按两个账户的传入顺序逐个阻塞。
    // 它不承诺原子地同时获取全部锁，也不承诺公平性。
    std::lock(source_lock, target_lock);
    // 两个余额都在各自锁的保护下修改，其他转账任务不能观察到一半完成的转移。
    // unique_lock 离开作用域时释放锁，异常退出也按作用域清理。
    source.balance -= amount;
    target.balance += amount;
}

int main()
{
    Account first{100};
    Account second{50};
    // 两个 lambda 借用同一组账户；账户必须活到所有任务结束，共享状态由上面的锁同步。
    // 这里明确使用 async 策略启动线程；async 并不会替代对账户余额的加锁。
    auto forward = std::async(std::launch::async, [&] { transfer(first, second, 20); });
    auto backward = std::async(std::launch::async, [&] { transfer(second, first, 10); });
    // 等待两个 future 后再直接读余额；任务完成与等待成功形成读取结果所需的同步。
    forward.get();
    backward.get();
    // 任务结束后检查结果，不依赖两次转账的执行顺序。
    // 每次转账保持总额 150；两次固定金额转移的最终余额与先后顺序无关。
    assert(first.balance == 90 && second.balance == 60);
    std::cout << "balances=" << first.balance << ',' << second.balance
              << " total=" << first.balance + second.balance << '\n';
}
```

实际输出（C++23；C++11 结果一致）：

```text
balances=90,60 total=150
```

运行方式：

```bash
clang++ -std=c++23 -Wall -Wextra -Wpedantic -Wshadow -Werror -pthread examples/13_concurrency/13_05_mutexes_and_deadlock_free_transfers.cpp -o /tmp/13_05_mutexes_and_deadlock_free_transfers
/tmp/13_05_mutexes_and_deadlock_free_transfers
```

## 13.6 等待事件（Waiting for Events）

原书第 146—147 页；PDF 第 157—158 页。

线程可以等待其他任务，也可以等待一段时间。`this_thread` 表示当前线程，只有主线程时也适用。

原书在调用 `sleep_for(milliseconds{20})` 前后，用 `high_resolution_clock::now()` 记录时刻，
再用 `duration_cast<nanoseconds>()` 将时间间隔换算成纳秒。

休眠不能代替线程同步。实测间隔不保证恰好 20 毫秒，该时钟也不保证单调。下例只验证单位换算。

`<condition_variable>` 的条件变量等待其他线程建立的条件。原书用 `queue<Message>`、互斥量和条件变量传递消息。

| 步骤 | 操作 |
|---|---|
| 生产者 | 锁住队列，入队，通知。 |
| 等待 | `wait()` 原子地释放锁并等待；返回前重新获取锁。 |
| 检查 | 在同一锁内检查谓词，处理虚假唤醒或其他消费者先取走消息。 |
| 消费者 | 持锁取队首并出队，解锁后处理副本。 |

通知提示重新检查状态，不表示队列一定非空。

**原书代码勘误：**`while (mcond.wait(lck))` 不能编译，该重载返回 `void`。已核对 PDF 第 158 页，并确认此写法编译失败。

正确写法用谓词重载，或循环检查队列。原书无限循环未提供停止协议；示例增加 `done`，停止后排空队列。

主线程负责生产消息，消费者独自累加结果。主线程在 `join()` 后输出。入队抛异常时也设置结束条件、通知并回收消费者。

**原书片段与补全。** 原书实际休眠后计算经过的纳秒，依赖 `<chrono>`、`<thread>`、`<iostream>`。不要求测得精确 20 毫秒；固定单位换算是另一项补充。队列例的 `Message` 由程序定义，完整代码用整数消息补齐有限的生产与结束协议。

```cpp
void wait_for_time()
{
    auto t0 = std::chrono::high_resolution_clock::now();
    std::this_thread::sleep_for(std::chrono::milliseconds{20});
    auto t1 = std::chrono::high_resolution_clock::now();
    std::cout << std::chrono::duration_cast<std::chrono::nanoseconds>(t1-t0).count()
              << " nanoseconds passed\n";
}
```

示例：[13_06_condition_variable_queue_shutdown_and_drain.cpp](../examples/13_concurrency/13_06_condition_variable_queue_shutdown_and_drain.cpp)。最低标准：C++11。

```cpp
// 对应《A Tour of C++》§13.6（Waiting for Events）；原书第 146 页。
// 用谓词等待、结束标志和排空协议组织生产者/消费者；时间示例只换算单位。

#include <cassert>
#include <chrono>
#include <condition_variable>
#include <initializer_list>
#include <iostream>
#include <mutex>
#include <queue>
#include <thread>

int main()
{
    // 队列与 done 共用 queue_mutex；total 仅由消费者累加，主线程等 join 后再读。
    std::queue<int> messages;
    std::mutex queue_mutex;
    std::condition_variable changed;
    bool done = false;
    int total = 0;
    // 引用捕获不延长对象寿命；队列、锁、条件变量和结果都保留到消费者 join 完成。
    std::thread consumer{[&] {
        for (;;) {
            std::unique_lock<std::mutex> lock{queue_mutex};
            // wait 等待时原子地释放锁并进入等待，返回前重新获取锁。
            // 谓词在持锁时检查，并自动重复检查以处理虚假唤醒；通知本身不等于条件已成立。
            changed.wait(lock, [&] { return done || !messages.empty(); });
            // 队列空且谓词成立只可能是 done；done 为真但仍有消息时继续处理，直到排空。
            if (messages.empty()) break; // 谓词保证此时 done 为真。
            // 持锁完成队首读取与出队，再使用消息副本处理，避免队列元素生命周期问题。
            const int message = messages.front();
            messages.pop();
            // 处理本地消息时不占用队列锁，让生产者或其他消费者能够访问队列。
            lock.unlock();
            total += message;
        }
    }};
    // 主线程充当生产者；只在持锁时修改队列和结束标志。
    try {
        std::lock_guard<std::mutex> lock{queue_mutex};
        for (int value : {1, 2, 3}) messages.push(value);
        // 正常结束标志也在同一把锁内更新；已入队消息随后仍需处理。
        done = true;
    } catch (...) {
        // 入队可能抛异常；原 lock_guard 已释放锁，再设置结束条件，避免消费者永久等待。
        {
            std::lock_guard<std::mutex> lock{queue_mutex};
            done = true;
        }
        // 即使只入队了一部分消息，也要通知停止、等待排空，再把生产者异常向外传播。
        changed.notify_one();
        consumer.join();
        throw;
    }
    // 更新状态后通知；通知前后消费者都会在同一互斥量下检查谓词，不依靠通知次数记录消息。
    changed.notify_one();
    // 成功 join 保证消费者写 total 的动作先行发生于主线程之后的断言与输出。
    consumer.join();
    // 确定的 20 毫秒到纳秒换算，不调用 sleep，也不把实测耗时当作同步或精确断言。
    const auto nanoseconds = std::chrono::duration_cast<std::chrono::nanoseconds>(
        std::chrono::milliseconds{20}).count();
    assert(total == 6 && nanoseconds == 20000000);
    std::cout << "messages sum=" << total << '\n';
    std::cout << "20 ms=" << nanoseconds << " ns\n";
}
```

实际输出（C++23；C++11 结果一致）：

```text
messages sum=6
20 ms=20000000 ns
```

运行方式：

```bash
clang++ -std=c++23 -Wall -Wextra -Wpedantic -Wshadow -Werror -pthread examples/13_concurrency/13_06_condition_variable_queue_shutdown_and_drain.cpp -o /tmp/13_06_condition_variable_queue_shutdown_and_drain
/tmp/13_06_condition_variable_queue_shutdown_and_drain
```

## 13.7 任务通信（Communicating Tasks）

原书第 147—147 页；PDF 第 158—158 页。

`<future>` 提供任务层接口，让程序围绕工作及其结果组织代码。

| 设施 | 用途 |
|---|---|
| `future` 与 `promise` | 把任务的值或异常交给接收者。 |
| `packaged_task` | 包装可调用对象，自动保存返回值或异常。 |
| `async()` | 以类似函数调用的接口发起可能异步的任务。 |

线程负责执行，future 负责获取结果；采用任务接口不保证任务一定并行。下例保存请求的 future，再取得回复；明确指定 `launch::async`。

示例：[13_07_async_request_and_future_result.cpp](../examples/13_concurrency/13_07_async_request_and_future_result.cpp)。最低标准：C++11。

```cpp
// 对应《A Tour of C++》§13.7（Communicating Tasks）；原书第 147 页。
// 在任务层表达请求与结果；future 保证结果传递所需的同步，不自动保护任务执行期间的共享业务状态。

#include <cassert>
#include <future>
#include <iostream>
#include <string>

// 请求参数按值传入，返回一个新字符串；任务无需借用主线程的可变对象。
std::string lookup(int identifier)
{
    return "record-" + std::to_string(identifier);
}

int main()
{
    // launch::async 明确异步启动；不指定时实现还可选择延迟执行。
    // 保存 future，把启动任务和获取结果分开，不依赖临时 future 的析构时机。
    auto response = std::async(std::launch::async, lookup, 7);
    // get 等待结果共享状态就绪并取值；任务抛出的异常也会在这里重新抛出。
    // 普通 future 的 get 消费结果状态，不能把同一个 future 当成可反复读取的容器。
    const std::string result = response.get();
    // 验证请求与回复的对应关系，不假定某种线程池或线程调度实现。
    assert(result == "record-7");
    std::cout << result << '\n';
}
```

实际输出（C++23；C++11 结果一致）：

```text
record-7
```

运行方式：

```bash
clang++ -std=c++23 -Wall -Wextra -Wpedantic -Wshadow -Werror -pthread examples/13_concurrency/13_07_async_request_and_future_result.cpp -o /tmp/13_07_async_request_and_future_result
/tmp/13_07_async_request_and_future_result
```

### 13.7.1 future 与 promise（future and promise）

原书第 147—149 页；PDF 第 158—160 页。

`promise<X>` 是写入端，`future<X>` 是接收端。二者连接同一个用于传递结果的共享状态，程序无须为这次传递显式加锁。

| 操作 | 行为 |
|---|---|
| `set_value()` | 写入结果，使状态就绪。 |
| `set_exception(current_exception())` | 保存当前捕获的异常。 |
| `get()` | 等待就绪，再取值或重新抛出保存的异常；也可能抛出系统的 future 错误。 |

直接使用 promise 时，任务需捕获并提交异常。普通线程入口抛出的异常不会自动传入 future；若异常逃出入口，会导致 `terminate()`。

接收者可以就地捕获异常，也可让它继续传播。`packaged_task` 与 `async` 自动保存任务异常。

**接口补充：**普通 future 的 `get()` 消费共享状态，只能获取一次。多个接收者可用 `shared_future`；同一 promise 也不能反复提交结果。

下例先回收线程，再展示值返回和异常传递。结果就绪不能替代显式线程的 `join()`。

示例：[13_07_01_promise_value_and_exception_delivery.cpp](../examples/13_concurrency/13_07_01_promise_value_and_exception_delivery.cpp)。最低标准：C++11。

```cpp
// 对应《A Tour of C++》§13.7.1（future and promise）；原书第 147 页。
// promise 写入值或异常，future 读取；显式 thread 仍须单独回收。

#include <cassert>
#include <exception>
#include <future>
#include <iostream>
#include <stdexcept>
#include <thread>

void run_request(bool fail)
{
    // promise 与 get_future 返回的 future 连接同一个结果共享状态；每次请求只提交一次结果。
    std::promise<int> promise;
    auto result = promise.get_future();
    // promise 按引用捕获且活到 join 后；fail 按值捕获，为任务保存独立输入。
    std::thread worker{[&promise, fail] {
        try {
            if (fail) throw std::runtime_error{"request failed"};
            // 成功路径写入一个值并使共享状态就绪，不需要调用方另加结果互斥量。
            promise.set_value(42);
        } catch (...) {
            // 任务入口内捕获异常；异常若直接逃出普通 thread 的入口，会导致 terminate。
            // current_exception 保存异常的 exception_ptr，交给共享状态。
            // 异常对象的寿命因此覆盖接收端的 get。
            promise.set_exception(std::current_exception());
        }
    }};
    // 先 join 回收显式线程，再调用可能抛异常的 get；future 就绪不能替代 thread 的 join。
    worker.join();
    try {
        // get 返回值，或重新抛出发送端保存的异常；普通 future 只取这一次。
        const int value = result.get();
        assert(value == 42 && !fail);
        std::cout << "value=" << value << '\n';
    } catch (const std::runtime_error& error) {
        // 接收线程处理重新抛出的原异常类型，区别于发送任务内部的 catch。
        assert(fail);
        std::cout << "error=" << error.what() << '\n';
    }
}

int main()
{
    // 分别覆盖成功与失败路径，不用线程调度或等待时间判断异常是否传到。
    run_request(false);
    run_request(true);
}
```

实际输出（C++23；C++11 结果一致）：

```text
value=42
error=request failed
```

运行方式：

```bash
clang++ -std=c++23 -Wall -Wextra -Wpedantic -Wshadow -Werror -pthread examples/13_concurrency/13_07_01_promise_value_and_exception_delivery.cpp -o /tmp/13_07_01_promise_value_and_exception_delivery
/tmp/13_07_01_promise_value_and_exception_delivery
```

### 13.7.2 打包任务 packaged_task（packaged_task）

原书第 149—150 页；PDF 第 160—161 页。

`packaged_task` 将可调用对象绑定到用于传递结果的共享状态。调用任务时，返回值或异常会自动存入该状态。

模板实参是函数签名，构造实参是实际任务。`get_future()` 提供结果接收端。

原书将向量分成两半，分别调用 `accumulate()`，再合并两个 future 的结果。任务只读共享输入，可在两条线程上并行。

`packaged_task` 是资源句柄，拥有共享状态和可调用对象。它不可复制，用 `std::move()` 转交线程。

**原书代码勘误：**原例创建线程后未 `join()`，返回时销毁 joinable 线程会终止程序。示例补齐守卫和等待，覆盖第二条线程构造失败的路径。

完整补充示例用迭代器分割 `vector<double>`，避免空向量上的 `&v[0]`。原书指针签名版本另给出；空区间的累积结果为初值 0.0。

future 只管理结果。打包任务也可交给已有工作线程调用，无须每次新建线程；显式线程仍须单独回收。

**原书片段与补全。** 原书打包签名是 `double(double*,double*,double)`，保留指针范围与初值。依赖 `<future>`、`<thread>`、`<numeric>`、`<vector>`、`<utility>`。下例补空输入处理及立即建立线程守卫；守卫采用完整示例中的 `JoinThread`，不执行原页遗漏 join 的终止路径。

```cpp
double accum(double* beg, double* end, double init)
{
    return std::accumulate(beg,end,init);
}
double comp2(std::vector<double>& v)
{
    if (v.empty()) return 0.0; // 原页 &v[0] 需要非空输入。
    using Task_type = double(double*,double*,double);
    std::packaged_task<Task_type> pt0{accum}, pt1{accum};
    auto f0 = pt0.get_future();
    auto f1 = pt1.get_future();
    double* first = &v[0];
    std::thread t1{std::move(pt0),first,first+v.size()/2,0.0};
    JoinThread guard1{t1};
    std::thread t2{std::move(pt1),first+v.size()/2,first+v.size(),0.0};
    JoinThread guard2{t2};
    t1.join(); t2.join();
    return f0.get()+f1.get();
}
```

示例：[13_07_02_packaged_task_parallel_sum.cpp](../examples/13_concurrency/13_07_02_packaged_task_parallel_sum.cpp)。最低标准：C++11。

```cpp
// 对应《A Tour of C++》§13.7.2（packaged_task）；原书第 149 页。
// packaged_task 连接函数与结果共享状态；移动任务，并用守卫补齐原书示例中的线程回收处理。

#include <cassert>
#include <cmath>
#include <cstddef>
#include <future>
#include <iostream>
#include <numeric>
#include <thread>
#include <utility>
#include <vector>

// 守卫借用 thread，离开作用域时等待；future 只管理结果，不能回收显式线程对象。
class JoinThread {
public:
    explicit JoinThread(std::thread& worker) : worker_{worker} {}
    ~JoinThread() { if (worker_.joinable()) worker_.join(); }
    // 每条线程只设置一个回收守卫，并禁止复制，避免重复承担等待责任。
    JoinThread(const JoinThread&) = delete;
    JoinThread& operator=(const JoinThread&) = delete;
private:
    std::thread& worker_;
};

double parallel_sum(const std::vector<double>& values)
{
    // vector 的只读迭代器支持随机访问，两个任务共享输入但都不修改元素。
    using Iterator = std::vector<double>::const_iterator;
    // 模板实参是任务的函数签名；真正的可调用对象由构造实参 sum 提供。
    using Signature = double(Iterator, Iterator);
    // accumulate 使用半开区间和初值 0；空区间不解引用任何元素，结果仍为 0。
    auto sum = [](Iterator first, Iterator last) {
        return std::accumulate(first, last, 0.0);
    };
    // packaged_task 自动把调用的返回值或异常写入共享状态，任务本身不可复制。
    std::packaged_task<Signature> first_task{sum};
    std::packaged_task<Signature> second_task{sum};
    // 先取得对应 future，再把任务句柄移动进线程，接收端继续使用同一共享状态。
    auto first_result = first_task.get_future();
    auto second_result = second_task.get_future();
    // 用迭代器分割而非 &values[0]，空 vector 也可合法构成两个空区间。
    const auto middle = values.begin() + static_cast<std::ptrdiff_t>(values.size() / 2);
    // std::move 允许 thread 构造时移动任务句柄，本身不调用任务；线程随后执行保存的对象。
    std::thread first_worker{std::move(first_task), values.begin(), middle};
    // 立即保护第一条线程；若第二条构造失败，也会先等待第一条结束，避免引用失效。
    JoinThread first_guard{first_worker};
    std::thread second_worker{std::move(second_task), middle, values.end()};
    JoinThread second_guard{second_worker};
    // 显式等待两条线程；输入引用及迭代器所指元素的生命周期覆盖全部任务执行。
    first_worker.join();
    second_worker.join();
    // get 收集值或重新抛出任务异常；不需要额外的结果锁，也不依赖哪项任务先完成。
    return first_result.get() + second_result.get();
}

int main()
{
    const double sum = parallel_sum({1, 2, 3, 4, 5});
    const double empty_sum = parallel_sum({});
    // 同时检查正常区间和空区间，不把原书空向量取首元素的风险带进运行示例。
    assert(std::abs(sum - 15.0) < 1e-12 && std::abs(empty_sum) < 1e-12);
    std::cout << "sum=" << sum << " empty=" << empty_sum << '\n';
}
```

实际输出（C++23；C++11 结果一致）：

```text
sum=15 empty=0
```

运行方式：

```bash
clang++ -std=c++23 -Wall -Wextra -Wpedantic -Wshadow -Werror -pthread examples/13_concurrency/13_07_02_packaged_task_parallel_sum.cpp -o /tmp/13_07_02_packaged_task_parallel_sum
/tmp/13_07_02_packaged_task_parallel_sum
```

### 13.7.3 异步调用 async()（async()）

原书第 150—151 页；PDF 第 161—162 页。

将任务视为可能与调用者并发执行的函数，适用于许多需求。需要时仍可采用共享内存等更复杂模型。

`async()` 将任务启动、执行和结果获取分开。它返回 future，调用者通过 `get()` 获取结果，
通常无须手工管理线程，也无须为结果传递加锁。

原书 `comp4()` 在元素少于 10000 时顺序求和，否则提交四段任务。阈值只是粗略猜测；工作量、启动成本和硬件都需测量。

| 策略 | 执行规则 |
|---|---|
| 默认标准重载 | 允许 `launch::async \| launch::deferred`，由实现选择。 |
| `launch::async` | 在独立线程执行。 |
| `launch::deferred` | 第一次非定时等待时，在调用等待的线程执行。 |
| 延迟任务的定时等待 | 不触发执行，返回 `future_status::deferred`。 |
| 延迟任务未被等待 | 可能从不执行。 |

标准不要求探测闲置核心、采用线程池或按核数分配线程。

原书建议保持任务独立，避免共享需要锁的资源。**语义澄清：**`async` 可以运行需要锁的任务，同步与对象寿命仍由程序负责。

若一个任务等待尚未执行的延迟任务解除阻塞，可能死锁。对于由 async 异步启动的任务，最后释放共享状态的操作可能等待任务完成。

丢弃临时 future 可能使调用依次执行。应保存 future，再明确收集结果。`async` 也能用于用户或外部服务请求，提高响应性。

原书默认策略的四段浮点求和片段已保留。完整补充示例继续采用 `vector<double>`，明确要求异步策略；另外验证延迟任务恰好调用一次。

**原书片段与补全。** 原书用默认 `async` 分成四段，并保留小于 10000 时的顺序分支。依赖上一节的 `accum`、`<vector>`、`<future>`、`<numeric>`。原页将 vector 迭代器直接传给仅接收指针的 `accum`，并非所有实现可用；顺序分支改为 `accumulate`。完整示例的显式策略与延迟调用是独立对照。

```cpp
double comp4(std::vector<double>& v)
{
    if (v.size() < 10000)
        return std::accumulate(v.begin(),v.end(),0.0);
    auto v0 = &v[0];
    auto sz = v.size();
    auto f0 = std::async(accum,v0,v0+sz/4,0.0);
    auto f1 = std::async(accum,v0+sz/4,v0+sz/2,0.0);
    auto f2 = std::async(accum,v0+sz/2,v0+sz*3/4,0.0);
    auto f3 = std::async(accum,v0+sz*3/4,v0+sz,0.0);
    return f0.get()+f1.get()+f2.get()+f3.get();
}
```

示例：[13_07_03_async_and_deferred_execution.cpp](../examples/13_concurrency/13_07_03_async_and_deferred_execution.cpp)。最低标准：C++11。

```cpp
// 对应《A Tour of C++》§13.7.3（async()）；原书第 150 页。
// 区分 async 与 deferred 策略，解释分段只读任务与借用迭代器的寿命。

#include <cassert>
#include <cmath>
#include <cstddef>
#include <future>
#include <iostream>
#include <numeric>
#include <vector>

double four_part_sum(const std::vector<double>& values)
{
    // 10000 只是沿用原书的粗略分界，不保证该阈值在任何机器上都能带来性能收益。
    if (values.size() < 10000)
        return std::accumulate(values.begin(), values.end(), 0.0);
    // future 不可复制；容器保存各项任务的独立结果句柄，最后统一收集。
    std::vector<std::future<double>> results;
    for (std::size_t part = 0; part < 4; ++part) {
        // 按半开区间划分四段，每个元素恰好属于一段；这里只读，无须保护元素写入。
        const auto first = values.begin() + static_cast<std::ptrdiff_t>(values.size() * part / 4);
        const auto last = values.begin() + static_cast<std::ptrdiff_t>(values.size() * (part + 1) / 4);
        // 迭代器按值捕获不复制或拥有容器；values 必须活到所有任务结束，且不能使迭代器失效。
        // launch::async 在独立线程执行；默认 async 重载允许 deferred，不能据名称断言并行。
        results.push_back(std::async(std::launch::async, [first, last] {
            return std::accumulate(first, last, 0.0);
        }));
    }
    double total = 0.0;
    // 按提交顺序收集，任务完成顺序可以不同；get 等待结果，并返回值或传播异常。
    // 保存的异步 future 在异常退出时释放最后共享状态也会等待，避免任务继续访问已销毁输入。
    for (auto& result : results) total += result.get();
    return total;
}

int main()
{
    // 临时 vector 活到整个函数调用结束；函数返回前已取得所有异步结果。
    const double sum = four_part_sum(std::vector<double>(10000, 1));
    int calls = 0;
    // deferred 不在此处启动线程；第一次非定时等待会在调用等待的线程中执行任务。
    // 引用捕获的 calls 仍在本作用域，下面 get 在主线程执行任务，不与主线程并发修改它。
    auto delayed = std::async(std::launch::deferred, [&calls] { return ++calls; });
    assert(calls == 0); // 此任务尚未运行，无并发访问 calls。
    // get 触发延迟计算；未调用 get/wait 的延迟任务可能从不执行，定时等待也不触发。
    const int result = delayed.get();
    // 只检查完整分段求和和恰好一次延迟调用，不断言运行时间或线程执行次序。
    assert(std::abs(sum - 10000.0) < 1e-9 && result == 1 && calls == 1);
    static_cast<void>(result); // 关闭断言时，get 调用仍执行且变量无警告。
    std::cout << "sum=" << sum << " deferred calls=" << calls << '\n';
}
```

实际输出（C++23；C++11 结果一致）：

```text
sum=10000 deferred calls=1
```

运行方式：

```bash
clang++ -std=c++23 -Wall -Wextra -Wpedantic -Wshadow -Werror -pthread examples/13_concurrency/13_07_03_async_and_deferred_execution.cpp -o /tmp/13_07_03_async_and_deferred_execution
/tmp/13_07_03_async_and_deferred_execution
```

## 13.8 建议（Advice）

原书第 151—152 页；PDF 第 162—163 页。

以下保留原书全部 24 条建议。它们以 C++11 设施为背景。

1. 本章内容在《The C++ Programming Language》第四版第 41—42 章中有更详细的说明。
2. 用并发改善响应性或吞吐量（§13.1）。
3. 在成本允许时，选用尽可能高层的抽象（§13.1）。
4. 考虑进程作为线程的替代方案（§13.1）。
5. 标准库并发设施提供类型安全的接口（§13.1）。
6. 内存模型使多数程序员无须直接处理机器体系结构（§13.1）。
7. 正确同步、没有数据竞争时，内存表现大体符合直观预期（§13.1）。
8. 原子操作使无锁编程成为可能（§13.1）。
9. 把无锁编程交给熟悉其规则的专家（§13.1）。
10. 顺序方案有时比并发方案更短、更快（§13.1）。
11. 避免数据竞争（§13.1、§13.2）。
12. `thread` 是系统线程的类型安全接口（§13.2）。
13. 用 `join()` 等待线程完成（§13.2）。
14. 尽可能避免显式共享数据（§13.2）。
15. 用 `unique_lock` 管理互斥量（§13.5）。
16. 用 `lock()` 获取多个锁（§13.5）。
17. 用条件变量管理线程间通信（§13.6）。
18. 围绕可并发执行的任务思考，而不是直接围绕线程（§13.7）。
19. 重视设计的简洁性（§13.7）。
20. 优先用 `packaged_task` 与 future 表达任务和结果，减少直接操作线程、互斥量（§13.7）。
21. 用 promise 返回结果，用 future 接收结果（§13.7.1）。
22. 用 `packaged_task` 捕获任务异常并传递返回值（§13.7.2）。
23. 用 `packaged_task` 与 future 表达外部服务请求及等待响应（§13.7.2）。
24. 用 `async()` 发起独立、结构明确的任务（§13.7.3）。

示例把服务请求当作有输入和返回值的任务。字符串按值传入，不共享可变状态。packaged_task 将异常存入共享状态，显式线程仍须单独等待。

示例：[13_08_packaged_task_request_and_response.cpp](../examples/13_concurrency/13_08_packaged_task_request_and_response.cpp)。最低标准：C++11。

```cpp
// 对应《A Tour of C++》§13.8（Advice）；原书第 151 页。
// 综合建议：按值请求、打包任务、future 取结果，分别管理任务与线程。

#include <cassert>
#include <future>
#include <iostream>
#include <string>
#include <thread>
#include <utility>

// 参数与返回值都是字符串值，任务不依赖调用方的可变字符串寿命或共享锁。
std::string request(std::string key) { return "reply:" + key; }

int main()
{
    // 函数签名给出输入、输出类型；包装器会捕获 request 的异常并保存到结果状态。
    std::packaged_task<std::string(std::string)> task{request};
    // 在转移任务前建立接收端；future 与随后线程里的任务仍连接同一状态。
    auto response = task.get_future();
    // std::move 允许把不可复制的任务句柄移入线程；请求字符串也由线程保存，不借用局部引用。
    std::thread worker{std::move(task), std::string{"item-7"}};
    // join 回收显式线程；即使 packaged_task 已使 future 就绪，也不能跳过这一步。
    worker.join();
    // get 取得回复或重新抛出任务异常，任务层的返回不要求调用者手动管理结果锁。
    const std::string value = response.get();
    assert(value == "reply:item-7");
    std::cout << value << '\n';
}
```

实际输出（C++23；C++11 结果一致）：

```text
reply:item-7
```

运行方式：

```bash
clang++ -std=c++23 -Wall -Wextra -Wpedantic -Wshadow -Werror -pthread examples/13_concurrency/13_08_packaged_task_request_and_response.cpp -o /tmp/13_08_packaged_task_request_and_response
/tmp/13_08_packaged_task_request_and_response
```
