#include <algorithm>
#include <iostream>
#include <optional>
#include <vector>

int legacy_find(const std::vector<int> &values, int target) {
    auto found = std::find(values.begin(), values.end(), target);
    return found == values.end() ? -1 : *found;
}

std::optional<int> find_value(const std::vector<int> &values, int target) {
    auto found = std::find(values.begin(), values.end(), target);
    if (found == values.end()) {
        return std::nullopt;
    }
    return *found;
}

int main() {
    std::vector<int> values{-1, 3};
    // 哨兵 -1 同时可能表示合法结果与“没找到”，调用方无法区分。
    std::cout << "legacy " << legacy_find(values, -1) << ' ' << legacy_find(values, 9)
              << '\n';
    auto found = find_value(values, -1);
    auto missing = find_value(values, 9);
    std::cout << std::boolalpha << "typed " << found.has_value() << ' '
              << missing.has_value() << ' ' << *found << '\n';
}
