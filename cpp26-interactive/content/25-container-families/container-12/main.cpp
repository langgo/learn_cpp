#include <iostream>
#include <vector>

int main() {
    std::vector<bool> bits{false, true};
    auto proxy = bits[0];    // 保存代理，仍关联原位。
    bool snapshot = bits[0]; // 转换并复制独立布尔值。
    proxy = true;
    std::cout << std::boolalpha << bits[0] << " " << snapshot << "\n";
    for (auto &&bit : bits)
        bit = false; // 代理临时对象用 auto&& 接收。
    std::cout << static_cast<bool>(bits[0]) << " " << static_cast<bool>(bits[1])
              << "\n";
}
