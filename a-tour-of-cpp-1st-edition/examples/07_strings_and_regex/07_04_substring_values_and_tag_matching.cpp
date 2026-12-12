// 对应《A Tour of C++》§7.4；原书第 84 页。
// 来源说明：补充示例：原书 Advice 没有姓名、数字与标签组合程序，本代码应用其建议。
// 教学重点：应用本章建议：组合 string、按值返回、数字解析与原始模式。

#include <cassert>
#include <iostream>
#include <regex>
#include <sstream>
#include <stdexcept>
#include <string>

// 采用组合：让 string 成员管理姓名，而不是从 string 继承以添加业务含义。
struct Person {
    std::string name;
};

std::string surname(const Person& person)
{
    // 本例已知姓名含空格；find 给出分隔位置，substr 按值返回独立姓氏。
    return person.name.substr(person.name.find(' ') + 1);
}

int main()
{
    // string 作为成员，按值返回子串，不从 string 派生。
    const Person person{"Niels Stroustrup"};
    // 结果拥有自己的字符，后续不需要保留指向 Person 内部字符的借用指针。
    const auto result = surname(person);
    assert(result == "Stroustrup");
    std::cout << result << '\n';
    // 用字符串流将数字文本转成 int；提取失败必须处理，不能直接使用结果。
    std::istringstream input{"42"};
    int number = 0;
    if (!(input >> number)) throw std::runtime_error{"number conversion failed"};
    assert(number == 42);
    std::cout << "number: " << number << '\n';
    const std::string text = "<b>bright</b>";
    // 原始字符串保留反向引用记法；两个非贪婪捕获组分别保存标签名和正文。
    const std::regex tag{R"(<(.*?)>(.*?)</\1>)"};
    std::smatch match;
    // 完整输入必须形成成对标签，结束标签由第一个捕获组约束；结果仍借用 text 的字符。
    const bool matched = std::regex_match(text, match, tag);
    assert(matched);
    if (!matched) return 1;
    std::cout << "tag: " << match[1] << ", body: " << match[2] << '\n';
}
