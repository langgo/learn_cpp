#include <iostream>
#include <type_traits>

struct Plain {
    int value;
};
struct UserProvided {
    int value;
    UserProvided() {
    }
};
struct Label {
    int value;
    explicit Label(int number = 4) : value(number) {
    }
};
// 这是函数声明：返回 Label，没有形参，并不是对象定义。
Label declared();

int main() {
    int zero{};
    int copied = 7;
    int direct(9);
    Plain aggregate{};
    Label label{};
    std::cout << zero << " " << copied << " " << direct << " " << aggregate.value << " "
              << label.value << "\n";
    std::cout << std::boolalpha << std::is_function<decltype(declared)>::value << "\n";
    // 用户提供的空构造不会给 value 初始化，本例不创建并读取该错误状态。
}
