// 对应《A Tour of C++》§3.2，分离编译；原书第 24 页。
// 来源说明：分离编译对照：标准 vector 与 const/size_t 接口是补全，原 Vector.h/user.cpp 形式见 §3.2 文档。
// 分离编译的使用单元：编译时依赖声明，链接时关联成员函数实现。
// 最低所需标准：C++11。此文件需和 vector_implementation.cpp 一起链接。
// 这里只包含接口，不包含 vector_implementation.cpp；两源文件各自产生目标文件，再一起链接。
#include "vector_interface.hpp"
#include <cassert>
#include <cmath>
#include <iostream>
// const 引用借用对象，不复制容器；本函数只依赖 size 和只读下标接口。
double sqrt_sum(const Vector& values) {
    double sum = 0;
    // 下标限制在有效区间 [0, size())；本例元素非负，满足实数平方根运算要求。
    for (std::size_t index = 0; index != values.size(); ++index) {
        sum += std::sqrt(values[index]);
    }
    return sum;
}
int main() {
    // 调用在本单元编译，构造函数定义来自另一个目标文件；链接时遗漏该目标文件会报错。
    Vector values(2);
    // 此处使用返回引用的非 const 下标重载；算法内则因参数 const 选择只读重载。
    values[0] = 4;
    values[1] = 9;
    const double result = sqrt_sum(values);
    // 验证分离编译版本与单文件版本保持相同计算行为，允许浮点舍入误差。
    assert(std::abs(result - 5) < 1e-10);
    std::cout << "sqrt_sum=" << result << '\n';
}
