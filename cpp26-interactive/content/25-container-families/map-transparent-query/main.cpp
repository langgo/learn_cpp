#include <functional>
#include <iostream>
#include <map>
#include <string>
#include <string_view>

int main() {
    const std::map<std::string, int, std::less<>> counts{{"alpha", 2}, {"beta", 5}};
    const std::string_view query{"beta"};
    // 直接按借用的字符范围查找，不在调用处构造 string 键。
    const auto found = counts.find(query);
    if (found != counts.end())
        std::cout << query << ' ' << found->second << '\n';
    else
        std::cout << "missing\n";
    std::cout << "size " << counts.size() << '\n';
}
