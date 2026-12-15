#ifndef CPP_INTERACTIVE_MACRO_CLASS_ODR_CONFIG_HPP
#define CPP_INTERACTIVE_MACRO_CLASS_ODR_CONFIG_HPP

#ifndef FEATURE_EXTRA
#define FEATURE_EXTRA 0
#endif

// 每个包含者都需要相同的预处理后类定义，头保护不统一编译宏。
struct Config {
    int value{7};
#if FEATURE_EXTRA
    int extra{9};
#endif
};

int library_value(const Config &config);

#endif
