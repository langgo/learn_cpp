#include <algorithm>
#include <iostream>
#include <type_traits>
#include <utility>

int main() {
    int a = 3;
    int b = 7;
    std::pair<const int &, const int &> borrowed = std::minmax(a, b);
    std::pair<int, int> owned = std::minmax({a, b});
    static_assert(std::is_same<decltype(std::minmax(a, b)),
                               std::pair<const int &, const int &>>::value,
                  "two arguments return references");
    static_assert(
        std::is_same<decltype(std::minmax({a, b})), std::pair<int, int>>::value,
        "initializer list returns values");
    // 引用仍绑定这次选中的 a、b，不会在修改后重新比较。
    a = 10;
    std::cout << borrowed.first << ' ' << borrowed.second << '\n';
    std::cout << owned.first << ' ' << owned.second << '\n';
}
