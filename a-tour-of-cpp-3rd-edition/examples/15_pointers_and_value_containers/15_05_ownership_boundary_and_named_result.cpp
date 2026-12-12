// 对应《A Tour of C++》第 3 版 §15.5（Advice）；书页 212。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20。。
#include <cassert>
import std;
struct Summary { int total; std::size_t count; };
Summary summarize(std::span<const int> values)
{
    int total = 0;
    for (int value : values) total += value;
    return {total, values.size()}; // 有业务含义的结果使用命名成员。
}
void increase(int& value) { ++value; } // 只借用对象，不传递所有权。
int main()
{
    std::vector<int> values{2, 3, 5};
    const auto result = summarize(values);
    auto owner = std::make_unique<int>(result.total);
    increase(*owner);
    assert(result.count == 3 && *owner == 11);
    std::cout << "total=" << result.total << " count=" << result.count
              << " borrowed update=" << *owner << '\n';
}
