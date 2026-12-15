#include <iostream>
#include <string>
#include <utility>

struct Widget {
    std::string name;

    explicit Widget(std::string value) : name(std::move(value)) {
    }

    ~Widget() {
        std::cout << "destroy: " << name << '\n';
    }
};

Widget make_widget() {
    // 按值返回，让调用方获得结果对象，而不是借用函数内的临时对象。
    return Widget{"temp"};
}

int main() {
    std::cout << "before\n";
    {
        const Widget &widget = make_widget();
        std::cout << widget.name << '\n';
    }
    std::cout << "after\n";
}
