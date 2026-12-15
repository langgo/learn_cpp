#include <iostream>

struct Root {
    int value;
    explicit Root(int initial) : value(initial) {
    }
};
struct Left : virtual Root {
    Left() : Root(1) {
    }
};
struct Right : virtual Root {
    Right() : Root(2) {
    }
};
struct Diamond : Left, Right {
    // 最派生类实际初始化共享虚基类，忽略中间层的 Root 初值。
    Diamond() : Root(7), Left(), Right() {
    }
};
struct PlainLeft : Root {
    PlainLeft() : Root(1) {
    }
};
struct PlainRight : Root {
    PlainRight() : Root(2) {
    }
};
struct PlainDiamond : PlainLeft, PlainRight {};

int main() {
    Diamond shared;
    const Root *first = static_cast<const Left *>(&shared);
    const Root *second = static_cast<const Right *>(&shared);
    std::cout << shared.value << " " << std::boolalpha << (first == second) << "\n";
    PlainDiamond separate;
    std::cout << separate.PlainLeft::value << " " << separate.PlainRight::value << "\n";
}
