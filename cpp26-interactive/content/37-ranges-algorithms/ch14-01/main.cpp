#include <iostream>
#include <algorithm>
#include <vector>

int main() {
    std::vector<int> values{3, 1, 2};
    // 在原范围内重排元素；比较规则必须满足严格弱序。
    auto sorted_end = std::ranges::sort(values);
    // 这里读取排序后的同一个容器，没有创建新的结果容器。
    for (int value : values)
        std::cout << value << " ";
    std::cout << "\n";
    std::cout << std::boolalpha << (sorted_end == values.end()) << "\n";
}
