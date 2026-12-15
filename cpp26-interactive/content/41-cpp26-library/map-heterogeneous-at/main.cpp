#include <functional>
#include <iostream>
#include <map>
#include <stdexcept>
#include <string>
#include <string_view>

using Ports = std::map<std::string, int, std::less<>>;

const int &lookup(const Ports &ports, std::string_view key) {
#if __cpp_lib_associative_heterogeneous_insertion >= 202306L
    // 透明比较器允许直接使用带长度的 string_view。
    return ports.at(key);
#else
    const auto found = ports.find(key);
    if (found == ports.end()) {
        throw std::out_of_range("missing port");
    }
    return found->second;
#endif
}

void show(const Ports &ports, std::string_view key) {
    try {
        std::cout << lookup(ports, key) << '\n';
    } catch (const std::out_of_range &) {
        std::cout << "missing\n";
    }
}

int main() {
#if __cpp_lib_associative_heterogeneous_insertion >= 202306L
    std::cout << "heterogeneous at\n";
#else
    std::cout << "compat find\n";
#endif
    const Ports ports{{"green", 7}};
    std::string_view prefix{"green,blue", 5};
    show(ports, prefix);
    show(ports, "blue");
    std::cout << ports.size() << '\n';
}
