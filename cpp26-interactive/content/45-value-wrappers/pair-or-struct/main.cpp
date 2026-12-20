#include <iostream>
#include <string_view>
#include <utility>

std::pair<int, bool> parse_pair(std::string_view text) {
    return text == "42" ? std::pair{42, true} : std::pair{0, false};
}

struct ParseResult {
    int value;
    bool valid;
};

ParseResult parse_named(std::string_view text) {
    return text == "42" ? ParseResult{42, true} : ParseResult{0, false};
}

int main() {
    // pair 依赖位置解释字段，具名结构体直接表达字段含义。
    auto parsed = parse_pair("42");
    auto [value, ok] = parsed;
    std::cout << value << ' ' << std::boolalpha << ok << '\n';

    // 整体赋值会更新已存在的两个成员。
    parsed = {7, true};
    std::cout << "updated " << parsed.first << ' ' << parsed.second << '\n';

    auto named = parse_named("bad");
    std::cout << named.value << ' ' << named.valid << '\n';
}
