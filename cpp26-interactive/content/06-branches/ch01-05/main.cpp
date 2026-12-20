#include <iostream>

int main() {
    int number{};
    // 读取状态决定分支，输入零也属于成功。
    if (std::cin >> number) {
        // 先限制数值范围，使两倍结果仍可用整数类型表示。
        if (number >= -1000 && number <= 1000)
            std::cout << number * 2 << "\n";
        else
            std::cout << "input out of range\n";
    } else {
        std::cout << "invalid input\n";
    }
}
