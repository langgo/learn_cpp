#include <iostream>
#include <compare>

struct Point {
    int x;
    int y;
    // 按成员声明顺序比较；默认的三路比较还会隐式声明相等比较。
    auto operator<=>(const Point &) const = default;
};

int main() {
    Point left{1, 9};
    Point right{2, 0};
    // 横坐标已分出大小，纵坐标不会改变这次排序结果。
    std::cout << std::boolalpha << (left < right) << " " << (left == right) << "\n";
}
