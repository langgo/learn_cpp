// 对应《A Tour of C++》§12.5（Random Numbers）；原书第 136 页。
// 重点：组合有状态引擎和分布，核对范围与计数而非跨实现样本序列。

#include <cassert>
#include <cstddef>
#include <functional>
#include <iostream>
#include <numeric>
#include <random>
#include <vector>

class RandInt {
public:
    // 前提 low<=high；默认构造引擎并设置均匀整数闭区间。
    RandInt(int low, int high) : engine_{}, distribution_{low, high} {}
    // 每次更新同一引擎的状态，不重建固定种子引擎。
    int operator()() { return distribution_(engine_); }
private:
    // 原书使用默认引擎，其类型由实现选择；默认种子不保证密码学不可预测性。
    std::default_random_engine engine_;
    std::uniform_int_distribution<int> distribution_;
};

int main()
{
    // bind 保存分布与引擎的副本，每次更新内部状态。
    auto die = std::bind(std::uniform_int_distribution<int>{1, 6}, std::default_random_engine{});
    // 闭区间包含两端；边界检查不证明统计质量。
    bool valid_die = true;
    for (int index = 0; index < 100; ++index) {
        const int value = die();
        valid_die = valid_die && value >= 1 && value <= 6;
    }
    constexpr int maximum = 8;
    RandInt random{0, maximum};
    // [0,8] 需要九个桶，计数初始化为零。
    std::vector<int> histogram(static_cast<std::size_t>(maximum + 1));
    for (int index = 0; index < 200; ++index) {
        const int value = random();
        // 检查边界，再转为下标类型。
        assert(value >= 0 && value <= maximum);
        ++histogram[static_cast<std::size_t>(value)];
    }
    // 总频数应为 200，各桶不要求相同。
    const int samples = std::accumulate(histogram.begin(), histogram.end(), 0);
    assert(valid_die && samples == 200);
    // 引擎序列有标准规定，分布映射可能因实现而异。
    // 以下边界、桶数和总数为不变量。
    std::cout << "die in [1,6]=" << std::boolalpha << valid_die << '\n';
    std::cout << "histogram bins=" << histogram.size() << " samples=" << samples << '\n';
    // 每个星号对应一次采样；各桶频数不保证相等。
    for (std::size_t index = 0; index < histogram.size(); ++index) {
        std::cout << index << '\t';
        for (int count = 0; count < histogram[index]; ++count) {
            std::cout << '*';
        }
        std::cout << '\n';
    }
}
