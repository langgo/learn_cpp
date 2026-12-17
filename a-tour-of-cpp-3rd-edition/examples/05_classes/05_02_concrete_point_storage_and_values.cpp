/*
文件：examples/05_classes/05_02_concrete_point_storage_and_values.cpp
示例：具体类布局、按值成员与不同存储期
作用：创建原点、局部点和含点成员的 Marker，移动局部点后，Marker 中复制的坐标不变。
知识点：
  - Point 自己保存两个坐标；private 限制直接访问，编译器仍知道成员类型和对象大小。
  - Marker 复制 Point 的值，不保存对原 Point 的引用。
  - 静态原点和局部点存活时间不同；整数位移结果不能超出 int 的范围。
背景与标准：
  对应《A Tour of C++》第三版 §5.2；书内第 54 页。
  教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11。
*/

#include <cassert>

import std;

// 每个 Point 自己存两个坐标；private 不让调用者直接访问，但编译器仍知道成员类型。
class Point {
public:
    Point(int x, int y) : x_{x}, y_{y} {}

    int x() const noexcept { return x_; }

    // 给当前横坐标加上 distance；调用方需保证结果不超出 int 的范围。
    void move_x(int distance) noexcept { x_ += distance; }

private:
    int x_;
    int y_;

public:
    int y() const noexcept { return y_; }
};

// 直接保存一个 Point 副本，原 Point 对象销毁后这里的坐标仍可用。
struct Marker {
    Point position;
};

// kOrigin 具有静态存储期，不随 main 返回而销毁。
static const Point kOrigin{0, 0};

int main() {
    Point local{2, 3};
    Marker marker{local}; // 复制 local 的坐标，后面改 local 不会改到这个成员。
    local.move_x(5);

    assert(marker.position.x() == 2 && local.x() == 7);

    std::cout << "origin=" << kOrigin.x() << ',' << kOrigin.y() << '\n';
    std::cout << "local=" << local.x() << ", member=" << marker.position.x() << '\n';
}
