// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20。
// 对应《A Tour of C++》第三版 §12.8，原书第 168—170 页。
#include <cassert>
import std;

int main()
{
    std::vector<std::pair<int, std::string>> entries;
    entries.push_back(std::pair{1, std::string{"copy or move"}});
    // 参数直接转发给 pair 的构造函数，无需显式临时 pair。
    entries.emplace_back(1, "build in place");
    for (const auto& [key, value] : entries)
        std::cout << key << ": " << value << '\n';
    const std::vector<int> left{1, 2}, right{1, 3};
    assert((left <=> right) < 0);
    std::deque<int> ends{2};
    ends.push_front(1);
    ends.push_back(3);
    std::queue<int> fifo;
    std::stack<int> lifo;
    std::priority_queue<int> priority;
    for (int value : ends) { fifo.push(value); lifo.push(value); priority.push(value); }
    assert(fifo.front() == 1 && lifo.top() == 3 && priority.top() == 3);
    std::cout << "queue=" << fifo.front() << " stack=" << lifo.top()
              << " priority=" << priority.top() << '\n';
    const std::array<int, 3> fixed{1, 2, 3};
    const std::bitset<4> bits{5};
    assert(fixed.size() == 3 && bits.count() == 2);
    std::cout << "array size=" << fixed.size() << " bits=" << bits << '\n';
}
