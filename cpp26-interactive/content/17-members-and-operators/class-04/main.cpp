#include <iostream>

class Gauge {
    int value_{0};
    mutable int reads_{0};

  public:
    Gauge &set(int value) {
        this->value_ = value;
        return *this;
    }
    // 读取计数是辅助状态，const 接口不改变观测值。
    int get() const {
        ++reads_;
        return value_;
    }
    int reads() const {
        return reads_;
    }
};

int main() {
    Gauge gauge;
    Gauge &same = gauge.set(7).set(9);
    const Gauge &view = gauge;
    int first_read = view.get();
    int second_read = view.get();
    std::cout << first_read << " " << second_read << " " << view.reads() << "\n";
    std::cout << std::boolalpha << (&same == &gauge) << "\n";
}
