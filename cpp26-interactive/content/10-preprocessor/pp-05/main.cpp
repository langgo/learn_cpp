#include <iostream>

#define COURSE_VALUE 7
// 直接字符串化保留参数记号，外层展开可改变时机。
#define STRINGIZE(x) #x
#define EXPAND_STRING(x) STRINGIZE(x)

int main() {
    std::cout << STRINGIZE(COURSE_VALUE) << " " << EXPAND_STRING(COURSE_VALUE) << "\n";
}
