#include <iostream>
#include <string>

// 参数只借用现有字符串；这里不复制内容，也不接管所有权。
void greet(const std::string &text) {
    std::cout << "Hello, " << text << "\n";
}

int main() {
    std::string name{"Ada"};
    // 被借用对象覆盖整个调用期间，函数不会保存这条引用。
    greet(name);
    std::cout << name << "\n";
}
