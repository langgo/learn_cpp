/*
文件：examples/19_history_and_compatibility/19_02_08_cpp20_ranges_span_latch_and_format.cpp
示例：等待元素修改完成，再筛选求和并格式化
作用：工作线程通过 span 把 1、2、3、4 乘二；latch 等到这些修改完成后，筛选大于 4 的值，求和得 14 并输出。
知识点：
  - span 使用 vector 的已有存储，不负责释放；使用期间不能销毁容器，也不能执行使元素地址失效的操作。
  - count_down 把计数减到零后，wait 返回的线程能看到此前写入。
  - filter 在遍历时才检查条件，直接读取已加倍的元素，不新建结果容器。
  - latch 等待指定的完成点；jthread 析构仍要 join 等线程结束。
背景与标准：
  对应《A Tour of C++》第 3 版 §19.2.8（C++20 Standard-Library Components）；原书第 266 页。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20；默认按 C++23 验证。
*/

#include <cassert>

import std;

int main()
{
    std::vector<int> values{1, 2, 3, 4};
    std::span<int> view{values}; // span 只使用 values 的已有元素，不负责释放容器。
    std::latch finished{1};
    std::jthread worker{[&] {
        for (int& value : view) value *= 2;
        finished.count_down(); // 计数减到零后，wait 返回的线程能看到前面的元素修改。
    }};

    // wait 返回后能读取已经改好的元素；它只等计数归零，worker 析构仍要 join 等线程结束。
    finished.wait();
    int total = 0;

    // 工作线程已经改完元素；filter 直接读这些元素，不另外创建筛选结果容器。
    for (int value : view | std::views::filter([](int value) { return value > 4; })) total += value;

    assert(total == 14);

    std::cout << std::format("filtered_sum={} size={}\n", total, view.size());
}
