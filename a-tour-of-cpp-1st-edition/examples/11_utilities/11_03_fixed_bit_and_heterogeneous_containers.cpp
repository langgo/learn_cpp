// 对应《A Tour of C++》§11.3（Specialized Containers）；原书第 121 页。
// 重点：按元素形态和操作需求选择专用容器，避免假定统一存储模型。

#include <array>
#include <cassert>
#include <bitset>
#include <iostream>
#include <string>
#include <tuple>
#include <utility>
#include <valarray>
#include <vector>

int main()
{
    // array 直接包含连续元素，长度属于类型。
    std::array<int, 3> fixed{{1, 2, 3}};
    // bitset 用固定五位表示整数 5。
    std::bitset<5> flags{5};
    // vector<bool> 的非 const 元素访问返回代理，不是 bool&。
    std::vector<bool> bits(4, true);
    // pair 组合不同类型；string 自行管理字符。
    auto pair = std::make_pair(std::string{"id"}, 7);
    // tuple 不保证成员连续，不能用指针算术访问。
    auto tuple = std::make_tuple(std::string{"row"}, 2, 3.5);
    // valarray 提供数值运算，sum 归约整个数组。
    std::valarray<int> numbers{1, 2, 3};
    assert(fixed.size() == 3 && bits.size() == 4);
    assert(numbers.sum() == 6);
    std::cout << "fixed=" << fixed.size() << " bits=" << flags << '\n';
    std::cout << pair.first << '=' << pair.second << '\n';
    // get 用编译期下标选择成员；tuple_size 不描述布局。
    std::cout << std::get<0>(tuple) << " columns=" << std::tuple_size<decltype(tuple)>::value << '\n';
    std::cout << "numeric sum=" << numbers.sum() << '\n';
}
