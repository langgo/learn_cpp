/*
文件：examples/01_basics/01_09_02_binding_and_assignment_semantics.cpp
示例：初始化绑定与已有对象赋值
作用：把引用绑定到 source，再比较传值和传引用的修改效果，给已存在的整数和字符串赋新值。
知识点：
  - 引用初始化决定绑定谁，引用赋值修改已绑定的对象。
  - 值参数是独立对象，引用参数可以修改调用者的原对象。
  - 未初始化的普通局部整数可以先直接赋值，再读取。
  - string 赋值会替换内容，原有内存由 string 自己处理。
背景与标准：
对应《A Tour of C++》第 3 版 §1.9.2，原书第 18–19 页。
运行补充：本例补齐可执行程序和结果检查；原书片段、原数据和必要修正见对应文档。
最低标准：C++23（标准库模块）；不使用模块导入时，本运行补充最低需要 C++11；具体规则见本节文档。
*/

#include <cassert>

import std;

// 把传入整数的副本加 1，返回结果；调用者的原整数不变。
int increment_copy(int value)
{
    return ++value;
}

// 把引用绑定的原整数加 1。
void increment_reference(int& value) { ++value; }

int main()
{
    int source{7};
    int& reference{source};
    reference = 9;

    assert(source == 9 && &reference == &source);

    // 这条声明用 = 把引用绑定到 source，与前面的花括号写法作用相同。
    int& equal_form = source;
    equal_form = 10;

    // 这个局部 int 还没有确定的值；直接赋值不读取旧值，所以合法。
    int written_later;
    written_later = 99;
    const int returned{increment_copy(source)};

    assert(source == 10 && returned == 11);

    increment_reference(source);
    std::string text{"old resource"};

    // text 已经存在；这里把内容换成新字符串，旧内存由 string 自己处理。
    text = "new resource";

    std::cout << "bound value = " << source << ", returned = " << returned << '\n';
    std::cout << "assigned int = " << written_later << ", string = " << text << '\n';
}
