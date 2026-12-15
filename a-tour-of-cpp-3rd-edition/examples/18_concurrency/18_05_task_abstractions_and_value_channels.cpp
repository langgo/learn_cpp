/*
文件：examples/18_concurrency/18_05_task_abstractions_and_value_channels.cpp
示例：用三种方式计算并取回结果
作用：分别让 promise 存入 10、packaged_task 在当前线程算出 20、async 在另一线程算出 30，再通过 future 取值。
知识点：
  - promise 只保存结果，不创建线程。
  - packaged_task 调用函数并保存结果，也不自行创建线程。
  - async 安排任务执行并返回 future；get 等待结果写好。
背景与标准：
  对应《A Tour of C++》第 3 版 §18.5（Communicating Tasks）；原书第 245 页。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11；默认按 C++23 验证。
*/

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

    // 三个结果都用 get 读取；在哪里计算，由 promise、packaged_task 和 async 的使用方式决定。
    const int first = promised.get();
    const int second = wrapped.get();
    const int third = launched.get();

    assert(first == 10 && second == 20 && third == 30);

    std::cout << "promise=" << first << " packaged=" << second << " async=" << third << '\n';
}
