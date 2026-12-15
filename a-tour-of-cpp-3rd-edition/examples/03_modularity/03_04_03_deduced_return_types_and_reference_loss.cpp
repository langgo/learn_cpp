/*
文件：examples/03_modularity/03_04_03_deduced_return_types_and_reference_loss.cpp
示例：auto 返回推导与 decltype(auto) 引用保留
作用：在编译时检查三种返回类型，再比较修改整数副本与通过引用修改原整数的结果。
知识点：
  - 普通 auto 返回独立的值，不把表达式的引用类型带到结果中。
  - decltype(auto) 按 decltype 检查表达式；本例的 (value) 是左值，得到 int&。
  - 返回 int& 只是访问原整数，使用这个引用时原整数必须还在。
背景与标准：
  对应《A Tour of C++》第三版 §3.4.3；书内第 40 页。
  教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++14。
*/

#include <cassert>

import std;

auto multiply(int value, double factor) { return value * factor; }

// auto 在这里返回整数副本，不把参数的引用带到返回类型中。
auto copy_value(int &value) { return value; }

// 返回原整数的引用，可以直接修改它；使用引用时原整数必须还在。
// decltype 看的是 (value) 这个左值表达式，所以结果是 int&。
decltype(auto) borrow_value(int &value) { return (value); }

int main() {
  static_assert(std::is_same<decltype(multiply(3, 2.5)), double>::value,
                "deduced double");
  static_assert(
      std::is_same<decltype(copy_value(std::declval<int &>())), int>::value,
      "value");
  static_assert(
      std::is_same<decltype(borrow_value(std::declval<int &>())), int &>::value,
      "reference");

  int value = 4;
  auto copy = copy_value(value);
  copy = 9;
  borrow_value(value) = 12;

  assert(copy == 9 && value == 12);

  std::cout << "multiply=" << multiply(3, 2.5)
            << " copy=" << copy
            << " borrowed=" << value
            << '\n';
}
