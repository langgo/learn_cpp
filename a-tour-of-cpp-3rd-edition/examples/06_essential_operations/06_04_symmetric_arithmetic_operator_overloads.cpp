/*
文件：examples/06_essential_operations/06_04_symmetric_arithmetic_operator_overloads.cpp
示例：以复合赋值实现非成员算术运算
作用：计算金额之和并比较非修改的加法与修改左操作数的复合赋值。
知识点：
  - operator+= 直接修改左边的金额并返回引用，operator+ 在左边的副本上计算。
  - operator+ 在左操作数的副本上调用 +=，因此不会修改原来的左操作数。
  - 有符号整数计算不能超出类型范围；写 noexcept 不会帮忙检查溢出。
背景与标准：
  对应《A Tour of C++》第三版 §6.4；书内第 80 页。
  教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11。
*/

#include <cassert>

import std;

class Money {
public:
    explicit Money(int cents) : cents_{cents} {}

    // 把 other 加到当前金额中并返回 *this；相加结果不能超出 int 的范围。
    Money& operator+=(const Money& other) noexcept {
        cents_ += other.cents_;
        return *this;
    }

    int cents() const noexcept { return cents_; }

private:
    int cents_;
};

// 复制左边的金额来保存结果，右边只读取；相加结果不能超出 int 的范围。
Money operator+(Money left, const Money& right) { return left += right; }

int main() {
    Money first{125};
    const Money second{75};
    const Money sum = first + second; // 按值复制左操作数，原对象不变。

    assert(sum.cents() == 200 && first.cents() == 125);

    // 复合赋值修改 first 本身；与前面的加法返回独立值形成对照。
    first += second;

    assert(first.cents() == sum.cents());

    std::cout << "sum cents=" << sum.cents() << ", accumulated=" << first.cents() << '\n';
}
