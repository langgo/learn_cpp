#include <iostream>

class Amount {
    int value_;

  public:
    // 本例刻意允许整数表示相同单位的 Amount。
    Amount(int value) : value_(value) {
    }
    Amount &operator+=(const Amount &other) {
        value_ += other.value_;
        return *this;
    }
    friend Amount operator+(Amount left, const Amount &right) {
        left += right;
        return left;
    }
#ifdef COURSE_TRACE_AMOUNT_OPERATORS
    Amount &operator++() {
        return *this += Amount{1};
    }
    Amount operator++(int) {
        Amount old = *this;
        ++*this;
        return old;
    }
    friend std::ostream &operator<<(std::ostream &out, const Amount &amount) {
        return out << amount.value_;
    }
#endif
    int value() const {
        return value_;
    }
};

int main() {
    Amount amount{5};
    auto right = amount + 2;
    auto left = 2 + amount;
    std::cout << right.value() << " " << left.value() << " " << amount.value() << "\n";
#ifdef COURSE_TRACE_AMOUNT_OPERATORS
    Amount old = amount++;
    Amount &current = ++amount;
    std::cout << "increment: " << old << " " << current << " " << amount << "\n";
#endif
}
