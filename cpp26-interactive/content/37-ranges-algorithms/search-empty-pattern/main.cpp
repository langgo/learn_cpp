#include <algorithm>
#include <iostream>
#include <string_view>

int main() {
    std::string_view text = "aba";
    std::string_view pattern = "";
    auto match = std::ranges::search(text, pattern);
    // 空模式在起点匹配，不能用区间是否为空来判断命中。
    bool found = pattern.empty() || match.begin() != text.end();
    std::cout << match.begin() - text.begin() << ' ' << match.end() - text.begin()
              << ' ' << std::boolalpha << found << '\n';
}
