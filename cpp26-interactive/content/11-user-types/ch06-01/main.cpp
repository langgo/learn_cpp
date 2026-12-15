#include <iostream>

struct Point {
    int x;
    int y;
};

int main() {
    // 聚合初值按成员声明顺序对应，两个字段都得到确定值。
    Point point{2, 3};
    std::cout << point.x << " " << point.y << "\n";
    // 本例只写横坐标，纵坐标与其他对象的成员不受影响。
    point.x += 5;
    std::cout << point.x << " " << point.y << "\n";
}
