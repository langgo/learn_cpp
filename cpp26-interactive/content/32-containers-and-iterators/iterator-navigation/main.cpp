#include <iostream>
#include <iterator>
#include <list>

int main() {
    std::list<int> values{10, 20, 30};
    auto first = values.begin();
    // next 返回移动后的副本，原 first 仍在第一项。
    auto third = std::next(first, 2);
    std::cout << *first << ' ' << *third << '\n';
    std::advance(first, 1);
    std::cout << *first << ' ' << std::distance(first, third) << '\n';
}
