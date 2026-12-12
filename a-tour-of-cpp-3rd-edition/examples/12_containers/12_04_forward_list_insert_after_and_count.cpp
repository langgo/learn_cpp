// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11。
// 对应《A Tour of C++》第三版 §12.4，原书第 164—164 页。
#include <cassert>
import std;

int main()
{
    std::forward_list<int> values{2, 3};
    // 单链表需要前驱位置，before_begin 表示首元素之前。
    values.insert_after(values.before_begin(), 1);
    const auto count = std::distance(values.begin(), values.end());
    assert(count == 3);
    std::cout << "count=" << count << '\n';
    values.erase_after(values.before_begin());
    for (int value : values)
        std::cout << value << '\n';
}
