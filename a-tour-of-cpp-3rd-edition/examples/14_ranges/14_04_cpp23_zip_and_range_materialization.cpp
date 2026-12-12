// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++23。
// 对应《A Tour of C++》第三版 §14.4，原书第 188—190 页。
#include <cassert>
import std;

int main()
{
    std::vector<std::string> names{"alpha", "beta", "gamma"};
    std::vector<int> numbers{10, 20};
    auto paired = std::views::zip(names, numbers);
    assert(paired.size() == 2);
    for (auto [name, number] : paired)
        std::cout << name << ": " << number << '\n';
    auto selected = numbers | std::views::transform([](int value) { return value + 1; })
                            | std::ranges::to<std::vector>();
    // 结果已拥有元素；随后修改源数组不影响已物化的结果。
    numbers[0] = 99;
    assert(selected == std::vector<int>({11, 21}));
    std::cout << "owned:";
    for (int value : selected) std::cout << ' ' << value;
    std::cout << '\n';
    auto owned = std::views::all(std::vector<int>{1, 2, 3});
    static_assert(std::ranges::view<decltype(owned)>);
    std::cout << "owning view size=" << owned.size() << '\n';
}
