#include <iostream>
#include <string>

int main() {
    std::string text{"old"};
    const char *pointer = text.c_str();
    std::cout << pointer << "\n";
    text += "extended";
    // 修改后不再使用旧地址，重新取得当前字符存储。
    pointer = text.c_str();
    std::cout << pointer << "\n";
}
