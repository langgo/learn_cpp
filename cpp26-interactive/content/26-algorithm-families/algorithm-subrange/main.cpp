#include <algorithm>
#include <iostream>
#include <iterator>
#include <vector>

int main() {
    std::vector<int> values{9, 3, 1, 2, 8};
    auto first = values.begin() + 1;
    auto last = values.end() - 1;
    std::cout << "count " << std::distance(first, last) << '\n';
    // 算法只处理 [first, last)，两端的 9 和 8 不参与排序。
    std::sort(first, last);
    for (int value : values) {
        std::cout << value << ' ';
    }
    std::cout << "\nempty " << std::distance(first, first) << '\n';
}
