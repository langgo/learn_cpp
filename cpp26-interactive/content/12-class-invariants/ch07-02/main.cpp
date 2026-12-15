#include <iostream>

class Temperature {
    int value_;

  public:
    // 先初始化成员，再按本例约定将温度限制在教学下限以上。
    explicit Temperature(int value) : value_(value) {
        if (value_ < -273) {
            value_ = -273;
        }
    }
    int value() const {
        return value_;
    }
};

int main() {
    Temperature value{-300};
    std::cout << value.value() << "\n";
}
