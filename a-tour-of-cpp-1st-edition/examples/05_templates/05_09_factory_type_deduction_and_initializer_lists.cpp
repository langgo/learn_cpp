// 对应《A Tour of C++》§5.9，原书第 68—69 页。
// 来源说明：补充示例：原书 Advice 没有工厂或求和程序，本代码应用参数推导与同类列表建议。
// 学习重点：函数模板推导类模板参数，同类实参优先用初始化列表。
// 最低标准：C++11。用函数模板推导类模板参数；同类数据用初始化列表。
#include <algorithm>
#include <cassert>
#include <initializer_list>
#include <iostream>
#include <numeric>
#include <vector>

// 先把判定操作表达为有名称的策略对象，状态随对象传递，算法不依赖外部全局阈值。
template<typename T>
class LessThan {
public:
    explicit LessThan(T value) : value_(value) {}
    bool operator()(const T& value) const { return value < value_; }
private:
    T value_;
};

// C++11 通过函数实参推导 T，再构造相应类模板实例；这不是 C++17 才加入的类模板实参推导。
template<typename T>
LessThan<T> make_less_than(T value)
{
    return LessThan<T>{value};
}

// 同类整数用 initializer_list 表达；它是对只读元素的视图，本例不把其元素引用保留到调用之后。
int total(std::initializer_list<int> values)
{
    // 初值 0 决定用 int 累加，本例的和在其表示范围内；通用代码仍须选择范围足够的累加类型。
    return std::accumulate(values.begin(), values.end(), 0);
}

int main()
{
    const std::vector<int> numbers{1, 2, 3, 4};
    // 工厂函数从 3 推导出 int，无需在调用处重复写 LessThan<int>。
    const auto predicate = make_less_than(3);
    // 标准算法接收函数对象决定哪些元素符合条件，不需要为每个阈值重写遍历。
    const auto count = std::count_if(numbers.begin(), numbers.end(), predicate);
    // 断言验证策略只计入 1、2 两项，并检查同类列表求和为 6，分别落实原书的两条建议。
    assert(count == 2 && total({1, 2, 3}) == 6);
    std::cout << "below 3=" << count << '\n';
    std::cout << "homogeneous sum=" << total({1, 2, 3}) << '\n';
}
