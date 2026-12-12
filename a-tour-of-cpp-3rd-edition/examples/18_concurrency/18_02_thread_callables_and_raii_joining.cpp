// 对应《A Tour of C++》第 3 版 §18.2（Tasks and threads）；原书第 238 页。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20；默认按 C++23 验证。

#include <cassert>
import std;

void greet(std::string& text) { text = "Hello "; }
struct Greeting {
    std::string& text; // 借用结果对象；线程结束前对象必须存活。
    void operator()() const { text = "Parallel World!"; }
};
int main()
{
    std::string first;
    std::string second;
    // thread 启动函数；这里只有一个 thread，立即 join。
    std::thread first_worker{greet, std::ref(first)};
    first_worker.join();
    {
        // jthread 启动函数对象，析构时请求停止并等待结束。
        std::jthread second_worker{Greeting{second}};
    }
    assert(first == "Hello " && second == "Parallel World!");
    // 汇合后统一输出，不依赖线程调度次序。
    std::cout << first << second << '\n';
}
