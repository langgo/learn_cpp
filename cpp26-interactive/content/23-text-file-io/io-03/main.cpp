#include <iostream>
#include <cctype>
#include <locale>

int main() {
    char letter = 'A';
    char blank = ' ';
    // 先转为 unsigned char，避免负 char 作为非法分类参数。
    bool upper = std::isupper(static_cast<unsigned char>(letter)) != 0;
    bool space = std::isspace(static_cast<unsigned char>(blank)) != 0;
    std::cout << std::boolalpha << upper << " " << space << "\n";
    std::locale classic = std::locale::classic();
    std::cout << std::isalpha(letter, classic) << " " << std::isdigit(letter, classic)
              << "\n";
}
