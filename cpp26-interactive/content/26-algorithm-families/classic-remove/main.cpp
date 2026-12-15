#include <algorithm>
#include <iostream>
#include <iterator>
#include <vector>

int main() {
    std::vector<int> values{4, 0, 7, 0, 2};
    const int target = 0;
    // 按值相等移走目标，返回一个逻辑末尾迭代器。
    const auto logical_end = std::remove(values.begin(), values.end(), target);
    std::cout << "size " << values.size() << " kept "
              << std::distance(values.begin(), logical_end) << '\n';
    // 只打印保留前缀；尾段的值没有确定结果。
    for (auto it = values.begin(); it != logical_end; ++it)
        std::cout << '[' << *it << ']';
    std::cout << '\n';
    // 区间 erase 删除整个逻辑尾段，此后不再使用 logical_end。
    values.erase(logical_end, values.end());
    std::cout << "size " << values.size() << '\n';
    for (int value : values)
        std::cout << '[' << value << ']';
    std::cout << '\n';
}
