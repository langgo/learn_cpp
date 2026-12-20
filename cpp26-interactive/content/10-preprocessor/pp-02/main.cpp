#include <iostream>

#define COURSE_LIMIT 9

int main() {
    // 常量对象有类型和作用域，宏只进行记号替换。
    constexpr int typed_limit{9};
    std::cout << COURSE_LIMIT << " " << typed_limit << "\n";
}
