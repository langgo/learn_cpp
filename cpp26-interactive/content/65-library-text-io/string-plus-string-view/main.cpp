#include <iostream>
#include <string>
#include <string_view>

template <class Prefix>
std::string compose(const Prefix &prefix, std::string_view name) {
    if constexpr (requires { prefix + name; }) {
        // 若该表达式可用，返回新建的拥有型字符串。
        std::cout << "operator+\n";
        return prefix + name;
    } else {
        std::cout << "compat append\n";
        std::string result(prefix);
        result.append(name);
        return result;
    }
}

int main() {
    const std::string prefix = "cache/";
    const std::string_view name = "config";
    const std::string path = compose(prefix, name);
    std::cout << path << '\n';
}
