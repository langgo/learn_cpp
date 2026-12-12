// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20。
// 对应《A Tour of C++》第三版 §17.3.1；书页 229—230。
// 重点：真实执行策略、可重排归约和正确的 scan/transform 参数。
#include <cassert>
import std;

void print_values(const char* label, const std::vector<int>& values)
{
    std::cout << label;
    for (int value : values) std::cout << ' ' << value;
    std::cout << '\n';
}

int main()
{
    const std::vector<int> values{1, 2, 3, 4};
    // 整数和在本例范围内无溢出，重排不影响结果。
    const int ordinary = std::reduce(values.begin(), values.end());
    const int initialized = std::reduce(values.begin(), values.end(), 10);
    const int sequenced = std::reduce(std::execution::seq, values.begin(), values.end(), 0);
    const int unsequenced = std::reduce(std::execution::unseq, values.begin(), values.end(), 0);
    const int parallel = std::reduce(std::execution::par, values.begin(), values.end());
    const int combined = std::reduce(std::execution::par_unseq, values.begin(), values.end(), 0);
    assert(ordinary == 10 && initialized == 20 && sequenced == 10);
    assert(unsequenced == 10 && parallel == 10 && combined == 10);
    std::cout << "reduce=" << ordinary << " with init=" << initialized
              << " seq/unseq/par/par_unseq=" << sequenced << '/' << unsequenced
              << '/' << parallel << '/' << combined << '\n';
    // scan 保持输出位置的前缀含义，计算分组仍可变化。
    std::vector<int> exclusive(values.size()), inclusive(values.size());
#if defined(LEARN_CPP_HAS_PARALLEL_SCANS)
    // 仅在标准库确实实现四种并行 scan 时启用此分支。
    std::exclusive_scan(std::execution::par, values.begin(), values.end(), exclusive.begin(), 0);
    std::inclusive_scan(std::execution::par, values.begin(), values.end(), inclusive.begin());
    std::cout << "scan implementation: execution::par\n";
#else
    // 当前 libc++ 未实现并行 scan；这里实际演示无策略的标准重载。
    std::exclusive_scan(values.begin(), values.end(), exclusive.begin(), 0);
    std::inclusive_scan(values.begin(), values.end(), inclusive.begin());
    std::cout << "parallel scans unavailable: using no-policy standard scans\n";
#endif
    print_values("exclusive:", exclusive);
    print_values("inclusive:", inclusive);
    // 无共享状态的变换可供并行调用；运算不加锁、不做 I/O。
    const auto square = [](int value) { return value * value; };
    const int squared_sum = std::transform_reduce(std::execution::par,
        values.begin(), values.end(), 0, std::plus<int>{}, square);
    // 双范围重载默认将对应项相乘后求和；第二范围须足够长。
    const int dot = std::transform_reduce(std::execution::par,
        values.begin(), values.end(), values.begin(), 0);
    std::vector<int> transformed_exclusive(values.size()), transformed_inclusive(values.size());
#if defined(LEARN_CPP_HAS_PARALLEL_SCANS)
    std::transform_exclusive_scan(std::execution::par, values.begin(), values.end(),
        transformed_exclusive.begin(), 0, std::plus<int>{}, square);
    std::transform_inclusive_scan(std::execution::par, values.begin(), values.end(),
        transformed_inclusive.begin(), std::plus<int>{}, square, 0);
#else
    std::transform_exclusive_scan(values.begin(), values.end(),
        transformed_exclusive.begin(), 0, std::plus<int>{}, square);
    std::transform_inclusive_scan(values.begin(), values.end(),
        transformed_inclusive.begin(), std::plus<int>{}, square, 0);
#endif
    assert(squared_sum == 30 && dot == 30);
    assert(exclusive == std::vector<int>({0, 1, 3, 6}));
    assert(inclusive == std::vector<int>({1, 3, 6, 10}));
    assert(transformed_exclusive == std::vector<int>({0, 1, 5, 14}));
    assert(transformed_inclusive == std::vector<int>({1, 5, 14, 30}));
    std::cout << "squared sum=" << squared_sum << " dot=" << dot << '\n';
    print_values("transformed exclusive:", transformed_exclusive);
    print_values("transformed inclusive:", transformed_inclusive);
    // 大数据调用也保留相同前提；本例不把时间或实际线程数作为断言。
    const std::vector<int> large(10000, 1);
    const int large_sum = std::reduce(std::execution::par_unseq, large.begin(), large.end(), 0);
    assert(large_sum == 10000);
    std::cout << "large sum=" << large_sum << '\n';
}
