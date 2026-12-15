#include <iostream>

consteval int square(int value) {
    return value * value;
}

int main() {
    // 这次即时函数调用必须在编译期完成，不能传入普通运行期输入。
    constexpr int answer = square(7);
    // 程序运行时只输出已确定的结果，输出操作本身并未常量求值。
    std::cout << answer << "\n";
}
