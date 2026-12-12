// 对应《A Tour of C++》第 3 版 §18.2.1（Passing Arguments）；原书第 239 页。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20；默认按 C++23 验证。

#include <cassert>
import std;

void double_values(std::vector<int>& values)
{
    for (int& value : values) value *= 2;
}
struct Increment {
    std::vector<int>& values;
    void operator()() const { for (int& value : values) ++value; }
};
int main()
{
    std::vector<int> first{1, 2, 3};
    std::vector<int> second{10, 11};
    {
        // 线程参数默认保存副本；ref 明确借用 first。
        std::jthread worker1{double_values, std::ref(first)};
        std::jthread worker2{Increment{second}};
        // 两个任务写不同容器；容器在线程之前构造。
    }
    assert((first == std::vector<int>{2, 4, 6}));
    assert((second == std::vector<int>{11, 12}));
    std::cout << "first:";
    for (int value : first) std::cout << ' ' << value;
    std::cout << "\nsecond:";
    for (int value : second) std::cout << ' ' << value;
    std::cout << '\n';
}
