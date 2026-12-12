// 对应《A Tour of C++》第三版 §6.3；书内第 78 页。
// 教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20。。
#include <cassert>
import std;

std::vector<int> initialize(std::vector<std::jthread>& workers, int& heartbeat, std::mutex& mutex) {
    std::jthread worker{[&heartbeat, &mutex] {
        std::lock_guard<std::mutex> lock{mutex}; // 持有区间结束时自动解锁。
        heartbeat = 1;
    }};
    workers.push_back(std::move(worker)); // 线程句柄不能复制，转移给容器。
    return std::vector<int>(4, 777); // 返回值的资源由容器管理。
}

int main() {
    int heartbeat = 0;
    std::mutex mutex;
    auto object = std::make_unique<int>(42);
    std::vector<int> values;
    {
        std::vector<std::jthread> workers;
        values = initialize(workers, heartbeat, mutex);
    } // jthread 自动汇合；同步完成后才读 heartbeat。
    assert(heartbeat == 1 && values.size() == 4 && *object == 42);
    for (int value : values) { assert(value == 777); }
    std::cout << "heartbeat=" << heartbeat << ", values=" << values.size() << " x " << values[0] << '\n';
    std::cout << "owned object=" << *object << '\n';
}
