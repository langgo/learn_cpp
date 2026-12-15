/*
文件：examples/18_concurrency/18_02_thread_callables_and_raii_joining.cpp
示例：用函数和函数对象启动线程
作用：分别用 thread 和 jthread 写出两段问候文本；等线程结束后，由主线程把文本连起来输出。
知识点：
  - thread 仍可 join 时，销毁前要调用 join 或 detach。
  - jthread 析构时先请求停止，再 join；请求不会强行中断任务。
  - 工作线程写字符串时，主线程不能同时读取它；先等线程结束。
背景与标准：
  对应《A Tour of C++》第 3 版 §18.2（Tasks and threads）；原书第 238 页。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20；默认按 C++23 验证。
*/

#include <cassert>

import std;

// 修改传入的字符串，不负责释放它；调用结束前字符串必须还在，其他线程不能同时读写它。
void greet(std::string& text) { text = "Hello "; }

// 保存已有字符串的引用，不负责释放；写入结束前字符串必须还在，其他线程不能同时读写它。
struct Greeting {
    std::string& text;

    void operator()() const { text = "Parallel World!"; }
};

int main()
{
    std::string first;
    std::string second;

    // 用 thread 执行 greet，下一步就等待这个线程结束。
    std::thread first_worker{greet, std::ref(first)};

    // join 返回时 greet 所在线程已结束，主线程能读到它写入的 first。
    first_worker.join();
    {
        // jthread 执行函数对象；离开作用域时先请求停止，再等待线程结束。
        // 这个任务不检查 stop_token，停止请求不会打断字符串赋值；析构仍会等待它结束。
        std::jthread second_worker{Greeting{second}};
    }

    assert(first == "Hello " && second == "Parallel World!");

    // 先等线程结束，再由主线程输出两段文本，输出不受工作线程先后顺序影响。
    std::cout << first << second << '\n';
}
