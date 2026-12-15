#include <iostream>
#include <vector>

int main() {
    std::vector<int> values{10, 20, 30};
    values.reserve(8);
    {
        int &first = values.at(0);
        // 仍在容量范围内，插入点之前的 first 保持有效。
        const auto inserted = values.insert(values.begin() + 1, 15);
        std::cout << first << " " << *inserted << "\n";
        auto next = values.erase(values.begin() + 1);
        std::cout << first << " " << *next << "\n";
    }
    if (values.capacity() == values.max_size())
        return 1;
    // 超过当前容量的请求会重新分配。之后重新获取元素。
    values.reserve(values.capacity() + 1);
    std::cout << values.at(0) << " " << values.size() << "\n";
}
