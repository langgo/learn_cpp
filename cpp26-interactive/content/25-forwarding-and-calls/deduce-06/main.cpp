#include <iostream>
#include <string>
#include <type_traits>
#include <utility>

void destination(const std::string &value) {
    std::cout << "const& " << value << "\n";
}
void destination(std::string &&value) {
    std::cout << "&& " << value << "\n";
}
template <class T> void relay(T &&value) {
    // 具名 value 是左值，forward 用推导的 T 恢复调用意图。
    destination(std::forward<T>(value));
}

int main() {
    std::string text{"hello"};
    // forward 的返回类型是 T&&；代入引用类型后仍要应用引用折叠。
    static_assert(
        std::is_same<decltype(std::forward<std::string &>(text)), std::string &>::value,
        "forward<string&> must return string&");
    static_assert(
        std::is_same<decltype(std::forward<std::string>(text)), std::string &&>::value,
        "forward<string> must return string&&");
    relay(text);
    relay(std::string{"world"});
    destination(std::move(text));
    std::cout << text << "\n";
}
