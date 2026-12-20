#include <algorithm>
#include <iostream>
#include <vector>

int main() {
    std::vector<int> values{1, 2, 3};
    auto missing = std::find(values.begin(), values.end(), 9);
    std::cout << std::boolalpha << "missing " << (missing == values.end()) << '\n';

    std::vector<int> empty;
    auto minimum = std::min_element(empty.begin(), empty.end());
    // 空范围返回 end；检查后不解引用。
    std::cout << "empty minimum " << (minimum == empty.end()) << '\n';

    auto found = std::find(values.begin(), values.end(), 2);
    if (found != values.end()) {
        std::cout << "found " << *found << '\n';
    }
}
