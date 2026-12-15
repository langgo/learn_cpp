#include <cstdint>
#include <iostream>

#include "packed_header.hpp"

// 本地数据类型沿用包含头文件之后的对齐设置。
struct JobHeader {
    char kind;
    std::uint32_t id;
};

int main() {
    std::cout << alignof(JobHeader) << '\n';
}
