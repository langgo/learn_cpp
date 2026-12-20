#include <iostream>
#include <string>
#include <string_view>

int main() {
    std::string text{"hello"};
    std::string_view view{text.data(), 3};
    std::cout << view << "\n";
    // 这里底层string确实零终止，但C字符串接口会忽略视图长度。
    std::cout << view.data() << "\n";
}
