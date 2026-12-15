/*
文件：examples/03_modularity/03_02_declarations_definitions_and_linked_calls.cpp
示例：重复声明、调用点与唯一函数定义
作用：在函数体出现前声明并调用 accumulated_score，把 18 和 24 相加得到 42。
知识点：
  - 调用前先有函数声明，编译器就能检查参数和返回类型。
  - 同一声明可以重复，普通非 inline 函数在程序中只能有一个定义。
  - 这里的声明、调用和定义都在同一文件；header_units 演示分别编译再链接。
背景与标准：
  对应《A Tour of C++》第三版 §3.2；书内第 30 页。
  教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11。
*/

#include <cassert>

import std;

// 同一声明可以重复出现；同一个普通非 inline 函数不能重复定义。
// 本例会调用 accumulated_score，因此需要定义；只声明而不使用时可以没有定义。
int accumulated_score(int first, int second);
int accumulated_score(int first, int second);

int main() {
    // 前面的声明让编译器检查这次调用，后面的函数体负责真正相加。
    const int score = accumulated_score(18, 24);

    assert(score == 42);

    std::cout << "linked score=" << score << '\n';
}

// 返回两个分数的和，结果不能超出 int 的范围。
// 单文件基础示例展示调用关系；本节的 header_units 示例再展示分离编译。
int accumulated_score(int first, int second) {
  return first + second;
}
