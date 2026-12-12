// 对应《A Tour of C++》第三版 §11.4；原书第 141—141 页。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11；宏所需头文件与模块共存。

#include <cassert>
import std;

std::vector<int> read_ints(std::istream& input, const std::string& terminator)
{
    std::vector<int> result;
    for (int value = 0; input >> value;) result.push_back(value);
    // badbit 表示底层严重错误；不能把它当作可恢复的词法失败。
    if (input.bad() || input.eof()) return result;
    if (input.fail()) {
        input.clear();
        std::string token;
        if (input >> token && token == terminator) return result;
        input.setstate(std::ios_base::failbit);
    }
    return result;
}
int main()
{
    std::istringstream stopped{"1 2 stop 9"};
    const auto values = read_ints(stopped, "stop");
    assert(values.size() == 2 && !stopped.fail());
    int next = 0;
    if (!(stopped >> next)) return 1;
    assert(next == 9);
    std::cout << "terminator recovered; next: " << next << '\n';
    std::istringstream invalid{"1 wrong"};
    const auto partial = read_ints(invalid, "stop");
    assert(partial.size() == 1 && invalid.fail());
    std::cout << "unexpected token fail: " << std::boolalpha << invalid.fail() << '\n';
    std::istringstream final_value{"42"};
    int last = 0;
    final_value >> last;
    // 成功读取末尾数值可能同时设置 eofbit，operator bool 仍为 true。
    assert(last == 42 && final_value.eof() && !final_value.fail());
    std::cout << "last value eof/bool: " << final_value.eof() << '/' << static_cast<bool>(final_value) << '\n';
}
