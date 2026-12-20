#include <iostream>
#include <stdexcept>

class Temperature {
    int value_;

  public:
    explicit Temperature(int value) : value_(value) {
        // 低于下限时，构造过程以异常结束。
        if (value < -273) {
            throw std::invalid_argument("below minimum");
        }
    }

    int value() const {
        return value_;
    }
};

int main() {
    try {
        Temperature first{-273};
        std::cout << "first: " << first.value() << '\n';

        Temperature second{-300};
        std::cout << "second: " << second.value() << '\n';
    } catch (const std::invalid_argument &) {
        std::cout << "rejected\n";
    }
}
