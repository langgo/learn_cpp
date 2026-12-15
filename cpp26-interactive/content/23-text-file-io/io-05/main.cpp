#include <iostream>
#include <sstream>
#include <limits>

int main() {
    std::istringstream input{"oops\n42\n"};
    int value{};
    input >> value;
    std::cout << std::boolalpha << input.fail() << " " << input.eof() << "\n";
    input.clear(); // 解除失败状态，不会移走坏字符。
    input.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    if (!(input >> value))
        return 1;
    std::cout << value << " " << static_cast<bool>(input) << "\n";
    int next{};
    input >> next; // 跳过最后换行后遇到末尾，没有读到下一整数。
    std::cout << input.fail() << " " << input.eof() << "\n";
}
