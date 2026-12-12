// 对应《A Tour of C++》第 3 版 §16.9（Advice）；书页 225。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20。。
#include <cassert>
import std;
std::optional<std::chrono::milliseconds> delay(int microseconds)
{
    if (microseconds < 0) return std::nullopt; // 让调用者处理常见输入错误。
    return std::chrono::duration_cast<std::chrono::milliseconds>(
        std::chrono::microseconds{microseconds});
}
int main()
{
    const auto valid = delay(2300);
    const auto invalid = delay(-1);
    assert(valid && valid->count() == 2 && !invalid);
    std::cout << "delay=" << *valid << " invalid=" << !invalid << '\n';
}
