#include <iostream>

struct Point {
    int x;
    int y;
};

int main() {
    Point point{2, 3};
    // 先形成隐藏的对象副本，拆出的名字访问副本成员。
    auto [x, y] = point;
    // 写入副本的横坐标，因此原对象保持原值。
    x = 9;
    std::cout << point.x << " " << x << " " << y << "\n";
}
