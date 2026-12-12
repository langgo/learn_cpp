// 对应《A Tour of C++》第三版 §3.4.3；书内第 40 页。
// 教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++14。。
#include <cassert>
import std;

auto multiply(int value, double factor) { return value * factor; }
auto copy_value(int& value) { return value; } // 普通 auto 返回类型丢弃引用。
decltype(auto) borrow_value(int& value) { return (value); }

int main() {
    static_assert(std::is_same<decltype(multiply(3, 2.5)), double>::value, "deduced double");
    static_assert(std::is_same<decltype(copy_value(std::declval<int&>())), int>::value, "value");
    static_assert(std::is_same<decltype(borrow_value(std::declval<int&>())), int&>::value, "reference");
    int value = 4;
    auto copy = copy_value(value);
    copy = 9;
    borrow_value(value) = 12;
    assert(copy == 9 && value == 12);
    std::cout << "multiply=" << multiply(3, 2.5) << " copy=" << copy << " borrowed=" << value << '\n';
}
