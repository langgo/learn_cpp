#include <future>
#include <iostream>
#include <numeric>
#include <vector>

int sum(std::vector<int> values) {
    return std::accumulate(values.begin(), values.end(), 0);
}

int main() {
    auto left = std::async(std::launch::async, sum, std::vector<int>{1, 2, 3});
    auto right = std::async(std::launch::async, sum, std::vector<int>{4, 5});
    // 只验证两个独立任务的最终合计，不依赖谁先完成或在哪个线程执行。
    const int total = left.get() + right.get();
    std::cout << total << '\n';
}
