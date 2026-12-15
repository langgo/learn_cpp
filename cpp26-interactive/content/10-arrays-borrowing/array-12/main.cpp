#include <iostream>
#include <span>

int main() {
    int values[3]{1, 2, 3};
    std::span<const int> whole{values};
    // 起点加数量限定子范围，底层数组仍要存活。
    auto tail = whole.subspan(1, 2);
    // 合法空子范围没有首项，先检查再读取。
    if (!tail.empty()) {
        std::cout << tail.front() << " ";
    } else {
        std::cout << "empty ";
    }
    std::cout << tail.size() << "\n";
}
