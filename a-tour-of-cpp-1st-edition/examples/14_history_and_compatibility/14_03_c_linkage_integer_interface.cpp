// 对应《A Tour of C++》§14.3（C/C++ Compatibility）；原书第 161 页。
// 以 C 链接接口说明公共部分与边界；C++ 并非 C11 的严格超集。

#include <cassert>
#include <iostream>

// extern "C" 指定函数的语言链接，不取消 C++ 对参数和返回值的类型检查。
// 跨 C/C++ 调用仍要求声明一致、目标 ABI 兼容；此文件只展示一个 C++ 翻译单元的接口。
extern "C" int add_values(int first, int second)
{
    // 接口只传整数值，不跨边界暴露 C++ 容器、类布局或所有权；示例输入的加法不会溢出。
    return first + second;
}

int main()
{
    // C++ 调用 C 链接函数仍需匹配两个 int 参数，不因 C 链接而允许错误签名。
    const int result = add_values(2, 3);
    // 检查函数行为，不能从这一单文件结果推出所有 C 源码都可直接作为 C++ 编译。
    assert(result == 5);
    std::cout << "C-linkage result=" << result << '\n';
}
