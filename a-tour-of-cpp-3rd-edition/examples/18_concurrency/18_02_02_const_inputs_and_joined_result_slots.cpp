// 对应《A Tour of C++》第 3 版 §18.2.2（Returning Results）；原书第 240 页。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20；默认按 C++23 验证。

#include <cassert>
import std;

void sum_values(const std::vector<int>& values, int* result)
{
    *result = std::accumulate(values.begin(), values.end(), 0);
}
class SumValues {
public:
    SumValues(const std::vector<int>& values, int* result)
        : values_{values}, result_{result} {}
    void operator()() const { sum_values(values_, result_); }
private:
    const std::vector<int>& values_;
    int* result_;
};
int main()
{
    const std::vector<int> first{1, 2, 3};
    const std::vector<int> second{4, 5};
    const std::vector<int> third{6, 7};
    int result1 = 0;
    int result2 = 0;
    int result3 = 0;
    {
        // const 输入与独立结果槽分别表示输入和输出。
        std::jthread worker1{sum_values, std::cref(first), &result1};
        std::jthread worker2{SumValues{second, &result2}};
        std::jthread worker3{[&] { sum_values(third, &result3); }};
    } // 等待全部结束后才能读取结果槽。
    assert(result1 == 6 && result2 == 9 && result3 == 13);
    std::cout << result1 << ' ' << result2 << ' ' << result3 << '\n';
}
