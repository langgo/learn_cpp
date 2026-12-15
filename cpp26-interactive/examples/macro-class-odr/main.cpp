#include "config.hpp"
#include <iostream>

int main() {
    // 当前配置构造的对象只能交给按同一公共定义编译的实现。
    Config config;
    std::cout << "extra " << FEATURE_EXTRA << ' ' << library_value(config) << '\n';
}
