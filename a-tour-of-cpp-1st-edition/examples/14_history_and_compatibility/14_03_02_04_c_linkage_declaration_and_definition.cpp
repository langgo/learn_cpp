// 对应《A Tour of C++》§14.3.2.4（Linkage）；原书第 166 页。
// 区分函数声明、定义与语言链接；C 链接保持参数检查且不支持同名重载。

#include <cassert>
#include <iostream>

// 链接说明块给其中的函数声明 C 语言链接，不创建新的名字空间或放宽 C++ 类型检查。
extern "C" {
    // 声明提供参数与返回类型；不同翻译单元中的 C 调用方也必须使用匹配的声明。
    int scale_value(int value, int factor);
}

// 定义与前面的声明保持签名、链接一致；同一作用域不能再给同名 C 链接函数定义重载。
extern "C" int scale_value(int value, int factor)
{
    // 边界只传整数，不传 C++ 专有对象或异常；跨语言链接仍需双方兼容的目标 ABI。
    return value * factor;
}

int main()
{
    // 本文件同时含声明、定义与调用，检查一个 C++ 翻译单元的行为；跨工具链 ABI 需另行验证。
    const int result = scale_value(7, 3);
    assert(result == 21);
    std::cout << "scaled=" << result << '\n';
}
