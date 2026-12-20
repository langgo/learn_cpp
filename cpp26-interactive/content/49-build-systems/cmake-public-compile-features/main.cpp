#include <iostream>
#include <span>

int total(std::span<const int> counts) {
    int sum = 0;
    for (int count : counts) {
        sum += count;
    }
    return sum;
}

int main() {
    // 传入具名数组，span 在调用期间借用它。
    const int counts[]{2, 4};
    std::cout << total(counts) << '\n';
}
