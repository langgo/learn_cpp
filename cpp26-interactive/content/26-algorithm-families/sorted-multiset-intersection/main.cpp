#include <algorithm>
#include <iostream>
#include <iterator>
#include <vector>

int main() {
    const std::vector<int> left{1, 1, 2, 4, 4};
    const std::vector<int> right{1, 2, 2, 4, 4, 4};
    std::vector<int> out;
    // 两侧均按升序排列，同值的输出次数取较小值。
    std::set_intersection(left.begin(), left.end(), right.begin(), right.end(),
                          std::back_inserter(out));
    for (std::size_t i = 0; i < out.size(); ++i)
        std::cout << (i == 0 ? "" : " ") << out[i];
    std::cout << '\n';
}
