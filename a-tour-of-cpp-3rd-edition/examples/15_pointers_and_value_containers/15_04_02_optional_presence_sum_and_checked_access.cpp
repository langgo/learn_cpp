/*
文件：examples/15_pointers_and_value_containers/15_04_02_optional_presence_sum_and_checked_access.cpp
示例：用 optional 返回消息、处理缺少的数值，并检查空值读取
作用：读取非空消息，把缺失的整数当作零求和，展示空 optional 的备用值，并捕获 value() 的检查异常。
知识点：
  - optional 自己保存一个值；先用 if 检查有没有值，再读取。
  - 使用 * 或 -> 前必须有值；空 optional 调用 value() 会抛 bad_optional_access。
  - value_or 返回已有值或备用值，不会把备用值写回原 optional。
背景与标准：
  对应《A Tour of C++》第 3 版 §15.4.2（optional）；书页 210。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++17。
*/

#include <cassert>

import std;

// 从传入的流读取一行并返回非空字符串；读取失败或字符串为空时返回 nullopt。
// 不保存流的引用；如果流按设置抛出异常，本函数不捕获，异常交给调用者。
std::optional<std::string> compose_message(std::istream& input)
{
    std::string message;
    if (std::getline(input, message) && !message.empty()) return message;

    return std::nullopt;
}

// 没有值的参数当作零；从零开始相加时，每一步结果都不能超出 int 范围。
int sum(std::optional<int> first, std::optional<int> second)
{
    int result = 0;
    if (first) result += *first; // 解引用前检查是否有值。
    if (second) result += *second;
    return result;
}

int main()
{
    std::istringstream input{"hello\n"};
    if (auto message = compose_message(input)) std::cout << *message << '\n';

    assert(sum(17, 19) == 36 && sum(17, {}) == 17 && sum({}, {}) == 0);

    std::cout << sum(17, 19) << ' ' << sum(17, {}) << ' ' << sum({}, {}) << '\n';

    std::optional<int> empty;

    // value_or(8) 返回备用整数，empty 本身仍为空，后面的 value() 调用仍会失败。
    std::cout << "fallback=" << empty.value_or(8) << '\n';

    try {
        static_cast<void>(empty.value()); // value() 与 operator* 对空值的处理不同。
        return 1;
    } catch (const std::bad_optional_access&) {
        std::cout << "checked access caught\n";
    }
}
