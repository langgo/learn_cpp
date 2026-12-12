// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20。
// 对应《A Tour of C++》第三版 §17.3；书页 229。
// 重点：初值类型、可替换运算、前缀结果与整数数值工具。
#include <cassert>
import std;

void print_values(const char* label, const std::vector<int>& values)
{
    std::cout << label;
    for (int value : values) std::cout << ' ' << value;
    std::cout << '\n';
}

int main()
{
    const std::list<double> readings{1, 2, 3, 4, 5, 9999.99999};
    // 0.0 使累积器类型为 double；若用 0，每次累积后都会转回整数。
    const double sum = std::accumulate(readings.begin(), readings.end(), 0.0);
    std::cout << std::fixed << std::setprecision(5) << "sum=" << sum << '\n';
    const std::vector<int> left{1, 2, 3};
    const std::vector<int> right{10, 20, 30};
    const int product = std::accumulate(left.begin(), left.end(), 1, std::multiplies<int>{});
    // 第二范围必须足够长；自定义运算先合并每对元素，再累积。
    const int dot = std::inner_product(left.begin(), left.end(), right.begin(), 0);
    const int pair_sum = std::inner_product(left.begin(), left.end(), right.begin(), 0,
        std::plus<int>{}, std::plus<int>{});
    assert(product == 6 && dot == 140 && pair_sum == 66);
    std::cout << "product=" << product << " dot=" << dot << " pair_sum=" << pair_sum << '\n';
    // 输出算法不会扩大容器，需提前创建相同数量的元素。
    std::vector<int> sums(left.size()), products(left.size());
    std::vector<int> differences(left.size()), adjacent_sums(left.size());
    std::partial_sum(left.begin(), left.end(), sums.begin());
    std::partial_sum(left.begin(), left.end(), products.begin(), std::multiplies<int>{});
    // 首项照抄；后续项由相邻输入计算，本例从整数前缀和恢复输入。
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
