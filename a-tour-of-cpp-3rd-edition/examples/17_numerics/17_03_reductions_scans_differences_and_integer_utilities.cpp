/*
文件：examples/17_numerics/17_03_reductions_scans_differences_and_integer_utilities.cpp
示例：求和、点积和逐项累计，再计算公约数、公倍数和中点
作用：累加浮点读数，计算整数乘积和点积，生成前缀和与差分，再展示递增序列、公约数、公倍数和安全中点。
知识点：
  - accumulate 用初值的类型保存中间结果，也可以把默认加法换成其他两参数运算。
  - 前缀和、相邻差分和 iota 只写入已有元素，不会自动给容器增加元素。
  - gcd 和 lcm 的输入与结果要在允许范围内；midpoint 求中点时避免直接相加溢出。
背景与标准：
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20。
  对应《A Tour of C++》第三版 §17.3；书页 229。
  重点：初值决定中间结果类型，可以换掉运算，并逐项输出累计结果。
*/

#include <cassert>

import std;

// 打印标签和传入的序列，不保存参数；label 的字符要在调用期间有效，并以空字符结尾。
void print_values(const char* label, const std::vector<int>& values)
{
    std::cout << label;
    for (int value : values) std::cout << ' ' << value;
    std::cout << '\n';
}

int main()
{
    const std::list<double> readings{1, 2, 3, 4, 5, 9999.99999};

    // 从 0.0 开始，中间结果用 double 保存；从整数 0 开始，每一步都转回整数。
    const double sum = std::accumulate(readings.begin(), readings.end(), 0.0);

    std::cout << std::fixed << std::setprecision(5) << "sum=" << sum << '\n';

    const std::vector<int> left{1, 2, 3};
    const std::vector<int> right{10, 20, 30};

    // 连乘要从 1 开始；如果从 0 开始，不管乘什么都还是零。
    const int product = std::accumulate(left.begin(), left.end(), 1, std::multiplies<int>{});

    // 第二组数据要够长；先计算每一对元素，再把这些结果合起来。
    const int dot = std::inner_product(left.begin(), left.end(), right.begin(), 0);
    const int pair_sum = std::inner_product(left.begin(), left.end(), right.begin(), 0,
        std::plus<int>{}, std::plus<int>{});
    assert(product == 6 && dot == 140 && pair_sum == 66);

    std::cout << "product=" << product << " dot=" << dot << " pair_sum=" << pair_sum << '\n';

    // 输出算法不会扩大容器，需提前创建相同数量的元素。
    std::vector<int> sums(left.size()), products(left.size());
    std::vector<int> differences(left.size()), adjacent_sums(left.size());

    // 按输入顺序算出从首项加到当前项的和；本例没有整数溢出，相邻结果相减能得到原值。
    std::partial_sum(left.begin(), left.end(), sums.begin());
    std::partial_sum(left.begin(), left.end(), products.begin(), std::multiplies<int>{});

    // 第一项直接复制，后面的项用当前输入减前一项；这里能从前缀和恢复原数组。
    std::adjacent_difference(sums.begin(), sums.end(), differences.begin());
    std::adjacent_difference(left.begin(), left.end(), adjacent_sums.begin(), std::plus<int>{});

    assert(differences == left);

    print_values("prefix sum:", sums);
    print_values("prefix product:", products);
    print_values("differences:", differences);
    print_values("adjacent sums:", adjacent_sums);

    // 先写初值，再递增；输出为 7、8、9。
    std::iota(sums.begin(), sums.end(), 7);
    print_values("iota:", sums);
    const int divisor = std::gcd(18, 24);

    // 18 与 24 的最小公倍数是 72，没有超出 int；换成较大输入时，仍要检查范围。
    const int multiple = std::lcm(18, 24);

    // midpoint 避免直接相加溢出；两整数相距奇数时，结果向第一实参舍入。
    const int middle = std::midpoint(std::numeric_limits<int>::max() - 2,
                                     std::numeric_limits<int>::max());
    assert(divisor == 6 && multiple == 72);
    assert(middle == std::numeric_limits<int>::max() - 1);

    std::cout << "gcd=" << divisor << " lcm=" << multiple
              << " midpoint safe=" << std::boolalpha
              << (middle == std::numeric_limits<int>::max() - 1) << '\n';
}
