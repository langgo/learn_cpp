#include <iostream>

struct Report {
    void print(this const auto &self) {
        std::cout << self.label() << '\n';
    }
    const char *label() const {
        return "text";
    }
};

struct JsonReport : Report {
    const char *label() const {
        return "json";
    }
};

int main() {
    JsonReport report;
    // 引用的静态类型决定显式对象参数的推导。
    const auto &view = report;
    view.print();
}
