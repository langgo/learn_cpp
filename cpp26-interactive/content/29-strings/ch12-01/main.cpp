#include <iostream>
#include <string>

int main() {
    std::string text{"hello"};
    // 追加可能重新分配存储，此前借用的指针或视图可能失效。
    text += ", C++";
    // 长度统计字符存储单元，不自动按 Unicode 字符或字素计数。
    std::cout << text << " " << text.size() << "\n";
}
