#include <iostream>

struct Bucket {
    // 检测调用是否合法只需要成员声明，不会真的调用这个函数。
    void clear();
};

template <class T>
concept Clearable = requires(T value) { value.clear(); };

int main() {
    // 要求定义在模板 concept 中，int 的替换失败得到 false。
    constexpr bool missing = !Clearable<int>;
    static_assert(missing);
    std::cout << std::boolalpha << Clearable<int> << ' ' << Clearable<Bucket> << ' '
              << missing << '\n';
}
