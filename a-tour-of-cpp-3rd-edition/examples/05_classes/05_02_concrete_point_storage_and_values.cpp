// 对应《A Tour of C++》第三版 §5.2；书内第 54 页。
// 教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11。。
#include <cassert>
import std;

class Point {
public:
    Point(int x, int y) : x_{x}, y_{y} {}
    int x() const noexcept { return x_; }
    void move_x(int distance) noexcept { x_ += distance; }
private:
    // 每个对象拥有自己的表示；private 限制访问，但不隐藏布局依赖。
    int x_;
    int y_;
public:
    int y() const noexcept { return y_; }
};

struct Marker { Point position; };
static const Point kOrigin{0, 0};

int main() {
    Point local{2, 3};
    Marker marker{local}; // 成员对象按值拥有独立状态。
    local.move_x(5);
    assert(marker.position.x() == 2 && local.x() == 7);
    std::cout << "origin=" << kOrigin.x() << ',' << kOrigin.y() << '\n';
    std::cout << "local=" << local.x() << ", member=" << marker.position.x() << '\n';
}
