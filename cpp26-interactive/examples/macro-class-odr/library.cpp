#include "config.hpp"

int library_value(const Config &config) {
    // 与 main.cpp 采用相同的 FEATURE_EXTRA，才能按同一定义访问公共类。
#if FEATURE_EXTRA
    return config.extra;
#else
    return config.value;
#endif
}
