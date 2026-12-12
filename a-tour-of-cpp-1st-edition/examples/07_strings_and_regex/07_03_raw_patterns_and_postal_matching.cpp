// 对应《A Tour of C++》§7.3；原书第 78 页。
// 来源说明：原例补全：保留邮编模式，固定匹配数据、替换和字母限制为补充。
// 教学重点：正则表达式：原始字符串、邮编模式及匹配和替换的区别。

#include <cassert>
#include <iostream>
#include <regex>
#include <string>

int main()
{
    // 保留原书模式：\w 也包括数字和下划线，并非仅字母。
    // 两个单词字符、零个以上空白、五位数字，以及可选的连字符和四位数字后缀。
    // regex 构造在运行时处理模式；这里复用同一对象，默认记法是 ECMAScript。
    const std::regex postal{R"(\w{2}\s*\d{5}(-\d{4})?)"};
    // 普通字符串先经过 C++ 转义解析，所以反斜杠需写两次；原始字符串不需要这一层转义。
    const std::regex escaped{"\\w{2}\\s*\\d{5}(-\\d{4})?"};
    // 每项构造为独立字符串；两个模式都检查完整输入，验证两种字面量写法语义相同。
    for (const std::string code : {"TX77845", "DC 20500-0001", "22 12345"}) {
        const bool raw_matched = std::regex_match(code, postal);
        const bool escaped_matched = std::regex_match(code, escaped);
        assert(raw_matched && escaped_matched);
        if (!raw_matched || !escaped_matched) return 1;
        std::cout << code << ": true\n";
    }
    // replace 生成新字符串，保留未匹配的前后文本，不改写这个 const 输入。
    const std::string text = "ship to TX77845 today";
    std::cout << std::regex_replace(text, postal, "[postal]") << '\n';
    // 将前缀限制为两个大写 ASCII 字母；这仍只是格式检查，不验证真实州名与邮编的关系。
    const std::regex letters{R"([A-Z]{2}\s*\d{5}(-\d{4})?)"};
    const bool rejected = !std::regex_match(std::string{"22 12345"}, letters);
    assert(rejected);
    std::cout << "letters only rejects 22: " << std::boolalpha << rejected << '\n';
}
