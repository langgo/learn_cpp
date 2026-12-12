// 对应《A Tour of C++》§11.3.1（array）；原书第 122 页。
// 重点：固定数组的直接存储、值初始化、复制和显式指针接口。

#include <algorithm>
#include <array>
#include <cassert>
#include <cstddef>
#include <iostream>

// 指针只观察元素；调用者须提供至少 count 项。
int sum_values(const int* values, std::size_t count)
{
    int sum = 0;
    for (std::size_t index = 0; index < count; ++index) {
        sum += values[index];
    }
    return sum;
}

int main()
{
    // 长度属于类型，元素直接存储；双层花括号适用于 C++11。
    // 省略的 int 元素初始化为零。
    std::array<int, 4> values{{1, 2, 3}};
    // 按值复制后，修改 copy 不影响 values。
    auto copy = values;
    copy[0] = 9;
    // find 接收半开范围，失败返回不可解引用的 end。
    auto found = std::find(values.begin(), values.end(), 3);
    // 检查零初始化及两个数组的值。
    assert(values[3] == 0 && values[0] == 1);
    // 先确认结果不是尾后迭代器，再解引用。
    assert(found != values.end());
    // array 不隐式转换为 int*；data 与 size 显式提供指针和长度。
    std::cout << "size=" << values.size() << " sum=" << sum_values(values.data(), values.size()) << '\n';
    std::cout << "original=" << values[0] << " copy=" << copy[0] << '\n';
    std::cout << "found=" << *found << '\n';
}
