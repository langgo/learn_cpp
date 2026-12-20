#include <algorithm>
#include <array>
#include <functional>
#include <iostream>
#include <string>

int main() {
    std::string first = "draft";
    std::string second = "ready";
    std::array refs{std::ref(first), std::ref(second)};
    // 通过底层字符串的值定位包装器。
    auto found = std::ranges::find(refs, std::string("ready"));
    if (found == refs.end()) {
        return 1;
    }
    found->get() = "done";
    std::cout << first << ' ' << second << '\n';
}
