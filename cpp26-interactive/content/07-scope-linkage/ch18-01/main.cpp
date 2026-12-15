#include <iostream>

namespace math {
int twice(int value) {
    return value * 2;
}
}
namespace text {
int twice(int value) {
    return value * 11;
}
}

int main() {
    // 同名函数由完整限定名区分，互不替代。
    std::cout << math::twice(3) << " " << text::twice(3) << "\n";
}
