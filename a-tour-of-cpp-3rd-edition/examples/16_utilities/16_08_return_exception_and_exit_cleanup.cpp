// 对应《A Tour of C++》第 3 版 §16.8（Exiting a Program）；书页 225。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11。。
#include <cassert>
#include <cstdlib>
import std;
struct Cleanup {
    ~Cleanup() { std::cout << "automatic cleanup\n"; }
};
void registered_cleanup() { std::cout << "atexit cleanup\n"; }
void quick_cleanup() { std::cout << "quick cleanup\n" << std::flush; }
int recoverable(bool valid) { return valid ? 0 : 1; }
void exceptional(bool valid)
{
    if (!valid) throw std::runtime_error{"invalid"};
}
int main(int argc, char* argv[])
{
    Cleanup cleanup;
    const int registration = std::atexit(registered_cleanup);
    if (registration != 0) return 2;
    if (argc > 1 && std::string{argv[1]} == "exit") {
        std::cout << "calling exit\n" << std::flush;
        std::exit(EXIT_SUCCESS); // 不展开当前函数的自动对象。
    }
    if (argc > 1 && std::string{argv[1]} == "quick_exit") {
        const int quick_registration = std::at_quick_exit(quick_cleanup);
        if (quick_registration != 0) return 2;
        std::cout << "calling quick_exit\n" << std::flush;
        std::quick_exit(EXIT_SUCCESS); // 只执行专用处理函数。
    }
    if (argc > 1 && std::string{argv[1]} == "terminate") {
        std::set_terminate([] {
            std::cout << "terminate handler\n" << std::flush;
            std::_Exit(3); // 演示处理函数，不触发默认 abort。
        });
        std::terminate();
    }
    if (argc > 1 && std::string{argv[1]} == "abort") std::abort();
    assert(recoverable(false) == 1);
    try {
        exceptional(false);
        return 1;
    } catch (const std::runtime_error&) {
        std::cout << "exception caught\n";
    }
    std::cout << "returning normally\n";
    return EXIT_SUCCESS; // 从 main 返回：自动对象先析构，再执行退出处理。
}
