#include <iostream>

int main() {
    const char data[]{"A\0B"};
    // 数组同时保存内嵌零、后续字符和末尾的终止零。
    std::cout << sizeof(data) << "\n";
    std::cout << std::boolalpha << (data[1] == '\0') << " " << (data[2] == 'B') << " "
              << (data[3] == '\0') << "\n";
    // 反斜杠和双引号本身也需要转义。
    std::cout << "quote: \" slash: \\" << "\n";
}
