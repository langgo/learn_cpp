/*
文件：examples/13_algorithms/13_04_predicate_object_lambda_and_map_values.cpp
示例：用函数对象与 lambda 查找映射值
作用：在 alpha=10、beta=50、gamma=100 中找首个大于 42 的值，用函数对象和 lambda 都找到 beta；阈值 200 时找不到。
知识点：
  - 函数对象用成员保存阈值，lambda 用值捕获保存阈值。
  - find_if 按遍历顺序返回首个符合条件的条目，找不到就返回 end。
  - map 的键是 const，检查条目时用引用读取，不复制或修改键值。
背景与标准：
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20。
  对应《A Tour of C++》第三版 §13.4，原书第 181—181 页。
*/

#include <cassert>

import std;

// 保存 threshold，用它检查条目的值是否更大；不修改条目的姓名或整数。
struct GreaterThan {
    int threshold;

    // 参数类型和 map 的实际条目一致；用引用读取，不复制姓名字符串。
    bool operator()(const std::pair<const std::string, int>& entry) const
    {
        return entry.second > threshold;
    }
};

int main()
{
    const std::map<std::string, int> values{{"alpha", 10}, {"beta", 50}, {"gamma", 100}};

    // map 按姓名顺序遍历，beta 是首个值大于 42 的条目；这不表示整数值已经排序。
    const auto object_result = std::ranges::find_if(values, GreaterThan{42});
    const int threshold = 42;
    const auto lambda_result = std::ranges::find_if(values, [threshold](const auto& entry) {
        return entry.second > threshold;
    });

    assert(object_result != values.end() && object_result == lambda_result);

    // 先确认确实找到条目，再用 -> 读取姓名和整数。
    std::cout << object_result->first << ": " << object_result->second << '\n';

    assert(std::ranges::find_if(values, GreaterThan{200}) == values.end());

    std::cout << "missing threshold found=false\n";
}
