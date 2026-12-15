/*
文件：examples/05_classes/05_04_virtual_dispatch_and_qualified_calls.cpp
示例：虚函数动态分派与显式基类调用
作用：通过 Speaker 引用调用 SpecialSpeaker，得到代码 2；明确指定基类函数后得到代码 1。
知识点：
  - 基类引用仍指向原派生对象，普通虚调用选择派生类的覆盖函数。
  - override 让编译器核对函数是否确实覆盖基类接口。
  - 用基类名限定调用时，直接执行基类版本，不再根据实际对象选择。
背景与标准：
  对应《A Tour of C++》第三版 §5.4；书内第 62 页。
  教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11。
*/

#include <cassert>

import std;

class Speaker {
public:
    virtual int code() const noexcept { return 1; }

    virtual ~Speaker() = default;
};

class SpecialSpeaker final : public Speaker {
public:
    int code() const noexcept override { return 2; }
};

// 参数写的是 Speaker，调用 code 时仍会按原对象的实际类型选择函数。
int read_code(const Speaker& speaker) {
  return speaker.code();
}

int main() {
    SpecialSpeaker special;
    const Speaker& interface = special;
    const int dynamic_code = read_code(interface);

    // 明确指定基类函数，这次直接调用基类版本，不按派生类型选择。
    const int base_code = special.Speaker::code();

    assert(dynamic_code == 2 && base_code == 1);

    std::cout << "virtual=" << dynamic_code << ", qualified=" << base_code << '\n';
}
