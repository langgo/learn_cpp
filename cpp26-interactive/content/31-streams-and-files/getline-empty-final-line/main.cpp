#include <iostream>
#include <sstream>
#include <string>

int main() {
    std::istringstream input{"A\n\nB"};
    std::string line;
    // 按本次 getline 的结果循环，保留空行和没有末尾换行的最后一行。
    while (std::getline(input, line)) {
        std::cout << '[' << line << "]\n";
    }
}
