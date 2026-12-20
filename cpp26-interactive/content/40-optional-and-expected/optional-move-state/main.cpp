#include <iostream>
#include <memory>
#include <optional>
#include <utility>

struct Resource {
    int value{7};
    ~Resource() {
        std::cout << "destroy " << value << '\n';
    }
};

int main() {
    std::optional<std::unique_ptr<Resource>> source{std::make_unique<Resource>()};
    auto destination = std::move(source);
    std::cout << std::boolalpha << "source " << source.has_value() << ' '
              << (source && static_cast<bool>(*source)) << '\n';
    std::cout << "destination " << destination.has_value() << ' '
              << (destination && static_cast<bool>(*destination)) << '\n';
    // 外层有值、内层指针非空，才能读取资源。
    if (destination && *destination) {
        std::cout << "value " << (**destination).value << '\n';
    }

    destination->reset();
    std::cout << "after first reset " << destination.has_value() << ' '
              << (destination && static_cast<bool>(*destination)) << '\n';
    destination.reset();
    std::cout << "after outer reset " << destination.has_value() << '\n';
    source.reset();
    std::cout << "source reset " << source.has_value() << '\n';
}
