#include <iostream>
#include <vector>
#include <algorithm>
#include <iterator>

int main() {
    // 二分算法先满足同一比较规则的分区前提；本例使用升序输入。
    std::vector<int> values{1, 3, 3, 7};
    const int target = 4;
    auto position = std::lower_bound(values.begin(), values.end(), target);
    std::cout << std::distance(values.begin(), position);
    if (position != values.end()) {
        std::cout << " " << *position << "\n";
    } else {
        std::cout << " end\n";
    }
    std::cout << std::boolalpha << std::binary_search(values.begin(), values.end(), 3)
              << " " << std::binary_search(values.begin(), values.end(), target)
              << "\n";
    auto found = std::lower_bound(values.begin(), values.end(), 3);
    if (found != values.end() && *found == 3)
        std::cout << "found " << *found << "\n";
}
