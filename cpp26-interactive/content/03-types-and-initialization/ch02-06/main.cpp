#include <iostream>

int main() {
    double value{3.75};
    std::cout << "before: " << value << "\n";
    // 截去小数部分，但转换不会修改原来的 value。
    int whole = static_cast<int>(value);
    std::cout << "after: " << value << " " << whole << "\n";
}
