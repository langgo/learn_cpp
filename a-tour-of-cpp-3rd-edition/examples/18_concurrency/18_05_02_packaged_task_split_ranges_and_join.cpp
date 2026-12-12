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
