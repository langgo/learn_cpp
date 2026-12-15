#include <iostream>
#include <sstream>
#include <string>
#include <utility>

struct Score {
    std::string name;
    int points;
};
std::ostream &operator<<(std::ostream &output, const Score &value) {
    return output << value.name << " " << value.points;
}
std::istream &operator>>(std::istream &input, Score &value) {
    std::string name;
    int points{};
    if (!(input >> name >> points))
        return input;
    if (points < 0) {
        input.setstate(std::ios::failbit);
        return input;
    }
    value = Score{std::move(name), points}; // 完整读取并验证后才更新目标。
    return input;
}

int main() {
    Score value{"old", 5};
    std::istringstream good{"Ada 8"};
    if (!(good >> value))
        return 1;
    std::cout << value << "\n";
    std::istringstream bad{"Grace -1"};
    bad >> value;
    std::cout << std::boolalpha << bad.fail() << " " << value << "\n";
}
