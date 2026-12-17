/*
文件：examples/08_concepts_and_generic_programming/08_02_05_abbreviated_templates_and_constrained_results_cpp20.cpp
示例：简写函数模板与受约束推导结果
作用：用 Number 约束整数翻倍及返回类型，以无约束模板重复字符串，并检查通道接口。
知识点：
  - 参数写 Number auto 时，编译器先从实参确定类型，再检查这个类型是否满足 Number。
  - 返回位置的受约束 auto 检查返回表达式推导的类型。
  - 变量前的概念只检查初始化结果的类型；对象当前状态仍需要运行时检查。
背景与标准：
  对应《A Tour of C++》第三版 §8.2.5，书第 110 页起。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20；主题：概念与 auto。
*/

#include <cassert>

import std;

template<typename T>
concept Number = std::integral<T> || std::floating_point<T>;

// 返回 value+value 的结果，类型也由这条加法确定；有符号加法不能溢出，Number 不会检查具体数值。
auto twice(Number auto value) { return value + value; }

// auto 参数使它成为函数模板；虽然没有写概念，传入具体类型后仍会检查该类型能否连续做两次 + 运算。
auto thrice(auto value) { return value + value + value; }

// 先从 return 确定返回类型，再检查 Number；传入整数时，翻倍的有符号加法仍不能溢出。
Number auto number_result(int value) { return twice(value); }

struct LocalChannel {
    bool open() const { return true; }
};

template<typename T>
concept Channel = requires(const T& value) {
    { value.open() } -> std::same_as<bool>;
};

LocalChannel open_channel() { return {}; }

int main()
{
    Number auto number = number_result(7);

    // Channel 只检查返回类型有没有规定的接口，不会替调用者确认通道当前是否打开。
    Channel auto channel = open_channel();

    // string 的 + 表示连接，因此同一表达式结构也能生成重复文本。
    const auto text = thrice(std::string{"Hello "});

    static_assert(std::is_same_v<decltype(number), int>);
    assert(number == 14 && channel.open() && text == "Hello Hello Hello ");

    std::cout << number << '\n' << text << '\n';
    std::cout << std::boolalpha << "channel=" << channel.open() << '\n';
}
