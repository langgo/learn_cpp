/*
文件：examples/16_utilities/16_09_explicit_time_units_and_recoverable_failure.cpp
示例：返回可选毫秒时长，把非法输入交给调用者处理
作用：将 2300 微秒截断为 2 毫秒，将负数返回为空，检查两种结果并显示单位。
知识点：
  - chrono 类型直接写明时间单位，调用者不会把微秒和毫秒混在一起。
  - 换成整数毫秒时向零截断，不足一毫秒的部分会丢掉。
  - 负数输入返回空 optional，让调用者处理；读取结果前先检查有没有值。
背景与标准：
  对应《A Tour of C++》第 3 版 §16.9（Advice）；书页 225。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20。
*/

#include <cassert>

import std;

// 输入按微秒计算；负数返回 nullopt，非负数换成整数毫秒，不足一毫秒的部分丢掉。
// 返回值按值保存这个时长；调用者要先检查有没有值。
std::optional<std::chrono::milliseconds> delay(int microseconds)
{
    if (microseconds < 0) return std::nullopt;

    // 先排除负数，再换算成毫秒；不足一毫秒的部分不进入结果。
    return std::chrono::duration_cast<std::chrono::milliseconds>(
        std::chrono::microseconds{microseconds});
}

int main()
{
    const auto valid = delay(2300);
    const auto invalid = delay(-1);

    // 短路求值先确认 valid 有值，再通过箭头读取内部时长。
    assert(valid && valid->count() == 2 && !invalid);

    std::cout << "delay=" << *valid << " invalid=" << !invalid << '\n';
}
