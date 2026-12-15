#include <iostream>
#include <meta>

struct Point {
    int x;
    int y;
};

int main() {
    Point point{2, 3};
    Point other{4, 5};
    constexpr auto member = ^^Point::x;
    // 拼接直接访问存活对象的指定成员，不另造一个字段副本。
    point.[:member:] = 7;
    std::cout << point.x << " " << point.y << "\n";
    std::cout << other.[:member:] << "\n";
}
