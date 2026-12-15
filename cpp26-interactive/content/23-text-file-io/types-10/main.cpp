#include <iostream>
#include <string_view>

int main() {
    const char8_t text[]{u8"\u4E2D"};
    std::u8string_view view{text};
    // “中”在 UTF-8 中占三个代码单元，数组还含终止零。
    std::cout << view.size() << " " << sizeof(text) / sizeof(text[0]) << "\n";
    std::cout << std::boolalpha << (text[3] == char8_t{}) << "\n";
    // 验证第一个 UTF-8 代码单元，不把它当作整个汉字。
    std::cout << (text[0] == char8_t{0xE4}) << "\n";
}
