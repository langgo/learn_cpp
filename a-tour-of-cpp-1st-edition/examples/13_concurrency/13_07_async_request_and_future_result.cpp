// 对应《A Tour of C++》§13.7（Communicating Tasks）；原书第 147 页。
// 在任务层表达请求与结果；future 保证结果传递所需的同步，不自动保护任务执行期间的共享业务状态。

#include <cassert>
#include <future>
#include <iostream>
#include <string>

// 请求参数按值传入，返回一个新字符串；任务无需借用主线程的可变对象。
std::string lookup(int identifier)
{
    return "record-" + std::to_string(identifier);
}

int main()
{
    // launch::async 明确异步启动；不指定时实现还可选择延迟执行。
    // 保存 future，把启动任务和获取结果分开，不依赖临时 future 的析构时机。
    auto response = std::async(std::launch::async, lookup, 7);
    // get 等待结果共享状态就绪并取值；任务抛出的异常也会在这里重新抛出。
    // 普通 future 的 get 消费结果状态，不能把同一个 future 当成可反复读取的容器。
    const std::string result = response.get();
    // 验证请求与回复的对应关系，不假定某种线程池或线程调度实现。
    assert(result == "record-7");
    std::cout << result << '\n';
}
