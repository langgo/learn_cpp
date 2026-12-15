#include <iostream>

struct Distance {
    int metres;
};
// 形参按值接收，计算结果作为新值返回，原对象不会被修改。
Distance operator+(Distance left, Distance right) {
    return Distance{left.metres + right.metres};
}

int main() {
    Distance first{2};
    Distance second{3};
    // 运算符语法调用自定义函数，优先级仍由语言固定。
    Distance total = first + second;
    std::cout << first.metres << " " << second.metres << " " << total.metres << "\n";
}
