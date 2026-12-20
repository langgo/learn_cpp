#include <iostream>
#include <tuple>

template <class Tuple> void describe(const Tuple &tuple) {
    // 借用元组进行分解。剩下的元素可以是零项。
    const auto &[first, ... rest] = tuple;
    std::cout << first << " " << sizeof...(rest) << "\n";
}

int main() {
    describe(std::tuple{1, 2, 3});
    describe(std::tuple{1});
}
