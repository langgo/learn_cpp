// 对应《A Tour of C++》第三版 §7.3，书第 93 页起。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11；主题：参数化操作。
#include <cassert>
import std;

template<typename T>
bool below(T value, T limit) { return value < limit; }

struct Below {
    int limit;
    // 状态随函数对象传递，无需全局阈值变量。
    bool operator()(int value) const { return value < limit; }
};

int main()
{
    int limit = 5;
    Below predicate{limit};
    auto lambda = [limit](int value) { return value < limit; };
    const bool first = below(3, limit);
    const bool second = predicate(3);
    const bool third = lambda(3);
    assert(first && second && third);
    std::cout << std::boolalpha << first << ' ' << second << ' ' << third << '\n';
}
