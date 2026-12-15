#include <iostream>
#include <memory>

int main() {
    // 数组版本进行值初始化，整数元素从零开始。
    auto values = std::make_unique<int[]>(3);
    values[1] = 7;
    std::cout << values[0] << " " << values[1] << "\n";
}
