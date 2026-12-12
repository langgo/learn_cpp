// 对应《A Tour of C++》第三版 §8.4.1，书第 115 页起。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++17；主题：折叠表达式。
#include <cassert>
import std;

template<typename... Values>
auto sum(Values... values) { return (values + ... + 0); }

template<typename... Values>
auto subtract_right(Values... values) { return (values - ... - 0); }

template<typename... Values>
auto subtract_left(Values... values) { return (0 - ... - values); }

template<typename... Values>
void print(const Values&... values)
{
    // 左折叠把输出流作为初值；每个插入操作仍遵循 << 的规则。
    (std::cout << ... << values) << '\n';
}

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
