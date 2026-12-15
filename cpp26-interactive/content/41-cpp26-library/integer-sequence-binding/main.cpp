#include <iostream>
#include <utility>

int main() {
    const std::integer_sequence<int, 80, 443> ports{};
    // 从同一份默认设置生成可单独改变的工作值。
    const auto &[http, https] = ports;
    const bool override_port = true;
    if (override_port)
        http = 8080;
    const auto &[default_http, default_https] = ports;
    std::cout << http << ' ' << default_http << ' ' << https << '\n';
}
