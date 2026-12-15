#include <algorithm>
#include <cstddef>
#include <functional>
#include <iostream>
#include <vector>

void print_top(std::vector<int> scores, std::size_t k) {
    if (k > scores.size()) {
        std::cout << "invalid count\n";
        return;
    }
    if (k == 0)
        scores.clear();
    else if (k < scores.size()) {
        // 分区取出前 K 项，组内次序由后续排序确定。
        auto boundary = scores.begin() + static_cast<std::ptrdiff_t>(k);
        std::ranges::nth_element(scores, boundary, std::ranges::greater{});
    }
    scores.resize(k);
    std::ranges::sort(scores, std::ranges::greater{});
    std::cout << "count " << scores.size();
    for (int score : scores)
        std::cout << ' ' << score;
    std::cout << '\n';
}

int main() {
    print_top({9, 3, 7, 9, 1}, 3);
}
