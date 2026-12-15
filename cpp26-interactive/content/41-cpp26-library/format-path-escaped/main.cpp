#include <filesystem>
#include <format>
#include <iostream>

int main() {
    const std::filesystem::path stored("cache/part\n7");

    // 转义路径中的换行，只在日志末尾写出真实换行。
    std::cout << std::format("restore={:?g}\n", stored);
}
