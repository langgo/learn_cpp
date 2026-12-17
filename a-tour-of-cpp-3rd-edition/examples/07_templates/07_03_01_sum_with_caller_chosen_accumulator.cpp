/*
文件：examples/07_templates/07_03_01_sum_with_caller_chosen_accumulator.cpp
示例：由初值决定类型的泛型累加
作用：对整数、浮点和复数序列累加，展示同一整数序列可以使用不同累加器类型。
知识点：
  - 编译器从第一个实参确定序列类型，从第二个实参确定累加器类型。
  - 初值决定起始值、累加器类型和返回类型。
  - 函数体要求可遍历序列且累加器支持 +=，不要求随机访问。
背景与标准：
  对应《A Tour of C++》第三版 §7.3.1，书第 93 页起。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11；主题：函数模板。
*/

#include <cassert>

import std;

// 从传入的 result 开始累加，并按 Value 返回；序列以 const 引用传入，必须可遍历；result += 元素和返回 result 都必须有效。
template<typename Sequence, typename Value>
Value sum(const Sequence& sequence, Value result)
{
    // 按 const 引用读取元素；真正参与运算的是 Value 的 +=，它负责元素转换。
    for (const auto& value : sequence) result += value;
    return result;
}

int main()
{
    std::vector<int> integers{1, 2, 3};
    std::list<double> reals{1.5, 2.5};
    std::vector<std::complex<double>> complex_values{{1, 2}, {3, 4}};
    const int integer_sum = sum(integers, 0);

    // 传入 0.0 后，Value 就是 double；左边写 double 接收结果，不会反过来决定模板类型。
    const double wider_sum = sum(integers, 0.0);
    const double real_sum = sum(reals, 0.0);
    const auto complex_sum = sum(complex_values, std::complex<double>{});

    assert(integer_sum == 6);

    // 只断言整数性质；浮点结果作为本次运行输出核对。
    std::cout << integer_sum << ' ' << wider_sum << ' ' << real_sum << ' ' << complex_sum << '\n';
}
