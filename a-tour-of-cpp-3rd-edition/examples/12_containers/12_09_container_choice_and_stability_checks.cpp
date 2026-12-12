// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11。
// 对应《A Tour of C++》第三版 §12.9，原书第 170—172 页。
#include <cassert>
import std;

int main()
{
    std::vector<int> sequence{1, 2};
    sequence.reserve(8);
    const int* first = &sequence.front();
    sequence.push_back(3);
    assert(first == &sequence.front());
    std::map<int, int> indexed{{1, 10}};
    const int* mapped = &indexed.at(1);
    indexed.emplace(2, 20);
    assert(mapped == &indexed.at(1));
    // 只访问未失效的地址；预留不保护中间插入和删除的位置。
    std::cout << "reserved first=" << *first << '\n';
    std::cout << "stable mapped=" << *mapped << '\n';
}
