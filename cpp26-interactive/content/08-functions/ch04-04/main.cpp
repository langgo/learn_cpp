#include <iostream>
#include <string>

std::string make_name() {
    // 返回字符串值，调用方可以把它保存在自己的变量里。
    return std::string{"Ada"};
}

int main() {
    // 调用方持有返回的字符串值，函数结束后仍可使用。
    std::string name = make_name();
    std::cout << name << "\n";
    // 函数已结束，调用方仍可修改自己保存的结果。
    name += "!";
    std::cout << name << "\n";
}
