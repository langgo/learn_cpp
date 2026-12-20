#include <iostream>
#include <type_traits>

int main() {
    int value{4};
    const int &original = value;
    auto copy = original;
    auto &edit = value;
    auto &readonly = original;
    const auto &view = value;
    // readonly 没显式写 const，仍沿用 original 的只读访问；copy 是独立整数。
    edit = 9;
    copy = 6;
    std::cout << copy << " " << value << " " << readonly << " " << view << "\n";
    static_assert(std::is_same<decltype(copy), int>::value,
                  "copy is an independent int");
    static_assert(std::is_same<decltype(edit), int &>::value, "edit borrows int");
    static_assert(std::is_same<decltype(readonly), const int &>::value,
                  "auto& preserves the referred const int");
    static_assert(std::is_same<decltype(view), const int &>::value,
                  "view borrows const int");
}
