// 对应《A Tour of C++》第 3 版 §15.4（Alternatives）；书页 208。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++17。。
#include <cassert>
import std;
int main()
{
    std::variant<int, std::string> closed{std::string{"ready"}};
    std::optional<int> maybe; // 没有值是类型明确定义的状态。
    std::any open{3.5}; // 候选类型没有预先列出，但保存类型信息。
    assert(std::holds_alternative<std::string>(closed) && !maybe && open.has_value());
    std::cout << "variant=" << std::get<std::string>(closed)
              << " optional=" << maybe.has_value()
              << " any=" << std::any_cast<double>(open) << '\n';
}
