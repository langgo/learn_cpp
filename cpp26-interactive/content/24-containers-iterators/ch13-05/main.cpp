#include <iostream>
#include <vector>

int main() {
    std::vector<int> values{2, 4, 6};
    // 每轮先比较终点，再读取当前元素。
    for (auto position = values.begin(); position != values.end(); ++position) {
        std::cout << *position << "\n";
    }
}
