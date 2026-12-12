// 对应《A Tour of C++》第 3 版 §16.2.1（Clocks）；书页 214。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20。。
#include <cassert>
import std;
int main()
{
    using namespace std::chrono;
    using namespace std::chrono_literals;
    std::vector<int> values(1000, 1);
    const auto first = steady_clock::now(); // 单调时钟适合测量间隔。
    const int sum = std::accumulate(values.begin(), values.end(), 0);
    const auto finish = steady_clock::now();
    const auto elapsed = duration_cast<nanoseconds>(finish - first);
    assert(sum == 1000); // 不断言执行耗时或时钟分辨率。
    std::cout << "sum=" << sum << " measurement=" << elapsed.count() << "ns\n";
    const auto interval = 10ms + 33us;
    assert(duration_cast<microseconds>(interval).count() == 10033);
    std::cout << "requested=" << interval << " truncated="
              << duration_cast<milliseconds>(interval) << '\n';
}
