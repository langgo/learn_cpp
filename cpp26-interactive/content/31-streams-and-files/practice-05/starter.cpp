#include <iostream>
#include <sstream>
#include <string>

int main() {
    std::string line;
    if (!std::getline(std::cin, line)) {
        std::cout << "invalid input\n";
        return 0;
    }
    std::istringstream header{line};
    long long count{};
    if (!(header >> count)) {
        std::cout << "invalid input\n";
        return 0;
    }
    // TODO：验证数量行和记录，再做实际文件往返。
    std::cout << "TODO: validate and verify roundtrip\n";
}
