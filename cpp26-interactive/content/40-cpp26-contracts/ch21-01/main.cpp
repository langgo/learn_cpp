#include <iostream>
#include <limits>

// 调用方须保证参数非负，且两倍结果在 int 范围内。
int twice(int value) pre(value >= 0 && value <= std::numeric_limits<int>::max() / 2) {
    return value * 2;
}

int main() {
    std::cout << twice(3) << "\n";
}
