#include <iostream>

// 模拟第一次包含头文件，保留常量定义。
#ifndef COURSE_LIMIT_HPP
#define COURSE_LIMIT_HPP
constexpr int course_limit{6};
#endif

// 模拟第二次包含同一头文件，这次跳过定义。
#ifndef COURSE_LIMIT_HPP
#define COURSE_LIMIT_HPP
constexpr int course_limit{6};
#endif

int main() {
    std::cout << course_limit << "\n";
}
