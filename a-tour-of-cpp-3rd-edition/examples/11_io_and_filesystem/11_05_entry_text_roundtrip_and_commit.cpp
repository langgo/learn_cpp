// 对应《A Tour of C++》第三版 §11.5；原书第 141—143 页。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++14；宏所需头文件与模块共存。

#include <cassert>
import std;

struct Entry {
    std::string name;
    int number;
};
std::ostream& operator<<(std::ostream& output, const Entry& entry)
{
    // quoted 对引号和反斜杠做转义，输入输出遵守同一约定。
    return output << '{' << std::quoted(entry.name) << ", " << entry.number << '}';
}
std::istream& operator>>(std::istream& input, Entry& entry)
{
    char open = '\0', comma = '\0', close = '\0';
    std::string name;
    int number = 0;
    // 先读取到局部变量；格式错误时，保留调用者原来的 Entry。
    if (!(input >> open) || open != '{' || !(input >> std::ws) || input.peek() != '"') {
        input.setstate(std::ios_base::failbit);
        return input;
    }
    if (input >> std::quoted(name) >> comma && comma == ',' && input >> number >> close && close == '}') {
        // std::string 使用标准 allocator，swap 不抛出异常；解析成功后统一更新记录。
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
