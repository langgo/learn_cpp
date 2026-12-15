#include <algorithm>
#include <iostream>
#include <vector>

void print(const std::vector<int> &values) {
    for (int value : values) {
        std::cout << value << ' ';
    }
    std::cout << '\n';
}

int main() {
    std::vector<int> transformed{1, 2, 3};
    // 一元 transform 允许输出起点等于输入起点，逐项原地替换。
    std::transform(transformed.begin(), transformed.end(), transformed.begin(),
                   [](int value) {
                       return value * 2;
                   });
    print(transformed);

    std::vector<int> shifted{1, 2, 3, 0};
    // 向右移动重叠范围，从末尾方向复制，结果为 1 1 2 3。
    std::copy_backward(shifted.begin(), shifted.begin() + 3, shifted.end());
    print(shifted);
}
