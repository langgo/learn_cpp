/*
文件：examples/03_modularity/03_04_const_reference_input_and_value_result.cpp
示例：只读引用输入与独立求和结果
作用：让 sum 读取七项 Fibonacci 整数，返回总和 53，输入容器仍有原来的七项。
知识点：
  - const 引用让函数读原容器，不复制容器，也不允许通过这个参数修改元素。
  - 循环每次复制一个 int 到 value，最后返回独立的整数结果。
  - C++17 根据列表中的整数推导 vector 的元素类型。
背景与标准：
  对应《A Tour of C++》第三版 §3.4；书内第 37 页。
  教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++17。
*/

#include <cassert>

import std;

// 只读原容器并返回一个整数和，每一步累加都不能超出 int 的范围。
int sum(const std::vector<int>& values) {
    int result = 0;
    for (const int value : values) result += value;
    return result;
}

int main() {
    // C++17 的类模板实参推导在这里得到 vector<int>，不必显式写元素类型。
    const std::vector fibonacci{1, 2, 3, 5, 8, 13, 21};
    const int result = sum(fibonacci);

    assert(result == 53 && fibonacci.size() == 7);

    std::cout << "sum=" << result << " input_size=" << fibonacci.size() << '\n';
}
