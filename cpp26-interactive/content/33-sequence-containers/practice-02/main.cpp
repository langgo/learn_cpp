#include <iostream>
#include <vector>
#include <span>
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
    return input.eof() && !input.bad();
}

std::vector<int> snapshot_window(std::span<const int> window) {
    std::vector<int> copy;
    for (int value : window)
        copy.push_back(value);
    return copy;
}

int main() {
    std::vector<int> owner;
    if (!read_values(std::cin, owner) || !no_extra_input(std::cin)) {
        std::cout << "invalid input\n";
        return 0;
    }
    std::vector<int> snapshot;
    {
        std::span<const int> all(owner);
        const auto length = owner.size() < 2 ? owner.size() : 2;
        snapshot = snapshot_window(all.first(length));
    } // 所有借用窗口在修改和扩容之前退出。
    if (!owner.empty())
        owner.front() += 10;
    if (owner.capacity() == owner.max_size()) {
        std::cerr << "growth unavailable\n";
        return 1;
    }
    owner.reserve(owner.capacity() + 1); // 实际请求更大容量，不再访问任何旧span。
    long long sum{};
    for (int value : snapshot)
        sum += value;
    std::cout << "window=" << snapshot.size() << " sum=" << sum << " snapshot_first=";
    if (snapshot.empty())
        std::cout << "none";
    else
        std::cout << snapshot.front();
    std::cout << " owner_first=";
    if (owner.empty())
        std::cout << "none\n";
    else
        std::cout << owner.front() << "\n";
}
