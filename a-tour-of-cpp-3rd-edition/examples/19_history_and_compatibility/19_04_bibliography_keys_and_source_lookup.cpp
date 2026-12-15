/*
文件：examples/19_history_and_compatibility/19_04_bibliography_keys_and_source_lookup.cpp
示例：按书目关键字查找固定标题
作用：保存三个关键字和标题，查询 D&E、WG21；查不到时返回 unknown reference。
知识点：
  - string_view 指向一直存在的字符串字面量，不另外复制文本。
  - 用固定 array 存三条记录，再逐条比较关键字。
  - 关键字匹配就返回对应标题，查不到时返回明确的缺失提示。
背景与标准：
  对应《A Tour of C++》第 3 版 §19.4（Bibliography）；原书第 271 页。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++17；默认按 C++23 验证。
*/

#include <cassert>

import std;

struct Reference { std::string_view key; std::string_view title; };

constexpr std::array references{
    Reference{"Stroustrup,1994", "The Design and Evolution of C++"},
    Reference{"Stroustrup,2020", "Thriving in a crowded and changing world: C++ 2006-2020"},
    Reference{"WG21", "The C++ Programming Language Standards Committee: Document Archive"}
};

// 逐条比较完整 key；匹配就返回一直存在的标题，查不到返回 unknown reference；返回文本不依赖 key 的寿命。
std::string_view title_for(std::string_view key)
{
    for (const auto& reference : references)
        if (reference.key == key) return reference.title;

    return "unknown reference";
}

int main()
{
    // 这个表只帮我们找到原书引用的标题，不检查网址现在能否打开，也不确认历史条目是否仍适用。
    assert(title_for("Stroustrup,1994") == "The Design and Evolution of C++");
    assert(title_for("missing") == "unknown reference");

    std::cout << "D&E: " << title_for("Stroustrup,1994") << '\n';
    std::cout << "WG21: " << title_for("WG21") << '\n';
}
