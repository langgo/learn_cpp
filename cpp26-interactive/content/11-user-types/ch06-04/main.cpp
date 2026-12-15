#include <iostream>

struct Config {
    int port{80};
    bool enabled{false};
};

int main() {
    // 指定项仍须遵循成员声明顺序；省略项优先使用默认成员初值。
    Config config{.port = 8080, .enabled = true};
    std::cout << config.port << " " << std::boolalpha << config.enabled << "\n";
}
