/*
文件：examples/15_pointers_and_value_containers/15_03_04_tuple_binding_and_compile_time_traversal.cpp
示例：tuple 中的不同类型、复制绑定与引用绑定
作用：创建包含鱼名、数量和价格的元组，分别修改副本中的鱼名和原元组中的数量，打印空元组及记录，再从 pair 构造二元素 tuple。
知识点：
  - get 的下标在编译时就要确定；按类型取元素时，这个类型只能出现一次。
  - auto 绑定会复制元组，auto& 绑定则直接使用原元组的成员。
  - if constexpr 在没有下一项时结束递归，不再编译越界的 get 调用。
背景与标准：
  对应《A Tour of C++》第 3 版 §15.3.4（tuple）；书页 207。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++17。
*/

#include <cassert>

import std;

// 从编译时确定的 Index 开始打印；要打印的元素必须能用 cout << 输出。
// 只读取传入的元组，不保存引用；Index 大于或等于元素个数时，不打印任何元素。
template<std::size_t Index = 0, typename... Types>
void print_tuple(const std::tuple<Types...>& values)
{
    // 没有这一项时，if constexpr 不编译分支里的代码，因此不会生成越界的 get<Index>。
    if constexpr (Index < sizeof...(Types)) {
        if constexpr (Index != 0) std::cout << ' ';
        std::cout << std::get<Index>(values); // 索引在编译期确定。
        print_tuple<Index + 1>(values);
    }
}

int main()
{
    std::tuple<> empty{};
    auto catch_today = std::make_tuple(std::string{"Herring"}, 10, 1.23);
    std::get<std::string>(catch_today) = "Tuna"; // 按类型访问要求该类型只出现一次。
    auto [fish, count, price] = catch_today;
    fish = "Sea Bass"; // fish 来自元组副本，修改它不会改动原 tuple。
    auto& [original_fish, original_count, original_price] = catch_today;

    // 给 original_count 赋值会直接修改原元组；先前复制出来的 count 仍是 10。
    original_count = 7;

    assert(std::get<0>(catch_today) == "Tuna" && count == 10);

    print_tuple(empty);
    print_tuple(catch_today);

    std::cout << '\n';

    std::tuple<int, int> converted{std::pair{1, 2}};

    assert(std::get<1>(converted) == 2);

    std::cout << "copy=" << fish << " price=" << price << " original=" << original_fish
              << " price=" << original_price << '\n';
}
