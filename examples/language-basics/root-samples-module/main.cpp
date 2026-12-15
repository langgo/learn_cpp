// 导入自定义模块后使用公开接口；数据与 03_01 相同。
// 最低标准：C++23；assert 宏仍由头文件提供。

#include <cassert>
import std;
import root_samples;

int main()
{
    const RootSamples samples{{{4, 9, 16}}};
    double total{0};
    for (std::size_t i = 0; i < samples.size(); ++i) {
        total += std::sqrt(samples[i]);
    }
    assert(std::abs(total - 9.0) < 1e-12);
    std::cout << "samples=" << samples.size() << " root_sum=" << total << '\n';
}
