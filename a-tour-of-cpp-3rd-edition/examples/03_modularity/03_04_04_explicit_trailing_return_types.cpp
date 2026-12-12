// 对应《A Tour of C++》第三版 §3.4.4；书内第 40 页。
// 教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11。。
#include <cassert>
import std;

auto multiply(int value, double factor) -> double { return value * factor; }

// 形参已经进入作用域，可以在后置返回类型中引用它们。
template<class Left, class Right>
auto add(Left left, Right right) -> decltype(left + right) { return left + right; }

struct Element { int value; };
auto next_element(Element& element) -> Element* { return &element; }
auto show(int value) -> void { std::cout << "element=" << value << '\n'; }

int main() {
    static_assert(std::is_same<decltype(add(2, 0.5)), double>::value, "result type");
    Element element{8};
    assert(next_element(element) == &element);
    std::cout << "multiply=" << multiply(3, 2.5) << " generic=" << add(2, 0.5) << '\n';
    show(next_element(element)->value);
}
