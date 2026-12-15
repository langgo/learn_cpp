#include <iostream>
#include <unordered_map>

int main() {
    std::unordered_map<int, int> scores{{20, 36}, {10, 85}};
    // 输出来自键查询，与遍历顺序无关。
    std::cout << scores.at(20) << " " << std::boolalpha << scores.contains(10) << "\n";
    std::cout << scores.contains(30) << " " << scores.size() << "\n";
}
