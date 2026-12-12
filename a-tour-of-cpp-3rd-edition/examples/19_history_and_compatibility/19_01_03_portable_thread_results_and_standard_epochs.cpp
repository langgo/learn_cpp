// 对应《A Tour of C++》第 3 版 §19.1.3（The ISO C++ Standards）；原书第 260 页。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20；默认按 C++23 验证。

#include <cassert>
import std;

int main()
{
    // C++11 提供可移植的共享状态和线程同步；C++20 增加线程的 RAII 管理。
    std::promise<int> promise;
    auto result = promise.get_future();
    std::jthread worker{[&promise] { promise.set_value(42); }};
    const int value = result.get();
    assert(value == 42);
    std::cout << "portable_result=" << value << '\n';
}
