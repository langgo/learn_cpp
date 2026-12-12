// 对应《A Tour of C++》第 3 版 §15.3（Containers）；书页 201。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++14。。
#include <cassert>
import std;
int main()
{
    std::array<int, 3> values{1, 2, 3};
    std::pair<std::string, int> named{"items", 3};
    auto record = std::make_tuple(std::string{"fish"}, 2, 7);
    std::bitset<5> flags{0b10101};
    std::vector<bool> dynamic_flags(5);
    auto proxy = dynamic_flags[1]; // 这是代理对象，不是 bool&。
    proxy = true;
    std::valarray<int> numbers{1, 2, 3};
    std::valarray<int> doubled = numbers * 2; // valarray 提供数值运算。
    assert(dynamic_flags[1] && doubled.sum() == 12);
    std::cout << named.first << '=' << values.size()
              << " tuple=" << std::get<0>(record) << " flags=" << flags
              << " numeric=" << doubled.sum() << '\n';
}
