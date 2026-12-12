// 对应《A Tour of C++》第 3 版 §16.3（Function Adaption）；书页 216。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11。。
#include <cassert>
import std;
struct Counter {
    int value = 0;
    int add(int amount) { value += amount; return value; }
};
int main()
{
    Counter counter;
    auto bound_call = [&](int amount) { return counter.add(amount); };
    auto member_call = std::mem_fn(&Counter::add);
    std::function<int(int)> stored = bound_call; // 保存适配后的统一签名。
    const int first = stored(2);
    const int second = member_call(counter, 3);
    assert(first == 2 && second == 5);
    std::cout << "stored=" << first << " member=" << second << '\n';
}
