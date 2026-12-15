# 第 18 章 并发（Concurrency）

> 尽可能保持简洁，同时保留必要的完整性。——原书题辞，A. Einstein。

依据《A Tour of C++》第 3 版，2022 年出版，2023 年版权。
正文按原书的 C++20 背景讲解，后续标准的变化会另行标明。
完整模块示例用 C++23 编译运行；去掉模块导入后的版本会另写最低标准。

示例保留原书的 `import std;` 入口，采用官方标准库模块。
需要用头文件兼容构建时，由 CMake 明确启用；正式源码仍保留模块入口。

在教程根目录运行命令；编译出的程序和日志保存在 Git 忽略的 `.agents/` 目录。

本章只断言能够确定的计算结果，不要求固定耗时、线程先后顺序或加速比。
协程示例使用真实的 C++20 协程，并写清谁负责保存和释放协程帧。

## 18.1 引言（Introduction）

原书第 237—238 页；PDF 第 250—251 页。

并发（concurrency）让多个任务在同一段时间内推进，不要求它们每一刻都同时运行。
有多个处理器时，任务可能一起计算，提高处理量；等待外部响应时，其他任务也可以继续工作，让程序及时响应。

标准库提供线程、锁等接口，编译器会检查参数类型，同一套写法可以用于不同系统。
其他库可以在这些接口上继续包装任务调度和结果等待。
原书指出，类似做法在此之前已用于 C++ 二十多年。

同一进程的线程可以访问同一份内存。C++ 内存模型规定哪些访问会冲突，以及一个线程何时能看到另一个线程的写入。
先避免数据竞争，多数程序就不用直接推算具体处理器怎样访问内存。
原子操作可用于无锁算法，但某个 atomic 类型的实现仍可能在内部使用锁。

本章讲线程、互斥量、锁，以及怎样安排任务和取回结果。
这些接口通常使用操作系统提供的能力。封装不一定增加开销，也不能据此断定它比直接调用系统接口更快。

按顺序计算有时写得更短，也跑得更快，因为线程间传数据和等待也要花时间。
可以先看标准并行算法能否完成任务，再决定是否自己创建线程。
协程只是保存函数暂停时的状态，不会自动创建线程。

示例：[引言示例](../examples/18_concurrency/18_01_isolated_tasks_and_future_results.cpp)。完整模块补充：C++23；不含模块导入：C++11。

```cpp
// 对应《A Tour of C++》第 3 版 §18.1（Introduction）；原书第 237 页。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11；默认按 C++23 验证。

#include <cassert>
import std;

int main()
{
    const std::vector<int> values{1, 2, 3, 4};
    // lambda 复制 values；launch::async 让另一个线程用副本计算。
    auto squares = std::async(std::launch::async, [values] {
        int total = 0;
        for (int value : values) total += value * value;
        return total;
    });
    const int sum = std::accumulate(values.begin(), values.end(), 0);
    const int square_sum = squares.get(); // get 等到结果写好再取值；任务的异常会在这里重新抛出。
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
两个线程输出的字符可能混在一起，不能要求每次都出现同一种交错。
下方先等待两段文本写好，再由主线程连起来输出，因此可以核对固定结果。

任务（task）是要完成的一段计算，它可能与其他任务一起推进。
线程（thread）负责在系统中执行任务；构造 `std::thread` 或 `std::jthread` 就可以让一个新线程开始执行指定任务。

任务可以写成普通函数，也可以写成带 `operator()` 的函数对象。
`join()` 等到线程结束后才返回，并保证调用者能看到该线程此前的写入。
如果 `thread` 仍处于可 join 状态就被销毁，析构会调用 `std::terminate()`，终止程序。

`jthread` 从 C++20 提供。离开作用域时，它先请求停止，再等待线程结束，这种由析构自动清理的方式叫 RAII。
停止请求不会强行中断线程，任务要自己检查并响应。
局部线程对象按创建的逆序析构，但工作线程不一定按这个顺序开始或完成。

同一进程的线程可以使用同一个对象，不同进程通常不直接共用地址空间。
线程一起读写可变数据时，要用锁等方式协调；能独立计算的任务应写清输入和返回结果。
也可以用不同进程隔开任务，但本章不讲进程管理接口。

原书两个任务同时输出 `Hello ` 与 `Parallel World!`。
标准流在默认同步设置下不会因这些输出造成流内部的数据竞争，但两个线程的字符仍可能混在一起。
可以由一个线程集中输出，或用 C++20 `osyncstream` 把一整段输出保持在一起。

示例：[任务与线程示例](../examples/18_concurrency/18_02_thread_callables_and_raii_joining.cpp)。完整模块补充：C++23；不含模块导入：C++20。

```cpp
// 对应《A Tour of C++》第 3 版 §18.2（Tasks and threads）；原书第 238 页。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20；默认按 C++23 验证。

#include <cassert>
import std;

void greet(std::string& text) { text = "Hello "; }
struct Greeting {
    std::string& text; // 使用原字符串，线程结束前不能销毁它。
    void operator()() const { text = "Parallel World!"; }
};
int main()
{
    std::string first;
    std::string second;
    // 用 thread 执行 greet，下一步就等待这个线程结束。
    std::thread first_worker{greet, std::ref(first)};
    first_worker.join();
    {
        // jthread 执行函数对象；离开作用域时先请求停止，再等待线程结束。
        std::jthread second_worker{Greeting{second}};
    }
    assert(first == "Hello " && second == "Parallel World!");
    // 先等线程结束，再由主线程输出两段文本，输出不受工作线程先后顺序影响。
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

两个任务分别使用原来的两个向量，不负责释放它们；先创建向量，再创建线程对象，向量会在两个线程结束后才销毁。
下方的 int 乘二和加一是另一个补充例子；原书没有指定这些修改或结果。

线程构造函数可以把多个参数交给任务，编译时会检查这些参数能否调用该任务。
默认会复制或移动参数，保存去掉引用等修饰后的类型，这叫衰减副本。想让线程使用原对象，就传 `std::ref`。
只读原对象时传 `std::cref`。

函数对象也可以用引用成员记住原容器，线程调用这个对象时就会使用原容器。
无论传 `ref` 还是保存引用，都不会替你释放或延长原对象的寿命。线程使用期间对象必须还在，其他线程的冲突读写也要加锁或等待。

如果复制容器传给任务，任务就只改自己的副本，避免两边一起修改原数据，但复制本身需要时间和存储。
下例使用引用，不过两个线程各改一个不同容器。

原书说不写 ref 就按值传递，还要结合函数参数来看。
这里的 `f(vector&)` 要求可修改的引用；漏掉 ref 会编译失败，不会自动改成修改副本。
目标函数能接收线程保存的副本就可以，例如 `vector` 值参数、`const vector&` 或 `vector&&`。本例要修改原容器，参数是 `vector&`，因此仍需使用 `ref`。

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
        // 线程默认复制参数；ref 让它直接修改原来的 first。
        std::jthread worker1{double_values, std::ref(first)};
        std::jthread worker2{Increment{second}};
        // 两个线程各改一个容器；先创建容器，线程结束后才销毁它们。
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
// 编译错误：线程保存的是参数副本，不能把供线程调用的这个参数绑定到可修改的 vector&。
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

每个任务写入自己的结果变量，主线程先等任务结束，再读取这些变量。
下方用整数求和、初值零和 jthread 补成可运行例子；上方仍保留原书的 double 和显式 join 写法。

函数接收非 `const` 引用时，可以修改传入的对象，也可以把计算结果写回那个对象。
原书把只读输入和结果地址分开，让调用者看出读哪里、写哪里。普通函数、函数对象和引用捕获的 lambda 都能这样写。

主线程先等工作线程结束，再读结果变量。
工作线程使用的输入和结果变量在这之前都不能销毁。
§18.5 会用 `future` 取结果，减少自己保存结果地址的需要。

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
        // 每个线程只读输入，把和写进自己的结果变量。
        std::jthread worker1{sum_values, std::cref(first), &result1};
        std::jthread worker2{SumValues{second, &result2}};
        std::jthread worker3{[&] { sum_values(third, &result3); }};
    } // 等三个线程全部结束后，才能读取结果变量。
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

任务有时要使用同一份数据。一边修改、一边读写时会冲突，需要先加锁或用其他同步方式。
最直接的做法是一次只让一个任务访问这份数据。
数据已经写好、对读者可见且不再变化时，多个任务通常可以一起读取，不必彼此互斥。

mutex 不会自动知道自己保护哪个对象，程序必须约定所有访问都使用同一把锁。
可以把锁和数据放进同一个类，让成员函数先锁住 mutex 再访问数据。
下例的 read 和 add 都这样做。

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
        total_ += amount; // 读取和修改 total_ 都要先取得同一把锁。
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

原书的 Record 把 rm 和数据字段放在一个类中，但调用者仍要遵守加锁约定。
下方的账户转账和 Catalog 是本教程补充的例子，不是原书的对象。

多个线程使用同一把互斥量（mutex）时，只有拿到锁的线程才能执行约定的数据访问。常见锁对象在构造时加锁，析构时自动放开仍持有的锁。
不过默认构造或传入 `defer_lock` 时，不会立即加锁。`scoped_lock` 可从构造参数推导模板实参。

| 机制 | 行为及条件 |
|---|---|
| `scoped_lock` | C++17；退出作用域时自动释放锁。 |
| 多参数 `scoped_lock` | 一起取得多把不同的锁，算法会避免相反加锁顺序造成的死锁。 |
| `shared_mutex` | C++17；多个读者可以同时持锁，写者则要独占这把锁。 |
| `shared_lock` | C++14；取得共享读锁，其他共享读者仍可同时持锁。 |
| `unique_lock` | C++11；一次独占一把锁，可以移动、手动解锁和再次加锁。 |

两个线程若各拿到一把锁，再等对方那把锁，就可能一直互相等待。
多参数 `scoped_lock` 的取锁算法会避免这种死锁。
但它不能保证程序的其他地方没有死锁，也不保证等待者按公平顺序被唤醒。

原书说取多把锁时不会拿着一把锁阻塞，这里是在解释避免死锁的思路，不是在规定实现每一步怎么调度。
把锁和它保护的数据放在一起，并确保所有访问都先拿同一把锁。

共享数据时，还要让读取方知道工作何时完成，因此通常比普通函数调用和返回更难管理。
共用大型输入可以少复制一次，但加锁和等待也要花时间。连续存放的小容器可能复制得很快，测量后再决定用哪种方式。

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
    assert(&source != &destination); // 不能把同一把 mutex 重复传给 scoped_lock。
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
        // 两个反向转账都用 scoped_lock 一起取锁，避免一边各拿一把锁、再互相等待。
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
atomic<bool> init_x; // 从 C++20 起，默认初始化这个 atomic<bool> 会得到 false
X x;
void user()
{
    if (!init_x) {
        lock_guard lck{mut};
        if (!init_x) {
            x.value = 42; // 在原书省略初始化的位置补入这个赋值
            init_x = true;
        }
    }
    // 初始化完成后只读 x，不继续无锁修改它
}
```

下方仍是先初始化、再通知其他线程，只是改用 release/acquire 写出内存顺序。
不能把 init_x 换成普通 bool，也不能随意去掉写入和读取之间的同步。

原子变量（atomic）的单次读写只会让其他线程看到完整值，不会看到写了一半的结果；原子读改写也作为一个整体完成，可以用来共享少量状态。
mutex 可以保护一整段操作，这段持锁代码叫临界区；一个原子操作不能替代任意临界区。
原书用“先检查、加锁后再检查”的双重检查初始化说明原子标记怎么用。

第一次检查发现已初始化，就不用再加锁；第二次检查防止另一个线程已经完成初始化后又做一次。
普通 `bool` 不能这样并发读写，否则有数据竞争。换成 atomic 也不够，还要选对内存顺序。

原书用默认的顺序一致操作，保证其他线程检查标记后可以读取初始化结果。
下例先写 value_，再用 release 存入 true；acquire 读到这次 true 后，就能看到此前写入。
锁内第二次检查时，mutex 已保证能看到此前持锁线程的写入，所以那次 load 可以使用 relaxed。

标记通知初始化完成后，实际数据不再修改。
只想初始化一次时，局部静态对象或 `call_once` 往往更容易写对。
atomic 是否在内部用锁，要看类型和实现；要证明整个算法无锁，还需另外分析。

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
        // acquire 读到 release 写入的 true 后，当前线程能看到初始化写入。
        if (!ready_.load(std::memory_order_acquire)) {
            std::lock_guard lock{mutex_};
            if (!ready_.load(std::memory_order_relaxed)) {
                value_ = 42;
                ++initializations_;
                ready_.store(true, std::memory_order_release);
            }
        }
        return value_; // 通知初始化完成后只读数据，不能继续无锁修改。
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
    const int count = published.initializations(); // 先 join 等线程结束，再读这个非原子计数。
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
        Message m; // 在原书省略消息内容的位置补入这个对象
        scoped_lock lck{mmutex};
        mqueue.push(m);
        mcond.notify_one();
    }
}
```

原书的生产者和消费者一直运行，这个片段没有退出条件，所以不直接当作有限教程程序运行。
下方增加 closed，让消费者知道不会再有新消息；通知放在解锁后，原书在锁内通知也合法。

线程可以等任务完成、等外部事件，也可以休眠一段时间。
`this_thread` 中的操作作用于当前线程，单线程程序也能调用。
`sleep_for` 指定请求休眠多久，但何时再次获得执行机会仍由系统调度决定。

原书在等待前后调用 `high_resolution_clock::now()`，用 `duration_cast<nanoseconds>(t1-t0)` 把差值换成纳秒。
这种时钟不一定一直向前走，要看实现；测量一段操作用了多久时，更适合用单调的 `steady_clock`。

条件变量（condition variable）让线程在条件未满足时等待。这里等待“队列有消息”或“生产者已关闭”。
检查队列和关闭标记的谓词必须持有同一把 mutex。
条件不成立时，`wait` 放开锁并阻塞；醒来后重新拿锁，再检查条件。

即使没收到有效通知，等待也可能醒来，这叫虚假唤醒；也可能醒来时消息已被其他消费者拿走。因此每次都要重新检查谓词。
通知不保存消息，消息保存在队列里。
下例生产者关闭后，消费者先处理完队列中的剩余消息，再退出。

原书的生产和消费循环不会自行结束，本示例增加正常退出的条件。
取出消息后先放开锁再处理，让生产者不必等处理完成才能入队。
`notify_one` 会通知一个等待者，但不保证它立刻开始执行。

`condition_variable::wait` 接收 `unique_lock<mutex>&`，因为等待过程中要放开锁，再重新取得它。
传入引用就够了，不用复制锁。`unique_lock` 本来也不能复制，只能移动，一次管理一把锁。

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
                // 醒来后重新检查是否有消息或已经关闭；关闭后先处理剩下的消息，再退出。
                ready.wait(lock, [&] { return closed || !messages.empty(); });
                if (messages.empty()) break;
                const int message = messages.front();
                messages.pop();
                lock.unlock(); // 先放开队列锁，再处理消息，生产者此时仍能入队。
                processed.push_back(message * 2);
            }
        }};
        std::jthread producer{[&] {
            for (int message : {1, 2, 3}) {
                { std::scoped_lock lock{mutex}; messages.push(message); }
                ready.notify_one(); // 可以放开锁后再通知；队列和 closed 的读写仍要加同一把锁。
            }
            { std::scoped_lock lock{mutex}; closed = true; }
            ready.notify_one();
        }};
    }
    assert((processed == std::vector<int>{2, 4, 6}));
    // sleep_for 请求休眠这段时间；实际多久后继续执行由调度决定，不能断言耗时精确相等。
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

`<future>` 提供安排任务、等待结果和读取结果的接口，让程序少写一些线程和锁的管理代码。

| 接口 | 做什么 |
|---|---|
| `promise` / `future` | promise 写入值或异常，future 等待并取出它。 |
| `packaged_task` | 保存要调用的函数，执行后把返回值或异常存起来，供 future 读取。 |
| `async` | 安排任务执行并返回 future；是否在新线程执行取决于启动策略。 |

这些对象不都创建线程。packaged_task 可以在当前线程直接调用，也可以移入另一个线程。
下面分别用 promise、packaged_task 和 async 产生结果，再用 future 读取。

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
    promise.set_value(10); // promise 保存 10，future 从同一共享状态取出它。
    std::packaged_task<int()> packaged{[] { return 20; }};
    auto wrapped = packaged.get_future();
    packaged(); // 直接调用 packaged 就在当前线程计算，不创建新线程。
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

`promise` 和 `future` 指向同一块结果存储，称为共享状态。
任务用 `set_value` 写值，或用 `set_exception` 写异常。
读取方调用 `get`，等内容写好后拿到值；存的是异常时，get 会重新抛出它。

| 原书图中的关系 | 数据流 |
|---|---|
| 任务 2 → promise | `set_value()` 或 `set_exception()`。 |
| promise → 共享状态 → future | promise 写好后，future 等待并读取，标准库保证读取方能看到这个结果。 |
| future → 任务 1 | `get()` 取走结果；还没写好时就等待。 |

传这一个结果时，用户不用另写一把锁。
`current_exception()` 在 catch 中取得正在处理的异常。
读取方可以在 `get()` 外面 catch，也可以不处理，让异常继续交给它的调用者。

普通 `future` 只能 get 一次，之后它不再有效；`std::shared_future` 可以重复 get。
异常若跑出线程入口会终止程序，所以这里在工作线程中 catch，再把异常存给 future。
原书指出，future 和 promise 是沿用的历史名称，不是作者创造的术语。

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
        // current_exception 取出 catch 中的异常，set_exception 保存它，接收线程在 get 时重新抛出它。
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
    assert(!good.valid() && !bad.valid()); // get 后普通 future 不再有效，不能再取一次结果。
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
// 未定义行为：&*end 读取了不能解引用的尾后位置；参数类型不一致还会让 comp2 编译失败。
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

即使改对参数类型，空 v 也不能访问 v[0]；thread 若还可 join 就析构，也会调用 terminate。
原例想让两个线程各算半个 double 向量，再用 future 取回和。可以直接传迭代器，并明确等待两个线程结束。
下方用 int 验证同样的分段做法，是另一个补充例子，不把整数写法当作原书的参数类型。

`packaged_task` 调用保存的函数，然后把返回值或异常存起来。
调用 `get_future()` 拿到读取这份结果的 future。
模板实参写清函数的参数和返回类型，构造时传入实际要执行的函数或函数对象。

packaged_task 管理结果存储，不能复制，但能移动。
把它移入线程后，调用者保留 future，等任务算完再取结果。
请求外部服务、等响应回来，也可以用这套写法。

原书把向量一分为二，每段用 `accumulate` 求和。这里保留这个划分，直接传迭代器，并检查空输入。
验证使用整数；不要求浮点结果精确相等。

**原书修正：**印出的函数读取了不能解引用的尾后位置，调用时又传入不匹配的参数类型。
原例还会销毁仍可 join 的 `thread`；future 取到结果不等于已经 join，析构仍会终止程序。
这里让函数与调用都使用迭代器，并改用 `jthread` 在析构时等待线程结束。

示例：[包装任务示例](../examples/18_concurrency/18_05_02_packaged_task_split_ranges_and_join.cpp)。完整模块补充：C++23；不含模块导入：C++20。

```cpp
// 对应《A Tour of C++》第 3 版 §18.5.2（packaged_task）；原书第 247 页。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20；默认按 C++23 验证。

#include <cassert>
import std;

using Iterator = std::vector<int>::const_iterator;
int sum_range(Iterator first, Iterator last, int initial)
{
    // 直接传入迭代器，last 可以等于 end；算法不读取这个尾后位置。
    return std::accumulate(first, last, initial);
}
int split_sum(const std::vector<int>& values)
{
    const auto middle = values.begin() + static_cast<std::ptrdiff_t>(values.size() / 2);
    std::packaged_task<int(Iterator, Iterator, int)> first_task{sum_range};
    std::packaged_task<int(Iterator, Iterator, int)> second_task{sum_range};
    auto first = first_task.get_future();
    auto second = second_task.get_future();
    // 任务不能复制，move 后由线程保存；即使后续抛异常，jthread 析构也会等线程结束。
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

少于 10,000 项时，算法直接处理迭代器区间，不读取 end；分四段的路径至少有 10,000 项，data 指向已有数组。
原书的默认策略可能选 deferred。下方明确写 launch::async，用来对照另一种执行方式。

可以把任务看成一个可能与调用者一起计算的函数。
`async` 先安排执行并返回 future，调用者以后再等结果，不必自己写线程管理，也不用为传回这个结果另加锁。

| 策略 | 标准保证 |
|---|---|
| `launch::async` | 在另一个线程执行。 |
| `launch::deferred` | 第一次调用 get 或不带超时的 wait 时，才在等待者线程执行；wait_for 不会触发计算。 |
| 默认策略 | 实现可以选 async，也可以选 deferred，所以不保证新建线程或并行计算。 |

普通 `future` 析构通常只放弃结果存储，不一定等待任务。
如果结果来自采用 `launch::async` 的 `std::async`，最后一个引用释放时可能要等后台任务结束。

deferred 任务没有启动这类后台线程，销毁状态不必等它。

原书说实现可以根据空闲处理器选择执行方式，这是可能的做法，不是标准要求。标准不保证检测处理器，也不保证使用线程池。
`async` 也可以在任务中加锁，不过任务共用数据后就不再像本节的只读分段任务那样独立。

原书在元素达到 10,000 时分四段求和。这个阈值只是估计，没有性能测量支持，不能直接用在所有程序里。
任务能用标准算法完成时，可以先看它的并行版本是否适用。

`async` 也能把读取输入或等待外部响应交给任务，让主程序继续响应。
下例检查直接求和、四段求和和 deferred 三种路径，不测加速比，也不要求任务按固定顺序执行。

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
    // launch::async 要求另一个线程执行；四个任务各读一段，期间不修改输入。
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
    // deferred 任务等 get 时才在当前线程计算；async 的默认策略也可能选择这种做法。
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
            result = static_cast<int>(p - base); // 原例直接转为 int，要求下标不能超出 int 范围
            return;
        }
    }
}
void find_all(vector<string>& vs, const string& key)
{
    int mid = static_cast<int>(vs.size()/2);
    string* pvs = &vs[0]; // 前提：vs 不能是空容器
    stop_source ss1{};
    jthread t1(::find, ss1.get_token(), pvs, Range{pvs, pvs + mid}, key);
    stop_source ss2{};
    jthread t2(::find, ss2.get_token(), pvs, Range{pvs + mid, pvs + vs.size()}, key);
    while (result == -1) this_thread::sleep_for(10ms);
    ss1.request_stop();
    ss2.request_stop();
}
```

原页创建线程时直接写 find；引入 std 名称后，还会找到 std::find 的多个重载，编译器无法确定传给线程的是哪个函数。这里用 `::find` 明确选择全局搜索函数。
这段代码不作为一般入口运行：没找到时一直等，全局 result 又没有重置，重复调用也会受影响。
两个线程若都找到匹配，原子赋值仍可能互相覆盖下标；它避免了该变量的数据竞争，却没有规定选第一个或最小结果。
下方每次调用创建自己的原子结果，两个线程共用停止状态，并用 join 等它们结束，也处理空输入和未命中。

强行中断线程可能来不及释放锁、结束子线程或关闭数据库连接。
更合适的做法是请求停止，让任务自己清理资源后退出。
`stop_source` 保存是否已请求停止，`stop_token` 让任务检查这个状态。

任务在循环中调用 `stop_requested()`，发现请求后主动退出。请求不会中断正在执行的语句，也不保证函数立刻返回。
入口函数接收相应参数时，`jthread` 可以自动把自己的 token 传给它。

原书让两个线程各搜半个向量，用原子下标报告匹配位置。
调用者每 10 ms 看一次结果，看到命中后再向两个 stop source 请求停止。
如果始终没命中，这个等待循环就不会结束；输入为空时也不能取 `&v[0]`。

下例两个搜索线程使用同一个停止状态，找到结果的线程会请求另一个线程停止。
调用者等两个线程结束；没有命中时，它们会把各自有限区间搜完，因此也能返回。
比较交换只保存第一个成功写入的下标，它不一定是最小的匹配下标。

`stop_callback` 注册收到停止请求时要调用的函数。第一次请求会执行已注册的回调，重复请求不会再次执行同一个回调。
示例只有一个匹配项，所以可以检查确定下标，不必猜线程谁先找到。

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
                // 只有第一个成功写入的结果被保存；它的下标不一定最小。
                result.compare_exchange_strong(expected, static_cast<int>(index));
                stop.request_stop(); // 两个工作线程的令牌都观察同一个 stop_source。
                return;
            }
        }
    };
    const auto middle = values.size() / 2;
    std::jthread worker1{search, stop.get_token(), std::size_t{0}, middle};
    std::jthread worker2{search, stop.get_token(), middle, values.size()};
    worker1.join();
    worker2.join(); // 没找到时也会搜完自己的区间并结束，不会让调用者一直轮询等待。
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
这里保留出版时只有写法、没有实现的接口，不把它当作后来的 C++23 std::generator。

```cpp
// 逻辑错误：第一次继续执行后 a 和 b 都是 1，while(a<b) 不再成立，因此只产生第一项。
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

每次重新调用 fib 都创建一个新协程，不会继续上一次的计算。
原书没有说明 generator 如何处理 co_return 0 或流输出，不能要求标准 std::generator 支持这些写法。
C++23 的正确用法是保存一个 `std::generator<long long>`，用范围 for 逐项读取，结束时写 `co_return;`。

协程（coroutine）可以暂停，之后从暂停位置继续执行。暂停时的局部变量和执行位置保存在协程帧里，不用手动写成函数对象的成员。
`co_yield` 交出当前值并暂停，`co_return` 结束协程。

原书想依次生成 Fibonacci 的 1、2、3、5、8、13。
要保存同一个生成器，每次继续它才会得到下一项；重新调用创建函数会从新状态开始，不会推进原来的序列。

调用者可以在当前线程直接继续协程，也可以安排异步操作在结果写好后继续它。
协程本身不会创建线程，也不保证并发运行。
编译器可能内联或展开同步协程，但标准没有要求这些优化必须发生。

| 接口 | 本例含义 |
|---|---|
| `get_return_object` | 创建返回给调用者的 Generator，由它负责释放这个帧。 |
| `initial_suspend` | 协程创建后先暂停，第一次 `next()` 才开始执行函数体。 |
| `yield_value` | 保存当前生成的值，然后暂停，等下一次继续。 |
| `final_suspend` | 函数结束后先保留帧，由 Generator 析构时释放。 |
| `unhandled_exception` | 保存协程异常，调用 next 的线程会收到重新抛出的异常。 |
| `destroy` | 销毁帧里的局部对象，并释放帧占用的存储。 |

原书指出，C++20 提供协程的底层接口，但没有标准 generator。
C++23 加入了 `std::generator`，不过本地两套标准库都还没有实现它。
下面的 `Generator` 是用标准协程接口写的教学类型。

这个类型不是 `std::generator`，也没有实现完整生产库的功能。
它只用于本例逐项返回整数，一个 Generator 负责释放一个帧，不能复制帧的释放责任。
实际项目优先选工具链明确支持的协程库，例如原书列出的 CppCoro。

**原书修正：**原例先产出 1，恢复后 `a`、`b` 都为 1。
此时 `a<b` 为假，循环立即结束，无法生成后续各项。

本例改成持续生成，每次相加前先检查会不会超出整数范围。
这个检查防止修正后的循环溢出，原书循环提前结束则是 a<b 已经不成立，两件事不能混为一谈。
本例 promise 定义了 `return_void`，所以结束时写 `co_return;`。

这个例子不能保证协程帧占多少字节，也不能保证编译器生成哪种机器指令。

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
    using promise_type = Promise; // 编译器按 promise_type 这个名字查找协程的 promise 类型，不能任意改名。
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
    ~Generator() { if (handle_) handle_.destroy(); } // 这个 Generator 析构时释放它负责管理的协程帧。
    bool next()
    {
        if (!handle_ || handle_.done()) return false;
        handle_.resume();
        if (handle_.promise().error) std::rethrow_exception(handle_.promise().error);
        return !handle_.done();
    }
    T value() const { return handle_.promise().value; } // 先调用 next，只有返回 true 后才能读取当前值。
private:
    Handle handle_;
};
Generator<long long> fibonacci()
{
    long long first = 0;
    long long second = 1;
    for (;;) {
        // 先确认和不会超出 long long 范围，再相加；已经溢出后再检查来不及。
        if (first > std::numeric_limits<long long>::max() - second) co_return;
        const auto next = first + second;
        co_yield next;
        first = second;
        second = next;
    }
}
int main()
{
    auto sequence = fibonacci(); // 只创建一个 sequence，每次 next 都继续同一个协程，沿用上次的局部变量。
    const std::vector<long long> expected{1, 2, 3, 5, 8, 13};
    for (auto value : expected) {
        const bool available = sequence.next();
        assert(available && sequence.value() == value);
        std::cout << sequence.value() << ' ';
    }
    std::cout << '\n';
    // 继续读取剩余项，检查下一次加法会溢出前协程能正常结束。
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
检查功能宏 `__cpp_lib_generator >= 202207L`，才能确认标准库提供这个组件；头文件写法需要包含 `<generator>`。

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
    auto sequence = fib(); // 只创建一次 sequence，循环每次都继续同一个协程。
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

标准库支持时，这个分支会读取同一生成器的六项，并核对原书想展示的序列。
当前环境没有编译运行该标准分支；自写 C++20 Generator 跑通，不能证明标准 generator 也已验证。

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
原书先 new 两个 Event，最后逐个 delete；补全可运行版本时，用 unique_ptr 自动释放，避免中途抛异常漏掉 delete。

原 task 的主要接口如下，但没有说明谁来释放协程帧：

```cpp
// 资源泄漏：task 没有释放 coroutine_handle 指向的帧，也没有禁止多个对象复制同一句柄。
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

原书的两个动作都是无限循环，每次 co_yield 0 后暂停，下次继续时再递增。
调用者只继续它们有限次；若要一直继续，还要在整数溢出前停止。下方分别限制五项和四项，保持原来的调度输出。

一个任务执行到暂停点就返回调用者，调用者再选择下一个任务。这叫协作式多任务（cooperative multitasking），不是在任意语句中强行抢占任务。

原书借鉴 Simula 的思路，组织事件驱动的模拟系统。
Knuth 也指出，协程往往在复杂系统中更能体现价值。

可以把系统拆成生成请求、计算和输出等小任务。请求可以来自随机数，也可以来自真实数据；作者倾向用消息队列让它们交换信息。

任务完成一段工作后暂停，等待调度器下一次选择它。调度器从事件队列取一个任务继续执行，不必因此创建操作系统线程。
本例不用猜选择顺序，直接按 order 中的下标继续两个协程。

| 原书设计要素 | 示例实现 |
|---|---|
| 多个保存状态的任务 | 两个协程分别记住自己的整数或字符，下次从原值继续。 |
| 统一调用不同类型 | 通过 `EventBase` 的虚函数调用不同的 `Event<Act>`。 |
| 调度器选择任务 | 读取 `order` 的下一项，决定继续哪个事件的协程。 |
| 事件的附加信息 | 名称随动作一起保存。 |

原书估计线程栈约一至二 MB，协程约数十字节。这只是当时的量级比较，实际大小和切换成本都取决于实现，标准不保证这些数值。
大量小任务使用协程可能少占空间，但还要用实际负载测量。

`Task` 的 promise 类型告诉编译器何时暂停、怎样保存值和异常。
`coroutine_handle` 只是访问协程帧的句柄，销毁句柄本身不会释放帧。
原书只是提示怎么实现，普通用户优先用协程库。

**原书修正：**原 `task` 不释放帧，也允许复制句柄。
这里禁止复制，只允许移动释放责任，析构时调用 `destroy()`。
Event 由 `unique_ptr` 管理，中途抛异常也会自动销毁它。

原书两个生成函数实际都返回 `task`。
本例仍保存两个 Event<Task>，通过同一个虚函数接口选择要继续的动作，不加入与原例无关的 lambda 类型。
每个序列只生成指定次数，避免一直递增直到溢出。

本例每次调用事件，只把其中的协程继续到下一次暂停或结束，不会中断另一个正在运行的协程。
每个事件保存自己的 Task；事件销毁时，Task 也析构并释放对应帧。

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
        co_yield 0; // 暂停并返回调用者；下次继续执行时从这里之后开始。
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
    // 原书的两个动作都返回 Task；整数和字符序列各保存自己的局部状态。
    events.push_back(std::make_unique<Event<Task>>("chars   ", char_seq('a')));
    const std::vector<int> order{0, 1, 1, 0, 1, 0, 1, 0, 0};
    int calls = 0;
    for (int index : order) {
        (*events[static_cast<std::size_t>(index)])();
        ++calls;
    }
    assert(calls == 9);
    events.clear(); // 销毁两个事件；其中的 Task 也随之析构并释放各自的协程帧。
    // unique_ptr 负责销毁 Event，Event 中的 Task 负责释放协程帧，避免漏掉动态分配的资源。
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

下面仍按原书顺序列出 36 条建议，并把“复制锁”改成标准接口实际允许的“移动锁”。
涉及无锁、帧大小和性能时，不能省掉正文中对类型、实现和测量的要求。

| 序号 | 原书内容与必要修正 |
|---|---|
| 1 | 需要更及时响应或处理更多任务时，再考虑并发；§18.1。 |
| 2 | 只要成本可接受，优先用较高层的任务接口，少自己管理底层细节；§18.1。 |
| 3 | 需要把数据隔开时，也可以考虑进程，而不只考虑线程；§18.1。 |
| 4 | 标准库并发接口会检查参数类型，避免随意传错类型；§18.1。 |
| 5 | 按照内存模型使用共享数据，多数程序不用直接推算机器架构；§18.1。 |
| 6 | 遵守内存模型、避免数据竞争后，读取结果才能符合通常预期；§18.1。 |
| 7 | 原子操作可写无锁程序，但某个 atomic 类型可能仍在内部用锁；§18.1。 |
| 8 | 把无锁算法交给熟悉内存模型的人员设计和检查；§18.1。 |
| 9 | 先比较顺序写法，它有时更短，也可能更快；§18.1。 |
| 10 | 不能让多个线程对同一数据进行没有同步的冲突读写，避免数据竞争；§18.1、§18.2。 |
| 11 | 先看并行算法是否适用，再决定是否自己创建线程、使用锁；§18.1、§18.5.3。 |
| 12 | thread 封装系统线程，并检查传给任务的参数类型；§18.2。 |
| 13 | 调用 join 等线程结束后，再读取它写出的数据；§18.2。 |
| 14 | 通常优先用 jthread，让析构自动等待线程结束；§18.2。 |
| 15 | 尽量让任务各自计算，再传结果，减少一起修改同一数据；§18.2。 |
| 16 | 让锁对象在析构时自动解锁，采用 RAII，减少手工 lock/unlock；§18.3；CG CP.20。 |
| 17 | 用 scoped_lock 在进入作用域时加锁，退出时自动解锁；§18.3。 |
| 18 | 要同时取得多把锁时，用 scoped_lock 的避免死锁算法；§18.3；CG CP.21。 |
| 19 | 读写锁中的读者用 shared_lock，共享读者可一起持锁；§18.3。 |
| 20 | 把 mutex 和它保护的数据放在一起，并让访问者使用同一把锁；§18.3；CG CP.50。 |
| 21 | 只共享少量状态时可用原子操作，但仍要选对内存序；§18.3.2。 |
| 22 | 线程需要等共享条件成立时，用条件变量等待和通知；§18.4。 |
| 23 | 需要移动锁、手动解锁或重新加锁时用 unique_lock；原书误写 copy，它不能复制；§18.4。 |
| 24 | 条件变量等待要传 unique_lock，不能用 scoped_lock 替代；§18.4。 |
| 25 | 等待时写出条件谓词，醒来后重新检查条件，避免虚假唤醒；§18.4；CG CP.42。 |
| 26 | 尽早放开锁，缩短临界区，不把无关的慢操作放在锁内；§18.4；CG CP.43。 |
| 27 | 先写清每个任务的输入和结果，再安排执行，减少直接操作线程；§18.5。 |
| 28 | 只保留完成任务需要的结构，让设计容易读懂和检查；§18.5。 |
| 29 | 优先用 packaged_task 和 future 执行任务、取回结果，少手工组织线程与锁；§18.5。 |
| 30 | 用 promise 写入结果或异常，接收方用 future 等待并读取；§18.5.1；CG CP.60。 |
| 31 | 让 packaged_task 保存任务异常，接收方在 future::get 时处理；§18.5.2。 |
| 32 | 请求外部服务时，用 packaged_task 执行请求，用 future 等响应结果；§18.5.2。 |
| 33 | 独立小任务可以用 async 安排执行，并用 future 取结果；§18.5.3；CG CP.61。 |
| 34 | 任务主动检查 stop_token，收到请求后清理并退出；请求不会强行中止线程；§18.5.4。 |
| 35 | 协程保存状态所需的空间可能比线程小很多，实际大小仍取决于实现；§18.6。 |
| 36 | 优先使用工具链支持的协程库，少自己写底层协程框架；§18.6。 |

示例：[建议示例](../examples/18_concurrency/18_07_isolated_results_and_scoped_shared_update.cpp)。完整模块补充：C++23；不含模块导入：C++20。

```cpp
// 对应《A Tour of C++》第 3 版 §18.7（Advice）；原书第 253 页。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20；默认按 C++23 验证。

#include <cassert>
import std;

int main()
{
    auto result = std::async(std::launch::async, [] { return 42; });
    const int value = result.get(); // 先取出独立任务的 42，再用锁保护后面的 total 更新。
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
// 编译错误：不能把同一把锁复制给 second，unique_lock 只允许移动。
#include <mutex>
int main()
{
    std::mutex mutex;
    std::unique_lock<std::mutex> first{mutex};
    auto second = first;
}
```

