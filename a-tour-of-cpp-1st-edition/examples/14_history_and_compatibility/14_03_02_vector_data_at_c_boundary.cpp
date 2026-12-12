// 对应《A Tour of C++》§14.3.2（Compatibility Problems）；原书第 163 页。
// 由 C++ 容器管理内存，在 C 风格接口边界传只读指针与元素数量。

#include <cassert>
#include <cstddef>
#include <iostream>
#include <vector>

// C 链接不替调用者验证长度；count 必须不超过 values 所指连续范围的元素数量。
// C 端需有参数类型与目标 ABI 一致的声明，不能直接把 C++ 的 std::vector 放进这个接口。
extern "C" int sum_buffer(const int* values, std::size_t count)
{
    int total = 0;
    // 按给定数量访问；count 为 0 时循环体不执行，因此下面的空指针只用于空区间。
    for (std::size_t index = 0; index < count; ++index) total += values[index];
    return total;
}

int main()
{
    // vector 拥有并释放存储；接口中的 const int* 只是借用，不能释放或修改这些元素。
    const std::vector<int> values{2, 4, 6};
    // data 与 size 成对取自同一容器；调用期间容器存活且不扩容，指针保持有效。
    const int result = sum_buffer(values.data(), values.size());
    // 同时检查正常输入和空区间边界，不能把 nullptr 合法推广为非零 count 也可访问。
    const int empty_result = sum_buffer(nullptr, 0);
    assert(result == 12 && empty_result == 0);
    static_cast<void>(empty_result); // NDEBUG 下仍执行空区间调用。
    std::cout << "buffer sum=" << result << '\n';
}
