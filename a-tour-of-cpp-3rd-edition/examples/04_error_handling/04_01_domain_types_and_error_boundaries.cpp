// 对应《A Tour of C++》第三版 §4.1；书内第 43 页。
// 教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11。。
#include <cassert>
import std;

class SeatCount {
public:
    explicit SeatCount(int value) : value_{value} {
        if (value < 0) throw std::invalid_argument{"negative seat count"};
    }
    int value() const noexcept { return value_; }
private:
    int value_;
};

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
