// 对应《A Tour of C++》§14.3.1（C and C++ Are Siblings）；原书第 162 页。
// 在兄弟语言的公共部分展示结构体、按值参数与复制；完整程序仍使用 C++ 标准库。

#include <cassert>
#include <iostream>

// 这种只含整数成员的结构体语法可见于 C 与 C++；公共语法不等于两语言所有规则相同。
struct Point {
    int x;
    int y;
};

// 保留 struct Point 写法并显式写出参数类型，不依赖旧式 C 的隐式声明规则。
// 参数按值传入，函数使用自己的 Point 副本，不修改调用者。
int coordinate_sum(struct Point point)
{
    return point.x + point.y;
}

int main()
{
    // 按成员顺序聚合初始化 x、y，两个成员都有明确初值。
    struct Point point = {2, 3};
    // 结构体复制逐成员复制两个整数，不需手写内存复制或指针算术。
    struct Point copy = point;
    const int result = coordinate_sum(copy);
    // 只验证公共风格的结构体行为；完整文件使用 iostream 和 <cassert>，仍按 C++ 构建。
    assert(result == 5);
    std::cout << "struct copy sum=" << result << '\n';
}
