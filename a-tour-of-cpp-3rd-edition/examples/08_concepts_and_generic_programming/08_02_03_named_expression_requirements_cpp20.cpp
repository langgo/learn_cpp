/*
文件：examples/08_concepts_and_generic_programming/08_02_03_named_expression_requirements_cpp20.cpp
示例：简单表达式要求与完整偏移接口
作用：比较不完整类型对两组概念的满足情况，并用有效指针执行偏移。
知识点：
  - 写 position[distance] 只检查这条表达式能否编译，不检查它返回哪种类型。
  - 复合要求可约束 += 返回引用及 + 返回值的类型。
  - 算法接口的约束应覆盖函数体实际使用的操作。
背景与标准：
  对应《A Tour of C++》第三版 §8.2.3，书第 106 页起。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20；主题：有效代码。
*/

#include <cassert>

import std;

template<typename Iter>
concept IndexAndAdd = requires(Iter position, int distance) {
    // 这里只检查能不能写下标表达式，不检查返回类型，也不能证明它符合迭代器的全部规则。
    position[distance];
    position + distance;
};

template<typename Iter>
concept Offsettable = IndexAndAdd<Iter> && requires(Iter& position, int distance) {
    // same_as<Iter&> 要求 += 的结果必须正好是 Iter&，不能只要求它能转换成这个类型。
    { position += distance } -> std::same_as<Iter&>;
    { position + distance } -> std::same_as<Iter>;
};

// 仅实现 [] 与 +：通过 IndexAndAdd，但不满足 Offsettable 或标准随机访问迭代器概念。
struct IncompleteOffset {
    int operator[](int) const { return 0; }
    IncompleteOffset operator+(int) const { return {}; }

};

// 移动后的位置必须还在同一个序列的有效范围内；概念只检查类型，不知道当前指向哪里。
template<std::random_access_iterator Iter>
void advance_position(Iter& position, std::iter_difference_t<Iter> distance)
{
    // 实际前进使用 +=，因此仅具备下标和 + 的类型不足以支持这个函数体。
    position += distance;
}

int main()
{
    static_assert(IndexAndAdd<IncompleteOffset>);
    static_assert(!Offsettable<IncompleteOffset>);
    static_assert(Offsettable<int*>);

    int values[]{4, 5, 6};
    int* position = values;
    advance_position(position, 2);

    assert(*position == 6);

    std::cout << "weak=true complete=false\n";
    std::cout << "advanced=" << *position << '\n';
}
