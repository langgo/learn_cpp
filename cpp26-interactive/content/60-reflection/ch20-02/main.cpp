#include <iostream>
#include <meta>
#include <type_traits>

int main() {
    constexpr auto reflected = ^^int;
    // 类型位置要求描述类型的元信息，拼接得到原类型的别名。
    using Number = [:reflected:];
    Number value{42};
    std::cout << std::boolalpha << std::is_same_v<Number, int> << " " << value << "\n";
}
