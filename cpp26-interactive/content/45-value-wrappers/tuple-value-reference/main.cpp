#include <iostream>
#include <tuple>

int main() {
    int source{1};
    // make_tuple 保存值，tie 保存对 source 的引用。
    auto owned = std::make_tuple(source);
    auto borrowed = std::tie(source);
    std::get<0>(owned) = 7;
    std::get<0>(borrowed) = 9;
    auto [owned_value] = owned;
    auto &[borrowed_value] = borrowed;
    borrowed_value = 11;
    std::cout << owned_value << ' ' << source << ' ' << std::get<0>(borrowed) << '\n';
}
