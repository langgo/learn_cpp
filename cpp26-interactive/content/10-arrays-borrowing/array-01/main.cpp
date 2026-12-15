#include <iostream>
#include <array>

int main() {
    std::array<int, 3> values{1, 2, 3};
    std::cout << "before: " << values.at(1) << "\n";
    // 只修改现有元素，固定数量不变。
    values.fill(7);
    std::cout << "after: " << values.size() << " " << values.at(1) << "\n";
}
