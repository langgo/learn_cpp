#include <iostream>
#include <type_traits>

struct Success {
    int kind;
    int count;
    int sequence;
};
struct Failure {
    int kind;
    double retry_after;
    int sequence;
};
union Reply {
    Success ok;
    Failure failure;
};

int main() {
    static_assert(std::is_standard_layout_v<Success> &&
                  std::is_standard_layout_v<Failure>);
    static_assert(std::is_standard_layout_v<Reply>);
    Reply reply{.ok = {1, 7, 42}};
    // 共同的标志用于选择活动记录。
    const int kind = reply.failure.kind;
    if (kind == 1) {
        std::cout << kind << ' ' << reply.ok.sequence << '\n';
    } else {
        std::cout << kind << ' ' << reply.failure.retry_after << '\n';
    }
}
