// 对应《A Tour of C++》第 3 版 §18.7（Advice）；原书第 253 页。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20；默认按 C++23 验证。

#include <cassert>
import std;

int main()
{
    auto result = std::async(std::launch::async, [] { return 42; });
    const int value = result.get(); // 独立任务先返回值，再进行必要的共享更新。
    std::mutex mutex;
    int total = 0;
    {
        std::jthread worker{[&] {
            std::scoped_lock lock{mutex};
            total += value;
        }};
    }
    assert(total == 42);
    std::stop_source source;
    const bool requested = source.request_stop();
    const bool observed = source.get_token().stop_requested();
    assert(requested && observed);
    std::cout << "total=" << total << " stop=" << std::boolalpha << observed << '\n';
}
