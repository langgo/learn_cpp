#include <functional>
#include <iostream>

constexpr int add(int a, int b) {
    return a + b;
}

constexpr bool accepts(int status) {
    return status == 200;
}

int main() {
    // 以编译期确定的非空函数指针创建包装器。
    constexpr auto plus_seven = std::bind_front<&add>(7);
    constexpr auto rejected = std::not_fn<&accepts>();
    std::cout << plus_seven(3) << ' ' << rejected(200) << ' ' << rejected(503) << '\n';
}
