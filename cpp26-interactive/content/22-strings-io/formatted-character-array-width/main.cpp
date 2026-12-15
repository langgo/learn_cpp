#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>

int main() {
    std::istringstream words{"abcdefghijklmnop"};
    // 预先用非零字符填满两块缓冲区，方便观察提取写入的终止零。
    char first[5] = {'?', '?', '?', '?', '?'};
    char second[5] = {'?', '?', '?', '?', '?'};
    if (!(words >> std::setw(4) >> first)) {
        return 1;
    }
    const auto first_width = words.width();
    if (!(words >> second)) {
        return 1;
    }
    const auto second_width = words.width();

    std::string remaining;
    if (!(words >> remaining)) {
        return 1;
    }
    std::cout << first << ' ' << second << '\n'
              << first_width << ' ' << second_width << '\n'
              << std::boolalpha << (first[3] == '\0') << ' ' << (second[4] == '\0')
              << '\n'
              << remaining << '\n';
}
