// 对应《A Tour of C++》第三版 §4.5.1，书内第 49 页。
// 教程运行补充：原书断言片段见对应文档，这里用计数演示关闭断言后的行为。
// 本例要点：先完成程序必须做的动作，再用 assert 检查结果。
// 定义 NDEBUG 后，assert(...) 连括号内的表达式都不执行。
// 因此不能把 ++increments 这类必须执行的动作只写在 assert 里。
// 最低标准：C++23（import std）；不含模块导入时的运行补充最低标准为 C++11。

#include <cassert>

import std;

// text 可以指向空字符串 ""，但不能是 nullptr，且必须指向有效的、以 '\0' 结尾的字符串。
// strlen 计算 '\0' 之前的字节数；"C++" 的长度是 3，空字符串的长度是 0。
std::size_t checked_length(const char* text) {
    // 开启断言时检查指针是否为 nullptr；失败会终止程序，不是抛出异常。
    // 定义 NDEBUG 后，这个检查完全不执行，后面的 strlen 仍会执行。
    // 因此调用者仍需保证 text 有效；断言也不能判断一个非空指针是否指向合法字符串。
    assert(text != nullptr);

    return std::strlen(text);
}

int main() {
    int increments = 0;
    // 用计数加一模拟程序必须完成的动作：无论是否定义 NDEBUG，都要执行。
    ++increments;

    // 只检查已经得到的结果；即使删掉断言，前面的加一也已完成。
    // 不写 assert(++increments == 1)，否则关闭断言时连加一动作也会消失。
    assert(increments == 1);

    const auto length = checked_length("C++");
    // 这是普通 if，不受 NDEBUG 控制；用它确认两种模式下都得到 length=3、increments=1。
    if (length != 3 || increments != 1)
        return 1;
#ifdef NDEBUG
    std::cout << "assert enabled=false\n";
#else
    std::cout << "assert enabled=true\n";
#endif

    std::cout << "length=" << length << " increments=" << increments << '\n';
}
