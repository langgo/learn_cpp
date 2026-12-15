#include <iostream>
#include <initializer_list>
#include <type_traits>

int main() {
    auto single{3};
    auto list = {3};
    auto many = {2, 4};
    // initializer_list 借用 const 元素，不能经迭代器修改。
    static_assert(std::is_same<decltype(single), int>::value,
                  "single direct-list is int");
    static_assert(std::is_same<decltype(list), std::initializer_list<int>>::value,
                  "copy-list is initializer_list");
    int sum{0};
    for (int item : many) {
        sum += item;
    }
    std::cout << single << " " << list.size() << " " << sum << "\n";
}
