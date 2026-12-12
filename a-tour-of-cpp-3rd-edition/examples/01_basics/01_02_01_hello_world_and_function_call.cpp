// 对应《A Tour of C++》第 3 版 §1.2.1，原书第 2–4 页。
// 教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11；教学重点见本节文档。

import std;

// 通过返回值独立复用计算；平方运算本身不负责输出。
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
    // 包含提供声明的头文件后，cout 才能用于流插入表达式。
    std::cout << "Hello, World!\n";
    print_square(1.234);
    // 到达 main 末尾等价于 return 0。
}
