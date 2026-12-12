// 对应《A Tour of C++》第三版 §8.1，书第 103 页起。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++17；主题：引言。
#include <cassert>
import std;

template<typename T, std::size_t N, template<typename...> class Container>
Container<T> repeat(const T& value)
{
    // 值参数 N 参与具体实例的构造，不需要保存运行期类型标签。
    return Container<T>(N, value);
}

template<std::size_t N>
constexpr std::size_t triangle() { return N * (N + 1) / 2; }

int main()
{
    constexpr auto total = triangle<4>();
    static_assert(total == 10);
    auto values = repeat<int, 3, std::vector>(7);
    assert(values.size() == 3 && values.front() == 7);
    std::array<int, total> fixed{};
    std::cout << "compile-time=" << fixed.size() << " repeated=" << values.size() << '\n';
}
