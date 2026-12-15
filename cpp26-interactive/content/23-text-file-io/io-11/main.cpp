#include <iostream>
#include <regex>
#include <string>

int main() {
    std::regex digits{R"(\d+)"}; // 原始字符串避免 C++ 转义层重复反斜杠。
    std::string text{"id=42;"};
    std::smatch result;
    std::cout << std::boolalpha << std::regex_match(text, digits) << " "
              << std::regex_search(text, result, digits) << "\n";
    std::cout << result.str() << "\n";
    std::cout << std::regex_replace(text, digits, "#") << "\n";
    std::regex pair{R"((\w+)=(\d+))"};
    std::cout << std::regex_replace(text, pair, "$2:$1") << "\n";
}
