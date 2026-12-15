/*
文件：examples/07_templates/07_04_traits_aliases_and_compile_time_dispatch.cpp
示例：表达式特征、别名与编译期接口选择
作用：查询容器和标量是否具有 size 接口，再分别返回容器大小或标量大小 1。
知识点：
  - requires 在编译时检查能否调用 size()，把检查结果保存为 true 或 false。
  - 变量模板保存每个类型的查询结果，别名模板复用容器类型。
  - if constexpr 只为这个类型生成选中的依赖分支，不要求被排除的分支适用于它。
背景与标准：
  对应《A Tour of C++》第三版 §7.4，书第 99 页起。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20；主题：模板机制。
*/

#include <cassert>

import std;

template<typename T>
using Values = std::vector<T>;

template<typename T>
constexpr bool kHasSize = requires(const T& value) {
    // 不仅要求 size() 存在，还要求结果能转为 size_t；此检查不会真的调用函数。
    { value.size() } -> std::convertible_to<std::size_t>;
};

// const 对象有 size() 且结果能转为 size_t 时，就返回它；否则把对象当作一个值，返回 1。
template<typename T>
std::size_t extent(const T& value)
{
    // kHasSize<T> 为 true 时，才为这个类型生成调用 size() 的分支。
    if constexpr (kHasSize<T>) return static_cast<std::size_t>(value.size());

    else return 1;
}

int main()
{
    Values<int> values{2, 4, 6};

    static_assert(kHasSize<Values<int>> && !kHasSize<int>);

    const auto vector_extent = extent(values);
    const auto scalar_extent = extent(9);

    assert(vector_extent == 3 && scalar_extent == 1);

    std::cout << vector_extent << ' ' << scalar_extent << '\n';
}
