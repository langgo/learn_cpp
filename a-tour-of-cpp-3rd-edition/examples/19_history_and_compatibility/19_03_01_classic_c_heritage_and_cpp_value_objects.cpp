/*
文件：examples/19_history_and_compatibility/19_03_01_classic_c_heritage_and_cpp_value_objects.cpp
示例：复制结构体时，也复制其中的字符串
作用：复制含 id 和 string 的 Record，把副本名称改成 second，检查原对象仍保存 first。
知识点：
  - 复制 struct 时会分别复制成员，string 使用自己的复制操作。
  - string 副本保存独立文本，修改副本不改变原字符串，这叫值语义。
  - 含 string 的对象不能当作普通 C 字节记录，不能用 memcpy 代替成员复制。
背景与标准：
  对应《A Tour of C++》第 3 版 §19.3.1（C and C++ Are Siblings）；原书第 268 页。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11；默认按 C++23 验证。
*/

#include <cassert>

import std;

// 复制 Record 会逐个复制成员，也会复制 string 文本；不能用复制原始字节来代替。
struct Record {
    int id;
    std::string name;
};

int main()
{
    Record original{1, "first"};

    // Record 的默认复制会调用 string 复制；这里不是用 memcpy 原样复制字节。
    Record copy = original;
    copy.name = "second";

    assert(original.name == "first" && copy.name == "second");

    std::cout << original.id << ':' << original.name << ' ' << copy.id << ':' << copy.name << '\n';
}
