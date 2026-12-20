#include <iostream>
#include <string>
#include <string_view>

int main() {
    std::string text{"hello"};
    // 视图借用字符，字符串必须保持存活且字符地址有效。
    std::string_view view{text};
    // 起点从零计数；子视图仍借用原字符，不新建字符串。
    std::cout << view.substr(1, 3) << "\n";
}
