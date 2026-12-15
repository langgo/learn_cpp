// 本文件以两个斜杠开头，作为网页环境可用的嵌入资源。
#include <iostream>

int main() {
#if defined(__has_embed)
    constexpr unsigned char raw[] = {
#embed __FILE__ limit(2)
    };
    constexpr unsigned char terminated[] = {
#embed __FILE__ limit(2) suffix(, 0) if_empty(0)
    };
    constexpr unsigned char empty[] = {
#embed __FILE__ limit(0) suffix(, 0) if_empty(0)
    };
    std::cout << sizeof(raw) << ' ' << static_cast<int>(raw[1]) << '\n';
    std::cout << sizeof(terminated) << ' ' << static_cast<int>(terminated[2]) << '\n';
    std::cout << sizeof(empty) << ' ' << static_cast<int>(empty[0]) << '\n';
#else
    std::cout << "embed unavailable: standard branch not executed\n";
#endif
}
