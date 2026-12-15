#include <cstddef>
#include <iostream>
#include <string>
#include <version>

int main() {
#if __cpp_lib_string_resize_and_overwrite >= 202110L
    std::string text;
    text.resize_and_overwrite(5, [](char *p, std::size_t n) noexcept {
        const std::size_t written = 3;
        if (written > n)
            return std::size_t{0};
        // 初始化最终保留的每个字符，不读取原来的未初始化字符。
        for (std::size_t index = 0; index < written; ++index)
            p[index] = 'x';
        return written;
    });
    std::cout << "text " << text << " size " << text.size() << '\n';
    // 回调结束后重新取得 data，不保留或复用回调中的 p。
    const char *current = text.data();
    if (!text.empty())
        std::cout << "current " << current[0] << '\n';
#else
    std::cout << "resize_and_overwrite unsupported\n";
#endif
}
