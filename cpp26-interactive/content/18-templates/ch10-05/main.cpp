#include <iostream>

template <class... Ts>
// 每个实参独立推导类型，按值接收，可接受空参数列表。
auto sum(Ts... values) {
    // 这是从左侧初值开始的折叠；空参数包直接得到初值。
    return (0 + ... + values);
}

int main() {
    std::cout << sum(1, 2, 3) << " " << sum() << "\n";
}
