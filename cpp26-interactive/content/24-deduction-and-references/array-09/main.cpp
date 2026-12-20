#include <iostream>
#include <type_traits>

int main() {
    int &&value = 4;
    // 具名右值引用作为表达式仍是左值。
    int &alias = value;
    alias = 9;
    std::cout << value << " " << std::boolalpha
              << std::is_lvalue_reference_v<decltype((value))> << "\n";
}
