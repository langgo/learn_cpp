#include <iostream>
#include <vector>
#include <algorithm>
#include <iterator>

int main() {
    std::vector<int> values{1, 2, 3, 4};
    auto logical_end = std::remove_if(values.begin(), values.end(), [](int value) {
        return value % 2 == 0;
    });
    std::cout << values.size() << " " << std::distance(values.begin(), logical_end)
              << "\n";
    for (auto it = values.begin(); it != logical_end; ++it)
        std::cout << *it << " ";
    std::cout << "\n";
    values.erase(logical_end, values.end()); // 现在才改变物理元素数量。
    std::cout << values.size() << "\n";
    std::vector<int> direct{1, 2, 3, 4};
    const auto removed = std::erase_if(direct, [](int value) {
        return value % 2 == 0;
    });
    std::cout << removed << " " << direct.size() << "\n";
}
