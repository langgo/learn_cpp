/*
文件：examples/19_history_and_compatibility/19_03_02_01_containers_spans_and_named_conversions.cpp
示例：用容器保存元素，用 span 传入求和范围
作用：先预留容量，再把 1、2、3 乘二后追加到 vector；复制并追加字符串，通过 span 求和得到 12，再把已知大小转为 int。
知识点：
  - reserve 只预留空间，push_back 才增加实际元素。
  - span<const int> 只读 vector 的元素，vector 仍负责保存和释放数据。
  - string 的复制和追加自动处理存储，不用手算容量。
  - static_cast 写出要做的转换，但转换前仍要确认数值没有超出目标类型范围。
背景与标准：
  对应《A Tour of C++》第 3 版 §19.3.2.1（Style Problems）；原书第 269 页。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20；默认按 C++23 验证。
*/

#include <cassert>

import std;

constexpr int kScale = 2; // kScale 是有类型、有作用域的常量，不是靠宏替换文本。

// 只读 span 指向的元素并求和，不负责释放；调用结束前元素必须还在，不能被其他线程修改，每一步的累加和不能超出 int 范围。
int sum(std::span<const int> values)
{
    int total = 0;

    for (int value : values) total += value;
    return total;
}

int main()
{
    std::vector<int> values;
    values.reserve(3); // reserve 只预留空间；push_back 才真正增加元素。
    for (int value : {1, 2, 3}) values.push_back(value * kScale);
    std::string name = "original";
    std::string copy = name; // 复制初始化创建一份独立文本，不用 strcpy，也不用自己计算缓冲区容量。
    copy += " copy";
    const int total = sum(values);
    const auto size = static_cast<int>(values.size()); // 本例只有三个元素，大小没有超出 int 范围，所以可以转换。

    assert(total == 12 && size == 3 && name == "original" && copy == "original copy");

    std::cout << copy << " size=" << size << " sum=" << total << '\n';
}
