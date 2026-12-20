#include <iostream>
#include <vector>
#include <stdexcept>
#include <cstddef>

int main() {
    std::vector<int> values{1, 2};
    const std::size_t index = 2;
    if (index < values.size()) {
        std::cout << "[] " << values[index] << "\n";
    } else {
        std::cout << "[] skipped\n";
    }
    try {
        // 先完成边界检查，成功后再输出取到的元素。
        const int value = values.at(index);
        std::cout << "at " << value << "\n";
    } catch (const std::out_of_range &) {
        std::cout << "out of range\n";
    }
}
