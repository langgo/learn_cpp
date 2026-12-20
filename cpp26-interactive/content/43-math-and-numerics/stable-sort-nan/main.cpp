#include <algorithm>
#include <cmath>
#include <iostream>
#include <limits>
#include <vector>

struct Sample {
    int id;
    double score;
};

int main() {
    static_assert(std::numeric_limits<double>::is_iec559, "requires IEC 60559 double");
    const double invalid = std::numeric_limits<double>::quiet_NaN();
    std::vector<Sample> samples{
        {1, invalid}, {2, 3.0}, {3, 1.0}, {4, invalid}, {5, 1.0}};
    std::stable_sort(samples.begin(), samples.end(),
                     [](const Sample &left, const Sample &right) {
                         bool left_invalid = std::isnan(left.score);
                         bool right_invalid = std::isnan(right.score);
                         if (left_invalid != right_invalid) {
                             return !left_invalid;
                         }
                         // 两条失败读数归为等价，由稳定排序保持到达顺序。
                         return !left_invalid && left.score < right.score;
                     });
    std::cout << "ids";
    for (const auto &sample : samples) {
        std::cout << ' ' << sample.id;
    }
    std::cout << '\n';
    if (!samples.empty() && !std::isnan(samples.front().score)) {
        std::cout << "first " << samples.front().id << '\n';
    }
}
