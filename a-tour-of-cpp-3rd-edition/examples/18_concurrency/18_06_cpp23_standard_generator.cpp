// 最低标准：C++23（标准库模块）。
// 对应《A Tour of C++》第 3 版 §18.6（Coroutines）；原书第 250 页。
// C++23 对照：使用真实 std::generator；还需要标准库提供该组件。
#include <cassert>
#include <version>
import std;
#if defined(__cpp_lib_generator) && __cpp_lib_generator >= 202207L

std::generator<long long> fib()
{
    long long a = 0;
    long long b = 1;
    for (;;) {
        if (a > std::numeric_limits<long long>::max() - b) co_return;
        const auto next = a + b;
        co_yield next;
        a = b;
        b = next;
    }
}
#endif

int main()
{
#if defined(__cpp_lib_generator) && __cpp_lib_generator >= 202207L
    auto sequence = fib(); // 只创建一次，迭代时恢复同一协程。
    const long long expected[]{1, 2, 3, 5, 8, 13};
    int index = 0;
    for (long long value : sequence) {
        assert(value == expected[index]);
        std::cout << value << ' ';
        if (++index == 6) break;
    }
    assert(index == 6);
    std::cout << '\n';
#else
    std::cout << "std::generator unavailable; standard branch not executed\n";
#endif
}
