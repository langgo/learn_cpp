/*
文件：examples/19_history_and_compatibility/19_01_user_defined_types_and_standard_algorithms.cpp
示例：给 Reading 提供比较规则，再用 sort 排序
作用：构造值为 3、1、2 的 Reading，按 value 排序，检查最小值为 1、最大值为 3。
知识点：
  - Reading 用成员函数提供数值，算法不直接访问私有成员。
  - 把比较函数交给 sort，就能对自己定义的类型排序。
  - 比较函数使用整数小于关系；三个数不同，不需要规定相等元素的先后顺序。
背景与标准：
  对应《A Tour of C++》第 3 版 §19.1（History）；原书第 255 页。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11；默认按 C++23 验证。
*/

#include <cassert>

import std;

class Reading {
public:
    // explicit 不允许把 int 自动转成 Reading；仍可写 Reading{3} 显式创建对象。
    explicit Reading(int value) : value_{value} {}

    int value() const { return value_; }

private:
    int value_;
};

int main()
{
    std::vector<Reading> readings{Reading{3}, Reading{1}, Reading{2}};

    // 比较函数只读取两个 Reading 的数值，按整数小于关系比较；这个关系满足严格弱序，sort 即可排序。
    std::sort(readings.begin(), readings.end(), [](const Reading& left, const Reading& right) {
        return left.value() < right.value();
    });

    assert(readings.front().value() == 1 && readings.back().value() == 3);

    for (const auto& reading : readings) std::cout << reading.value() << ' ';
    std::cout << '\n';
}
