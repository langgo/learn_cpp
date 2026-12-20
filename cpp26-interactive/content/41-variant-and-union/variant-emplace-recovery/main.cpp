#include <iostream>
#include <stdexcept>
#include <variant>

struct Loaded {
    explicit Loaded(bool fail) {
        if (fail) {
            throw std::runtime_error("load failed");
        }
    }
};

int main() {
    std::variant<int, Loaded> result{3};
    try {
        result.emplace<Loaded>(true);
        std::cout << "loaded\n";
    } catch (const std::runtime_error &) {
        // 失败后的无值状态与旧整数是否仍活跃，必须从当前对象查询。
        bool has_old = std::get_if<int>(&result) != nullptr;
        std::cout << "caught " << std::boolalpha
                  << (result.valueless_by_exception() == !has_old) << '\n';
    }
    result.emplace<int>(7);
    std::cout << std::boolalpha << result.valueless_by_exception() << ' '
              << result.index() << ' ' << std::get<int>(result) << '\n';
}
