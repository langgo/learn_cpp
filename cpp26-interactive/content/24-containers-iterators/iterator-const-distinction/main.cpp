#include <iostream>
#include <vector>

int main() {
    std::vector<int> values{10, 20};
    const auto fixed = values.begin();
    // 固定的是迭代器对象，解引用仍得到可修改的元素。
    *fixed = 11;
    auto read_only = values.cbegin();
    ++read_only;
    std::cout << values.front() << ' ' << *read_only << '\n';
}
