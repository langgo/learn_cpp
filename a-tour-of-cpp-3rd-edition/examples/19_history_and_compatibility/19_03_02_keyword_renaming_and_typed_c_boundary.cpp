// 对应《A Tour of C++》第 3 版 §19.3.2（Compatibility Problems）；原书第 269 页。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11；默认按 C++23 验证。

#include <cassert>
import std;

// C 源码中的 class/private 标识符，迁移时要改为合法 C++ 名称。
struct LegacyRecord { int class_id; int private_value; };
extern "C" int legacy_sum(const int* values, int count)
{
    int total = 0;
    for (int i = 0; i < count; ++i) total += values[i];
    return total;
}
int main()
{
    const LegacyRecord record{1, 42};
    const int values[]{record.class_id, record.private_value};
    const int result = legacy_sum(values, 2);
    assert(result == 43);
    std::cout << "legacy_sum=" << result << '\n';
}
