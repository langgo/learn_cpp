#include <algorithm>
#include <cmath>
#include <iostream>
#include <iterator>
#include <random>
#include <vector>

int main() {
    const std::vector<int> original{1, 2, 3, 4, 5};
    auto shuffled = original;
    // 固定种子让教学运行可复现，但不把具体排列当成跨实现保证。
    std::mt19937 engine{42};
    std::shuffle(shuffled.begin(), shuffled.end(), engine);
    auto sorted = shuffled;
    std::sort(sorted.begin(), sorted.end());
    std::cout << std::boolalpha << "permutation " << (sorted == original) << '\n';

    std::vector<int> sample;
    std::sample(original.begin(), original.end(), std::back_inserter(sample), 3,
                engine);
    const bool all_from_source =
        std::all_of(sample.begin(), sample.end(), [&](int item) {
            return std::find(original.begin(), original.end(), item) != original.end();
        });
    std::cout << "sample " << sample.size() << ' ' << all_from_source << '\n';
}
