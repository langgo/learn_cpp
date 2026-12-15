#include <iostream>

struct CloseAudit {};
struct RetryAudit {};
using RetryPolicy = RetryAudit;

struct Slot {
    [[no_unique_address]] CloseAudit on_close;
    [[no_unique_address]] RetryPolicy on_retry;
    int fd = -1;
};

#ifdef COURSE_TRACE_EMPTY_BASE
struct Compressed : CloseAudit {
    int fd = -1;
};

struct Separate : CloseAudit {
    CloseAudit audit;
};
#endif

int main() {
    const Slot slot{};
    // 转成同一指针类型后，只比较有效成员的地址。
    const auto *close_key = static_cast<const void *>(&slot.on_close);
    const auto *retry_key = static_cast<const void *>(&slot.on_retry);
    std::cout << (close_key == retry_key) << '\n';
#ifdef COURSE_TRACE_EMPTY_BASE
    const Compressed compressed{};
    const Separate separate{};
    const auto *compressed_base = static_cast<const CloseAudit *>(&compressed);
    const auto *separate_base = static_cast<const CloseAudit *>(&separate);
    std::cout << "empty base: "
              << (static_cast<const void *>(compressed_base) == &compressed.fd) << ' '
              << (separate_base == &separate.audit) << '\n';
#endif
}
