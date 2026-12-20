#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include <array>
#include <thread>
#include <cstddef>

bool read_integer(std::istream &input, long long &value) {
    std::string token;
    if (!(input >> token))
        return false;
    // 先按空白取出一个字段，再要求整数解析消耗整个字段。
    std::istringstream fields{token};
    return (fields >> value) && fields.eof();
}

bool read_values(std::istream &input, std::vector<int> &values) {
    long long count{};
    if (!read_integer(input, count) || count < 0 || count > 8)
        return false;
    // 数量检查在有符号值转 size_t 及分配之前，reserve 不创建元素。
    values.reserve(static_cast<std::size_t>(count));
    for (long long index = 0; index < count; ++index) {
        long long candidate{};
        if (!read_integer(input, candidate) || candidate < -100 || candidate > 100)
            return false;
        values.push_back(static_cast<int>(candidate));
    }
    return true;
}
bool no_extra_input(std::istream &input) {
    input >> std::ws;
    return input.eof() && !input.bad();
}

int main() {
    std::vector<int> values;
    if (!read_values(std::cin, values) || !no_extra_input(std::cin)) {
        std::cout << "invalid input\n";
        return 0;
    }
    // 线程通过 const 引用读取输入，各写自己的结果槽。
    const auto &input = values;
    std::array<long long, 2> partial{};
    const std::size_t middle = input.size() / 2;
    std::jthread first([&input, &partial, middle] {
        for (std::size_t index = 0; index < middle; ++index)
            partial[0] += input[index];
    });
    std::jthread second([&input, &partial, middle] {
        for (std::size_t index = middle; index < input.size(); ++index)
            partial[1] += input[index];
    });
    first.join();
    second.join(); // 普通结果槽写入完成后，主线程才读取并聚合。
    std::cout << "left=" << partial[0] << " right=" << partial[1]
              << " sum=" << partial[0] + partial[1] << "\n";
}
