/*
文件：examples/08_concepts_and_generic_programming/08_04_01_fold_direction_result_types_and_streams.cpp
示例：折叠方向、空参数包与结果类型
作用：计算整数和混合类型总和，对比左右减法折叠，并用流折叠打印异构实参。
知识点：
  - 折叠中写了初值 0，即使没有传入参数，sum() 也能返回 0。
  - 左右折叠改变运算分组，对减法等非结合运算可产生不同结果。
  - auto 保留表达式结果类型，返回类型固定为 int 时可能发生数值转换。
  - 流左折叠按 << 运算符链依次输出各个实参。
背景与标准：
  对应《A Tour of C++》第三版 §8.4.1，书第 115 页起。
  最低标准：C++23（标准库模块）；不含模块导入的运行补充，最低标准为 C++17；主题：折叠表达式。
*/

#include <cassert>

import std;

// 从右边分组，最后接上初值 0；没有传参数时，结果就是 int 类型的 0。
template<typename... Values>
auto sum(Values... values) { return (values + ... + 0); }

// 三个值时展开为 a - (b - (c - 0))，不是从左到右连续相减。
template<typename... Values>
auto subtract_right(Values... values) { return (values - ... - 0); }

// 三个值时展开为 ((0 - a) - b) - c；本例与右折叠产生不同结果。
template<typename... Values>
auto subtract_left(Values... values) { return (0 - ... - values); }

template<typename... Values>
void print(const Values&... values)
{
    // 先从 cout 开始，再依次插入各个参数；这里是左折叠，执行顺序仍按 << 的规则。
    (std::cout << ... << values) << '\n';
}

// 与原书一样返回 int；求和值必须能转换成 int，浮点数去掉小数部分后的结果不能超出 int 的范围。
template<typename... Values>
int book_sum(Values... values) { return static_cast<int>((values + ... + 0)); }

int main()
{
    const auto integers = sum(1, 2, 3, 4, 5);
    const int book_x = book_sum(1, 2, 3, 4, 5);
    const int book_y = book_sum('a', 2.4, book_x);

    // 字符编码由实现决定；不把 ASCII 的 114 作为标准断言。
    std::cout << "book sum=" << book_x << " character sum=" << book_y << '\n';

    const auto mixed = sum(1, 2.5);

    static_assert(std::is_same_v<decltype(sum(1, 2.5)), double>);
    assert(integers == 15 && sum() == 0);
    assert(subtract_right(1, 2, 3) == 2);
    assert(subtract_left(1, 2, 3) == -6);

    print("sum=", integers, " mixed=", mixed, " empty=", sum());
    print("right=", subtract_right(1, 2, 3), " left=", subtract_left(1, 2, 3));
    print("Hello!", ' ', "World ", 2017);
}
