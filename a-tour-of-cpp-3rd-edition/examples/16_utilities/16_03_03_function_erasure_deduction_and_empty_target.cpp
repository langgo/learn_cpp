/*
文件：examples/16_utilities/16_03_03_function_erasure_deduction_and_empty_target.cpp
示例：推导 function 的参数类型，换掉保存的函数，再检查空调用
作用：从长度函数推导包装签名，先执行倍增再换为加五操作，最后捕获调用空包装的异常。
知识点：
  - C++17 起，可以从函数指针推导 function 的参数和返回类型。
  - function 能换成另一种可复制的函数对象，但参数和返回类型不变。
  - function 没有保存函数时，调用会抛 bad_function_call；可以先用 if 检查。
背景与标准：
  对应《A Tour of C++》第 3 版 §16.3.3（function）；书页 217。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++17。
*/

#include <cassert>

import std;

// 把字符数转成 int 返回；要得到完整长度，text.size() 不能超过 int 的最大值。
// 只读取 text，不保存引用，也不会检查长度是否超出范围。
int length(const std::string& text) { return static_cast<int>(text.size()); }

int main()
{
    std::function deduced{length}; // 推导出 int(const string&) 签名。
    std::function<int(int)> operation = [](int value) { return value * 2; };

    // 保存的是本次调用的整数结果；之后更换包装目标不会回溯改变 doubled。
    const int doubled = operation(3);
    operation = [](int value) { return value + 5; }; // 换一个函数对象，仍按 int(int) 调用。

    assert(deduced("fish") == 4 && doubled == 6 && operation(3) == 8);

    std::cout << "length=" << deduced("fish") << " double=" << doubled
              << " add=" << operation(3) << '\n';

    // 默认构造没有目标，空状态合法；只有尝试调用时才检查并抛出异常。
    std::function<void()> empty;
    try {
        empty(); // 空 function 调用抛 bad_function_call。
        return 1;
    } catch (const std::bad_function_call&) {
        std::cout << "empty target caught\n";
    }
}
