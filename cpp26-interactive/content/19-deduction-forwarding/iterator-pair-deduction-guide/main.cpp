#include <iostream>
#include <iterator>
#include <list>
#include <type_traits>
#include <vector>

template <class T> struct Buffer {
    template <class It> Buffer(It first, It last) : values(first, last) {
    }

    std::vector<T> values;
};

// 构造函数的 It 无法自己决定类模板的 T。
template <class It>
Buffer(It, It) -> Buffer<typename std::iterator_traits<It>::value_type>;

int main() {
    int numbers[]{1, 2, 3};
    Buffer from_array(numbers, numbers + 3);
    const std::list<int> items{7, 8};
    Buffer from_list(items.begin(), items.end());
    static_assert(std::is_same_v<decltype(from_array), Buffer<int>>);
    static_assert(std::is_same_v<decltype(from_list), Buffer<int>>);
    std::cout << from_array.values.size() << ' ' << from_list.values.front() << '\n';
}
