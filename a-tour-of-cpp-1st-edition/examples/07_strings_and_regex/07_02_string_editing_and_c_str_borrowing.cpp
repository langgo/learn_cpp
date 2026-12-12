// 对应《A Tour of C++》§7.2；原书第 75—77 页。
// 来源说明：原例补全：保留邮箱、姓名与追加意图，增加 at 验证，printf/流提示语作了缩短。
// 教学重点：字符串操作：按值拼接、子串副本、范围检查与 c_str 的借用边界。

#include <cassert>
#include <cctype>
#include <cstdio>
#include <iostream>
#include <stdexcept>
#include <string>

// 参数引用只借用调用方字符串；返回值则拥有拼接后的独立内容。
std::string compose(const std::string& name, const std::string& domain)
{
    // string 的 + 执行拼接；按值返回可受益于复制消除或 C++11 移动语义。
    return name + '@' + domain;
}

int main()
{
    const auto address = compose("dmr", "bell-labs.com");
    assert(address == "dmr@bell-labs.com");
    std::cout << address << '\n';

    std::string name = "Niels Stroustrup";
    // 索引从 0 开始，位置 6 后恰有 10 个字符；substr 返回副本，不借用 name。
    const auto surname = name.substr(6, 10);
    // 把 5 个字符替换为 8 个字符，长度可以改变；独立的 surname 副本不受影响。
    name.replace(0, 5, "nicholas");
    // cctype 接受 unsigned char 可表示的值或 EOF。
    // 先转 unsigned char，避免负 char 值违反 toupper 的参数要求；name 非空才能访问首字符。
    name[0] = static_cast<char>(std::toupper(static_cast<unsigned char>(name[0])));
    assert(surname == "Stroustrup" && name == "Nicholas Stroustrup");
    std::cout << surname << '\n' << name << '\n';

    std::string first = "yes";
    // 复制产生独立字符串；后面的 == 比较内容，而不是内部存储地址。
    std::string second = first;
    // 先拼接再赋值与使用 += 追加，得到的内容相同；+= 更直接地表达对原字符串的修改。
    first = first + '\n';
    second += '\n';
    assert(first == second);
    std::cout << "append equal: " << std::boolalpha << (first == second) << '\n';
    std::cout << "answer yes: " << (second.substr(0, 3) == "yes") << '\n';
    std::size_t count = 0;
    // 范围遍历复制每个字符，不修改源串；这里的计数验证姓氏中没有空格。
    for (char ch : surname) {
        if (ch != ' ') ++count;
    }
    assert(count == surname.size());
    if (count != surname.size()) return 1;
    // at 做范围检查，size() 已越过最后一个有效字符，必须抛出 out_of_range。
    try {
        static_cast<void>(name.at(name.size()));
        return 1;
    } catch (const std::out_of_range&) {
        std::cout << "at: out_of_range\n";
    }
    // 此调用期间 name 存活且未被修改，c_str() 指针有效。
    // c_str() 返回借用的零终止数组，不能通过它写入或释放内存。
    // 字符串销毁或某些修改可能使旧指针失效；此处直接调用 C 接口，不保存指针。
    std::printf("C interface: %s\n", name.c_str());
    // 流直接处理 string 的完整长度；C 的 %s 则在首个零字符处停止。
    std::cout << "stream: " << name << '\n';
}
