#include <iostream>
#include <compare>

struct Entry {
    int group;
    int id;
};

std::weak_ordering by_group(const Entry &left, const Entry &right) {
    // 不同 id 的记录只要分组相同，就在此规则下等价。
    return left.group <=> right.group;
}

std::partial_ordering by_id_within_group(const Entry &left, const Entry &right) {
    if (left.group != right.group) {
        return std::partial_ordering::unordered;
    }
    return left.id <=> right.id;
}

int main() {
    Entry first{1, 8};
    Entry second{1, 9};
    Entry outside{2, 8};
    auto integer = 3 <=> 5;
    auto grouped = by_group(first, second);
    std::cout << std::boolalpha << (integer < 0) << " " << std::is_eq(grouped) << "\n";
    auto partial = by_id_within_group(first, outside);
    std::cout << (partial == std::partial_ordering::unordered) << " "
              << std::is_eq(partial) << "\n";
}
