#include <iostream>
#include <sstream>

int main() {
    std::istringstream input{"oops"};
    int value{};
    try {
        input.exceptions(std::ios::failbit | std::ios::badbit);
        std::cout << "mask set\n";
        input >> value;
        std::cout << "value " << value << '\n';
    } catch (const std::ios_base::failure &) {
        // 转入 catch 不会自动清除导致失败的状态或输入字符。
        std::cout << "caught fail=" << std::boolalpha << input.fail() << '\n';
    }
}
