#include <iostream>
#include <concepts>

struct Sized {
    // 只有声明；检查 requires 表达式不调用这个成员。
    int size() const;
};

template <class T>
// 这里只描述假想参数，不构造对象，也不要求默认构造能力。
concept HasSize = requires(T value) {
    // 只检查成员调用是否合法，不执行它，也不限制返回类型。
    value.size();
};

int main() {
    std::cout << std::boolalpha << HasSize<Sized> << " " << HasSize<int> << "\n";
}
