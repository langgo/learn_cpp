// 对应《A Tour of C++》§8.4；原书第 89—90 页。
// 教学重点：流状态：检查成功、区分 EOF 和失败，并消费分隔符恢复读取。

#include <cassert>
#include <ios>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

// 接收通用 istream 引用，既适用于内存文本，也适用于文件；返回的 vector 独立拥有元素。
std::vector<int> read_ints(std::istream& input)
{
    std::vector<int> result;
    // 条件检查提取返回的流，不检查 value 的真假；失败的提取结果不会加入序列。
    for (int value = 0; input >> value;) result.push_back(value);
    return result;
}

int main()
{
    std::istringstream sequence{"1 2 3"};
    const auto values = read_ints(sequence);
    // 最后一项读取成功后循环还会再试一次，读不到值时 EOF 与 fail 状态同时出现。
    assert(values.size() == 3 && sequence.eof() && sequence.fail());
    std::cout << "integers: " << values.size() << ", stopped at EOF\n";

    std::istringstream nested{"1 { 2 } 3"};
    // depth 是当前嵌套层数，不允许未打开就关闭；count 只记录成功读取的整数。
    int depth = 0;
    int count = 0;
    for (;;) {
        int value = 0;
        if (nested >> value) {
            std::cout << "value " << value << " at depth " << depth << '\n';
            ++count;
            continue;
        }
        // 先排除底层严重错误，再将 EOF 当作输入结束；不能把所有失败都视为可恢复格式问题。
        if (nested.bad()) return 1;
        if (nested.eof()) break;
        // 清除格式失败，再消费阻碍整数读取的字符，避免重复失败。
        // clear 只复位状态，输入中的花括号仍在；随后必须读取它，才能继续尝试整数。
        nested.clear();
        char delimiter = '\0';
        if (!(nested >> delimiter)) return 1;
        // 用读出的分隔符调整层级；未知分隔符或无对应开括号的闭括号属于本格式错误。
        if (delimiter == '{') ++depth;
        else if (delimiter == '}' && depth > 0) --depth;
        else {
            // setstate 在已有状态上追加 failbit，让外层代码用统一的流状态观察格式失败。
            nested.setstate(std::ios_base::failbit);
            return 1;
        }
    }
    // 对本次成功路径同时核对整数个数和配对层级；本例没有实现任意嵌套语法的完整解析器。
    assert(count == 3 && depth == 0);
    if (count != 3 || depth != 0) return 1;
    std::cout << "balanced: true\n";

    std::istringstream final_value{"9"};
    int value = 0;
    // 这次提取成功读到最后的 9，同时可能设置 eofbit；只有 eofbit 时，流条件不会变为假。
    final_value >> value;
    assert(final_value.eof() && !final_value.fail());
    // operator bool 等价于 !fail()，good() 则要求所有状态位为零，因此本例二者不同。
    std::cout << std::boolalpha << "last read succeeded: "
              << static_cast<bool>(final_value) << ", good: "
              << final_value.good() << '\n';
}
