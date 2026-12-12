// 对应《A Tour of C++》第三版 §6.4；书内第 80 页。
// 教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11。。
#include <cassert>
import std;

class Money {
public:
    explicit Money(int cents) : cents_{cents} {}
    Money& operator+=(const Money& other) noexcept {
        cents_ += other.cents_; // 前提：结果可由 int 表示。
        return *this;
    }
    int cents() const noexcept { return cents_; }
private:
    int cents_;
};

Money operator+(Money left, const Money& right) { return left += right; }

int main() {
    Money first{125};
    const Money second{75};
    const Money sum = first + second; // 按值复制左操作数，原对象不变。
    assert(sum.cents() == 200 && first.cents() == 125);
    first += second;
    assert(first.cents() == sum.cents());
    std::cout << "sum cents=" << sum.cents() << ", accumulated=" << first.cents() << '\n';
}
