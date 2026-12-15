#include <iostream>
#include <forward_list>
#include <vector>
#include <list>
#include <iterator>
#include <concepts>

int main() {
    std::vector<int> values{10, 20, 30};
    static_assert(std::contiguous_iterator<decltype(values.begin())>);
    std::list<int> nodes{4, 5};
    static_assert(std::bidirectional_iterator<decltype(nodes.begin())>);
    static_assert(!std::random_access_iterator<decltype(nodes.begin())>);
    static_assert(std::input_iterator<std::istream_iterator<int>>);
    static_assert(std::forward_iterator<std::forward_list<int>::iterator>);
    static_assert(std::contiguous_iterator<const int *>);
    static_assert(!std::output_iterator<const int *, int>);
    static_assert(
        std::output_iterator<std::back_insert_iterator<std::vector<int>>, int>);
    auto read_only = values.cbegin(); // const_iterator 限制通过此位置修改元素。
    std::cout << *read_only << " " << *std::next(nodes.begin()) << "\n";
    auto reverse = values.rbegin();
    std::cout << *reverse << " " << (reverse.base() == values.end()) << "\n";
    auto counted = std::counted_iterator(values.begin(), 2);
    for (; counted != std::default_sentinel; ++counted)
        std::cout << *counted << " ";
    std::cout << "\n";
}
