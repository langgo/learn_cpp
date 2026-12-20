#include <iostream>
#include <string>
#include <utility>

struct Widget {
    std::string name;

    explicit Widget(std::string value) : name(std::move(value)) {
    }
    ~Widget() = default;

    Widget(const Widget &other) : name(other.name) {
        std::cout << "copy ctor\n";
    }

    // 补回移动操作时，同时明确保留原本需要的复制赋值。
    Widget(Widget &&) = default;
    Widget &operator=(const Widget &) = default;
    Widget &operator=(Widget &&) = default;
};

int main() {
    Widget first{"a"};
    Widget copied = first;
    Widget moved = std::move(first);
    copied = moved;
    copied = std::move(moved);
    std::cout << "result " << copied.name << '\n';
}
