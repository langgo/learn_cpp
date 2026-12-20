#include <iostream>
#include <type_traits>
#include <utility>

struct CopyOnly {
    CopyOnly() = default;
    CopyOnly(const CopyOnly &) {
        std::cout << "copy\n";
    }
};

struct DeletedMove {
    DeletedMove() = default;
    DeletedMove(const DeletedMove &) = default;
    // 被删除的函数仍参与重载；它匹配得更好时，调用会被拒绝。
    DeletedMove(DeletedMove &&) = delete;
};

int main() {
    CopyOnly first;
    CopyOnly second = std::move(first);
    static_cast<void>(second);
    std::cout << std::boolalpha << std::is_move_constructible<CopyOnly>::value << ' '
              << std::is_move_constructible<DeletedMove>::value << '\n';
}
