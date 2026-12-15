#include <iostream>
#include <string>
#include <utility>

int main() {
    std::string first{"hello"};
    // 移动构造取得原文本；短文本是否需要转移堆存储取决于实现。
    std::string second = std::move(first);
    // 先赋新值再使用，不依赖移动后原字符串是否为空。
    first = "reused";
    std::cout << second << " " << first << "\n";
}
