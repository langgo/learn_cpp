// 对应《A Tour of C++》第三版 §10.2；原书第 125—127 页。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++17；宏所需头文件与模块共存。

#include <cassert>
import std;

std::string compose(const std::string& name, const std::string& domain)
{
    // 按值返回拥有字符的字符串，可以利用复制消除或移动。
    return name + '@' + domain;
}
int main()
{
    using namespace std::literals::string_literals;
    const auto address = compose("dmr", "bell-labs.com");
    std::string name{"Niels Stroustrup"};
    const auto family = name.substr(6, 10);
    name.replace(0, 5, "nicholas");
    // cctype 接口只接受 EOF 或 unsigned char 可表示的值。
    name[0] = static_cast<char>(std::toupper(static_cast<unsigned char>(name[0])));
    name += '!';
    assert(family == "Stroustrup" && name == "Nicholas Stroustrup!");
    const auto cat = "Cat"s;
    const char* dog = "Dog";
    std::cout << address << '\n' << family << '\n' << name << '\n';
    std::printf("C access: %s; literal: %s\n", cat.c_str(), dog);
    assert(cat.data()[cat.size()] == '\0');
    // at 在越界时抛出异常；本例不执行越界下标访问。
    try { (void)cat.at(cat.size()); }
    catch (const std::out_of_range&) { std::cout << "checked access: out_of_range\n"; }
    const std::string bytes{"a\0b", 3};
    assert(bytes.size() == 3);
    std::cout << "embedded zero size: " << bytes.size() << '\n';
}
