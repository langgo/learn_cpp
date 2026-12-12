// 对应《A Tour of C++》第 3 版 §15.3.1（array）；书页 202。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20。。
#include <cassert>
import std;
void fill_raw(int* data, std::size_t size)
{
    for (std::size_t i = 0; i < size; ++i) data[i] = static_cast<int>(i + 1);
}
struct Shape { virtual ~Shape() = default; };
struct Circle : Shape { int radius = 1; };
int main()
{
    std::array<int, 3> values{};
    fill_raw(values.data(), values.size()); // C 接口需要显式 data()。
    auto copy = values;
    copy[1] = 5;
    values = copy; // 整个 array 可复制、赋值。
    const auto found = std::ranges::find(values, 5);
    std::array<int, 0> empty{}; // 标准允许零长度 array。
    std::array deduced{7, 8, 9}; // C++17 起可推导元素类型及长度。
    static_assert(!std::is_convertible_v<std::array<Circle, 3>, Shape*>);
    assert(found != values.end() && empty.empty() && deduced.size() == 3);
    std::cout << "copied=" << values[1] << " empty=" << empty.size()
              << " deduced=" << deduced[0] << '\n';
}
