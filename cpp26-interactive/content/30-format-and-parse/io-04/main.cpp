#include <iostream>
#include <sstream>
#include <string>
#include <limits>

int main() {
    std::istringstream input{"7\nAda Lovelace\n"};
    int number{};
    if (!(input >> number))
        return 1;
    std::string line;
    if (!std::getline(input, line))
        return 1; // 消耗数字后残留的换行，得到空行。
    std::cout << "[" << line << "]\n";
    if (!std::getline(input, line))
        return 1;
    std::cout << number << " [" << line << "]\n";
    std::istringstream deliberate{"7\nAda Lovelace\n"};
    if (!(deliberate >> number))
        return 1;
    deliberate.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    if (!std::getline(deliberate, line))
        return 1;
    std::cout << "[" << line << "]\n";
}
