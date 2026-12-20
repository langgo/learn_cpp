#include <iostream>
#include <execution>
#include <version>
#include <tuple>
#include <utility>
#include <thread>

int main() {
#if defined(__cpp_lib_senders)
    // 此处先描述成功操作链，尚未开始消费计算。
    auto operation = std::execution::just(21) | std::execution::then([](int value) {
                         return value * 2;
                     });
    // 等待会消费操作；先检查成功结果，再读取其中的值。
    auto result = std::this_thread::sync_wait(std::move(operation));
    if (result)
        std::cout << std::get<0>(*result) << "\n";
// 缺少标准发送者接口时只运行提示，整条操作链没有执行。
#else
    std::cout << "execution senders unavailable: standard branch not executed\n";
#endif
}
