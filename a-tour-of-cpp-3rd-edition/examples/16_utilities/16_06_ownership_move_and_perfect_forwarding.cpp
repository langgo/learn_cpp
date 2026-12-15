/*
文件：examples/16_utilities/16_06_ownership_move_and_perfect_forwarding.cpp
示例：转移指针的删除责任，重新使用字符串，并保留参数值类别
作用：转交唯一整数所有权，比较字符串复制与移动入容器，重赋移动源后交换两个字符串，并展示转发重载选择。
知识点：
  - move 只让表达式可以被当作右值；后面的构造或赋值才可能转移资源。
  - 移动 unique_ptr 后原指针为空；字符串仍是有效对象，但原内容是什么没有统一保证。
  - 参数传进函数后，参数名本身是左值；forward 可以恢复调用前的左值或右值类别。
背景与标准：
  对应《A Tour of C++》第 3 版 §16.6（move() and forward()）；书页 223。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++14。
*/

#include <cassert>

import std;

// 交换两个对象；T 要能从 T&& 创建对象，也要能从 T&& 赋值。
// 如果两个参数指向同一个对象，T 的移动赋值还要能处理自己赋值给自己。
// 操作抛异常后的对象状态由 T 决定，本函数不会恢复已经完成的修改。
template<typename T>
void exchange_values(T& first, T& second)
{
    // 先移动构造临时值，再进行两次移动赋值。
    T temporary{std::move(first)};
    first = std::move(second);
    second = std::move(temporary);
}

const char* category(const std::string&) { return "lvalue"; }

const char* category(std::string&&) { return "rvalue"; }

// 按原来的左值或右值类别调用 category，返回对应的固定字符串，不保存参数。
// 传入的参数必须能这样调用 category。
template<typename T>
const char* relay(T&& value)
{
    // value 作为参数名是左值；forward<T> 把它恢复为调用前的值类别。
    return category(std::forward<T>(value));
}

int main()
{
    auto owner = std::make_unique<int>(2);
    auto receiver = std::move(owner);

    assert(!owner && *receiver == 2); // unique_ptr 对源为空有明确保证。

    std::string first = "Hello";
    std::string second = "World";
    std::vector<std::string> values;

    // first 是已有字符串，这次插入会复制它；emplace_back(first) 也会从它复制一个字符串。
    values.push_back(first);
    values.push_back(std::move(second));
    second = "reused"; // 先赋新值，再使用；不假定移动后的字符串为空。
    values.emplace_back(first);

    assert(first == "Hello" && values[1] == "World");

    exchange_values(first, second);

    std::cout << "owner=" << *receiver << " swapped=" << first << ',' << second << '\n';
    std::cout << "forward=" << relay(first) << ',' << relay(std::string{"temporary"}) << '\n';
}
