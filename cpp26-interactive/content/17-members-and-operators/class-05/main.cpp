#include <iostream>

namespace geometry {
class Point {
    int x_;

  public:
    explicit Point(int x) : x_(x) {
    }
    // 这是非成员友元，ADL 从 Point 实参关联到它。
    friend int distance(const Point &left, const Point &right) {
        return left.x_ > right.x_ ? left.x_ - right.x_ : right.x_ - left.x_;
    }
};
}

int main() {
    geometry::Point first{2};
    geometry::Point second{9};
    std::cout << distance(first, second) << "\n";
}
