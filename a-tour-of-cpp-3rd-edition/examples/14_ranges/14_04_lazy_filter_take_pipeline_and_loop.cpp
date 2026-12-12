// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20。
// 对应《A Tour of C++》第三版 §14.4，原书第 188—190 页。
#include <cassert>
import std;

int main()
{
    const std::vector<int> input{1, 2, 3, 4, 5, 6, 7, 8, 0};
    auto odd = [](int value) { return value % 2 != 0; };
    auto pipeline = input | std::views::filter(odd) | std::views::take(3);
    std::vector<int> selected;
    for (int value : pipeline) selected.push_back(value);
    std::vector<int> conventional;
    for (int value : input) {
        if (!odd(value)) continue;
        conventional.push_back(value);
        if (conventional.size() == 3) break;
    }
    assert(selected == conventional && selected == std::vector<int>({1, 3, 5}));
    for (std::size_t index = 0; index < selected.size(); ++index)
        std::cout << (index == 0 ? "" : " ") << selected[index];
    std::cout << "\npipeline agrees with loop\n";
}
