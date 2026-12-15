#include <iostream>
#include <vector>
#include <ranges>
#include <algorithm>
#include <type_traits>

int main() {
    std::vector<int> values{1, 2};
    auto saved = values.end();
    {
        auto borrowed = std::views::all(values);
        static_assert(std::ranges::borrowed_range<decltype(borrowed)>);
        saved = borrowed.begin();
    } // borrowed 已销毁，迭代器仍借用存活的 values。
    auto owned =
        std::views::all(std::vector<int>{7, 8}); // owning_view 接管临时 vector。
    static_assert(!std::ranges::borrowed_range<decltype(owned)>);
    values[0] = 5;
    std::cout << *saved << " " << *owned.begin() << "\n";
    auto result = std::ranges::find(std::vector<int>{3, 4}, 4);
    static_assert(std::is_same_v<decltype(result), std::ranges::dangling>);
    std::cout << "temporary find returns dangling\n";
}
