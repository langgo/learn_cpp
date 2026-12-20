#include <iostream>

class Point {
    int x_;
    int y_;

  public:
    constexpr Point(int x, int y) : x_(x), y_(y) {
    }
    constexpr int sum() const {
        return x_ + y_;
    }
};

int main() {
    // 这个对象的构造和随后的成员调用都满足常量表达式要求。
    constexpr Point fixed{2, 3};
    static_assert(fixed.sum() == 5, "coordinate sum");
    Point ordinary{4, 5};
    std::cout << fixed.sum() << ' ' << ordinary.sum() << '\n';
}
