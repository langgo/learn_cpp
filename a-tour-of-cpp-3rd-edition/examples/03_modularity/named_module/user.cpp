// 对应《A Tour of C++》第三版 §3.2.2；书内第 33—35 页。
// 教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
// 最低所需标准：C++20；import 与普通标准头文件可以共存。
#include <cassert>
#include <cmath>
#include <iostream>
#include <vector>
import tour_samples;

int main() {
    const Samples samples{{{4, 9, 16}}};
    const Samples same{{{4, 9, 16}}};
    assert(samples == same);
    double total = 0;
    for (std::size_t i = 0; i < samples.size(); ++i) total += std::sqrt(samples[i]);
    assert(std::abs(total - 9.0) < 1e-12);
    std::cout << "module equal=" << std::boolalpha << (samples == same) << " root_sum=" << total << '\n';
    print_values(std::vector<int>{1, 2, 3}, std::cout);
}
