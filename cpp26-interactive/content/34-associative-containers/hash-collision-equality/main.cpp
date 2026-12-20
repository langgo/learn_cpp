#include <cstddef>
#include <iostream>
#include <unordered_map>

struct SameHash {
    std::size_t operator()(int) const noexcept {
        return 0;
    }
};

int main() {
    std::unordered_map<int, int, SameHash> values;
    values.emplace(1, 10);
    values.emplace(2, 20);
    // 哈希碰撞后仍按键相等关系区分记录，不依赖遍历顺序。
    std::cout << values.size() << ' ' << values.at(1) << ' ' << values.at(2) << '\n';
}
