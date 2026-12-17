/*
文件：examples/13_algorithms/13_06_execution_policies_and_constrained_sort.cpp
示例：约束排序范围并比较四种执行策略
作用：对 5、1、4、2、3 用四种执行策略分别排序，检查都得到同一升序结果；不能据此判断用了几个线程。
知识点：
  - 带策略的传统 sort 需要能随机访问，且 begin/end 的类型相同。
  - concept 和 requires 在编译时检查范围、元素和策略能否用于这个调用。
  - par 允许并行，但实现仍可以顺序运行，是否更快要测量。
  - 并行调用要避免数据竞争；非顺序调用中，互斥锁这类操作不安全，不能使用。
背景与标准：
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20。
  对应《A Tour of C++》第三版 §13.6，原书第 183—183 页。
*/

#include <cassert>

import std;

// 函数会把 range 改成升序；begin/end 要是同一类型，迭代器还要能直接跳到任意位置。
// 使用标准执行策略时，用户操作抛异常会调用 terminate 终止程序；申请空间失败仍可能抛出 bad_alloc。
template<class Policy, std::ranges::random_access_range R>
    requires std::is_execution_policy_v<std::remove_cvref_t<Policy>>
          && std::ranges::common_range<R>
          && std::sortable<std::ranges::iterator_t<R>>
void policy_sort(Policy&& policy, R& range)
{
    std::sort(std::forward<Policy>(policy), std::ranges::begin(range), std::ranges::end(range));
}

int main()
{
    const std::vector<int> input{5, 1, 4, 2, 3};
    auto sequential = input, parallel = input, unsequenced = input, both = input;
    policy_sort(std::execution::seq, sequential);

    // par 允许多个线程工作，但实现也可以只顺序执行；这里的数据量只适合检查排序结果。
    policy_sort(std::execution::par, parallel);
    policy_sort(std::execution::unseq, unsequenced);

    policy_sort(std::execution::par_unseq, both);

    assert(std::ranges::is_sorted(sequential));
    assert(parallel == sequential && unsequenced == sequential && both == sequential);

    // 四种结果应该一致；一致并不说明实现用了多个线程。
    for (std::size_t index = 0; index < parallel.size(); ++index)
        std::cout << (index == 0 ? "" : " ") << parallel[index];
    std::cout << "\nall four policy results agree\n";
}
