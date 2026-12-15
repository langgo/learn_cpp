#include <iostream>

// 未定义行为：对同一变量使用 BAD_SQUARE(++value)；本例仅定义，不调用。
#define BAD_SQUARE(x) ((x) * (x))
constexpr int square(int value) {
    return value * value;
}

int main() {
    int value{3};
    int result = square(++value);
    std::cout << result << " " << value << "\n";
}
