// 对应《A Tour of C++》第 3 版 §16.3.3（function）；书页 217。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++23；实际接口另需支持 __cpp_lib_move_only_function 的标准库。
#include <cassert>
#include <version>
import std;
int main()
{
#if defined(__cpp_lib_move_only_function) && __cpp_lib_move_only_function >= 202110L
    // 可移动的闭包持有 unique_ptr，不要求可复制。
    std::move_only_function<int()> operation{
        [owner = std::make_unique<int>(7)] { return *owner; }};
    const int result = operation();
    assert(result == 7);
    std::cout << "move-only result=" << result << '\n';
#else
    std::cout << "std::move_only_function unavailable\n";
#endif
}
