#include <iostream>
#include <set>

struct ByTens {
    bool operator()(int left, int right) const {
        return left / 10 < right / 10;
    }
};

int main() {
    std::set<int, ByTens> groups;
    groups.insert(11);
    // 本例使用正整数，同一十位组在两个比较方向上都不是更小。
    auto result = groups.insert(19);
    std::cout << std::boolalpha << "equal " << (11 == 19) << '\n';
    std::cout << "inserted " << result.second << " representative " << *result.first
              << '\n';
    std::cout << "size " << groups.size() << '\n';
}
