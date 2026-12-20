#include <iostream>

struct Token {
    Token() = default;
    // 禁止从现有对象复制构造；被选中时直接产生编译错误。
    Token(const Token &) = delete;
    // 复制赋值也被禁止；这些声明同时阻止隐式移动操作的生成。
    Token &operator=(const Token &) = delete;
};

int main() {
    [[maybe_unused]] Token token;
    std::cout << "token alive\n";
}
