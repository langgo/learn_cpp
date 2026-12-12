// 对应《A Tour of C++》§14.2.1（Language Features）；原书第 158 页。
// 把 C++11 强类型枚举、列表初始化、lambda、类型推导与范围循环组成筛选任务。

#include <algorithm>
#include <cassert>
#include <iostream>
#include <vector>

// 枚举成员位于 State 的作用域，不会隐式变成整数或与其他枚举混用。
enum class State { ready, waiting };

struct Job {
    int identifier;
    State state;
};

int main()
{
    // 外层初始化容器，内层分别初始化 Job 的标识与枚举状态；输入在筛选中保持只读。
    const std::vector<Job> jobs{{1, State::ready}, {2, State::waiting}, {3, State::ready}};
    std::vector<int> ready;
    // [] 表示无捕获；lambda 用 const 引用检查一个 Job，不复制或修改输入。
    const auto is_ready = [](const Job& job) { return job.state == State::ready; };
    // 范围 for 借用各个 Job；只复制满足条件的整数标识到另一个容器。
    for (const auto& job : jobs)
        if (is_ready(job)) ready.push_back(job.identifier);
    // 检查筛选结果及保留的原遍历顺序，同时展示这些语言设施如何配合完成任务。
    assert((ready == std::vector<int>{1, 3}));
    std::cout << "ready:";
    for (int identifier : ready) std::cout << ' ' << identifier;
    std::cout << '\n';
}
