#include <iostream>

void configure(){
#define COURSE_LIMIT 9
}

int main() {
    std::cout << COURSE_LIMIT << "\n";
// 取消只影响后续预处理文本。
#undef COURSE_LIMIT
#ifndef COURSE_LIMIT
    std::cout << "undefined\n";
#endif
}
