#include <iostream>
#include <numeric>
#include <vector>

void print(const std::vector<int> &values) {
    for (int value : values) {
        std::cout << value << ' ';
    }
    std::cout << '\n';
}

int main() {
    std::vector<int> input{1, 2, 3, 4};
    std::vector<int> inclusive(input.size());
    std::vector<int> exclusive(input.size());
    std::vector<int> recovered(input.size());
    // inclusive_scan 保留当前项，exclusive_scan 在写入前使用已有累计值。
    std::inclusive_scan(input.begin(), input.end(), inclusive.begin());
    std::exclusive_scan(input.begin(), input.end(), exclusive.begin(), 0);
    std::adjacent_difference(inclusive.begin(), inclusive.end(), recovered.begin());
    print(inclusive);
    print(exclusive);
    print(recovered);
}
