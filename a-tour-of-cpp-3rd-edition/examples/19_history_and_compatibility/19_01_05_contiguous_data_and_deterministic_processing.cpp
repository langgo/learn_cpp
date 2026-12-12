// 对应《A Tour of C++》第 3 版 §19.1.5（C++ Use）；原书第 262 页。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11；默认按 C++23 验证。

#include <cassert>
import std;

int main()
{
    // 连续容器同时提供直接数据表示和高层算法接口。
    const std::vector<int> samples{2, 4, 6, 8};
    const int total = std::accumulate(samples.begin(), samples.end(), 0);
    assert(total == 20 && samples.data()[2] == 6);
    std::cout << "samples=" << samples.size() << " total=" << total << '\n';
}
