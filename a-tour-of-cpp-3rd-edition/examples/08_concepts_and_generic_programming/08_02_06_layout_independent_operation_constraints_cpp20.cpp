/*
文件：examples/08_concepts_and_generic_programming/08_02_06_layout_independent_operation_constraints_cpp20.cpp
示例：按操作约束类型而不依赖对象布局
作用：用同一 extent 接口读取动态 vector 和固定 array 的元素数量。
知识点：
  - Sized 只检查 const 对象能否调用 size()，以及结果能否转成 size_t。
  - 传入 vector 与 array 会分别生成对应函数，约束只检查它们是否提供所需操作。
  - 接口复用无需公共基类，也不要求容器内存布局一致。
背景与标准：
  对应《A Tour of C++》第三版 §8.2.6，书第 111 页起。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20；主题：概念与类型。
*/

#include <cassert>

import std;

// 检查能否对 const 对象调用 size()，以及结果能否转成 size_t；不规定对象内部怎样存储数据。
template<typename T>
concept Sized = requires(const T& object) {
    { object.size() } -> std::convertible_to<std::size_t>;
};

// 调用对象自己的 size() 并返回 size_t 结果，不需要知道对象内部怎样存储。
std::size_t extent(const Sized auto& object)
{
    return static_cast<std::size_t>(object.size());
}

int main()
{
    std::vector<int> dynamic{1, 2};
    std::array<int, 3> fixed{1, 2, 3};
    const auto dynamic_size = extent(dynamic);

    // array 与 vector 不靠继承共享接口，分别实例化后都调用自己的 size()。
    const auto fixed_size = extent(fixed);

    assert(dynamic_size == 2 && fixed_size == 3);

    std::cout << dynamic_size << ' ' << fixed_size << '\n';
}
