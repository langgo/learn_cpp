#include <iostream>
#include <format>
#include <string>

int main() {
    // 格式化返回拥有字符的字符串；固定精度只改变显示，不改变数值。
    std::string text = std::format("name={}, value={:.2f}", "Ada", 3.5);
    // 先生成文本，再在这里写入输出流。
    std::cout << text << "\n";
}
