// 对应《A Tour of C++》§8.8；原书第 92—93 页。
// 教学重点：字符串流：泛型文本转换、模板实参推导和完整输入检查。

#include <cassert>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>

// 源类型须支持流插入，目标类型须支持流提取，模板才可实例化；文本表示还须相容，转换才可能成功。
template<typename Target = std::string, typename Source = std::string>
// 参数只借用源对象，返回的目标值拥有自己的结果；转换并非按内存布局重新解释对象。
Target to(const Source& argument)
{
    // 同一字符串流有输入与输出位置，先格式化写入，再从起点按目标类型提取。
    std::stringstream interpreter;
    // 目标须可默认初始化，只有提取成功才返回；数值转换还受默认精度和 locale 影响。
    Target result{};
    // 短路判断让写入失败后不继续解析，提取失败统一转为运行时异常。
    if (!(interpreter << argument) || !(interpreter >> result))
        throw std::runtime_error{"to<>() failed"};
    // 提取可能已成功并置 eofbit；只在尚未到末尾时跳过尾部空白。
    if (!interpreter.eof()) interpreter >> std::ws;
    // 跳过尾部空白后还须确认 EOF，否则 42x 之类输入虽可先读出整数，仍应判为整体转换失败。
    if (interpreter.bad() || !interpreter.eof())
        throw std::runtime_error{"to<>() failed"};
    return result;
}

int main()
{
    std::ostringstream output;
    // 输出流先在内存中格式化，可把 str() 得到的独立文本交给 GUI 等调用方。
    output << "{temperature," << std::scientific << 123.4567890 << '}';
    std::cout << output.str() << '\n';
    // 四种调用展示显式实参、Source 推导和默认 Target；无需显式指定每个模板参数。
    const auto first = to<std::string, double>(1.2);
    const auto second = to<std::string>(1.2);
    const auto third = to<>(1.2);
    const auto fourth = to(1.2);
    assert(first == "1.2" && first == second && second == third && third == fourth);
    std::cout << first << ' ' << second << ' ' << third << ' ' << fourth << '\n';
    // 允许尾部空白，却不允许额外非空白内容，转换范围在函数内被完整检查。
    const int number = to<int>(std::string{"42   "});
    assert(number == 42);
    std::cout << "parsed with trailing spaces: " << number << '\n';
    try {
        // 把带多余字符的文本作为失败路径；成功提取前缀不等于成功转换完整输入。
        static_cast<void>(to<int>(std::string{"42x"}));
        return 1;
    } catch (const std::runtime_error&) {
        std::cout << "42x: rejected\n";
    }
    try {
        // 目标 string 的 >> 仍只读一个词，后面的 Bloodaxe 未消费，因此拒绝这个多词转换。
        static_cast<void>(to<std::string>(std::string{"Eric Bloodaxe"}));
        return 1;
    } catch (const std::runtime_error&) {
        std::cout << "multiword string: rejected by token conversion\n";
    }
}
