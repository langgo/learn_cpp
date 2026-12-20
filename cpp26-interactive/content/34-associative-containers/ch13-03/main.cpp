#include <iostream>
#include <map>

int main() {
    std::map<int, int> scores{{20, 36}};
    auto found = scores.find(10);
    std::cout << std::boolalpha << (found == scores.end()) << " " << scores.size()
              << "\n";
    // 缺失键会被插入，新的 int 值初始化为 0。
    const int new_score = scores[10];
    std::cout << new_score << " " << scores.size() << "\n";
    // 新插入的 10 比 20 小，因此排在最前面。
    std::cout << scores.begin()->first << "\n";
}
