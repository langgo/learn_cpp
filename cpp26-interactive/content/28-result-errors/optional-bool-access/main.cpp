#include <iostream>
#include <optional>

int main() {
    std::optional<bool> flag{false};
    std::cout << std::boolalpha << flag.has_value() << ' ' << *flag << '\n';
    std::optional<int> empty;
    try {
        std::cout << empty.value() << '\n';
    } catch (const std::bad_optional_access &) {
        // value() 报告空状态；无检查 operator* 不应拿来做失败实验。
        std::cout << "bad_optional_access\n";
    }
}
