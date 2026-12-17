/*
文件：examples/11_io_and_filesystem/11_04_stream_fail_recovery_and_eof.cpp
示例：识别停止词，并检查读取失败的原因
作用：读到 stop 后继续读取 9，检查读到错误词时留下的失败状态，再观察末尾整数成功读入时的状态。
知识点：
  - badbit 记录底层严重错误，failbit 记录格式提取等操作失败。
  - clear() 只重设状态，不删输入字符，也不修复设备。
  - 匹配停止词后保留读词后的状态；不认识的词会设置 failbit。
  - 读到输入末尾时可以成功取得最后一个值；只有 eofbit 时，流转为 bool 仍是 true。
背景与标准：
  对应《A Tour of C++》第三版 §11.4；原书第 141—141 页。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11；宏所需头文件与模块共存。
*/

#include <cassert>

import std;

// 返回已经读到的整数；如果到了输入末尾或遇到底层严重错误，不清除流的状态。
// 读整数失败，但还没到输入末尾时，尝试读取停止词。
// 词与 terminator 相同就返回，保留读词后的流状态；读词失败或不匹配时设置 failbit。
std::vector<int> read_ints(std::istream& input, const std::string& terminator)
{
    std::vector<int> result;
    for (int value = 0; input >> value;) result.push_back(value);

    // badbit 说明底层读写出了严重错误；不能只清掉状态，把这种情况当成读到了错误的词。
    if (input.bad() || input.eof()) return result;
    if (input.fail()) {
        // clear 让流可以再次读取；它不删字符，刚才没读出的词还留在输入中。
        input.clear();
        std::string token;
        if (input >> token && token == terminator) return result;

        // 没有读到指定的 terminator，或读词失败；设置 failbit，让调用者知道输入不符合要求。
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

    // 42 已经读入，但也到了末尾；只有 eofbit 时，流转成 bool 仍是 true。
    assert(last == 42 && final_value.eof() && !final_value.fail());

    std::cout << "last value eof/bool: " << final_value.eof() << '/' << static_cast<bool>(final_value) << '\n';
}
