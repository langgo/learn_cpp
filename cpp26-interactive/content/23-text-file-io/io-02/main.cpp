#include <iostream>
#include <string>
#include <cstring>

int main() {
    const char terminated[] = "AB"; // 包含末尾零字符，数组共三个 char。
    const char embedded[] = {'A', '\0', 'B', '\0'};
    std::string text(embedded, 3); // 显式长度保留中间零字符。
    std::cout << sizeof terminated << " " << std::strlen(terminated) << "\n";
    std::cout << std::strlen(embedded) << " " << text.size() << " " << text.at(2)
              << "\n";
    std::string truncated(embedded); // 零终止构造只复制首个零之前的内容。
    std::cout << truncated.size() << "\n";
}
