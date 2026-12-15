#include <iostream>
#include <string>

int main() {
    std::string line;
    // 按整行读取，保留行内空格；换行被消耗但不保存。
    if (std::getline(std::cin, line)) {
        // 只有流状态表示读取成功时才使用本次文本。
        std::cout << "[" << line << "]\n";
    }
}
