/*
文件：examples/03_modularity/header_units/user.cpp
示例：普通头文件接口的分离编译调用端
作用：重复包含 samples.hpp，把最后一个样本改成 25，再调用 samples.cpp 中的函数，得到平方根和 10。
知识点：
  - 本文件读声明，链接时再把另一个源文件中的函数实现接进程序。
  - 重复包含由保护宏处理，调用者不应直接包含 samples.cpp。
  - 这里使用普通 include，没有导入标准头单元。
背景与标准：
  对应《A Tour of C++》第三版 §3.2.1；书内第 31—33 页。
  教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
  最低所需标准：C++11；用户只包含接口，不包含实现源文件。
*/

#include "samples.hpp"
#include "samples.hpp" // 重复包含由 include guard 处理。
#include <cassert>
#include <cmath>
#include <iostream>

int main() {
    Samples samples{{{4, 9, 16}}};

    // 这个下标函数实现在 samples.cpp 中，链接时必须把它一起加进来。
    samples[2] = 25;
    const double result = root_sum(samples);

    assert(std::abs(result - 10.0) < 1e-12);

    std::cout << "separate root_sum=" << result << '\n';
}
