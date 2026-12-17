/*
文件：examples/06_essential_operations/06_05_01_spaceship_default_custom_and_partial_order.cpp
示例：默认、手写与浮点部分序的三路比较
作用：验证键的逐项比较、自定义等级比较、字符串前缀比较和 NaN 的无序结果。
知识点：
  - 默认 <=> 先比较 group，再比较 item；编译器还会声明对应的 ==。
  - 手写 <=> 可以供 <、> 等关系比较使用，但不会自动补出 ==。
  - 浮点比较返回 partial_ordering，NaN 与普通数值可能无序。
背景与标准：
  对应《A Tour of C++》第三版 §6.5.1；书内第 81 页。
  教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20。
*/

#include <cassert>

import std;

struct Key {
    int group;
    int item;

    // 按成员声明顺序比较，遇到差异就停止；编译器还会声明默认的 ==。
    auto operator<=>(const Key&) const = default;
};

struct Rank {
    int value;

    std::strong_ordering operator<=>(const Rank& other) const noexcept {
        return value <=> other.value; // 比较本对象的 value 与 other.value，方向不能颠倒。
    }

    // 手写的 <=> 不会自动生成 ==，因此 Rank 单独定义相等规则。
    bool operator==(const Rank& other) const noexcept { return value == other.value; }
};

int main() {
    const Key first{1, 9};
    const Key copy = first;

    // 先比较 group；group 不同时，item 不会改变比较结果。
    const Key later{2, 0};

    assert(first == copy && first <= copy && first < later && later > first);
    assert(!(first != copy) && later >= first);

    const Rank low{1};
    const Rank high{2};

    assert(low < high && low != high && (low <=> high) < 0);

    std::cout << "default less=" << std::boolalpha << (first < later)
              << ", custom less=" << (low < high) << '\n';

    const std::string longer = "asdfghjkl";
    const std::string prefix = "asdfghjk";

    assert(longer != prefix && longer > prefix);

    std::cout << "string equal=" << (longer == prefix) << ", three-way equal=" << ((longer <=> prefix) == 0) << '\n';

    // NaN 与 1.0 比较得到无序结果，既不是相等，也不是小于或大于。
    const double nan = std::numeric_limits<double>::quiet_NaN();

    assert((nan <=> 1.0) == std::partial_ordering::unordered);

    std::cout << "nan unordered=" << ((nan <=> 1.0) == std::partial_ordering::unordered) << '\n';
}
