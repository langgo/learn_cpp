// 对应《A Tour of C++》§12.3（Numerical Algorithms）；原书第 135 页。
// 重点：数值算法的初值类型、输入输出范围和自定义操作，核对 iota 起点。

#include <cassert>
#include <cmath>
#include <functional>
#include <iomanip>
#include <iostream>
#include <list>
#include <numeric>
#include <vector>

void print_values(const std::vector<int>& values)
{
    for (int value : values) {
        std::cout << value << ' ';
    }
    std::cout << '\n';
}

int main()
{
    // 迭代器算法不要求连续存储，list 也可参与累积。
    const std::list<double> readings{1, 2, 3, 4, 5, 9999.99999};
    // 0.0 决定 double 累积；整数 0 会改变每步转换。
    const double sum = std::accumulate(readings.begin(), readings.end(), 0.0);
    // 容差检查数值；显示位数不代替误差分析。
    assert(std::abs(sum - 10014.99999) < 1e-8);
    std::cout << std::fixed << std::setprecision(5) << "sum=" << sum << '\n';

    const std::vector<int> left{1, 2, 3};
    const std::vector<int> right{10, 20, 30};
    // 乘积初值用 1；若用 0，乘积会一直为零。
    const int product = std::accumulate(left.begin(), left.end(), 1, std::multiplies<int>{});
    // 第二范围至少与第一范围同长。
    const int dot = std::inner_product(left.begin(), left.end(), right.begin(), 0);
    // 先合并每对元素再累积；两个 plus 计算配对和。
    const int pair_sum = std::inner_product(left.begin(), left.end(), right.begin(), 0,
        std::plus<int>{}, std::plus<int>{});
    assert(product == 6 && dot == 140 && pair_sum == 66);
    std::cout << "product=" << product << " dot=" << dot << " pair_sum=" << pair_sum << '\n';

    // 先创建同长输出；写入算法不会自动扩大 vector。
    std::vector<int> sums(left.size());
    std::vector<int> products(left.size());
    std::vector<int> differences(left.size());
    std::vector<int> adjacent_sums(left.size());
    // 默认重载输出前缀和，自定义乘法输出前缀积。
    std::partial_sum(left.begin(), left.end(), sums.begin());
    std::partial_sum(left.begin(), left.end(), products.begin(), std::multiplies<int>{});
    // 首项复制，其余作差；本例从整数前缀和恢复输入。
    std::adjacent_difference(sums.begin(), sums.end(), differences.begin());
    // 首项不变，其余计算 f(当前项,前一项)。
    std::adjacent_difference(left.begin(), left.end(), adjacent_sums.begin(), std::plus<int>{});
    // 小整数无溢出或舍入；浮点不保证精确恢复。
    assert(differences == left);
    print_values(sums);
    print_values(products);
    print_values(differences);
    print_values(adjacent_sums);
    // iota 先写 v，再递增；修正原表从 v+1 开始的说法。
    std::iota(sums.begin(), sums.end(), 7);
    assert(sums == std::vector<int>({7, 8, 9}));
    print_values(sums);
}
