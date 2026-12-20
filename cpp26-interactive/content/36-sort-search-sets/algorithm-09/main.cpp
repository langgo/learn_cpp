#include <iostream>
#include <vector>
#include <algorithm>
#include <iterator>

int main() {
    // 分组只保证谓词的两侧，不能推断每组已经排序。
    std::vector<int> values{1, 2, 3, 4, 5};
    auto even = [](int value) {
        return value % 2 == 0;
    };
    auto boundary = std::partition(values.begin(), values.end(), even);
    std::cout << std::distance(values.begin(), boundary) << " " << std::boolalpha
              << std::is_partitioned(values.begin(), values.end(), even) << "\n";
    std::vector<int> stable{1, 2, 3, 4, 5};
    std::stable_partition(stable.begin(), stable.end(), even);
    for (int value : stable)
        std::cout << value << " ";
    std::cout << "\n";
}
