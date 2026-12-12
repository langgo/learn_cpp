// 对应《A Tour of C++》§5.3，原书第 62 页。
// 来源说明：范围对照：const 引用遍历替代原书按值循环，标准 vector 替代自定义 Vector。
// 学习重点：容器形式与累加类型分别推导。
// 最低标准：C++11。初值决定累加器的类型。
#include <cassert>
#include <complex>
#include <iostream>
#include <list>
#include <vector>

// 算法分别将范围和累加值参数化；Container 须支持 const 范围遍历，Value 须支持对元素执行 +=。
template<typename Container, typename Value>
Value sum(const Container& container, Value value)
{
    // 本例只读元素并避免复制它们；累加器按值传入，修改的是这次调用的局部副本。
    for (const auto& element : container) value += element;
    return value;
}

int main()
{
    const std::vector<int> integers{1, 2, 3};
    const std::list<double> fractions{0.5, 1.5};
    const std::vector<std::complex<double>> complex_values{{1, 2}, {3, -1}};
    // 实参 0 推导出 int 累加器，0.0 推导出 double；元素是 int 并不强制结果也为 int。
    const int integer_sum = sum(integers, 0);
    // double 可扩大这里的数值范围，但不保证所有大整数都能无损表示，也不保证任意求和不溢出。
    const double wide_sum = sum(integers, 0.0);
    // 复数默认初值的实部和虚部均为零；同一算法依靠复数的 += 实现累加。
    const auto complex_sum = sum(complex_values, std::complex<double>{});
    assert(integer_sum == 6);
    // 空范围不执行任何累加，返回调用者的初值；初值不必为零。
    assert(sum(std::vector<int>{}, 7) == 7);
    std::cout << "integer=" << integer_sum << ", double=" << wide_sum << '\n';
    std::cout << "list=" << sum(fractions, 0.0) << '\n';
    std::cout << "complex=" << complex_sum << '\n';
}
