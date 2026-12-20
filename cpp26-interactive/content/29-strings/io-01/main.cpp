#include <iostream>
#include <string>

int main() {
    std::string text{"red,green,blue"};
    auto position = text.find("green");
    if (position == std::string::npos)
        return 1;
    auto saved = text.substr(position, 5); // 返回拥有副本，非借用视图。
    text.replace(position, 5, "gold");
    std::cout << saved << " " << text << "\n";
    std::cout << std::boolalpha << (text.find("violet") == std::string::npos) << "\n";
}
