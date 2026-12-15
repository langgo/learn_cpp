/*
文件：examples/15_pointers_and_value_containers/15_04_alternative_sets_and_empty_states.cpp
示例：对比 variant 保存的类型，以及 optional 和 any 没有值时的状态
作用：让 variant 保存字符串，让 optional 保持无值，让 any 保存 double，并分别检查活动类型和有值状态。
知识点：
  - variant 提前列出可保存的类型，并记住现在保存的是哪一种。
  - optional<T> 可以保存一个 T，也可以没有值。
  - any 可以保存不同的可复制类型，但读取时要写出实际保存的类型。
背景与标准：
  对应《A Tour of C++》第 3 版 §15.4（Alternatives）；书页 208。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++17。
*/

#include <cassert>

import std;

int main()
{
    // 这里保存的是字符串，虽然 int 排在类型列表第一位，也不能按 int 读取。
    std::variant<int, std::string> closed{std::string{"ready"}};
    std::optional<int> maybe; // 没有值是类型明确定义的状态。
    std::any open{3.5}; // 没有提前列出所有类型，但 any 记住了现在保存的类型。

    // has_value() 只检查有没有值；any_cast<double> 还要求里面实际保存的是 double。
    assert(std::holds_alternative<std::string>(closed) && !maybe && open.has_value());

    std::cout << "variant=" << std::get<std::string>(closed)
              << " optional=" << maybe.has_value()
              << " any=" << std::any_cast<double>(open) << '\n';
}
