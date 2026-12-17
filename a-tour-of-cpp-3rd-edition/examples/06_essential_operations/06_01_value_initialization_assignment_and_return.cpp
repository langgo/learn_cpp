/*
文件：examples/06_essential_operations/06_01_value_initialization_assignment_and_return.cpp
示例：值返回、复制初始化与移动赋值
作用：按值返回记录，修改副本后将其赋给已有对象，并重新使用移动后的副本。
知识点：
  - Record copy = original 创建新对象；target = ... 修改已经存在的对象。
  - 编译器生成的复制、移动和析构，会分别调用 string 和 vector 对应的操作。
  - 资源移走后可以重新赋值；重新赋值前，不能猜测容器里还剩什么内容。
背景与标准：
  对应《A Tour of C++》第三版 §6.1；书内第 71 页。
  教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11。
*/

#include <cassert>

import std;

// string 和 vector 自己管理数据，Record 不必另写复制、移动和析构。
struct Record {
    std::string name;
    std::vector<int> values;
};

// 返回一个 Record 对象，字符串和数组数据由它的成员保存，不返回指向函数内局部对象的引用。
Record make_record() { return {"sample", {1, 2, 3}}; }

int main() {
    Record original = make_record();
    Record copy = original; // 初始化新对象，逐个拷贝成员。
    copy.values[0] = 9;

    // 先创建一个空的 Record，再把 copy 的成员移动赋值给它；这里调用移动赋值，不是移动构造。
    Record target;
    target = std::move(copy); // 已有对象使用移动赋值。

    assert(original.values[0] == 1 && target.values[0] == 9);

    std::cout << original.name << ": original=" << original.values[0]
              << ", target=" << target.values[0] << '\n';

    copy = make_record(); // 移动后的 Record 仍可重新赋值。

    assert(copy.values.size() == 3);
}
