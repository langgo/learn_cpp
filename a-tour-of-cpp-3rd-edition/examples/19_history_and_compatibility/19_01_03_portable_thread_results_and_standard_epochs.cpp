/*
文件：examples/19_history_and_compatibility/19_01_03_portable_thread_results_and_standard_epochs.cpp
示例：用标准组件取结果并等待线程结束
作用：jthread 把 42 写入 promise；主线程调用 future::get 等待并输出，展示 C++11 和 C++20 组件一起使用。
知识点：
  - C++11 提供 promise、future 和线程间的结果同步。
  - C++20 的 jthread 在析构时先请求停止，再等待线程结束。
  - get 等的是结果写好，join 等的是线程结束，两者不是同一件事。
背景与标准：
  对应《A Tour of C++》第 3 版 §19.1.3（The ISO C++ Standards）；原书第 260 页。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20；默认按 C++23 验证。
*/

#include <cassert>

import std;

int main()
{
    // C++11 的 promise/future 传回结果，C++20 的 jthread 在析构时自动等线程结束。
    std::promise<int> promise;
    auto result = promise.get_future();
    std::jthread worker{[&promise] { promise.set_value(42); }};

    // get 返回后能读到 promise 写入的结果；worker 析构时还要 join 等线程结束。
    const int value = result.get();

    assert(value == 42);

    std::cout << "portable_result=" << value << '\n';
}
