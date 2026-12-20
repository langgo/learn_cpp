#include <array>
#include <iostream>
#include <sstream>

int main() {
    std::istringstream input{"ABC"};
    std::array<char, 5> buffer{};
    input.read(buffer.data(), static_cast<std::streamsize>(buffer.size()));
    const std::streamsize count = input.gcount();
    if (input.bad()) {
        return 1;
    }
    std::cout << "count " << count << " eof=" << std::boolalpha << input.eof()
              << " fail=" << input.fail() << '\n';
    // 短读后只处理实际取得的 count 项，不输出整个缓冲区。
    std::cout.write(buffer.data(), count);
    std::cout << '\n';
}
