// 对应《A Tour of C++》§3.5，建议；原书第 31 页。
// 来源说明：补充示例：原书 Advice 没有 Count 程序，本代码应用接口与不变式建议。
// 组合本章建议：命名空间组织接口、构造建立不变式、调用层捕获专用异常。
// 最低所需标准：C++11。
#include <cassert>
#include <iostream>
#include <stdexcept>

// 将相关类型放在同一逻辑作用域内，避免把自定义 Count 的名字引入全局。
namespace Quantities {
// 专用异常让调用者明确区分数量不合法与其他失败。
class InvalidCount : public std::invalid_argument {
public:
    InvalidCount() : std::invalid_argument{"count must be nonnegative"} {}
};

class Count {
public:
    // 声明表示接口；explicit 禁止从 int 进行不期望的隐式类型转换。
    explicit Count(int value);
    int value() const noexcept;
private:
    int value_;
};

// 类外定义提供实现；只有通过非负检查，Count 对象才能构造完成。
Count::Count(int value) : value_{value} {
    if (value < 0) { throw InvalidCount{}; }
}
// 读取保持不变式并承诺不抛出；若 noexcept 函数有异常逃出，会终止程序。
int Count::value() const noexcept { return value_; }
}

int main() {
    // noexcept 运算符不实际构造对象；整个表达式仍包含可抛的构造函数，因此结果为 false。
    // 即使 value() 自身 noexcept、实参为 1，也不能据此把整个表达式视为不抛异常。
    static_assert(noexcept(Quantities::Count{1}.value()) == false,
                  "construction can fail");
    const Quantities::Count count{3};
    assert(count.value() == 3);
    std::cout << "count=" << count.value() << '\n';
    try {
        const Quantities::Count invalid{-1};
        (void)invalid;
    } catch (const Quantities::InvalidCount& error) {
        // 只在能决定如何处理的调用层捕获，不要求每个函数都设置处理器。
        std::cout << error.what() << '\n';
    }
}
