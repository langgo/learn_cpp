#include <iostream>

struct Meter {
    inline static int total{0};
    int value;
    explicit Meter(int reading) : value(reading) {
        total += value;
    }
    // 静态函数没有 this，只能直接使用静态成员。
    static int sum() {
        return total;
    }
};

int main() {
    Meter first{2};
    Meter second{5};
    std::cout << first.value << " " << second.value << " " << Meter::sum() << "\n";
    first.value = 9;
    std::cout << first.value << " " << second.value << " " << Meter::sum() << "\n";
}
