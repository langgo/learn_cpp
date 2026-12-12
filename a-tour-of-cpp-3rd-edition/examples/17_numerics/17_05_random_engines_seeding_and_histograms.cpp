// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11。
// 对应《A Tour of C++》第三版 §17.5；书页 231—233。
// 重点：组合引擎与分布、重设种子，以及范围和总数的不变量。
#include <cassert>
import std;

class RandInt {
public:
    // low<=high 是分布构造前提，区间包含两端。
    RandInt(int low, int high) : distribution_{low, high} {}
    int operator()() { return distribution_(engine_); }
    // 重设状态用于可重复调试；新种子并不保证所有结果都不同。
    void seed(unsigned int value) { engine_.seed(value); distribution_.reset(); }
private:
    std::default_random_engine engine_{};
    std::uniform_int_distribution<int> distribution_;
};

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
    // 引用捕获使调用更新同一引擎；捕获对象须在 lambda 使用期间始终存活。
    auto die = [&engine, &distribution] { return distribution(engine); };
    const int roll = die();
    assert(roll >= 1 && roll <= 6);
    std::cout << "die in [1,6]=" << std::boolalpha << (roll >= 1 && roll <= 6) << '\n';
    constexpr int kMaximum = 9;
    RandInt random{0, kMaximum};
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
    repeatable.seed(999);
    std::cout << "implementation draws: reset seed 999\n";
    print_draws(repeatable);
}
