#include <iostream>
#include <memory>
#include <utility>

struct Content {
    virtual ~Content() = default;
};
struct Text : Content {
    int count = 7;
};
struct Image : Content {};

std::shared_ptr<Content> load(bool text) {
    if (text) {
        return std::make_shared<Text>();
    }
    return std::make_shared<Image>();
}

int main() {
    auto current = load(true);
    // 右值重载只在转型成功时移交这份共享所有权。
    auto selected = std::dynamic_pointer_cast<Text>(std::move(current));
    std::cout << std::boolalpha << bool(selected) << ' ' << bool(current) << '\n';
    if (selected) {
        std::cout << selected->count << '\n';
    }
}
