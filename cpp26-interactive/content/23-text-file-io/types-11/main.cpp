#include <iostream>

int main() {
    const char16_t utf16[]{u"\U0001F600"};
    const char32_t utf32[]{U"\U0001F600"};
    // 同一码点在 UTF-16 中用代理对，在 UTF-32 中用一个代码单元。
    std::cout << (sizeof(utf16) / sizeof(utf16[0]) - 1) << " "
              << (sizeof(utf32) / sizeof(utf32[0]) - 1) << "\n";
    std::cout << std::boolalpha
              << (utf16[0] == char16_t{0xD83D} && utf16[1] == char16_t{0xDE00}) << " "
              << (utf32[0] == char32_t{0x1F600}) << "\n";
}
