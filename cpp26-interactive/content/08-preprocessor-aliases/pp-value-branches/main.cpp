#include <iostream>

#ifndef LESSON_LEVEL
#define LESSON_LEVEL 1
#endif

// 在编译前按照宏的数值保留一条有效分支。
#if LESSON_LEVEL == 0
const char *const mode = "quiet";
#elif LESSON_LEVEL == 1
const char *const mode = "normal";
#else
#error Invalid LESSON_LEVEL
#endif

int main() {
    std::cout << mode << '\n';
}
