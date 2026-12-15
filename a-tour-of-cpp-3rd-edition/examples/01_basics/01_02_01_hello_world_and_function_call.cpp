/*
文件：examples/01_basics/01_02_01_hello_world_and_function_call.cpp
示例：函数调用与 Hello World 输出
作用：输出问候语，再调用 square 计算 1.234 的平方，由 print_square 显示结果。
知识点：
  - square 返回计算结果，print_square 负责输出，两项工作分开。
  - 调用时用实参初始化参数，返回值可继续参与计算。
  - main 执行到末尾，等价于返回成功状态 0。
背景与标准：
对应《A Tour of C++》第 3 版 §1.2.1，原书第 2–4 页。
运行补充：本例补齐可执行程序和结果检查；原书片段、原数据和必要修正见对应文档。
最低标准：C++23（标准库模块）；不使用模块导入时，本运行补充最低需要 C++11；具体规则见本节文档。
*/

import std;

// 返回 value 的平方，不输出；double 按值传入，计算不会修改调用者的原对象。
double square(double value)
{
    return value * value;
}

void print_square(double value)
{
    std::cout << "the square of " << value << " is " << square(value) << '\n';
}

int main()
{
    // import std 提供 cout 的声明；这里用 << 把字符串写到标准输出。
    std::cout << "Hello, World!\n";

    // 1.234 是 double 字面量；这里只显示计算结果，不断言浮点值精确相等。
    print_square(1.234);

    // 到达 main 末尾等价于 return 0。
}
