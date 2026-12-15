/*
文件：examples/15_pointers_and_value_containers/15_03_homogeneous_heterogeneous_and_bit_storage.cpp
示例：同一种类型的数组、不同类型的记录和位访问
作用：并列创建 array、pair、tuple、bitset 和 vector<bool>，通过代理写位，并将数值数组逐项加倍。
知识点：
  - array 中所有元素类型相同；pair 和 tuple 可以把不同类型的值放在一起。
  - 修改 vector<bool> 的一位时，拿到的是负责读写该位的代理对象，不是普通 bool&。
  - valarray 乘以一个数时会逐项相乘，可以把所有结果保存到另一个数组。
背景与标准：
  对应《A Tour of C++》第 3 版 §15.3（Containers）；书页 201。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++14。
*/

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

    // proxy 仍指向 dynamic_flags 的第二位；给它赋值会改动容器，不是只改一份 bool 副本。
    proxy = true;
    std::valarray<int> numbers{1, 2, 3};

    // 把结果保存到新的 valarray doubled 中，后续读取不再依赖临时计算对象。
    std::valarray<int> doubled = numbers * 2; // valarray 提供数值运算。

    assert(dynamic_flags[1] && doubled.sum() == 12);

    std::cout << named.first << '=' << values.size()
              << " tuple=" << std::get<0>(record) << " flags=" << flags
              << " numeric=" << doubled.sum() << '\n';
}
