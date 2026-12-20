#include <iostream>

struct Point {
    int x;
    int y;
};

template <Point P> void show() {
    // 一个模板实参携带两个成员值。
    std::cout << P.x << ' ' << P.y << '\n';
}

int main() {
    show<Point{2, 3}>();
    show<Point{2, 7}>();
}
