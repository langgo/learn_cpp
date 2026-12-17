/*
文件：examples/18_concurrency/18_01_isolated_tasks_and_future_results.cpp
示例：异步计算平方和，再等待结果
作用：复制 1、2、3、4 给异步任务求平方和；主线程求普通和，再取出结果核对 10 与 30。
知识点：
  - lambda 按值捕获 values，任务使用自己的副本。
  - launch::async 让另一个线程执行任务，但两个线程谁先算完没有保证。
  - future::get 等到结果写好后取值；任务失败时会重新抛出异常。
背景与标准：
  对应《A Tour of C++》第 3 版 §18.1（Introduction）；原书第 237 页。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11；默认按 C++23 验证。
*/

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

    // 主线程读取原容器，任务读取副本，两边不修改同一份数据。
    const int sum = std::accumulate(values.begin(), values.end(), 0);
    const int square_sum = squares.get(); // get 等到结果写好再取值；任务的异常会在这里重新抛出。

    // 结果已经取到；不管哪个线程先算完，检查的都是这两个和。
    assert(sum == 10 && square_sum == 30);

    std::cout << "sum=" << sum << " squares=" << square_sum << '\n';
}
