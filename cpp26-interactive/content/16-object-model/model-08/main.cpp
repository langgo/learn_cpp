#include <iostream>
#include <utility>
#include <type_traits>

struct Member {
    Member() = default;
    Member(const Member &) {
        std::cout << "member copy\n";
    }
    Member(Member &&) noexcept {
        std::cout << "member move\n";
    }
};
struct Quiet {
    Member member;
};
struct Logged {
    Member member;
    // 即使 = default，这仍是用户声明的析构，抑制隐式移动。
    ~Logged() = default;
};

int main() {
    std::cout << std::boolalpha << std::is_move_constructible<Logged>::value << " "
              << std::is_nothrow_move_constructible<Logged>::value << "\n";
    Logged first;
    Logged copied_from_rvalue = std::move(first);
    Quiet second;
    Quiet moved = std::move(second);
    static_cast<void>(copied_from_rvalue);
    static_cast<void>(moved);
}
