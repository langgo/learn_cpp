// 对应《A Tour of C++》§7.3.2；原书第 79—83 页。
// 来源说明：勘误验证：原模式库存逐项保留，非捕获组与捕获数按规则修正，补充真实匹配检查。
// 教学重点：正则记法：字符类、量词、捕获、反向引用与贪婪策略。

#include <cassert>
#include <iostream>
#include <regex>
#include <stdexcept>
#include <string>
#include <vector>

struct Case {
    std::string text;
    bool expected;
};

// 集中对比原书模式的正反例；引用参数借用测试数据，不修改它们。
void check(const std::string& pattern, const std::vector<Case>& cases)
{
    // 每组测试只构造一次模式；regex_match 检查完整内容，不只是其中的一个片段。
    const std::regex expression{pattern};
    for (const auto& item : cases) {
        const bool matched = std::regex_match(item.text, expression);
        assert(matched == item.expected);
        if (matched != item.expected) throw std::runtime_error{"unexpected match"};
    }
    std::cout << pattern << ": " << cases.size() << " cases passed\n";
}

int main()
{
    // ^ 和 $ 约束范围边界；A 可不存在，B 至少一个，C 至多一个。
    check(R"(^A*B+C?$)", {{"AAAAAAAAAAAABBBBBBBBBC", true}, {"BC", true},
          {"B", true}, {"AAAAA", false}, {" AAAABC", false}, {"AABBCC", false}});
    // 花括号量词约束 A 恰好三个、B 两至四个；不符合次数的完整输入必须拒绝。
    check(R"(A{3}B{2,4}C*)", {{"AAABBC", true}, {"AAABBB", true},
          {"AABBC", false}, {"AAABC", false}, {"AAABBBBBCCC", false}});
    // 命名类别须放在外层 [] 内，且 alpha 不含下划线；这里单独将下划线加入集合。
    // 这个模式只检查标识符外形，不排除关键字或保留名称。
    check(R"([_[:alpha:]]\w*)", {{"name", true}, {"_value_2", true},
          {"2name", false}, {"a-b", false}});
    // * 允许零次，+ 要求至少一次；下一组的 A 因缺少 x 而失败。
    check(R"(Ax*)", {{"A", true}, {"Ax", true}, {"Axxxx", true}});
    check(R"(Ax+)", {{"Ax", true}, {"Axxx", true}, {"A", false}});
    // ? 仅修饰前面的连字符；两位数字仍不可缺少，连续两个连字符不符合格式。
    check(R"(\d-?\d)", {{"1-2", true}, {"12", true}, {"1--2", false}});
    // 单词字符包含数字，因此 22 是合法模式前缀；后部数字只能有四或五位。
    check(R"(\w{2}-\d{4,5})", {{"Ab-1234", true}, {"XX-54321", true},
          {"22-5432", true}});
    // 整个冒号前缀可选，且冒号前的数字允许为空，所以 :123 也匹配。
    check(R"((\d*:)?(\d+))", {{"12:3", true}, {"1:23", true},
          {"123", true}, {":123", true}, {"123:", false}});
    // 候选分支只列出 bs 和 BS，默认大小写敏感，bS 不能命中任一分支。
    check(R"((bs|BS))", {{"bs", true}, {"BS", true}, {"bS", false}});
    // [] 选择一个集合成员；^ 只有在集合开头才取反，放在 a 后面就表示字符本身。
    check(R"([aeiouy])", {{"a", true}, {"o", true}, {"u", true}, {"x", false}});
    check(R"([^aeiouy])", {{"x", true}, {"k", true}, {"e", false}});
    check(R"([a^eiouy])", {{"a", true}, {"^", true}, {"o", true}, {"u", true}});

    // 对同一输入比较量词策略：贪婪量词优先尝试更多重复，非贪婪量词优先尝试更少重复，仍须满足后续模式。
    const std::string repeated = "ababab";
    // 先执行匹配，再断言结果；定义 NDEBUG 也不跳过匹配。
    // match 借用当前输入，输入在使用结果期间保持有效。
    std::smatch match;
    const bool greedy_found = std::regex_search(repeated, match, std::regex{R"((ab)*)"});
    assert(greedy_found);
    if (!greedy_found) return 1;
    std::cout << "greedy: " << match[0] << '\n';
    // *? 允许零次，因此局部搜索的首个成功匹配为空串；不能把它解释成首个 ab。
    const bool lazy_star_found = std::regex_search(repeated, match, std::regex{R"((ab)*?)"});
    assert(lazy_star_found);
    if (!lazy_star_found) return 1;
    assert(match.length() == 0);
    std::cout << "lazy star length: " << match.length() << '\n';
    // +? 至少重复一次，在没有后续约束的本例中先匹配一个 ab。
    const bool lazy_plus_found = std::regex_search(repeated, match, std::regex{R"((ab)+?)"});
    assert(lazy_plus_found);
    if (!lazy_plus_found) return 1;
    assert(match[0] == "ab");
    std::cout << "lazy plus: " << match[0] << '\n';

    // 捕获按左括号顺序编号，允许嵌套；重复组不会增加槽数，反向引用也不是新组。
    const std::regex nested{R"((\d*)(\s(\w+))+)"};
    const std::regex tag{R"(<(.*?)>(.*?)</\1>)"};
    assert(nested.mark_count() == 3 && tag.mark_count() == 2);
    std::cout << "nested groups: " << nested.mark_count()
              << ", tag groups: " << tag.mark_count() << '\n';
    const std::string separators = " :,,42";
    // (?:...) 只分组不捕获，跳过不关心的分隔符；仅数字 (...) 占一个捕获槽。
    const std::regex number{R"((?:\s|:|,)*(\d*))"};
    const bool number_matched = std::regex_match(separators, match, number);
    assert(number_matched);
    if (!number_matched) return 1;
    // size 包含完整匹配，比 mark_count 多一；match[1] 只保留所需数字。
    assert(match.size() == 2 && match[1] == "42");
    std::cout << "noncapturing separators, number: " << match[1] << '\n';

    // 两个 .*? 避免跨越后面的同名标签；反向引用要求结束标签与第一个捕获组相同。
    // 这只演示平坦标签片段，不能据此解析任意嵌套 XML。
    const std::string xml = "Always look for the <b>bright</b> side of <b>life</b>.";
    const bool tag_found = std::regex_search(xml, match, tag);
    assert(tag_found);
    if (!tag_found) return 1;
    assert(match[0] == "<b>bright</b>");
    std::cout << "first tag: " << match[0] << '\n';
    // 反复匹配同一捕获组，只保存最后一次参与的内容，不保存完整重复历史。
    const std::string words = "one two";
    const bool words_matched = std::regex_match(words, match, std::regex{R"((\s*\w*)+)"});
    assert(words_matched);
    if (!words_matched) return 1;
    // 捕获记录最后一次参与匹配的内容；此模式最终重复可匹配空串。
    std::cout << "repeated group final length: " << match[1].length() << '\n';
    // 语法选项与 icase 按位组合；后者改变大小写比较，使前面失败的 bS 在此匹配。
    const std::regex insensitive{"bs", std::regex::ECMAScript | std::regex::icase};
    const bool case_matched = std::regex_match(std::string{"bS"}, insensitive);
    assert(case_matched);
    std::cout << "icase: " << std::boolalpha << case_matched << '\n';
}
