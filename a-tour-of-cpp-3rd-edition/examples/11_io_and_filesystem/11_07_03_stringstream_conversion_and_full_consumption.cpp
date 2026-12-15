/*
文件：examples/11_io_and_filesystem/11_07_03_stringstream_conversion_and_full_consumption.cpp
示例：取出字符串流副本和视图，再做完整转换
作用：格式化温度，对照复制和直接读取缓冲的结果，再比较模板调用并拒绝没有读完的文本。
知识点：
  - str() 复制字符，view() 直接读取流内的字符，不负责释放它们。
  - 重设缓冲后不能继续使用旧视图，复制出来的 string 仍能使用。
  - 读取什么类型，就按什么类型的规则解析；string 默认只读一个词。
  - 转换后只允许剩下空白，不允许还有其他字符；这不是任意类型之间的通用转换。
背景与标准：
  对应《A Tour of C++》第三版 §11.7.3；原书第 147—148 页。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20；宏所需头文件与模块共存。
*/

#include <cassert>

import std;

// 先把 argument 写成文本，再按 Target 读取；Source 要支持 <<，Target 要支持 {} 初始化和 >>。
// 返回读出的值，末尾可以有空白；转换检查失败或还有其他字符时，抛出 runtime_error。
template<typename Target = std::string, typename Source = std::string>
Target to(const Source& argument)
{
    std::stringstream buffer;
    Target result{};

    // 只读出前面的值还不够；ws 跳过空白后检查末尾，才能排除 42x 这类仍有残留的输入。
    if (!(buffer << argument) || !(buffer >> result) || !(buffer >> std::ws).eof())
        throw std::runtime_error{"to conversion failed"};
    return result;
}

int main()
{
    std::ostringstream output;

    // 先把温度按科学计数法写进内存里的字符串流，与原书的用途相同。
    output << "{temperature," << std::scientific << 123.4567890 << '}';

    if (!output) return 1;
    const std::string copy = output.str();

    // borrowed 直接读取 output 内的字符，不复制，也不负责释放；下面只在重设缓冲前使用它。
    const std::string_view borrowed = output.view();

    assert(borrowed == copy);

    std::cout << "borrowed view: " << borrowed << '\n';

    // 重设缓冲后不再使用旧视图；copy 已经复制了字符，仍可独立读取。
    output.str("replacement");

    assert(copy.starts_with("{temperature,") && output.view() == "replacement");

    std::cout << "owned copy after reset: " << copy << '\n';
    std::cout << "current view: " << output.view() << '\n';

    const auto explicit_result = to<std::string, double>(1.2);
    const auto deduced_result = to<std::string>(1.2);
    const auto defaulted_result = to<>(1.2);
    const auto no_brackets = to(1.2);

    assert(explicit_result == deduced_result && deduced_result == defaulted_result && defaulted_result == no_brackets);

    std::cout << "template forms: " << no_brackets << '\n';

    const int integer = to<int>(std::string{"42  "});

    assert(integer == 42);

    std::cout << "integer: " << integer << '\n';

    try { (void)to<int>(std::string{"42x"}); }
    catch (const std::runtime_error&) { std::cout << "trailing characters rejected\n"; }

    // >> 只读出 two，后面还有 words，所以转换失败；这个函数不能原样转换任意字符串。
    try { (void)to<std::string>(std::string{"two words"}); }
    catch (const std::runtime_error&) { std::cout << "string extraction reads one token\n"; }
}
