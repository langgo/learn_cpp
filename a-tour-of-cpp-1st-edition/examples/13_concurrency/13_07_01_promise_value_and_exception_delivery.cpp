// 对应《A Tour of C++》§13.7.1（future and promise）；原书第 147 页。
// promise 写入值或异常，future 读取；显式 thread 仍须单独回收。

#include <cassert>
#include <exception>
#include <future>
#include <iostream>
#include <stdexcept>
#include <thread>

void run_request(bool fail)
{
    // promise 与 get_future 返回的 future 连接同一个结果共享状态；每次请求只提交一次结果。
    std::promise<int> promise;
    auto result = promise.get_future();
    // promise 按引用捕获且活到 join 后；fail 按值捕获，为任务保存独立输入。
    std::thread worker{[&promise, fail] {
        try {
            if (fail) throw std::runtime_error{"request failed"};
            // 成功路径写入一个值并使共享状态就绪，不需要调用方另加结果互斥量。
            promise.set_value(42);
        } catch (...) {
            // 任务入口内捕获异常；异常若直接逃出普通 thread 的入口，会导致 terminate。
            // current_exception 保存异常的 exception_ptr，交给共享状态。
            // 异常对象的寿命因此覆盖接收端的 get。
            promise.set_exception(std::current_exception());
        }
    }};
    // 先 join 回收显式线程，再调用可能抛异常的 get；future 就绪不能替代 thread 的 join。
    worker.join();
    try {
        // get 返回值，或重新抛出发送端保存的异常；普通 future 只取这一次。
        const int value = result.get();
        assert(value == 42 && !fail);
        std::cout << "value=" << value << '\n';
    } catch (const std::runtime_error& error) {
        // 接收线程处理重新抛出的原异常类型，区别于发送任务内部的 catch。
        assert(fail);
        std::cout << "error=" << error.what() << '\n';
    }
}

int main()
{
    // 分别覆盖成功与失败路径，不用线程调度或等待时间判断异常是否传到。
    run_request(false);
    run_request(true);
}
