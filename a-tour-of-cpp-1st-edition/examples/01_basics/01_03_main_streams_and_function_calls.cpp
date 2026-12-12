// 对应《A Tour of C++》§1.3，原书第 2–3 页。
// 来源说明：原例补全：合并最小输出与平方调用，保留原书字符串、1.234 和输出意图。
// 教学重点：main、流输出和函数调用；函数返回类型区分计算结果与输出操作。

// 引入标准流声明后才能使用 std::cout 和相应的 << 重载。
#include <iostream>

// 参数按值传入，return 交回 double 结果；调用者变量不会被这个计算修改。
double square(double value)
{
    return value * value;
}

// void 表示没有返回值；这个函数把求平方与输出组合成一个命名操作。
void print_square(double value)
{
    // 每次 << 都返回流，因而能连接多个输出；浮点显示会按流的格式舍入。
    std::cout << "the square of " << value << " is " << square(value) << '\n';
}

// 在宿主执行环境中，main 是用户程序入口；返回的 int 是退出状态。
int main()
{
    // 字符串字面量中的 \n 是换行转义，不是要输出的两个普通字符。
    std::cout << "Hello, World!\n";
    // 调用链为 main → print_square → square，执行语句由函数组织。
    print_square(1.234);
    // 到达 main 的末尾等价于返回 0。
}
