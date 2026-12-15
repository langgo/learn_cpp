#include <iostream>
#include <variant>
#include <string>

struct Print {
    void operator()(int item) const {
        std::cout << item << "\n";
    }
    void operator()(const std::string &item) const {
        std::cout << item << "\n";
    }
};

int main() {
    std::variant<int, std::string> value{7};
    // 访问器明确覆盖所有候选类型；新增候选后也要重新检查。
    std::visit(Print{}, value);
    // 切换活跃类型后，旧值不能再按原类型读取。
    value = std::string{"hello"};
    std::visit(Print{}, value);
}
