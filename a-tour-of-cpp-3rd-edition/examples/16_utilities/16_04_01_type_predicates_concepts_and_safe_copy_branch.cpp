/*
文件：examples/16_utilities/16_04_01_type_predicates_concepts_and_safe_copy_branch.cpp
示例：检查算术类型，并为整数和字符串选择复制方法
作用：验证自定义算术概念，分别复制整数数组和字符串数组，核对两个分支都得到相同元素值。
知识点：
  - is_arithmetic 检查是不是内置整数或浮点类型，Arithmetic 把这个检查作为模板条件。
  - if constexpr 对可平凡复制的类型复制内存字节，对字符串逐项赋值。
  - memcpy 要写入已经存在的对象，字节数要正确，输入和输出不能重叠。
背景与标准：
  对应《A Tour of C++》第 3 版 §16.4.1（Type Predicates）；书页 218。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20。
*/

#include <cassert>

import std;

template<typename T>
concept Arithmetic = std::is_arithmetic_v<T>;

// 只接受内置整数或浮点类型，实部和虚部使用同一种类型。
template<Arithmetic T>
struct Complex { T real; T imaginary; };

// 把 source 的元素复制到已经创建的 target；两个数组不能重叠。
// 不走字节复制分支的类型要支持从 const T& 赋值；途中抛异常时，已修改的元素不会恢复。
template<typename T, std::size_t Size>
void copy_values(const std::array<T, Size>& source, std::array<T, Size>& target)
{
    // 可平凡复制的元素按字节复制，其他类型逐项赋值。
    if constexpr (std::is_trivially_copyable_v<T>) {
        // 没有元素时不调用 memcpy，不把空数组的数据地址交给它。
        if constexpr (Size != 0) std::memcpy(target.data(), source.data(), Size * sizeof(T));
    } else {
        // 本例的字符串通过赋值管理内部资源，不能直接覆盖对象表示。
        for (std::size_t i = 0; i < Size; ++i) target[i] = source[i];
    }
}

int main()
{
    static_assert(Arithmetic<int> && !Arithmetic<std::string>);

    Complex<int> value{2, 3};
    std::array<int, 2> source{1, 2};
    std::array<int, 2> target{};
    copy_values(source, target);
    std::array<std::string, 2> words{"Ada", "Reg"};
    std::array<std::string, 2> copied{};
    copy_values(words, copied);

    assert(target == source && copied == words);

    std::cout << "arithmetic=" << value.real << ',' << value.imaginary
              << " copied=" << target[1] << ',' << copied[0] << '\n';
}
