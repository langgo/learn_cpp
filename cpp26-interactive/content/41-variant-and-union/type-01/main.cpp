#include <iostream>
#include <variant>

union Number {
    int whole;
    double fraction;
};

int main() {
    std::variant<int, double> modern{7};
    std::cout << "variant: " << std::get<int>(modern) << " ";
    modern = 2.5;
    // 查询当前活跃类型，确认拿到有效指针后再读取。
    if (const double *fraction = std::get_if<double>(&modern)) {
        std::cout << *fraction << "\n";
    } else {
        std::cout << "no double\n";
    }
    Number legacy{7};
    std::cout << "union: " << legacy.whole << " ";
    // 对本例平凡标量成员赋值切换活跃成员，只读当前成员。
    legacy.fraction = 2.5;
    std::cout << legacy.fraction << "\n";
}
