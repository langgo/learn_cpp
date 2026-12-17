/*
文件：examples/15_pointers_and_value_containers/15_03_01_array_copy_zero_extent_and_c_interface.cpp
示例：复制固定长度数组，并把首地址和长度传给函数
作用：用指针加长度接口填充三个元素的 array，复制后修改并赋回，查找 5，同时核对零长度和类型推导。
知识点：
  - array 的元素个数写在类型里；复制或赋值整个 array 会处理每个元素。
  - data() 返回首元素地址；array 本身不会自动变成普通指针。
  - array<T,0> 合法但没有可访问元素；C++17 可推导元素类型与长度。
背景与标准：
  对应《A Tour of C++》第 3 版 §15.3.1（array）；书页 202。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20。
*/

#include <cassert>

import std;

// 把已有元素依次写成 1 到 size；size 不能超过 int 的最大值。
// data 指向的位置要有 size 个可修改的 int，调用期间这些 int 必须有效；size 为零时不读取或写入 data。
void fill_raw(int* data, std::size_t size)
{
    for (std::size_t i = 0; i < size; ++i) data[i] = static_cast<int>(i + 1);
}

struct Shape { virtual ~Shape() = default; };

struct Circle : Shape { int radius = 1; };

int main()
{
    std::array<int, 3> values{};
    fill_raw(values.data(), values.size()); // C 接口需要显式 data()。

    // copy 保存了另外三个元素，修改 copy 不会同时修改 values。
    auto copy = values;
    copy[1] = 5;
    values = copy; // 整个 array 可复制、赋值。
    const auto found = std::ranges::find(values, 5);

    // 没有元素的 array 可以查询 empty() 和 size()，但不能读取 begin() 指向的位置或第零项。
    std::array<int, 0> empty{}; // 标准允许零长度 array。
    std::array deduced{7, 8, 9}; // C++17 起可推导元素类型及长度。

    // array<Circle,3> 不会自动转成 Shape*；也不能用 Shape* 的下标逐个访问 Circle 数组。
    static_assert(!std::is_convertible_v<std::array<Circle, 3>, Shape*>);
    assert(found != values.end() && empty.empty() && deduced.size() == 3);

    std::cout << "copied=" << values[1] << " empty=" << empty.size()
              << " deduced=" << deduced[0] << '\n';
}
