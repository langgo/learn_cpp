#include <iostream>
#include <string>

int main() {
    // 直接局部绑定适用寿命延长，返回引用不会自动传递它。
    const std::string &text = std::string{"hello"};
    std::cout << text.size() << "\n";
}
