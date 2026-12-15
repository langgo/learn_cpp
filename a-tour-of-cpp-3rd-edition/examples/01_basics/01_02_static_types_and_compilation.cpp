/*
文件：examples/01_basics/01_02_static_types_and_compilation.cpp
示例：静态类型与编译期类型检查
作用：把 vector 中的 2、3、4 相加，输出并检查总和 9；编译时检查 total 是 int。
知识点：
  - int 和 for 由语言提供，vector 和 cout 由标准库提供。
  - decltype 取得类型，is_same 比较类型，static_assert 在编译时检查结果。
  - assert 在运行时检查总和；变量值改变不会改变其静态类型。
背景与标准：
对应《A Tour of C++》第 3 版 §1.2，原书第 2–2 页。
运行补充：本例补齐可执行程序和结果检查；原书片段、原数据和必要修正见对应文档。
最低标准：C++23（标准库模块）；不使用模块导入时，本运行补充最低需要 C++11；具体规则见本节文档。
*/

#include <cassert>

import std;

int main()
{
    // int 和 for 属于语言；vector 和 cout 属于标准库。
    // 花括号给出三个元素；vector 负责存放它们，const 禁止通过 values 修改元素。
    const std::vector<int> values{2, 3, 4};
    int total{0};

    // 每轮复制一个元素到 value，再加到 total；原容器中的元素不变。
    for (int value : values) {
        total += value;
    }

    // 编译器在编译时检查 total 的类型是否为 int，不需要先运行循环。
    static_assert(std::is_same<decltype(total), int>::value, "static type");
    assert(total == 9);

    std::cout << "statically typed total = " << total << '\n';
}
