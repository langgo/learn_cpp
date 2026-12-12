// 对应《A Tour of C++》§14.2.2（Standard-Library Components）；原书第 159 页。
// 用 C++11 新增的 unordered_map 和 tuple 配合已有 string/vector 完成计数。

#include <cassert>
#include <iostream>
#include <string>
#include <tuple>
#include <unordered_map>
#include <vector>

int main()
{
    const std::vector<std::string> words{"red", "blue", "red"};
    // 哈希容器不规定元素遍历顺序；输出不能依赖桶分布或迭代顺序。
    std::unordered_map<std::string, int> counts;
    // 下标在键不存在时插入值初始化的 int，也就是 0；随后递增，已有键则累加。
    for (const auto& word : words) ++counts[word];
    // at 查询确定的键，缺键会抛异常而非自动插入；make_tuple 把这两个计数按值保存。
    const auto summary = std::make_tuple(counts.at("red"), counts.at("blue"));
    // get 的位置是在编译期确定的模板实参；检查确定键的计数，不检查哈希表的内部布局。
    assert(std::get<0>(summary) == 2 && std::get<1>(summary) == 1);
    // 按明确的 red/blue 次序输出，即使哈希实现或扩容策略变化，教学结果也可核对。
    std::cout << "red=" << std::get<0>(summary)
              << " blue=" << std::get<1>(summary) << '\n';
}
