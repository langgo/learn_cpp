#include <iostream>
// 编译此入口前，需先准备同一工具链生成的模块接口产物。
import course_math;

int main() {
    const int result = math::add_two(4);
    if (result != math::twice(3)) {
        return 1;
    }
    std::cout << result << "\n";
}
