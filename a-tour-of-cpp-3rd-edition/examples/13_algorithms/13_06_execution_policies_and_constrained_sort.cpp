// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20。
// 对应《A Tour of C++》第三版 §13.6，原书第 183—183 页。
#include <cassert>
import std;

template<class Policy, std::ranges::random_access_range R>
    requires std::is_execution_policy_v<std::remove_cvref_t<Policy>>
          && std::ranges::common_range<R>
          && std::sortable<std::ranges::iterator_t<R>>
void policy_sort(Policy&& policy, R& range)
{
    // 传统策略重载需要同型首尾迭代器及随机访问能力。
    std::sort(std::forward<Policy>(policy), std::ranges::begin(range), std::ranges::end(range));
}

int main()
{
    const std::vector<int> input{5, 1, 4, 2, 3};
    auto sequential = input, parallel = input, unsequenced = input, both = input;
    policy_sort(std::execution::seq, sequential);
    policy_sort(std::execution::par, parallel);
    policy_sort(std::execution::unseq, unsequenced);
    policy_sort(std::execution::par_unseq, both);
    assert(std::ranges::is_sorted(sequential));
    assert(parallel == sequential && unsequenced == sequential && both == sequential);
    // 结果不依赖执行顺序，也不据此推断实际使用多个线程。
    for (std::size_t index = 0; index < parallel.size(); ++index)
        std::cout << (index == 0 ? "" : " ") << parallel[index];
    std::cout << "\nall four policy results agree\n";
}
