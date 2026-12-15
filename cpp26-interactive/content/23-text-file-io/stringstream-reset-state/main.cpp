#include <iostream>
#include <sstream>

int main() {
    std::istringstream input{"12"};
    int first{};
    input >> first;
    std::cout << first << ' ' << input.eof() << ' ';

    // str 只替换字符缓冲区，先前的 eofbit 仍然存在。
    input.str("34");
    int next{7};
    input >> next;
    std::cout << next << ' ';

    // clear 只恢复状态，不移动缓冲区的读取位置。
    input.clear();
    input >> next;
    std::cout << next << '\n';
}
