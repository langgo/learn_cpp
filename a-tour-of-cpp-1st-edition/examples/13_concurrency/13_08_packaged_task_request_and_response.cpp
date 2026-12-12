// 对应《A Tour of C++》§13.8（Advice）；原书第 151 页。
// 综合建议：按值请求、打包任务、future 取结果，分别管理任务与线程。

#include <cassert>
#include <future>
#include <iostream>
#include <string>
#include <thread>
#include <utility>

// 参数与返回值都是字符串值，任务不依赖调用方的可变字符串寿命或共享锁。
std::string request(std::string key) { return "reply:" + key; }

int main()
{
    // 函数签名给出输入、输出类型；包装器会捕获 request 的异常并保存到结果状态。
    std::packaged_task<std::string(std::string)> task{request};
    // 在转移任务前建立接收端；future 与随后线程里的任务仍连接同一状态。
    auto response = task.get_future();
    // std::move 允许把不可复制的任务句柄移入线程；请求字符串也由线程保存，不借用局部引用。
    std::thread worker{std::move(task), std::string{"item-7"}};
    // join 回收显式线程；即使 packaged_task 已使 future 就绪，也不能跳过这一步。
    worker.join();
    // get 取得回复或重新抛出任务异常，任务层的返回不要求调用者手动管理结果锁。
    const std::string value = response.get();
    assert(value == "reply:item-7");
    std::cout << value << '\n';
}
