#include <iostream>
#include <sstream>
#include <string>

int main() {
    // 解析来源是已有字符串，不会读取标准输入。
    std::istringstream input{"42 Ada"};
    int age{};
    std::string name;
    // 检查整条提取链的最终状态，两项都成功才使用结果。
    if (input >> age >> name)
        std::cout << age << " " << name << "\n";
}
