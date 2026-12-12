// 对应《A Tour of C++》第 3 版 §16.6（move() and forward()）；书页 223。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++14。。
#include <cassert>
import std;
template<typename T>
void exchange_values(T& first, T& second)
{
    T temporary{std::move(first)};
    first = std::move(second);
    second = std::move(temporary);
}
const char* category(const std::string&) { return "lvalue"; }
const char* category(std::string&&) { return "rvalue"; }
template<typename T>
const char* relay(T&& value)
{
    return category(std::forward<T>(value)); // 按推导的 T 恢复原值类别。
}
int main()
{
    auto owner = std::make_unique<int>(2);
    auto receiver = std::move(owner);
    assert(!owner && *receiver == 2); // unique_ptr 对源为空有明确保证。
    std::string first = "Hello";
    std::string second = "World";
    std::vector<std::string> values;
    values.push_back(first);
    values.push_back(std::move(second));
    second = "reused"; // 先赋新值，再使用；不假定移动后的字符串为空。
    values.emplace_back(first);
    assert(first == "Hello" && values[1] == "World");
    exchange_values(first, second);
    std::cout << "owner=" << *receiver << " swapped=" << first << ',' << second << '\n';
    std::cout << "forward=" << relay(first) << ',' << relay(std::string{"temporary"}) << '\n';
}
