// 对应《A Tour of C++》第 3 版 §15.2.2（span）；书页 200。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20。。
#include <cassert>
import std;
void clear_values(std::span<int> values)
{
    for (int& value : values) value = 0; // 长度与指针一起传递。
}
void clear_middle(std::span<int> values)
{
    // subspan 的前提：偏移和长度必须落在原范围内。
    clear_values(values.subspan(1, 2));
}
int main()
{
    int raw[]{1, 2, 3, 4};
    clear_middle(raw); // 由数组推导长度，不手写元素个数。
    std::vector<int> dynamic{5, 6};
    clear_values(dynamic);
    std::span<const int> read_only{raw};
    assert(read_only.size() == 4 && raw[0] == 1 && raw[3] == 4);
    for (int value : read_only) std::cout << value << ' ';
    std::cout << "dynamic=" << dynamic[0] << ',' << dynamic[1] << '\n';
}
