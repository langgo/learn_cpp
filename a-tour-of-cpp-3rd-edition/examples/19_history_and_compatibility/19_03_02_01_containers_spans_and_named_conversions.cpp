// 对应《A Tour of C++》第 3 版 §19.3.2.1（Style Problems）；原书第 269 页。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20；默认按 C++23 验证。

#include <cassert>
import std;

constexpr int kScale = 2; // 具备类型和作用域的常量，取代文本替换宏。
int sum(std::span<const int> values)
{
    int total = 0;
    for (int value : values) total += value;
    return total;
}
int main()
{
    std::vector<int> values;
    values.reserve(3); // 仅准备容量；push_back 才增加元素数量。
    for (int value : {1, 2, 3}) values.push_back(value * kScale);
    std::string name = "original";
    std::string copy = name; // 字符串复制不需要 strcpy 及手工容量计算。
    copy += " copy";
    const int total = sum(values);
    const auto size = static_cast<int>(values.size()); // 已知本例的元素数量在 int 的表示范围内。
    assert(total == 12 && size == 3 && name == "original" && copy == "original copy");
    std::cout << copy << " size=" << size << " sum=" << total << '\n';
}
