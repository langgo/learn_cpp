#include <iostream>
#include <algorithm>

void record_pair(int first, int second) {
    std::cout << "arguments: " << std::min(first, second) << " "
              << std::max(first, second) << "\n";
}

int main() {
    int count{0};
    auto next = [&count] {
        return count++;
    };
    // 参数先后不指定，记录函数将结果排序，输出不依赖选择。
    record_pair(next(), next());
    std::cout << "count: " << count << "\n";
    // C++17 起，流插入的左操作数先于右操作数求值。
    int index{0};
    auto advance = [&index] {
        return index++;
    };
    std::cout << advance() << " " << advance() << "\n";
}
