/*
文件：examples/06_essential_operations/06_07_rule_zero_copy_move_and_reuse.cpp
示例：Rule of Zero 下的值复制与移动后复用
作用：复制 Dataset、修改副本、移动到目标并给源对象重新赋值。
知识点：
  - string 和 vector 会自己管理数据，Dataset 可以直接使用编译器生成的特殊成员。
  - 复制时 string 和 vector 各自创建副本；移动时分别调用这两个成员的移动操作。
  - 移动后可以重新赋值，不需要知道源对象里还剩哪些内容。
背景与标准：
  对应《A Tour of C++》第三版 §6.7；书内第 85 页。
  教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11。
*/

#include <cassert>

import std;

// string 和 vector 自己复制、移动和释放数据，Dataset 不必再手写这些操作。
struct Dataset {
    std::string label;
    std::vector<int> values;
};

Dataset make_dataset() { return {"values", {1, 2, 3}}; }

int main() {
    const Dataset original = make_dataset();

    // 复制两个拥有资源的成员；随后修改副本的元素不会影响 original。
    Dataset copy = original;
    copy.values[0] = 9;

    // std::move 让这次初始化选择移动构造，再分别移动 label 和 values；不是直接复制整块对象字节。
    Dataset target = std::move(copy);

    assert(original.values[0] == 1 && target.values[0] == 9);

    copy = make_dataset(); // 只要求移动后的对象可重新赋值，不依赖其此前的具体内容。

    assert(copy.values.size() == 3);

    std::cout << "original=" << original.values[0] << ", moved target=" << target.values[0] << '\n';
    std::cout << "reused=" << copy.label << ", size=" << copy.values.size() << '\n';
}
