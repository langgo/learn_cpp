/*
文件：examples/16_utilities/16_08_return_exception_and_exit_cleanup.cpp
示例：比较正常返回、异常处理与不同退出入口的清理
作用：默认捕获错误后正常返回；可按参数改为 exit、quick_exit、terminate 或 abort，观察对应处理函数和自动对象清理。
知识点：
  - main 正常返回时先析构局部对象，再执行正常退出时注册的处理函数。
  - exit 不析构正在执行的函数里的局部对象；quick_exit 只执行专门注册的处理函数。
  - terminate 调用终止处理函数；本例在该处理函数里调用 _Exit(3) 立即结束进程。
背景与标准：
  对应《A Tour of C++》第 3 版 §16.8（Exiting a Program）；书页 225。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11。
*/

#include <cassert>
#include <cstdlib>

import std;

// 析构时打印一行，用来观察局部对象何时被清理；是否析构仍由退出方式决定。
struct Cleanup {
    ~Cleanup() { std::cout << "automatic cleanup\n"; }
};

// 注册给 atexit，在正常退出时调用；它不负责析构当前函数的局部对象。
void registered_cleanup() { std::cout << "atexit cleanup\n"; }

// 注册给 at_quick_exit，在快速退出时调用；输出后立即刷新流。
void quick_cleanup() { std::cout << "quick cleanup\n" << std::flush; }

// 参数有效时返回 0，否则返回错误码 1，由调用者决定是否继续。
int recoverable(bool valid) { return valid ? 0 : 1; }

// valid 为 false 时抛 runtime_error，true 时正常返回。
void exceptional(bool valid)
{
    if (!valid) throw std::runtime_error{"invalid"};
}

int main(int argc, char* argv[])
{
    Cleanup cleanup;

    // 注册的退出函数和局部对象析构分别处理；直接调用 exit 仍会执行这个回调。
    const int registration = std::atexit(registered_cleanup);
    if (registration != 0) return 2;
    if (argc > 1 && std::string{argv[1]} == "exit") {
        std::cout << "calling exit\n" << std::flush;
        std::exit(EXIT_SUCCESS); // 不析构当前函数的局部对象。
    }

    if (argc > 1 && std::string{argv[1]} == "quick_exit") {
        // quick_exit 只调用它自己的注册函数，不调用上面的 atexit 回调，也不析构这里的 Cleanup。
        const int quick_registration = std::at_quick_exit(quick_cleanup);
        if (quick_registration != 0) return 2;
        std::cout << "calling quick_exit\n" << std::flush;
        std::quick_exit(EXIT_SUCCESS); // 只调用 at_quick_exit 注册的函数。
    }

    if (argc > 1 && std::string{argv[1]} == "terminate") {
        std::set_terminate([] {
            std::cout << "terminate handler\n" << std::flush;
            std::_Exit(3); // 本例的终止处理函数，不触发默认 abort。
        });
        std::terminate();
    }

    if (argc > 1 && std::string{argv[1]} == "abort") std::abort();

    // 默认路径由调用方检查返回码，再捕获异常，因此可继续到正常返回。
    assert(recoverable(false) == 1);

    try {
        exceptional(false);
        return 1;
    } catch (const std::runtime_error&) {
        std::cout << "exception caught\n";
    }

    std::cout << "returning normally\n";

    return EXIT_SUCCESS; // 从 main 返回，先析构局部对象，再执行正常退出处理。
}
