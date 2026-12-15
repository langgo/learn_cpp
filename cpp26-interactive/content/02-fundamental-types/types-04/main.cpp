#include <iostream>
#include <limits>

int main() {
    int debt{-3};
    unsigned int last{std::numeric_limits<unsigned int>::max()};
    // unsigned int 的加法按可表示值个数取模。
    unsigned int wrapped = last + 1U;
    int signed_last{std::numeric_limits<int>::max()};
    int safe_start = signed_last - 1;
    // 先证明结果在范围内，再做有符号加法。
    std::cout << debt << " " << wrapped << "\n";
    std::cout << std::boolalpha << (safe_start + 1 == signed_last) << "\n";
}
