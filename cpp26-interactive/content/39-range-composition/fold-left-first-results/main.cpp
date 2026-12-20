#include <algorithm>
#include <iostream>
#include <span>

#if defined(__cpp_lib_ranges_fold) && __cpp_lib_ranges_fold >= 202207L
void probe(std::span<const int> values) {
    int calls = 0;
    // 首项用于构造累计，回调只处理之后的值。
    auto result = std::ranges::fold_left_first(values, [&](double current, int next) {
        ++calls;
        return current / next;
    });
    if (result)
        std::cout << *result;
    else
        std::cout << "empty";
    std::cout << ' ' << calls << '\n';
}
#endif

int main() {
#if defined(__cpp_lib_ranges_fold) && __cpp_lib_ranges_fold >= 202207L
    const int values[]{3, 2, 2};
    probe(values);
    probe(std::span(values).first(1));
    probe({});
#else
    std::cout << "range fold unavailable: standard branch not executed\n";
#endif
}
