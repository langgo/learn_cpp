/*
文件：examples/07_templates/07_02_02_fixed_buffers_and_string_values_cpp20.cpp
示例：值模板参数、固定数组与结构化字符串值
作用：构造不同编译期长度的 Buffer，分别以字符数组地址和 FixedString 值输出文本。
知识点：
  - N 在编译时决定数组长度；Buffer<int,10> 与 Buffer<int,0> 是不同类型。
  - 指针实参只固定地址；FixedString 这样的结构化类值实参保存字符内容。
  - C++20 允许满足结构化类型规则的类对象作为模板实参。
背景与标准：
  对应《A Tour of C++》第三版 §7.2.2，书第 90 页起。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20；主题：值模板实参。
*/

#include <cassert>

import std;

template<typename T, std::size_t N>
struct Buffer {
    // 花括号使元素值初始化；int 元素为零，N 为零时也能形成合法空 array。
    std::array<T, N> elements{};

    constexpr std::size_t size() const { return N; }
};

Buffer<char, 1024> global_buffer;

// message 是具名数组，一直存在到程序结束；可以把它的地址传给模板，不能直接传字符串字面量给这个指针参数。
char message[] = "Weird workaround!";

// Text 必须指向有效且以空字符结尾的字符序列；输出字符内容。
template<const char* Text>
void write_address_text() { std::cout << Text << '\n'; }

// C++20 允许这种类对象作为模板实参；这里的字符数组是 public 且不是 mutable，满足结构化类型的要求。
template<std::size_t N>
struct FixedString {
    char data[N]{};

    // 数组引用保留长度 N；复制全部 N 个字符，包括传入数组已有的结尾空字符。
    constexpr FixedString(const char (&text)[N])
    {
        for (std::size_t i = 0; i < N; ++i) data[i] = text[i];
    }
};

// 从 Text.data 输出字符，直到遇到结尾空字符；调用前必须保证数组中有这个结束标记。
template<FixedString Text>
void write_value_text() { std::cout << Text.data << '\n'; }

int main()
{
    Buffer<int, 10> local_buffer;
    Buffer<int, 0> empty_buffer;

    assert(local_buffer.elements[0] == 0 && empty_buffer.size() == 0);

    std::cout << "sizes=" << global_buffer.size() << ',' << local_buffer.size() << '\n';

    write_address_text<message>();
    write_value_text<"value string">();
}
