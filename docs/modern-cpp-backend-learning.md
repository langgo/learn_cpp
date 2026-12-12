# 现代 C++ 学习资料：后端与基础设施

面向已有编程经验、准备重新学习 C++ 的读者。
先恢复语言基础，再通过实际开源项目学习工程。
以 C++17/20 为重点，按需补充 C++23。

## 1. 先选一条学习路线

建议先读一本概览书，再读小范围的库。
HTTP 与存储可以按兴趣选择先后。
每次读通一条调用链，不要求读完整仓库。

| 顺序 | 内容 | 学习目标 |
|---|---|---|
| 1 | A Tour of C++ 第 3 版 | 恢复语言与标准库的整体认识 |
| 2 | Effective Modern C++ | 理解类型推导、所有权与移动语义 |
| 3 | fmt、spdlog | 学习库接口、模板边界与资源管理 |
| 4 | cpp-httplib | 读通请求接收、路由与响应 |
| 5 | LevelDB | 读通一次写入及其持久化过程 |
| 6 | Asio；Muduo 作为对照 | 学习异步 I/O、协程与事件循环 |

**要点**

- 语言学习与工程阅读并行进行。
- 项目的标准版本，不等于代码的写作风格。
- 先掌握生命周期，再学习并发和协程。

## 2. 书籍与在线资料

### 2.1 主线书籍

书籍链接指向作者或出版社页面。
页面不代表可以免费获取整本书。
第一轮读前两本，其余按主题查阅。

| 资料 | 适合怎样读 | 版本与侧重点 |
|---|---|---|
| [A Tour of C++，第 3 版](https://www.stroustrup.com/tour3.html) | 先通读，遇到复杂模板暂时跳过 | C++20 概览；适合有经验的程序员 |
| [Effective Modern C++](https://www.aristeia.com/books.html) | 重点读类型推导、智能指针、移动、lambda | C++11/14；仍有学习价值，但不覆盖 C++20 |
| [C++20 — The Complete Guide](https://josuttis.com/cppstd20/cppstd20.html) | 基础恢复后，按 concepts、ranges、协程查阅 | C++20 专题；适合作为补充 |
| [C++ Concurrency in Action，第 2 版](https://www.manning.com/books/c-plus-plus-concurrency-in-action-second-edition) | 读线程、锁、条件变量，再读内存模型 | 以 C++17 为基础；后端并发专题 |

项目已有 [A Tour of C++ 第一版（版权 2014）](<../book/A Tour of C++ - 1st Edition (2013, C++11) - Bjarne Stroustrup.pdf>)。
可用于恢复基础，但它不是第 3 版。
C++20 的 concepts、ranges、协程需要另外补充。

### 2.2 在线查阅

| 资料 | 用法 |
|---|---|
| [LearnCpp](https://www.learncpp.com/) | 免费教程；按章节补类型、初始化、对象和模板 |
| [cpp-books 书籍资料库](https://github.com/ytx-readings/cpp-books) | 按书名与版次查找 C++ PDF，下载后核对版本 |
| [cppreference](https://en.cppreference.com/w/cpp.html) | 查精确语义、标准版本、失效条件和复杂度 |
| [C++ Core Guidelines](https://isocpp.github.io/CppCoreGuidelines/CppCoreGuidelines) | 查工程建议；从 R.1、R.20、F.16、CP.42 开始 |
| [Compiler Explorer](https://godbolt.org/) | 比较编译器与标准版本，观察诊断和汇编 |
| [{fmt} 文档](https://fmt.dev/latest/index.html) | 学格式化接口与自定义 formatter |
| [Asio 文档](https://think-async.com/Asio/) | 从 tutorial 开始，再查异步接口和协程示例 |

Core Guidelines 是工程建议，不是语言标准。
Compiler Explorer 的汇编对应具体编译配置。
查语言规则时，优先核对 cppreference 的版本标记。

## 3. 重新学习时，先补哪些内容

| 阶段 | 必须能解释的问题 |
|---|---|
| 类型与初始化 | 值、引用、指针有何区别？花括号初始化会选哪个构造函数？ |
| 生命周期 | 对象何时销毁？容器扩容后，引用是否仍然有效？ |
| 资源管理 | 谁拥有资源？异常或提前返回时，谁负责释放？ |
| 拷贝与移动 | std::move 做什么？移动后还能依赖哪些性质？ |
| 标准库 | string 与 string_view 谁拥有内存？迭代器何时失效？ |
| 模板 | 模板在哪实例化？concepts 限制什么？ |
| 并发 | 哪些状态共享？锁保护什么？条件变量等待什么条件？ |
| 异步 | 回调何时执行？跨挂起点的数据由谁保存？ |

先用一个资源管理例子恢复基本习惯。
旧写法与现代写法完成相同的分配和读取。

旧写法：C++98，手动释放资源。

```cpp
#include <iostream>

int main() {
    int* value = new int(42);
    std::cout << *value << '\n';
    delete value;
    return 0;
}
```

现代写法：C++14，使用 RAII 管理资源。

```cpp
#include <iostream>
#include <memory>

int main() {
    auto value = std::make_unique<int>(42);
    std::cout << *value << '\n';
    return 0;
}
```

两段程序都输出：

```text
42
```

**要点**

- RAII 将资源释放绑定到对象生命周期。
- 裸指针也可以用于观察，不能仅凭类型判断所有权。
- 不需要动态生命周期时，优先直接创建局部对象。

## 4. 推荐的实际开源项目

以下项目有可用的库接口和完整实现。
“阅读难度”指建议阅读范围，不是整个仓库。
商业用户等信息仅在有明确出处时列出。

| 项目 | 工程用途 | 建议阅读范围 | 阅读难度 |
|---|---|---|---|
| [fmt](https://github.com/fmtlib/fmt) | 格式化与输出 | 调用接口、自定义类型格式化 | 入门；模板内部较复杂 |
| [spdlog](https://github.com/gabime/spdlog) | 同步与异步日志 | logger、sink、阻塞队列 | 入门至中等 |
| [cpp-httplib](https://github.com/yhirose/cpp-httplib) | HTTP 客户端与服务端 | 一个 GET 请求的处理链 | 入门至中等 |
| [LevelDB](https://github.com/google/leveldb) | 嵌入式有序 KV 存储 | Slice、DB 接口、写入链 | 中等 |
| [Asio](https://github.com/chriskohlhoff/asio) | 网络与异步 I/O | 官方 echo、定时器与协程示例 | 示例中等；内部较复杂 |
| [Muduo](https://github.com/chenshuo/muduo) | Linux TCP 网络库 | Buffer、Channel、EventLoop | 中等；用于历史与机制对照 |

### 4.1 fmt：先学使用，再看模板

fmt 的功能边界集中，但内部实现并不短。
适合先学习类型安全的格式化和扩展接口。
其 [README](https://github.com/fmtlib/fmt/blob/50ba042c25e6ba793bf3f4b1d64b644a2f97c87b/README.md) 列出了 Envoy、ClickHouse 等用户。

| 阅读入口 | 关注什么 |
|---|---|
| [core.h](https://github.com/fmtlib/fmt/blob/50ba042c25e6ba793bf3f4b1d64b644a2f97c87b/include/fmt/core.h) | format_string、formatter、format_args |
| [format.h](https://github.com/fmtlib/fmt/blob/50ba042c25e6ba793bf3f4b1d64b644a2f97c87b/include/fmt/format.h) | 格式化接口与扩展方式 |
| [format-test.cc](https://github.com/fmtlib/fmt/blob/50ba042c25e6ba793bf3f4b1d64b644a2f97c87b/test/format-test.cc) | 用测试理解接口行为和边界 |

练习：让一个业务类型直接参与格式化。
以下是完整示例，需 fmt 头文件，最低 C++11。
验证时使用本页记录的 fmt 提交。

```cpp
#define FMT_HEADER_ONLY
#include <fmt/format.h>

struct RequestId {
    int value;
};

template <>
struct fmt::formatter<RequestId> : fmt::formatter<int> {
    auto format(const RequestId& id, fmt::format_context& context) const
        -> fmt::format_context::iterator {
        return fmt::formatter<int>::format(id.value, context);
    }
};

int main() {
    fmt::print("request_id={}\n", RequestId{42});
    return 0;
}
```

```text
request_id=42
```

**要点**

- 自定义 formatter 展示了模板特化与接口复用。
- 对照 C++20 的 std::format、C++23 的 std::print。
- 第一轮跳过浮点转换、SIMD 和平台兼容分支。

### 4.2 spdlog：适合读第一个工程模块

日志库可以连接接口设计、资源管理和并发。
先读同步日志，再读异步队列。
[README](https://github.com/gabime/spdlog/blob/71ab85cdcde1de4c4ab824305ec8cbde8f30c483/README.md) 提供完整用法；普通接口支持 C++11。

| 阅读入口 | 关注什么 |
|---|---|
| [example.cpp](https://github.com/gabime/spdlog/blob/71ab85cdcde1de4c4ab824305ec8cbde8f30c483/example/example.cpp) | 控制台、文件、轮转和异步日志的用法 |
| [logger-inl.h](https://github.com/gabime/spdlog/blob/71ab85cdcde1de4c4ab824305ec8cbde8f30c483/include/spdlog/logger-inl.h) | sink_it_ 如何分发到各个 sink |
| [base_sink.h](https://github.com/gabime/spdlog/blob/71ab85cdcde1de4c4ab824305ec8cbde8f30c483/include/spdlog/sinks/base_sink.h) | 用 Mutex 模板参数区分同步策略 |
| [mpmc_blocking_q.h](https://github.com/gabime/spdlog/blob/71ab85cdcde1de4c4ab824305ec8cbde8f30c483/include/spdlog/details/mpmc_blocking_q.h) | unique_lock、条件变量、入队与出队 |
| [thread_pool-inl.h](https://github.com/gabime/spdlog/blob/71ab85cdcde1de4c4ab824305ec8cbde8f30c483/include/spdlog/details/thread_pool-inl.h) | 后台消费、队列满策略、退出和 join |

```text
同步：logger → sink_it_ → sink::log
异步：消息入队 → 后台线程出队 → backend_sink_it_
```

**练习**

- 给同一个 logger 配置两个 sink，比较各自的日志等级。
- 追踪队列满时 block、overrun_oldest、discard_new 的区别。
- 解释 thread_pool 析构时怎样通知并等待工作线程。

这里的 MPMC 队列使用互斥锁和条件变量。
MPMC 表示多生产者、多消费者，并不表示无锁。

### 4.3 cpp-httplib：用一个 HTTP 请求串起后端代码

它提供单头文件形式的 HTTP/1.1 库。
README 标注支持 C++11；本页按 C++23 使用。
接口容易上手，但头文件内部已有较大规模。
真实使用例见 [llama.cpp 的 HTTP 服务实现](https://github.com/ggml-org/llama.cpp/blob/master/tools/server/server-http.cpp)。

| 阅读入口 | 关注什么 |
|---|---|
| [hello.cc](https://github.com/yhirose/cpp-httplib/blob/3091751b5d09122b589743579d9433513e21785f/example/hello.cc) | 最小服务入口 |
| [httplib.h](https://github.com/yhirose/cpp-httplib/blob/3091751b5d09122b589743579d9433513e21785f/httplib.h) | Server、ThreadPool、路由和请求处理 |
| [README](https://github.com/yhirose/cpp-httplib/blob/3091751b5d09122b589743579d9433513e21785f/README.md) | 超时、线程池和 HTTPS 支持条件 |

以下是完整 HTTP 示例，需 httplib.h。

```cpp
#include <httplib.h>

int main() {
    httplib::Server server;
    server.Get("/health", [](const httplib::Request&,
                             httplib::Response& response) {
        response.set_content("ok\n", "text/plain");
    });
    return server.listen("127.0.0.1", 18080) ? 0 : 1;
}
```

保存为 health.cpp，头文件放在同一目录。
以下命令用于独立学习目录。

```bash
# 终端一：编译并运行，结束时按 Ctrl+C
clang++ -std=c++23 -Wall -Wextra -Wpedantic -Wshadow -pthread -I. health.cpp -o health
./health

# 终端二：请求接口
curl --fail http://127.0.0.1:18080/health
```

```text
ok
```

从 httplib.h 中搜索这些函数，按请求方向阅读：

```text
Server::Get：注册 handler
Server::listen → listen_internal → accept_loop
  → process_and_close_socket → process_request
  → routing → dispatch_request → handler
```

**要点**

- socket I/O 是阻塞式；有线程池不等于非阻塞 I/O。
- 该库支持 HTTP/1.1，不能用它学习 HTTP/2 或 HTTP/3 实现。
- 第一轮只读普通 HTTP，之后再看 TLS 和压缩。

### 4.4 LevelDB：学习存储与历史接口

LevelDB 是 Google 开源的嵌入式有序 KV 库。
没有内置网络服务，适合专注存储主线。
[README](https://github.com/google/leveldb/blob/29465588d3dfdc80fba5e198037582b8fdb5dd60/README.md) 明确说明当前维护受限。

当前 [构建配置](https://github.com/google/leveldb/blob/29465588d3dfdc80fba5e198037582b8fdb5dd60/CMakeLists.txt) 要求 C++17。
部分接口仍以裸指针表达资源交接。
适合对照现代所有权写法，不适合照抄全部接口风格。

| 阅读入口 | 关注什么 |
|---|---|
| [doc/index.md](https://github.com/google/leveldb/blob/29465588d3dfdc80fba5e198037582b8fdb5dd60/doc/index.md) | API、批量写入、同步写和快照 |
| [slice.h](https://github.com/google/leveldb/blob/29465588d3dfdc80fba5e198037582b8fdb5dd60/include/leveldb/slice.h) | 指针与长度；非拥有型视图的生命周期 |
| [db.h](https://github.com/google/leveldb/blob/29465588d3dfdc80fba5e198037582b8fdb5dd60/include/leveldb/db.h) | DB::Open、Get、Put、Iterator 的契约 |
| [db_impl.cc](https://github.com/google/leveldb/blob/29465588d3dfdc80fba5e198037582b8fdb5dd60/db/db_impl.cc) | 写入队列、日志、MemTable 与错误处理 |
| [log_writer.cc](https://github.com/google/leveldb/blob/29465588d3dfdc80fba5e198037582b8fdb5dd60/db/log_writer.cc) | 日志记录怎样写入文件 |
| [table_builder.cc](https://github.com/google/leveldb/blob/29465588d3dfdc80fba5e198037582b8fdb5dd60/table/table_builder.cc) | 后续阅读 SSTable 的生成过程 |

```text
DBImpl::Put → DB::Put → WriteBatch → DBImpl::Write
  → 写日志 AddRecord
  → options.sync 为 true 时调用 Sync
  → InsertInto，将批次应用到 MemTable
```

上述顺序描述正常写入路径。
错误处理和恢复要单独追踪。
“写入返回成功”与“掉电后仍可恢复”不能直接等同。

**练习**

- 对照 Slice 与 C++17 的 string_view，找出谁拥有底层内存。
- 按 db.h 的释放契约，用 unique_ptr 接管 DB 和 Iterator。
- 比较 sync 开关；之后再读恢复、压缩与版本管理。

### 4.5 Asio：从示例学习现代异步代码

这里推荐 standalone Asio，接口使用 asio:: 命名空间。
Boost.Asio 使用 boost::asio::，构建方式也不同。
不要混用两套教程的头文件和链接命令。

| 阅读入口 | 关注什么 |
|---|---|
| [官方文档](https://think-async.com/Asio/) | 定时器、同步 TCP、异步 TCP 的递进用法 |
| [C++20 echo_server.cpp](https://github.com/chriskohlhoff/asio/blob/18358e8d8161f7f998f8c495b1c32976f035bc81/src/examples/cpp20/coroutines/echo_server.cpp) | async_accept、async_read_some、async_write |
| [io_context.hpp](https://github.com/chriskohlhoff/asio/blob/18358e8d8161f7f998f8c495b1c32976f035bc81/include/asio/io_context.hpp) | run、执行上下文和 handler 的契约 |
| [awaitable.hpp](https://github.com/chriskohlhoff/asio/blob/18358e8d8161f7f998f8c495b1c32976f035bc81/include/asio/awaitable.hpp) | 协程返回类型；第二轮再看内部 |
| [co_spawn.hpp](https://github.com/chriskohlhoff/asio/blob/18358e8d8161f7f998f8c495b1c32976f035bc81/include/asio/co_spawn.hpp) | 启动协程与完成处理 |

```text
io_context.run()
  → 执行 listener 协程
  → async_accept 得到 socket
  → co_spawn 启动 echo 协程
  → async_read_some → async_write
```

**练习**

- 先运行回调版 echo，再读 C++20 协程版。
- 解释 socket 按值传入 echo 后的所有权。
- 解释 data 缓冲区为何能跨 co_await 使用。

协程本身不保证并行，也不保证线程安全。
先理解执行线程和对象生命周期，再增加工作线程。
优先使用稳定发行版；本页源码入口固定到核验提交。

### 4.6 Muduo：补事件循环，作为旧风格对照

Muduo 是基于 Reactor 模式的多线程网络库。
[构建配置](https://github.com/chenshuo/muduo/blob/f1fc77e0c13b80e5086ff457362c8a86d1b609d4/CMakeLists.txt) 使用 C++11；[README](https://github.com/chenshuo/muduo/blob/f1fc77e0c13b80e5086ff457362c8a86d1b609d4/README) 要求 Linux 和 Boost。
它适合解释网络机制，不覆盖 C++20 协程写法。

| 阅读入口 | 关注什么 |
|---|---|
| [echo.cc](https://github.com/chenshuo/muduo/blob/f1fc77e0c13b80e5086ff457362c8a86d1b609d4/examples/simple/echo/echo.cc) | TCP 服务的最小用法 |
| [Buffer.h](https://github.com/chenshuo/muduo/blob/f1fc77e0c13b80e5086ff457362c8a86d1b609d4/muduo/net/Buffer.h) | 接收缓冲、读写位置与扩容 |
| [Channel.cc](https://github.com/chenshuo/muduo/blob/f1fc77e0c13b80e5086ff457362c8a86d1b609d4/muduo/net/Channel.cc) | 就绪事件与回调分发 |
| [EventLoop.cc](https://github.com/chenshuo/muduo/blob/f1fc77e0c13b80e5086ff457362c8a86d1b609d4/muduo/net/EventLoop.cc) | poll、活动 Channel 与任务执行 |
| [TcpConnection.cc](https://github.com/chenshuo/muduo/blob/f1fc77e0c13b80e5086ff457362c8a86d1b609d4/muduo/net/TcpConnection.cc) | 读回调、发送与连接生命周期 |

```text
EventLoop::loop → poller_->poll
  → Channel::handleEvent → TcpConnection::handleRead
  → Buffer::readFd → messageCallback_
```

**练习**

- 解释短读、短写为何不能当作一次完整业务消息。
- 把一个 std::bind 回调改写为 lambda，比较捕获方式。
- 追踪 shared_from_this 在回调中的生命周期作用。

macOS 本地先做前面的项目。
Muduo 的运行练习放在 Linux 环境完成。

## 5. 怎样读工程代码

先找到可运行入口，再沿一个请求或操作往下读。
接口声明提供契约，实现提供实际行为。
测试用于寻找边界，不只看成功路径。

| 每轮阅读 | 要留下的结果 |
|---|---|
| 跑一个示例 | 记录输入、输出和构建条件 |
| 读公开接口 | 记录参数、返回值、所有权和线程约束 |
| 跟一条调用链 | 画出涉及的函数和主要对象 |
| 找失败路径 | 记录错误如何传播、资源如何释放 |
| 做一处小实验 | 修改配置或输入，验证理解 |

建议用以下格式写阅读笔记：

```text
操作：一次 HTTP GET / 一次 Put / 一次日志写入
入口：文件 + 函数
调用链：A → B → C
资源：创建者、拥有者、释放点
并发：执行线程、共享状态、保护方式
错误：发生位置、返回方式、清理动作
验证：执行命令、实际输出、尚未验证的部分
```

### 5.1 六个学习阶段

阶段长度可以按已有基础调整。
每个阶段都有一个可检查的成果。

| 阶段 | 内容 | 完成标志 |
|---|---|---|
| 1 | 概览书、初始化、RAII、标准容器 | 能解释资源的创建、转移和销毁 |
| 2 | fmt 用法、类型推导、模板特化 | 完成一个自定义 formatter |
| 3 | spdlog 同步与异步主线 | 能解释队列满策略和线程退出 |
| 4 | cpp-httplib 请求链 | 跑通 /health，定位到 handler 调用 |
| 5 | LevelDB 写入链 | 能区分日志、MemTable、同步与恢复 |
| 6 | Asio；可选 Muduo 对照 | 能解释缓冲区、socket 与回调的生命周期 |

### 5.2 第二轮再看的项目

| 项目 | 后续适合研究的主题 | 后置原因 |
|---|---|---|
| [RocksDB](https://github.com/facebook/rocksdb) | 更完整的存储引擎、压缩和性能调优 | 功能与配置较多，先读 LevelDB 主线 |
| [Envoy](https://github.com/envoyproxy/envoy) | 代理、连接管理、过滤器和服务治理 | 构建与模块关系较复杂 |
| [Seastar](https://github.com/scylladb/seastar) | 每核执行、future、调度与高性能 I/O | 需要先掌握并发和异步生命周期 |

## 6. 来源与验证范围

核验日期：2026-12-03。
源码入口按以下提交固定，避免目录变化。
阅读难度和学习顺序是本页的建议。

| 项目 | 本页核验提交 |
|---|---|
| fmt | 50ba042c25e6ba793bf3f4b1d64b644a2f97c87b |
| spdlog | 71ab85cdcde1de4c4ab824305ec8cbde8f30c483 |
| cpp-httplib | 3091751b5d09122b589743579d9433513e21785f |
| LevelDB | 29465588d3dfdc80fba5e198037582b8fdb5dd60 |
| Asio | 18358e8d8161f7f998f8c495b1c32976f035bc81 |
| Muduo | f1fc77e0c13b80e5086ff457362c8a86d1b609d4 |

书籍版本依据作者或出版社说明。
库用途、限制和阅读入口依据官方文档与源码。
文内四段完整 C++ 示例已编译并运行。

独立示例使用 Apple Clang 21，按 C++23 验证。
旧资源管理示例还按 C++98 验证。
HTTP 示例核对了 /health 的状态码与响应正文。

make_unique 示例还按 C++14、fmt 示例按 C++11 验证。
当前 HTTP 头文件在本机 C++11 下有属性扩展警告。
本机 C++14 和 C++23 模式下，该示例无警告。

本页未完成六个项目的完整构建与测试。
fmt、HTTP 示例使用临时获取的第三方头文件验证。
未向本项目引入第三方依赖或新增构建系统。
