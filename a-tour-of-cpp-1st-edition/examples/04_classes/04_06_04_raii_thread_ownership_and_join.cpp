// 对应《A Tour of C++》§4.6.4，资源管理；原书第 54 页。
// 来源说明：线程安全补全：原书用全局线程集合与一万元素；本代码以局部线程组补连接与异常清理。
// RAII 线程组接管不可复制的线程资源，通过连接保证异常清理与结果可见。
// 最低所需标准：C++11。
#include <cassert>
#include <iostream>
#include <thread>
#include <utility>
#include <vector>

class ThreadGroup {
public:
    ThreadGroup() = default;
    // 线程资源不能被逐成员复制；明确禁止复制也避免多个拥有者尝试连接同一线程。
    ThreadGroup(const ThreadGroup&) = delete;
    ThreadGroup& operator=(const ThreadGroup&) = delete;
    // 作用域结束或异常展开都连接已接管的线程；std::thread 自身不会自动 join。
    // 本例线程组在创建者主线程中销毁，线程只由它连接，避免重复连接或自己连接自己。
    ~ThreadGroup() {
        for (auto& worker : workers_) {
            // 可连接线程析构会 terminate，所以先 join；成功连接后，工作线程的完成与调用线程建立同步关系。
            if (worker.joinable()) { worker.join(); }
        }
    }
    // 按值参数通过移动取得线程句柄，不复制并发活动；具名参数表达式仍是左值。
    void add(std::thread worker) {
        try {
            // 再移动句柄进容器。vector 分配可能失败，所以加入过程也需要清理策略。
            workers_.push_back(std::move(worker));
        } catch (...) {
            // 插入失败时由仍持有句柄的局部 worker 连接，避免它以 joinable 状态析构。
            if (worker.joinable()) { worker.join(); }
            // 完成局部清理后重抛原异常，调用者仍能获知加入线程失败。
            throw;
        }
    }
private:
    std::vector<std::thread> workers_;
};

std::vector<double> initialize(int& completed) {
    ThreadGroup workers;
    // 捕获计数槽引用，主线程在连接之前不读写它；该槽在整个线程活动期间存活。
    std::thread heartbeat{[&completed] { ++completed; }};
    // 将线程资源转入作用域拥有者；成功后局部 heartbeat 不再拥有这个执行线程。
    workers.add(std::move(heartbeat));
    // 元素分配若失败，线程组仍在栈展开时连接已启动线程，资源管理覆盖异常路径。
    std::vector<double> values(3, 777);
    // 按值返回允许拷贝省略或移动；离开函数时线程组析构会在调用者继续之前完成连接。
    return values;
}

int main() {
    int completed = 0;
    const auto values = initialize(completed);
    // 连接已经完成，此时读取计数得到同步后的结果；输出不依赖调度顺序。
    assert(completed == 1 && values.size() == 3);
    std::cout << "completed=" << completed << '\n';
    std::cout << "values=";
    for (double value : values) { std::cout << ' ' << value; }
    std::cout << '\n';
}
