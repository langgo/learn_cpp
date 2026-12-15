/*
文件：examples/11_io_and_filesystem/11_05_entry_text_roundtrip_and_commit.cpp
示例：整条记录读对后，再改写目标对象
作用：读取并输出姓名和号码，检查错误格式不会改掉原记录，再验证引号和反斜杠能够读回。
知识点：
  - << 和 >> 返回同一个流，既能连续使用，也能继续检查状态。
  - quoted 为引号和反斜杠加转义，读回时按相同规则还原。
  - 姓名、号码和标点全部读对后，才更新调用者的 Entry。
  - quoted 也能读取没有引号、由空白分隔的词，所以程序先检查开头是否有引号。
背景与标准：
  对应《A Tour of C++》第三版 §11.5；原书第 141—143 页。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++14；宏所需头文件与模块共存。
*/

#include <cassert>

import std;

// name 自己保存姓名字符；记录的文本写成带引号的姓名加整数号码。
struct Entry {
    std::string name;
    int number;
};

// 把记录写成 {"姓名", 号码}；quoted 处理姓名里的引号和反斜杠，函数返回原输出流。
std::ostream& operator<<(std::ostream& output, const Entry& entry)
{
    return output << '{' << std::quoted(entry.name) << ", " << entry.number << '}';
}

// 按相同格式读记录，全部读对后才改写 entry；格式错误会设置 failbit，entry 保持原值。
// 返回原输入流，调用者可以检查它的状态，判断记录有没有读成功。
std::istream& operator>>(std::istream& input, Entry& entry)
{
    // 先把读到的姓名和号码放在局部变量里，不边读边改 entry。
    char open = '\0', comma = '\0', close = '\0';
    std::string name;
    int number = 0;

    // quoted 也能读无引号的词，所以先用 peek 检查这里是否有引号；peek 不取走字符。
    if (!(input >> open) || open != '{' || !(input >> std::ws) || input.peek() != '"') {
        input.setstate(std::ios_base::failbit);
        return input;
    }

    if (input >> std::quoted(name) >> comma && comma == ',' && input >> number >> close && close == '}') {
        // 本例 string 使用标准分配器，swap 不抛出异常；全部读对后才交换姓名并更新号码。
        entry.name.swap(name);
        entry.number = number;
    } else {
        input.setstate(std::ios_base::failbit);
    }

    return input;
}

int main()
{
    std::istringstream input{R"({ "John Marwood Cleese", 123456 } {"Michael Edward Palin", 987654})"};
    int count = 0;
    for (Entry entry{"", 0}; input >> entry;) {
        ++count;
        std::cout << entry << '\n';
    }

    assert(count == 2);

    Entry preserved{"kept", 7};
    std::istringstream bad{R"({"bad", 3])"};

    // 末尾是 ] 而不是 }，读取失败；还没改写 preserved，所以它仍是 kept、7。
    bad >> preserved;

    assert(bad.fail() && preserved.name == "kept" && preserved.number == 7);

    std::cout << "failed input preserves: " << preserved << '\n';

    const Entry escaped{"quote \" and \\", 9};
    std::ostringstream encoded;

    encoded << escaped;

    std::istringstream decoded{encoded.str()};
    Entry restored{"", 0};
    if (!(decoded >> restored)) return 1;

    assert(restored.name == escaped.name && restored.number == 9);

    std::cout << "escaped roundtrip: true\n";
}
