// 对应《A Tour of C++》第 3 版 §19.4（Bibliography）；原书第 271 页。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++17；默认按 C++23 验证。

#include <cassert>
import std;

struct Reference { std::string_view key; std::string_view title; };
constexpr std::array references{
    Reference{"Stroustrup,1994", "The Design and Evolution of C++"},
    Reference{"Stroustrup,2020", "Thriving in a crowded and changing world: C++ 2006-2020"},
    Reference{"WG21", "The C++ Programming Language Standards Committee: Document Archive"}
};
std::string_view title_for(std::string_view key)
{
    for (const auto& reference : references)
        if (reference.key == key) return reference.title;
    return "unknown reference";
}
int main()
{
    // 索引只用于定位原书资料，不能据此确认网络链接可达或历史条目仍然有效。
    assert(title_for("Stroustrup,1994") == "The Design and Evolution of C++");
    assert(title_for("missing") == "unknown reference");
    std::cout << "D&E: " << title_for("Stroustrup,1994") << '\n';
    std::cout << "WG21: " << title_for("WG21") << '\n';
}
