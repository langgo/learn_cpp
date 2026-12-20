#include <algorithm>
#include <array>
#include <iostream>

int main() {
    std::array saved{12, 18, 21};
    std::array incoming{12, 18};
    // 三迭代器重载只检查第二段的等长前缀；这里第二段足够长。
    bool prefix = std::equal(incoming.begin(), incoming.end(), saved.begin());
    bool whole = std::ranges::equal(incoming, saved);
    std::cout << std::boolalpha << prefix << ' ' << whole << '\n';
}
