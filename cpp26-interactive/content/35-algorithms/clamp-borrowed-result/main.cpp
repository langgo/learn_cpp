#include <algorithm>
#include <iostream>

int main() {
    int reading = -5;
    const int lower = 0;
    const int upper = 100;
    // 按值保存结果，避免绑定到临时界限对象。
    int shown = std::clamp(reading, 0, 100);
    const int &chosen = std::clamp(reading, lower, upper);
    std::cout << std::boolalpha << shown << ' ' << (&chosen == &reading) << '\n';
}
