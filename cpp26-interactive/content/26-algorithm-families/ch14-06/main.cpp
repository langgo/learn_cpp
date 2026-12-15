#include <iostream>
#include <numeric>
#include <vector>

int main() {
    std::vector<double> values{1.5, 2.5};
    // 浮点零使累加器采用浮点类型，避免每一步转换回整数而丢失小数。
    auto total = std::accumulate(values.begin(), values.end(), 0.0);
    // 按迭代顺序逐项累加；不要把浮点结果推广为任意求和顺序都相同。
    std::cout << total << "\n";
}
