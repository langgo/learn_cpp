#include <iostream>
#include <tuple>

void display(int number) {
    const auto values = std::tuple{number, "hello", 2.5};
    // 每项分别生成并检查代码，输出动作仍发生在运行期。
    template for (const auto &item : values) {
        std::cout << item << "\n";
    }
}

int main() {
    display(1);
}
