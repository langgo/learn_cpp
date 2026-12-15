#include <algorithm>
#include <iostream>
#include <vector>
#include <version>

int main() {
#if defined(__cpp_lib_ranges_contains) && __cpp_lib_ranges_contains >= 202207L
    const int target = 4;
    // 临时 vector 存活到调用所在的完整表达式结束。
    const bool found = std::ranges::contains(std::vector<int>{3, 4, 5}, target);
    std::cout << "temporary " << std::boolalpha << found << '\n';
    const bool empty_found = std::ranges::contains(std::vector<int>{}, target);
    std::cout << "empty " << empty_found << '\n';
#else
    std::cout << "ranges::contains unsupported\n";
#endif
}
