#include <iostream>
#include <string>
#include <tuple>

int main() {
    std::tuple<int, std::string> record{3, "cpp"};
    // 元组各位置依次作为参数传入，不改变函数的普通调用规则。
    auto text = std::apply(
        [](int count, const std::string &label) {
            return label + " " + std::to_string(count);
        },
        record);
    std::cout << text << "\n";
}
