/*
文件：examples/17_numerics/17_05_random_engines_seeding_and_histograms.cpp
示例：组合随机引擎、整数分布并按种子重复抽样
作用：模拟一次六面骰，抽取 200 个零到九的整数绘制十桶直方图，再比较默认种子和两次重置为 999 的抽样。
知识点：
  - 引擎生成下一批伪随机值，分布把它们转换成指定区间内的整数，包含两端。
  - 每次抽样都更新同一个引擎；lambda 使用引擎和分布时，两者必须仍然存在。
  - 重新设置相同种子并重置分布，可以在同一个库里复现结果；换一个库不保证得到相同序列。
  - 可以检查样本是否在范围内、总共是否有 200 项；每个桶的数量不一定相等。
背景与标准：
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11。
  对应《A Tour of C++》第三版 §17.5；书页 231—233。
  重点：一起使用引擎和分布，重设种子，并检查抽样范围与总项数。
*/

#include <cassert>

import std;

// 在对象内保存引擎和分布，每次调用都生成设定区间内的整数，包含两端。
// 重置后可以在同一个标准库里重复抽样；换库后具体序列可能不同。
class RandInt {
public:
    // 创建时 low 不能大于 high，生成的整数可以等于两端。
    RandInt(int low, int high) : distribution_{low, high} {}

    // 返回设定区间内的下一个整数，并更新内部状态。
    int operator()() { return distribution_(engine_); }

    // 重设状态用于可重复调试；不同种子不保证得到不同的序列。
    void seed(unsigned int value) { engine_.seed(value); distribution_.reset(); }

private:
    std::default_random_engine engine_{};
    std::uniform_int_distribution<int> distribution_;
};

// 抽十个整数并打印，random 的状态会改变；生成的每个数都要在 [10,20] 内。
void print_draws(RandInt& random)
{
    for (int index = 0; index < 10; ++index) {
        const int value = random();
        assert(value >= 10 && value <= 20);
        if (index != 0) std::cout << ' ';
        std::cout << value;
    }

    std::cout << '\n';
}

int main()
{
    using Engine = std::default_random_engine;
    using Distribution = std::uniform_int_distribution<int>;
    Engine engine{};
    Distribution distribution{1, 6};

    // lambda 直接使用同一个引擎和分布；每次调用都会更新它们，使用期间两者必须仍然存在。
    auto die = [&engine, &distribution] { return distribution(engine); };
    const int roll = die();

    assert(roll >= 1 && roll <= 6);

    std::cout << "die in [1,6]=" << std::boolalpha << (roll >= 1 && roll <= 6) << '\n';

    constexpr int kMaximum = 9;
    RandInt random{0, kMaximum};

    // 十个整数元素都值初始化为零，桶索引直接对应闭区间 [0,9] 的样本值。
    std::vector<int> histogram(static_cast<std::size_t>(kMaximum + 1));
    for (int index = 0; index < 200; ++index) {
        const int value = random();
        assert(value >= 0 && value <= kMaximum);
        ++histogram[static_cast<std::size_t>(value)];
    }

    const int samples = std::accumulate(histogram.begin(), histogram.end(), 0);

    assert(samples == 200 && histogram.size() == 10);

    // 不断言具体桶频数、均匀程度或伪随机样本序列。
    std::cout << "implementation histogram: bins=" << histogram.size()
              << " samples=" << samples << '\n';

    for (std::size_t index = 0; index < histogram.size(); ++index) {
        std::cout << index << '\t';
        for (int count = 0; count < histogram[index]; ++count) std::cout << '*';
        std::cout << '\n';
    }

    RandInt repeatable{10, 20};

    std::cout << "implementation draws: default seed\n";

    print_draws(repeatable);
    repeatable.seed(999);

    std::cout << "implementation draws: seed 999\n";

    print_draws(repeatable);

    // 再次设置相同种子并重置分布状态，可在当前实现中复现上一轮十项抽样；不保证跨标准库相同。
    repeatable.seed(999);

    std::cout << "implementation draws: reset seed 999\n";

    print_draws(repeatable);
}
