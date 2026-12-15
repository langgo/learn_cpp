#include <cmath>
#include <iostream>

double turn(double delta) {
    // 除数表示一整圈，转角输入为有限值。
    return std::fmod(delta, 360.0);
}

int main() {
    std::cout << turn(355.0 - 5.0) << '\n';
    std::cout << turn(5.0 - 355.0) << '\n';
}
