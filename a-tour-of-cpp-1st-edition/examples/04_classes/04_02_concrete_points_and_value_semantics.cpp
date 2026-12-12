// 对应《A Tour of C++》§4.2，具体类型；原书第 34 页。
// 来源说明：补充示例：原书具体类型节没有坐标程序，本代码展示直接存储与复制。
// 具体类型的表示出现在类定义中，可直接创建、组合和按值复制。
// 最低所需标准：C++11。
#include <cassert>
#include <iostream>

// 两个整数就是对象自身的表示；private 限制直接访问，不隐藏编译器需要知道的布局。
class Point {
public:
    // 成员初始化列表立即建立完整坐标；实际初始化顺序依成员声明顺序。
    Point(int x, int y) : x_{x}, y_{y} {}
    int x() const noexcept { return x_; }
    int y() const noexcept { return y_; }
    // 操作只改变当前对象；本例偏移及结果在 int 可表示范围内，不演示有符号整数溢出。
    void shift(int dx, int dy) noexcept { x_ += dx; y_ += dy; }
private:
    int x_;
    int y_;
};

// 具体 Point 可以直接作为另一个对象的成员，无需以指针间接保存。
struct Line {
    Point start;
    Point end;
};

int main() {
    // origin 有静态存储期，local 和 copied 则有自动存储期；具体类型支持这些用法。
    static const Point origin{0, 0};
    Point local{1, 2};
    // 默认逐成员复制两个坐标，得到独立的值对象，不是原对象的别名。
    Point copied = local;
    copied.shift(3, 0);
    const Line line{origin, copied};
    // 验证修改副本没有改变 local，Line 成员也保存独立的坐标值。
    assert(local.x() == 1 && line.end.x() == 4);
    std::cout << "local=" << local.x() << ',' << local.y() << '\n';
    std::cout << "line=" << line.start.x() << ',' << line.start.y()
              << " -> " << line.end.x() << ',' << line.end.y() << '\n';
}
