/*
文件：examples/19_history_and_compatibility/19_02_07_cpp17_optional_variant_and_character_conversion.cpp
示例：解析完整整数，用 optional 和 variant 保存结果
作用：解析 42 和 42x；只接受完整的整数文本，把成功的 42 存进 variant 的 int 分支。
知识点：
  - from_chars 返回错误码和停止位置，必须同时检查这两项。
  - optional 有值说明得到完整整数，无值说明解析失败。
  - variant 同时只保存一种候选类型，get<int> 要求当前保存的是 int。
背景与标准：
  对应《A Tour of C++》第 3 版 §19.2.7（C++17 Standard-Library Components）；原书第 266 页。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++17；默认按 C++23 验证。
*/

#include <cassert>

import std;

// 读取传入的字符，不复制文本；只有整段文本成功转成 int 才返回值，否则返回 nullopt。
std::optional<int> parse(std::string_view text)
{
    int value = 0;
    const auto [end, error] = std::from_chars(text.data(), text.data() + text.size(), value);

    // 即使没有转换错误，也要确认 end 到达文本末尾；42x 只读完 42，所以本例拒绝它。
    if (error != std::errc{} || end != text.data() + text.size()) return std::nullopt;
    return value;
}

int main()
{
    auto value = parse("42");
    const auto invalid = parse("42x");
    if (!value) return 1; // 先确认 optional 有值，才能读取 *value。

    // 这里用 *value 创建 variant，选中的是 int 分支，所以后面可以调用 get<int>。
    std::variant<int, std::string_view> result{*value};

    assert(value && *value == 42 && !invalid && std::get<int>(result) == 42);

    std::cout << "parsed=" << std::get<int>(result) << " invalid=" << std::boolalpha
              << invalid.has_value() << '\n';
}
