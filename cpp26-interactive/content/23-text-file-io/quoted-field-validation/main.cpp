#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>

bool restore(std::istream &input, std::string &label) {
    input >> std::ws;
    if (input.peek() != '"') {
        return false;
    }
    std::string candidate;
    if (!(input >> std::quoted(candidate))) {
        return false;
    }
    input >> std::ws;
    if (!input.eof()) {
        return false;
    }
    // 整个字段通过检查后才替换原值。
    label.swap(candidate);
    return true;
}

int main() {
    std::string label = "old";
    std::ostringstream out;
    out << std::quoted(std::string{R"(bay "7")"});
    const std::string encoded = out.str();
    std::cout << encoded << '\n';

    std::istringstream valid("  " + encoded + "  ");
    const bool restored = restore(valid, label);
    std::cout << restored << ' ' << std::quoted(label) << '\n';

    std::istringstream invalid("bare");
    const bool accepted = restore(invalid, label);
    std::cout << accepted << ' ' << std::quoted(label) << '\n';
}
