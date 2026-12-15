#include <iostream>
#include <queue>
#include <vector>
#include <functional>

int main() {
    std::priority_queue<int> largest;
    std::priority_queue<int, std::vector<int>, std::greater<int>> smallest;
    for (int value : {3, 1, 2}) {
        largest.push(value);
        smallest.push(value);
    }
    std::cout << largest.top() << " " << smallest.top() << "\n";
    while (!smallest.empty()) {
        int value = smallest.top();
        smallest.pop(); // 保存值后重建堆，再使用独立 value。
        std::cout << value << " ";
    }
    std::cout << "\n";
}
