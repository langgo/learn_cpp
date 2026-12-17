/*
文件：examples/15_pointers_and_value_containers/15_04_03_any_type_checks_and_cast_failures.cpp
示例：检查 any 保存的类型，修改里面的字符串，再清空 any
作用：将输入消息保存在 any 中，用指针转换追加感叹号，捕获错误的整数转换，再替换为整数错误码并清空。
知识点：
  - any 保存一个可复制的对象，并记住它的类型；不用提前列出所有可能的类型。
  - any_cast 的指针形式类型不符时返回 nullptr，值或引用形式抛 bad_any_cast。
  - any_cast 要写出实际保存的类型，不会自动把整数转成浮点数。
背景与标准：
  对应《A Tour of C++》第 3 版 §15.4.3（any）；书页 211。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++17。
*/

#include <cassert>

import std;

// 从传入的流读取一行：有非空消息就让 any 保存 string，否则让它保存整数 42。
// 返回的 any 保存自己的对象；读取或创建对象时抛出的异常，本函数不处理，继续交给调用者。
std::any compose_message(std::istream& input)
{
    std::string message;
    if (std::getline(input, message) && !message.empty()) return message;
    return 42;
}

int main()
{
    std::istringstream input{"hello\n"};
    std::any message = compose_message(input);

    // 指针形式失败时返回 nullptr；引用形式失败时抛异常。
    if (auto* text = std::any_cast<std::string>(&message)) {
        // text 指向 any 里面的字符串；any 换成别的值、清空或被销毁后，就不能再用 text。
        *text += "!";
        std::cout << *text << '\n';
    }

    assert(std::any_cast<int>(&message) == nullptr);

    try {
        static_cast<void>(std::any_cast<int>(message));
        return 1;
    } catch (const std::bad_any_cast&) {
        std::cout << "wrong type caught\n";
    }

    std::istringstream empty_input;
    message = compose_message(empty_input);

    assert(std::any_cast<int>(message) == 42);

    // reset 销毁所保存的整数，使 any 进入空状态；不是把整数值改成零。
    message.reset();

    std::cout << "empty=" << !message.has_value() << '\n';
}
