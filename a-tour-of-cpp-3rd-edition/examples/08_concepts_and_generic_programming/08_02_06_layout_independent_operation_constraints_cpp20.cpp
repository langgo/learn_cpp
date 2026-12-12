// 对应《A Tour of C++》第三版 §8.2.6，书第 111 页起。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20；主题：概念与类型。
#include <cassert>
import std;

template<typename T>
concept Sized = requires(const T& object) {
    { object.size() } -> std::convertible_to<std::size_t>;
};

// 两个对象布局不同；约束只要求这里实际使用的接口。
std::size_t extent(const Sized auto& object)
{
    return static_cast<std::size_t>(object.size());
}

int main()
{
    std::vector<int> dynamic{1, 2};
    std::array<int, 3> fixed{1, 2, 3};
    const auto dynamic_size = extent(dynamic);
    const auto fixed_size = extent(fixed);
    assert(dynamic_size == 2 && fixed_size == 3);
    std::cout << dynamic_size << ' ' << fixed_size << '\n';
}
