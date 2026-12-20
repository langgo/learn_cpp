#include <iostream>
#include <vector>
#include <algorithm>
#include <iterator>
#include <cstddef>

bool read_values(std::istream &input, std::vector<int> &values) {
    long long count{};
    if (!(input >> count) || count < 0 || count > 8)
        return false;
    // 数量检查在有符号值转 size_t 及分配之前，reserve 不创建元素。
    values.reserve(static_cast<std::size_t>(count));
    for (long long index = 0; index < count; ++index) {
        long long candidate{};
        if (!(input >> candidate) || candidate < -100 || candidate > 100)
            return false;
        values.push_back(static_cast<int>(candidate));
    }
    return true;
}
bool no_extra_input(std::istream &input) {
    input >> std::ws;
    return input.eof();
}

int main() {
    std::vector<int> values;
    long long query{};
    if (!read_values(std::cin, values) || !(std::cin >> query) || query < -100 ||
        query > 100 || !no_extra_input(std::cin)) {
        std::cout << "invalid input\n";
        return 0;
    }
    std::sort(values.begin(), values.end());
    auto logical_end = std::unique(values.begin(), values.end());
    values.erase(logical_end, values.end()); // unique不减少size，erase才删除实际尾部。
    auto position =
        std::lower_bound(values.begin(), values.end(), static_cast<int>(query));
    bool found =
        position != values.end() && *position == query; // 先排除end，再检查等值。
    std::cout << "unique=" << values.size() << " values:";
    for (int value : values)
        std::cout << " " << value;
    std::cout << "\nindex=" << std::distance(values.begin(), position)
              << " found=" << std::boolalpha << found << "\n";
}
