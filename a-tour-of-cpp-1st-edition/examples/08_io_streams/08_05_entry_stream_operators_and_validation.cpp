// 对应《A Tour of C++》§8.5；原书第 90—91 页。
// 教学重点：用户类型 I/O：操作符契约、分隔符解析及失败时保留目标值。

#include <cassert>
#include <ios>
#include <iostream>
#include <sstream>
#include <string>

// 姓名按值拥有字符；int 号码沿用原书教学，实际电话号码常需保留前导零等文本信息。
struct Entry {
    std::string name;
    int number;
};

// 非成员操作符借用输出流和只读条目；返回流引用使多次 << 可连写，无需修改 ostream。
std::ostream& operator<<(std::ostream& output, const Entry& entry)
{
    // 输出固定分隔符构成文本表示；本格式未转义姓名中的引号，只适用不含引号的姓名。
    return output << "{\"" << entry.name << "\", " << entry.number << '}';
}

// 输入目标通过可修改引用传入，但解析先在局部对象中完成，避免部分失败改变已有条目。
std::istream& operator>>(std::istream& input, Entry& entry)
{
    char opening = '\0';
    char quote = '\0';
    // 短路条件依次检查读取成功与分隔符内容；格式化 char 提取默认忽略外部空白。
    if (input >> opening && opening == '{' && input >> quote && quote == '"') {
        // 默认空字符串逐步积累姓名；get 不跳过空白，姓名中的空格因此保留。
        std::string name;
        char character = '\0';
        // 显式记录终止引号，区分正常结束姓名与提前 EOF。
        bool closed = false;
        // get() 保留姓名中的空格；本格式不支持转义引号。
        while (input.get(character)) {
            if (character == '"') { closed = true; break; }
            name += character;
        }
        int number = 0;
        char comma = '\0';
        char ending = '\0';
        // 姓名闭合后才能读取逗号、整数和右花括号；所有检查成功才提交目标赋值。
        if (closed && input >> comma && comma == ',' &&
            input >> number >> ending && ending == '}') {
            // 提交成功结果并返回同一流；失败路径不会执行这次赋值，但已消费的输入并不会回滚。
            entry = {name, number};
            return input;
        }
    }
    // 把自定义格式失败反映为 failbit，保留已有 EOF 或 bad 状态；返回值仍允许调用方统一检查。
    input.setstate(std::ios_base::failbit);
    return input;
}

int main()
{
    std::istringstream input{R"({ "John Marwood Cleese" , 123456 }
{"Michael Edward Palin",987654})"};
    int count = 0;
    // 用自定义 >> 作为条件，成功后再调用自定义 <<，验证格式变化不损失姓名中的空格。
    for (Entry entry{}; input >> entry;) {
        std::cout << entry << '\n';
        ++count;
    }
    assert(count == 2 && input.eof());
    if (count != 2 || !input.eof()) return 1;
    Entry unchanged{"keep", 7};
    // 用错误闭合符触发失败，断言同时检查失败状态和目标保留原值。
    std::istringstream invalid{R"({"broken",42])"};
    invalid >> unchanged;
    assert(invalid.fail() && unchanged.name == "keep" && unchanged.number == 7);
    std::cout << "invalid format: failbit, destination unchanged\n";
}
