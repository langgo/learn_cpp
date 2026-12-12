// 对应《A Tour of C++》§14.2（C++11 Extensions）；原书第 158 页。
// 配合使用 C++11 的 constexpr、列表初始化、auto 与范围 for，而非孤立记忆关键字。

#include <cassert>
#include <iostream>
#include <vector>

// C++11 constexpr 函数采用单条 return 的形式；函数仍可用运行期参数调用。
constexpr int square(int value) { return value * value; }

int main()
{
    // 这里参数为常量表达式，square(3) 必须在编译期满足断言，而非运行后才检查。
    static_assert(square(3) == 9, "constant expression");
    // auto 从初始化器推导成 vector<int>，列表给出元素初值；类型推导不是动态类型。
    auto values = std::vector<int>{1, 2, 3};
    // 引用绑定到容器元素，运行期调用 square 并写回；按值循环变量则不会写回元素。
    for (int& value : values) value = square(value);
    // 运行期断言检查三次写回的结果，与前面的编译期断言分别检查不同的性质。
    assert((values == std::vector<int>{1, 4, 9}));
    std::cout << "squares:";
    for (int value : values) std::cout << ' ' << value;
    std::cout << '\n';
}
