/*
文件：examples/08_concepts_and_generic_programming/08_06_named_constraints_and_generic_value_semantics_cpp20.cpp
示例：命名标准概念与泛型独立副本
作用：用 regular 约束复制字符串到 pair 的两个成员，修改第二项并验证第一项保留。
知识点：
  - regular 为默认构造、复制和相等比较等操作规定常规的值行为，不只是列出函数名。
  - 模板定义保持可见，具体函数体仍按实例检查。
  - 按值构造 pair 成员可获得两个独立副本。
背景与标准：
  对应《A Tour of C++》第三版 §8.6，书第 117 页起。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20；主题：建议。
*/

#include <cassert>

import std;

// 把传入值复制到 pair 的两个成员中，再返回 pair；regular 检查常规值操作，具体函数体仍按传入类型检查。
template<std::regular T>
std::pair<T, T> duplicate(const T& value)
{
    // 两个成员各复制一份传入的 T，不把参数本身的引用存进 pair。
    return {value, value};
}

int main()
{
    // 临时字符串活到整条初始化表达式结束；函数把字符值复制进 pair，不保存参数引用。
    auto pair = duplicate(std::string{"generic"});

    assert(pair.first == pair.second);

    // 两个 string 成员分别拥有自己的值，修改 second 不改变 first。
    pair.second = "changed";

    assert(pair.first == "generic");

    std::cout << pair.first << ' ' << pair.second << '\n';
}
