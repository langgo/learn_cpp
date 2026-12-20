#include <iostream>

int main() {
    // 常量计算允许在编译时折叠，输出语句仍在运行时产生结果。
    int answer = 6 * 7;
    std::cout << answer << "\n";
}
