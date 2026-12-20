#include <iostream>
#include <array>

int main() {
    std::array<int, 2> first{1, 2};
    // 按值构造另一个数组，每个元素都有独立的存储位置。
    auto second = first;
    // 只修改副本的元素，原容器的对应值保持不变。
    second[0] = 9;
    std::cout << first[0] << " " << second[0] << "\n";
}
