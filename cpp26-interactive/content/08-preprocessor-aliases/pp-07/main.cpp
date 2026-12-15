#include <iostream>

#define COURSE_FEATURE 0

int main() {
// 存在性判断不会把零值当成未定义。
#ifdef COURSE_FEATURE
    std::cout << "defined\n";
#endif
#if COURSE_FEATURE
    std::cout << "enabled\n";
#else
    std::cout << "disabled\n";
#endif
}
