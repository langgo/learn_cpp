#include "limit.hpp"

// 同一个源文件再次包含该头文件，保护宏使定义只保留一次。
#include "limit.hpp"

#include <iostream>

int main() {
    std::cout << course_limit << "\n";
}
