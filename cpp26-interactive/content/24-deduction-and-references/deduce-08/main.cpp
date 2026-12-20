#include <iostream>
#include <utility>
#include <string>
#include <type_traits>

template <class T> struct Box {
    T value;
    explicit Box(T item) : value(std::move(item)) {
    }
};
// 字符指针输入统一推导成拥有内容的字符串，而不是借用指针。
Box(char *) -> Box<std::string>;
Box(const char *) -> Box<std::string>;

int main() {
    Box number{7};
    Box text{"hello"};
    static_assert(std::is_same_v<decltype(number), Box<int>>);
    static_assert(std::is_same_v<decltype(text), Box<std::string>>);
    std::pair pair{2, 3.5};
    std::cout << number.value << " " << text.value << " " << pair.first << " "
              << pair.second << "\n";
}
