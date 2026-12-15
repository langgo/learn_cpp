#include <iostream>
#include <cstddef>

constexpr long double operator""_km(long double value) {
    return value * 1000.0L;
}
constexpr long double operator""_km(unsigned long long value) {
    return static_cast<long double>(value) * 1000.0L;
}
constexpr std::size_t operator""_len(const char *, std::size_t length) {
    return length;
}

int main() {
    // 浮点字面量传给 long double 重载，字符串长度包含嵌入的零字符。
    std::cout << 2.5_km << " " << 2_km << " " << "A\0B"_len << "\n";
}
