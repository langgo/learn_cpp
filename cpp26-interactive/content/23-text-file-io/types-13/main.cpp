#include <iostream>

int main() {
    wchar_t letter{L'A'};
    const wchar_t text[]{L"A"};
    // sizeof 仍以 C++ 字节计数，具体大小由实现决定。
    std::cout << "wchar_t bytes: " << sizeof(wchar_t) << "\n";
    // 用数组元素数验证终止零，避免假定 wchar_t 占两字节。
    std::cout << std::boolalpha << (sizeof(L'A') == sizeof(wchar_t)) << " "
              << (sizeof(text) / sizeof(text[0]) == 2) << " "
              << (text[0] == letter && text[1] == wchar_t{}) << "\n";
}
