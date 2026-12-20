#include <algorithm>
#include <iostream>
#include <iterator>
#include <sstream>
#include <vector>

int main() {
    std::istringstream input{"1 2 3"};
    std::vector<int> values;
    std::copy(std::istream_iterator<int>{input}, std::istream_iterator<int>{},
              std::back_inserter(values));
    std::cout << values.size() << ' ' << std::boolalpha << input.eof() << '\n';
    auto above_one = [](int value) {
        return value > 1;
    };
    // 已拥有的 vector 支持多遍；同一查询可以安全重复。
    std::cout << std::count_if(values.begin(), values.end(), above_one) << ' '
              << std::count_if(values.begin(), values.end(), above_one) << '\n';
}
