#include <iostream>

constexpr int checked(int value) {
    if (value < 0)
        throw value;
    return value;
}
// 异常须在本次常量求值内被捕获，才能得到合法常量结果。
constexpr int result(int input) {
    try {
        return checked(input);
    } catch (int) {
        return 42;
    }
}

int main() {
    constexpr int value = result(-1);
    // 这里核对编译期结果，运行期输出不会重新执行异常路径。
    static_assert(value == 42);
    static_assert(result(7) == 7);
    std::cout << value << "\n";
}
