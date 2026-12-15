#include "points.hpp"
#include <iostream>

int main() {
    // points.hpp 排在标准输出头之前，直接检验其依赖是否齐全。
    Points points;
    points.values.push_back(7);
    std::cout << points.values.front() << '\n';
}
