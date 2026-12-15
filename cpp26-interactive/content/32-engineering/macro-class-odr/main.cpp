#include <iostream>

#ifndef FEATURE_EXTRA
#define FEATURE_EXTRA 0
#endif

// 网页只有一个翻译单元，类和函数始终看到同一个宏配置。
struct Config {
    int value{7};
#if FEATURE_EXTRA
    int extra{9};
#endif
};

int library_value(const Config &config) {
#if FEATURE_EXTRA
    return config.extra;
#else
    return config.value;
#endif
}

int main() {
    Config config;
    std::cout << "extra " << FEATURE_EXTRA << ' ' << library_value(config) << '\n';
}
