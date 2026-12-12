// 对应《A Tour of C++》第三版 §7.3.3，书第 95 页起。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++17；主题：Lambda 表达式。
#include <cassert>
import std;

struct Threshold {
    int value;
    auto observe() { return [this] { return value; }; }
    // 保存对象副本，使结果不受原对象后续修改的影响。
    auto snapshot() const { return [*this] { return value; }; }
};

int main()
{
    int limit = 10;
    auto reference = [&limit](int value) { return value < limit; };
    auto copy = [limit](int value) { return value < limit; };
    auto no_capture = [](int value) { return value * 2; };
    limit = 3;
    assert(!reference(5) && copy(5) && no_capture(2) == 4);
    Threshold threshold{7};
    auto observed = threshold.observe();
    auto saved = threshold.snapshot();
    threshold.value = 9;
    assert(observed() == 9 && saved() == 7);
    std::cout << std::boolalpha << "reference=" << reference(5) << " copy=" << copy(5) << '\n';
    std::cout << "object=" << observed() << " snapshot=" << saved() << '\n';
}
