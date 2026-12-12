// 对应《A Tour of C++》第三版 §8.2，书第 104 页起。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11；主题：概念。
#include <cassert>
import std;

// 要求：const Sequence 可范围遍历；Value 可用元素执行 +=，并支持返回构造。
template<typename Sequence, typename Value>
Value sum(const Sequence& sequence, Value result)
{
    for (const auto& element : sequence) result += element;
    return result;
}

int main()
{
    std::vector<int> vector{1, 2, 3};
    std::list<int> list{4, 5};
    const int first = sum(vector, 0);
    const int second = sum(list, first);
    assert(first == 6 && second == 15);
    std::cout << "vector=" << first << " list with initial=" << second << '\n';
}
