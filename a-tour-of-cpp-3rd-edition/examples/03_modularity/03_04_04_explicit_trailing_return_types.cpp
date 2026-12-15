/*
文件：examples/03_modularity/03_04_04_explicit_trailing_return_types.cpp
示例：后置返回类型与依赖实参的模板结果
作用：把返回类型写在参数列表后，声明乘法、泛型加法、元素指针和输出函数，并检查加法结果类型。
知识点：
  - 箭头后已经给出返回类型，前面的 auto 不让函数体另行推导它。
  - 形参名已在箭头前声明，decltype(left + right) 可以用它们判断加法结果类型。
  - next_element 返回已有元素的地址，不创建或释放元素，原元素必须继续存活。
背景与标准：
  对应《A Tour of C++》第三版 §3.4.4；书内第 40 页。
  教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11。
*/

#include <cassert>

import std;

auto multiply(int value, double factor) -> double { return value * factor; }

// left 和 right 已在前面声明，箭头后的 decltype 可以用它们判断加法结果类型。
template<class Left, class Right>
auto add(Left left, Right right) -> decltype(left + right) { return left + right; }

struct Element { int value; };

// 返回原 element 的地址，不创建或删除对象；用指针时 element 必须还在。
auto next_element(Element& element) -> Element* { return &element; }

auto show(int value) -> void { std::cout << "element=" << value << '\n'; }

int main() {
    static_assert(std::is_same<decltype(add(2, 0.5)), double>::value, "result type");

    Element element{8};

    assert(next_element(element) == &element);

    std::cout << "multiply=" << multiply(3, 2.5) << " generic=" << add(2, 0.5) << '\n';

    show(next_element(element)->value);
}
