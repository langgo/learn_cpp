#include <iostream>
#include <meta>

struct Point {
    int x;
    int y;
};

int main() {
    // 元信息只用于常量求值，不会创建被描述类型的对象。
    constexpr std::meta::info reflected = ^^Point;
    static_assert(std::meta::is_type(reflected));
    constexpr auto name = std::meta::identifier_of(reflected);
    // 运行期读取的是编译期提取的名称字符串。
    std::cout << name << "\n";
}
