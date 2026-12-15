#include <iostream>

int read_quota() {
    // 网页直接提供数值，配套工程从生成的头文件读取它。
    constexpr int quota_value = 5;
    return quota_value;
}

int main() {
    std::cout << read_quota() << '\n';
}
