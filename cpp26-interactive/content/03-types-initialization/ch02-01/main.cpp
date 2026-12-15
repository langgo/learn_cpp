#include <iostream>

int main() {
    int count{3};
    // 本例的小数可精确表示，一般十进制小数可能发生舍入。
    double price{2.5};
    bool available{true};
    // 真假格式设置作用于输出流，不会改写原变量。
    std::cout << count << " " << price << " " << std::boolalpha << available << "\n";
}
