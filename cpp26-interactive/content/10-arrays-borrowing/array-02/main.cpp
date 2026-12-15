#include <iostream>
#include <array>

int main() {
    int values[3]{1, 2, 3};
    std::array<int, 3> modern{1, 2, 3};
    // sizeof观察整个数组；这个公式不能用于退化后的指针。
    std::cout << sizeof(values) / sizeof(values[0]) << " " << modern.size() << "\n";
}
