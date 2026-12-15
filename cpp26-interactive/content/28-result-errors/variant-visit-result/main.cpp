#include <iostream>
#include <variant>

struct Identity {
    int operator()(int item) const {
        return item;
    }
    double operator()(double item) const {
        return item;
    }
};

int main() {
    std::variant<int, double> value{5};
    // 基础 visit 的每种调用都返回 double 类型的值。
    auto numeric = [](auto item) -> double {
        return static_cast<double>(item);
    };
    std::cout << "uniform " << std::visit(numeric, value) << '\n';
    // C++20：明确要求把每种重载的结果转换为 double。
    std::cout << "explicit " << std::visit<double>(Identity{}, value) << '\n';
    value = 2.5;
    std::cout << "changed " << std::visit<double>(Identity{}, value) << '\n';
}
