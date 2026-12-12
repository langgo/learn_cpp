// 对应《A Tour of C++》第 3 版 §15.3.4（tuple）；书页 207。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++17。。
#include <cassert>
import std;
template<std::size_t Index = 0, typename... Types>
void print_tuple(const std::tuple<Types...>& values)
{
    if constexpr (Index < sizeof...(Types)) {
        if constexpr (Index != 0) std::cout << ' ';
        std::cout << std::get<Index>(values); // 索引在编译期确定。
        print_tuple<Index + 1>(values);
    }
}
int main()
{
    std::tuple<> empty{};
    auto catch_today = std::make_tuple(std::string{"Herring"}, 10, 1.23);
    std::get<std::string>(catch_today) = "Tuna"; // 类型访问要求该类型只出现一次。
    auto [fish, count, price] = catch_today;
    fish = "Sea Bass"; // 值绑定修改副本，不修改 tuple。
    auto& [original_fish, original_count, original_price] = catch_today;
    original_count = 7;
    assert(std::get<0>(catch_today) == "Tuna" && count == 10);
    print_tuple(empty);
    print_tuple(catch_today);
    std::cout << '\n';
    std::tuple<int, int> converted{std::pair{1, 2}};
    assert(std::get<1>(converted) == 2);
    std::cout << "copy=" << fish << " price=" << price << " original=" << original_fish
              << " price=" << original_price << '\n';
}
