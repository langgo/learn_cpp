/*
文件：examples/10_strings_and_regex/10_02_string_concatenation_mutation_and_c_access.cpp
示例：拼接、截取和修改字符串
作用：拼出邮箱，复制姓氏并改写姓名，再展示 C 接口、越界检查和字符串内的零字符。
知识点：
  - substr 返回一份新字符串，修改原字符串不会改变这份副本。
  - c_str() 给出以零结尾的字符序列；C 字符串函数读到第一个零就停止。
  - 调用 toupper 前先把 char 转为 unsigned char，避免负值超出函数允许的范围。
  - at 越界会抛出 out_of_range；给出明确长度可以把内部的零字符也存进去。
背景与标准：
  对应《A Tour of C++》第三版 §10.2；原书第 125—127 页。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++17；宏所需头文件与模块共存。
*/

#include <cassert>

import std;

// 把 name、@、domain 拼成新字符串；结果自己保存字符，不依赖调用之后参数是否还在。
// 按值返回时可以省掉一次复制，或移动已有存储；对应复制消除和移动。
std::string compose(const std::string& name, const std::string& domain)
{
    return name + '@' + domain;
}

int main()
{
    using namespace std::literals::string_literals;
    const auto address = compose("dmr", "bell-labs.com");
    std::string name{"Niels Stroustrup"};

    // substr 把姓氏复制到 family；之后修改 name，family 仍是 Stroustrup。
    const auto family = name.substr(6, 10);
    name.replace(0, 5, "nicholas");

    // toupper 的输入只能是 EOF 或 unsigned char 范围内的值；先转换可避免负 char 越界。
    name[0] = static_cast<char>(std::toupper(static_cast<unsigned char>(name[0])));
    name += '!';

    assert(family == "Stroustrup" && name == "Nicholas Stroustrup!");

    const auto cat = "Cat"s;
    const char* dog = "Dog";

    std::cout << address << '\n' << family << '\n' << name << '\n';

    // %s 从指针读到第一个零；c_str() 指向 cat 的存储，cat 销毁或重分配后不能继续用旧指针。
    std::printf("C access: %s; literal: %s\n", cat.c_str(), dog);

    assert(cat.data()[cat.size()] == '\0');

    // at 检查到下标越界后抛出 out_of_range；这里用它触发错误路径，不执行越界 []。
    try { (void)cat.at(cat.size()); }
    catch (const std::out_of_range&) { std::cout << "checked access: out_of_range\n"; }

    // 给出长度 3，零字符也会存进去；只按零结尾读取时，在 a 后面的零处就停了。
    const std::string bytes{"a\0b", 3};

    assert(bytes.size() == 3);

    std::cout << "embedded zero size: " << bytes.size() << '\n';
}
