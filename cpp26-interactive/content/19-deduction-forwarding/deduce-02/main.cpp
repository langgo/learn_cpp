#include <iostream>
#include <type_traits>

int main() {
    int value{4};
    const int &original = value;
    auto copy = original;
    auto &edit = value;
    const auto &view = value;
    // 引用只借用 value，copy 是独立整数。
    edit = 9;
    copy = 6;
    std::cout << copy << " " << value << " " << view << "\n";
    static_assert(std::is_same<decltype(copy), int>::value,
                  "copy is an independent int");
    static_assert(std::is_same<decltype(edit), int &>::value, "edit borrows int");
    static_assert(std::is_same<decltype(view), const int &>::value,
                  "view borrows const int");
}
