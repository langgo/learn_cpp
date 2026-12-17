/*
文件：examples/07_templates/07_03_three_callable_forms.cpp
示例：函数模板、函数对象与 Lambda 的调用对照
作用：用三种可调用形式对同一个整数和同一个阈值做比较，验证它们得到相同的布尔结果。
知识点：
  - 函数模板每次传入阈值；函数对象和 Lambda 可以先保存阈值，再接收比较值。
  - 函数对象把阈值等数据存进成员，用 operator() 定义调用方式。
  - Lambda 通过捕获把阈值保存进闭包对象。
背景与标准：
  对应《A Tour of C++》第三版 §7.3，书第 93 页起。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11；主题：参数化操作。
*/

#include <cassert>

import std;

// 两个参数的类型都必须是同一个 T；如果实参类型不同，编译器可能无法确定该用哪一个类型。
template<typename T>
bool below(T value, T limit) { return value < limit; }

// limit 保存在这个对象里，不必另外用全局变量保存阈值。
struct Below {
    int limit;

    bool operator()(int value) const { return value < limit; }
};

int main()
{
    int limit = 5;
    Below predicate{limit};

    // 值捕获在创建闭包时保存 limit，调用闭包时不需要再提供阈值参数。
    auto lambda = [limit](int value) { return value < limit; };
    const bool first = below(3, limit);
    const bool second = predicate(3);
    const bool third = lambda(3);

    assert(first && second && third);

    std::cout << std::boolalpha << first << ' ' << second << ' ' << third << '\n';
}
