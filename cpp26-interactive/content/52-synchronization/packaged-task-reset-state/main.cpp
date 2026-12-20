#include <iostream>
#include <future>

int main() {
    std::packaged_task<int()> task{[count = 0]() mutable {
        return ++count;
    }};
    auto first = task.get_future();
    task();

    // reset 新建结果状态，移动已有闭包，不重新初始化 count，也不执行任务。
    task.reset();
    auto second = task.get_future();
    task();

    // 第一个已就绪结果仍由旧 future 保存，第二个属于新共享状态。
    std::cout << first.get() << " " << second.get() << "\n";
}
