#include <expected>
#include <iostream>
#include <optional>

enum class LookupError {
    unavailable
};

std::expected<std::optional<int>, LookupError> lookup(bool ready, bool found) {
    if (!ready) {
        return std::unexpected(LookupError::unavailable);
    }
    if (!found) {
        return std::optional<int>{};
    }
    return std::optional<int>{7};
}

void print(std::expected<std::optional<int>, LookupError> result) {
    // 外层区分操作失败，内层区分成功但没有找到值。
    if (!result) {
        std::cout << "operation error\n";
    } else if (!*result) {
        std::cout << "success not found\n";
    } else {
        std::cout << "success value " << **result << '\n';
    }
}

int main() {
    print(lookup(false, false));
    print(lookup(true, false));
    print(lookup(true, true));
}
