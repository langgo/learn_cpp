/*
文件：examples/03_modularity/03_04_05_structured_bindings_and_named_records.cpp
示例：命名记录返回与结构化绑定的复制或借用
作用：读取一条 Entry，比较复制和直接引用成员的绑定，遍历 map，再拆分 pair、tuple 和数组。
知识点：
  - 结构化绑定为成员起名字；用已有左值做 auto 绑定会复制对象，auto& 使用原对象。返回的临时结果也可直接用来创建绑定所用的对象。
  - 通过引用绑定赋值会改到原成员，map 的键仍然不能修改。
  - C++23 complex 不能直接这样拆分，本例先转成 pair；数组的绑定数必须等于元素数。
背景与标准：
  对应《A Tour of C++》第三版 §3.4.5；书内第 41 页。
  教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++17。
*/

#include <cassert>

import std;

struct Entry { std::string name; int value; };

// 读取名称和整数，返回新的 Entry；读失败就抛出异常，不退回已读取的输入。
Entry read_entry(std::istream& input) {
    Entry entry{};
    if (!(input >> entry.name >> entry.value)) throw std::runtime_error{"entry input"};
    return entry;
}

int main() {
    std::istringstream input{"alpha 7"};
    auto [name, value] = read_entry(input); // 为返回对象的字段绑定局部名称。

    assert(name == "alpha" && value == 7);

    std::cout << "entry={" << name << ',' << value << "}\n";

    Entry entry{"beta", 10};
    auto [copy_name, copy_value] = entry; // 省略 & 时，先初始化一个隐藏副本。

    // 这里不复制 entry，两个名字直接指向原记录的成员。
    auto& [shared_name, shared_value] = entry;
    copy_value = 20;
    shared_value = 30;

    assert(entry.value == 30 && copy_value == 20 && shared_name == copy_name);

    std::cout << "copy=" << copy_value << " original=" << entry.value << '\n';

    std::map<std::string, int> counts{{"alpha", 1}, {"beta", 2}};
    for (auto& [key, count] : counts)
      ++count; // 键保持 const，仅值可修改。

    for (const auto& [key, count] : counts)
      std::cout << key << '=' << count << '\n';

    const std::complex<double> number{1, 2};
    const auto shifted = number + 2.0;

    // C++23 的 complex 没有标准 tuple 协议；显式转成 pair 后再拆分。
    const auto [real, imag] = std::pair{shifted.real(), shifted.imag()};

    std::cout << "complex={" << real << ',' << imag << "}\n";

    const auto [first, second] = std::tuple{4, 5}; // tuple 协议也适用。

    // 两个名字只读访问原数组的元素，没有复制数组。
    const int values[]{6, 7};
    const auto& [third, fourth] = values; // 数组元素数必须与绑定数一致。

    assert(first + second + third + fourth == 22);
}
