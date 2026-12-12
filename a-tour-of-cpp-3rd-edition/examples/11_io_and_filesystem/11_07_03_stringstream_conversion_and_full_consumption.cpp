// 对应《A Tour of C++》第三版 §11.7.3；原书第 147—148 页。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20；宏所需头文件与模块共存。

#include <cassert>
import std;

template<typename Target = std::string, typename Source = std::string>
Target to(const Source& argument)
{
    std::stringstream buffer;
    Target result{};
    // 完整读取输入；允许尾部空白，但拒绝剩余的非空白字符。
    if (!(buffer << argument) || !(buffer >> result) || !(buffer >> std::ws).eof())
        throw std::runtime_error{"to conversion failed"};
    return result;
}
int main()
{
    std::ostringstream output;
    // 按原书的用途，先在内存中用科学计数法格式化温度。
    output << "{temperature," << std::scientific << 123.4567890 << '}';
    if (!output) return 1;
    const std::string copy = output.str();
    const std::string_view borrowed = output.view();
    assert(borrowed == copy);
    std::cout << "borrowed view: " << borrowed << '\n';
    // 重设缓冲区会使旧视图失效；此后只使用拥有字符的 copy。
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
    try { (void)to<std::string>(std::string{"two words"}); }
    catch (const std::runtime_error&) { std::cout << "string extraction reads one token\n"; }
}
