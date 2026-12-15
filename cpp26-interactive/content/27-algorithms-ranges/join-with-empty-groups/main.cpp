#include <array>
#include <iostream>
#include <ranges>
#include <string_view>

int main() {
#if defined(__cpp_lib_ranges_join_with) && __cpp_lib_ranges_join_with >= 202202L
    using namespace std::string_view_literals;
    const std::array groups{"edge"sv, ""sv, "bulk"sv};
    // 分隔符对应组间边界，空组也是一个组。
    for (char letter : groups | std::views::join_with('|')) {
        std::cout << letter;
    }
    std::cout << '\n';
#else
    std::cout << "join_with unavailable: standard branch not executed\n";
#endif
}
