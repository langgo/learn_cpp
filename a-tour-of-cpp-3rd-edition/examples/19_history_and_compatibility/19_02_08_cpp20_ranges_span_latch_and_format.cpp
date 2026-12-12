// 对应《A Tour of C++》第 3 版 §19.2.8（C++20 Standard-Library Components）；原书第 266 页。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20；默认按 C++23 验证。

#include <cassert>
import std;

int main()
{
    std::vector<int> values{1, 2, 3, 4};
    std::span<int> view{values}; // 借用连续存储，不拥有容器。
    std::latch finished{1};
    std::jthread worker{[&] {
        for (int& value : view) value *= 2;
        finished.count_down(); // 发布写入；wait 返回后可读结果。
    }};
    finished.wait();
    int total = 0;
    for (int value : view | std::views::filter([](int value) { return value > 4; })) total += value;
    assert(total == 14);
    std::cout << std::format("filtered_sum={} size={}\n", total, view.size());
}
