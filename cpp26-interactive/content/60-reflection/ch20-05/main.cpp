#include <iostream>
#include <meta>

enum class Color {
    red = 1,
    green = 2,
    lime = 2,
};

int main() {
    // 把临时查询列表提升为静态存储，供编译期逐项展开。
    template for (constexpr auto item :
                  std::define_static_array(std::meta::enumerators_of(^^Color))) {
        constexpr auto name = std::meta::identifier_of(item);
        // 拼接得到具名枚举常量，不代表所有底层整数都是枚举项。
        constexpr auto value = [:item:];
        std::cout << name << "=" << static_cast<int>(value) << "\n";
    }
}
