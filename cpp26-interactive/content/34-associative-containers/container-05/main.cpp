#include <iostream>
#include <set>
#include <iterator>

int main() {
    std::set<int> unique{3, 1, 3};
    auto [position, inserted] = unique.insert(1);
    std::cout << std::boolalpha << inserted << " " << *position << "\n";
    for (int value : unique)
        std::cout << value << " ";
    std::cout << "\n";
    std::multiset<int> repeated{2, 1, 2};
    auto [first, last] = repeated.equal_range(2);
    std::cout << std::distance(first, last) << " ";
    repeated.erase(first); // 按迭代器只删除这一项，不是所有等价键。
    std::cout << repeated.count(2) << "\n";
}
