#include <iostream>

struct Quota {
    int limit;
};
struct Reader : virtual Quota {};
struct Writer : virtual Quota {};

struct Session : Reader, Writer {
    constexpr explicit Session(int limit) : Quota{limit} {
    }
};

constexpr int path_total(int limit) {
    // 最派生对象为两条继承路径构造同一个 Quota。
    Session session(limit);
    const Reader &read_side = session;
    const Writer &write_side = session;
    return read_side.limit + write_side.limit;
}

constexpr int requested_quota = 7;
static_assert(path_total(requested_quota) == 2 * requested_quota);

int main() {
    std::cout << path_total(requested_quota) << '\n';
}
