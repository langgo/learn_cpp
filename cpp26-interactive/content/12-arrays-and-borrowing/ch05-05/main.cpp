#include <iostream>
#include <array>
#include <span>

int main() {
    std::array<int, 3> data{2, 4, 6};
    // 视图记录连续元素范围，底层数组仍负责存储和生命周期。
    std::span<int> view{data};
    // 下标在视图长度内；写入会直接改变数组中的同一元素。
    view[1] = 9;
    std::cout << data[1] << " " << view.size() << "\n";
}
