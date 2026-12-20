#include <algorithm>
#include <iostream>
#include <iterator>
#include <vector>

int main() {
    std::vector<int> values{1, 3, 2, 9, 8};
    int target = 5;
    auto before_target = [target](int value) {
        return value < target;
    };
    std::cout << std::boolalpha
              << std::is_partitioned(values.begin(), values.end(), before_target)
              << '\n';
    // 整段并非升序，但对查询 5 已满足“小于 5 在前”的分区条件。
    auto boundary = std::lower_bound(values.begin(), values.end(), target);
    std::cout << std::distance(values.begin(), boundary) << ' ' << *boundary << '\n';
}
