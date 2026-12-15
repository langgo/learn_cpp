#include <iostream>
#include <type_traits>

struct Stamp {
    const int serial;
};

int main() {
    Stamp first{7};
    // 新对象的 const 成员可以从已有值初始化。
    Stamp second = first;
    std::cout << first.serial << ' ' << second.serial << '\n';
    std::cout << std::boolalpha << std::is_copy_constructible<Stamp>::value << ' '
              << std::is_copy_assignable<Stamp>::value << '\n';
}
