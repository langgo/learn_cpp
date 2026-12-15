#include <algorithm>
#include <cstddef>
#include <iostream>
#include <iterator>
#include <vector>

int main() {
    const std::vector<int> left{1, 4};
    const std::vector<int> right{2, 3};
    std::vector<int> merged;
    // 输入各自有序，输出容器独立，通过插入迭代器接收全部元素。
    std::ranges::merge(left, right, std::back_inserter(merged));
    for (std::size_t index = 0; index < merged.size(); ++index) {
        if (index != 0)
            std::cout << ' ';
        std::cout << merged[index];
    }
    std::cout << '\n';
}
