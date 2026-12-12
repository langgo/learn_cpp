// 对应《A Tour of C++》第三版 §7.4，书第 99 页起。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20；主题：模板机制。
#include <cassert>
import std;

template<typename T>
using Values = std::vector<T>;

template<typename T>
constexpr bool kHasSize = requires(const T& value) {
    { value.size() } -> std::convertible_to<std::size_t>;
};

template<typename T>
std::size_t extent(const T& value)
{
    // 只有提供 size() 的类型才会实例化这个调用。
    if constexpr (kHasSize<T>) return static_cast<std::size_t>(value.size());
    else return 1;
}

int main()
{
    Values<int> values{2, 4, 6};
    static_assert(kHasSize<Values<int>> && !kHasSize<int>);
    const auto vector_extent = extent(values);
    const auto scalar_extent = extent(9);
    assert(vector_extent == 3 && scalar_extent == 1);
    std::cout << vector_extent << ' ' << scalar_extent << '\n';
}
