/*
文件：examples/04_error_handling/04_01_domain_types_and_error_boundaries.cpp
示例：座位数领域类型与调用边界错误处理
作用：把九个座位按每排四个计算成三排，再尝试创建负座位数，在 main 中捕获并打印错误。
知识点：
  - SeatCount 创建成功后总是非负，负输入在构造时被拒绝。
  - explicit 要求调用者明确写出 SeatCount，不能直接把任意整数传给排数函数。
  - 构造函数发现错误，main 决定怎样报告错误并继续执行。
背景与标准：
  对应《A Tour of C++》第三版 §4.1；书内第 43 页。
  教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11。
*/

#include <cassert>

import std;

// SeatCount 创建成功后一定非负，排数函数可以依赖这个条件。
class SeatCount {
public:
    // value 为负时抛出 invalid_argument，创建失败，调用者拿不到 SeatCount。
    explicit SeatCount(int value) : value_{value} {
        if (value < 0) throw std::invalid_argument{"negative seat count"};
    }

    int value() const noexcept { return value_; }

private:
    int value_;
};

// 余数是否非零用于补足一排，避免先加 3 导致大整数溢出的写法。
int required_rows(SeatCount seats) { return seats.value() / 4 + (seats.value() % 4 != 0); }

int main() {
    const int rows = required_rows(SeatCount{9});

    assert(rows == 3);

    std::cout << "rows=" << rows << '\n';

    try {
        const SeatCount invalid{-1}; // 检测点在类型中，处理点在调用边界。
        std::cout << invalid.value() << '\n';
    } catch (const std::invalid_argument& error) {
        std::cout << "rejected=" << error.what() << '\n';
    }
}
