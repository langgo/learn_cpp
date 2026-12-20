#include <iostream>
#include <vector>
#include <algorithm>

int main() {
    std::vector<int> values{1, 1, 2, 1, 1};
    auto ordered = values; // 用同一份原始输入比较两种去重方式。
    auto last = std::unique(values.begin(), values.end());
    values.erase(last, values.end());
    for (int value : values)
        std::cout << value << " ";
    std::cout << "\n";
    std::sort(ordered.begin(), ordered.end());
    ordered.erase(std::unique(ordered.begin(), ordered.end()), ordered.end());
    for (int value : ordered)
        std::cout << value << " ";
    std::cout << "\n";
}
