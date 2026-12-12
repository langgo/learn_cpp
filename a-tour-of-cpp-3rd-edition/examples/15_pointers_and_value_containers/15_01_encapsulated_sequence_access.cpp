// 对应《A Tour of C++》第 3 版 §15.1（Introduction）；书页 195。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11。。
#include <cassert>
import std;
int main()
{
    // vector 把元素与大小、资源释放操作封装为一个对象。
    std::vector<int> values{1, 2, 3};
    values.push_back(4);
    const int total = std::accumulate(values.begin(), values.end(), 0);
    assert(values.size() == 4 && total == 10);
    std::cout << "size=" << values.size() << " sum=" << total << '\n';
}
