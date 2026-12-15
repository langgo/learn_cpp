#include <iostream>

class Counter {
    int value_{};

  public:
    int value() const {
        return value_;
    }

    bool try_add(int amount) {
        // 先检查剩余空间，再允许修改成员。
        if (amount < 0 || amount > 3 - value_) {
            return false;
        }
        value_ += amount;
        return true;
    }
};

int main() {
    Counter counter;
    std::cout << std::boolalpha;

    bool filled = counter.try_add(3);
    std::cout << filled << ' ' << counter.value() << '\n';
    bool added_again = counter.try_add(1);
    std::cout << added_again << ' ' << counter.value() << '\n';
    bool added_negative = counter.try_add(-1);
    std::cout << added_negative << ' ' << counter.value() << '\n';
}
