/*
文件：examples/17_numerics/17_03_01_cpp20_execution_policies_and_numeric_scans.cpp
示例：按执行策略求和，并逐项生成累计结果
作用：对 1 到 4 用四种执行策略求和，计算平方和、点积与逐项累计结果，再对一万个 1 求和。
知识点：
  - reduce 可以换相加的顺序和分组；指定并行策略不保证会创建多少线程，也不保证更快。
  - exclusive_scan 输出当前项之前的结果，inclusive_scan 包含当前项；输出元素要先创建好。
  - 并行执行的函数不要共同修改数据，运算结果也不能超出类型范围。
  - 配置宏决定是否调用并行 scan；库不支持时，调用不带执行策略的标准函数。
背景与标准：
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20。
  对应《A Tour of C++》第三版 §17.3.1；书页 229—230。
  重点：使用实际执行策略，允许改变合并顺序，并检查 scan/transform 的参数。
*/

#include <cassert>

import std;

// 打印标签和传入的序列，不保存参数；label 的字符要在调用期间有效，并以空字符结尾。
void print_values(const char* label, const std::vector<int>& values)
{
    std::cout << label;
    for (int value : values) std::cout << ' ' << value;
    std::cout << '\n';
}

int main()
{
    const std::vector<int> values{1, 2, 3, 4};

    // 本例的整数和不会溢出，换一个相加顺序仍得到同样的结果。
    const int ordinary = std::reduce(values.begin(), values.end());
    const int initialized = std::reduce(values.begin(), values.end(), 10);

    // 即使指定 seq，reduce 仍可换相加分组；accumulate 才是按输入顺序逐项相加。
    const int sequenced = std::reduce(std::execution::seq, values.begin(), values.end(), 0);
    const int unsequenced = std::reduce(std::execution::unseq, values.begin(), values.end(), 0);

    // par 允许并行，也允许库视情况按顺序执行；结果相同不能说明用了多少线程。
    const int parallel = std::reduce(std::execution::par, values.begin(), values.end());
    const int combined = std::reduce(std::execution::par_unseq, values.begin(), values.end(), 0);

    assert(ordinary == 10 && initialized == 20 && sequenced == 10);
    assert(unsequenced == 10 && parallel == 10 && combined == 10);

    std::cout << "reduce=" << ordinary << " with init=" << initialized
              << " seq/unseq/par/par_unseq=" << sequenced << '/' << unsequenced
              << '/' << parallel << '/' << combined << '\n';

    // inclusive_scan 包含当前项，exclusive_scan 只算当前项之前的部分；内部计算都可能换分组。
    // 先创建输出元素；只用 reserve 预留内存还没有元素，不能直接从 begin() 写入。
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

    // 每次平方只使用自己的输入，没有共同修改的数据，也不加锁、不输出。
    const auto square = [](int value) { return value * value; };
    const int squared_sum = std::transform_reduce(std::execution::par,
        values.begin(), values.end(), 0, std::plus<int>{}, square);

    // 双范围版本把对应项相乘再相加；第二组数据必须够长。
    const int dot = std::transform_reduce(std::execution::par,
        values.begin(), values.end(), values.begin(), 0);

    // 先把各项平方，再分别计算包含和不包含当前项的累计结果；本例整数计算都不会溢出。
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

    // 数据量变大也要满足同样的计算要求；这里不检查耗时和实际线程数。
    const std::vector<int> large(10000, 1);
    const int large_sum = std::reduce(std::execution::par_unseq, large.begin(), large.end(), 0);

    assert(large_sum == 10000);

    std::cout << "large sum=" << large_sum << '\n';
}
