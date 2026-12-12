// 对应《A Tour of C++》§11.7（Advice）；原书第 131 页。
// 重点：组合固定容器、独占句柄、值捕获和单位转换，落实本章资源与接口建议。

#include <array>
#include <cassert>
#include <chrono>
#include <functional>
#include <iostream>
#include <memory>
#include <numeric>

int main()
{
    // 固定长度用 array，保留大小和值语义。
    std::array<int, 3> values{{1, 2, 3}};
    // C++14 make_unique 管理动态对象；无需指针语义时用局部变量。
    auto total = std::make_unique<int>(std::accumulate(values.begin(), values.end(), 0));
    // C++14 初始化捕获只复制整数值，不延长动态对象寿命。
    std::function<int(int)> add_total = [value = *total](int input) { return input + value; };
    // 转换固定时间间隔，没有测量性能。
    auto milliseconds = std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::seconds{2});
    // 闭包保存值副本，不依赖拥有者的后续状态。
    assert(*total == 6 && add_total(4) == 10 && milliseconds.count() == 2000);
    std::cout << "total=" << *total << " callback=" << add_total(4) << '\n';
    std::cout << milliseconds.count() << " ms\n";
}
