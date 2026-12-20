#include <iostream>
#include <sstream>
#include <string>

namespace calc {
long long add(long long left, long long right);
long long multiply(long long left, long long right);
}
namespace calc {
long long add(long long left, long long right) {
    return left + right;
}
long long multiply(long long left, long long right) {
    return left * right;
}
}
bool read_integer(std::istream &input, long long &value) {
    std::string token;
    if (!(input >> token))
        return false;
    // 先按空白取出一个字段，再要求整数解析消耗整个字段。
    std::istringstream fields{token};
    return (fields >> value) && fields.eof();
}

bool no_extra_input(std::istream &input) {
    input >> std::ws;
    return input.eof() && !input.bad();
}

int main() {
    long long left{}, right{};
    if (!read_integer(std::cin, left) || !read_integer(std::cin, right) ||
        left < -100 || left > 100 || right < -100 || right > 100 ||
        !no_extra_input(std::cin)) {
        std::cout << "invalid input\n";
        return 0;
    }
    // 调用前已证明加法和乘法范围，不在溢出后补检查。
    std::cout << "sum=" << calc::add(left, right)
              << " product=" << calc::multiply(left, right) << "\n";
}
