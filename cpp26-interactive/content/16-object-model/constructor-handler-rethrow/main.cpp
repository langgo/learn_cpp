#include <iostream>

struct OpenError {};

struct Trace {
    int alive = 0;
    int logged = 0;
    int caught = 0;
};

struct Lease {
    Trace &trace;
    explicit Lease(Trace &state) : trace(state) {
        ++trace.alive;
    }
    ~Lease() {
        --trace.alive;
    }
};

int load_limit(bool fail) {
    if (fail) {
        throw OpenError{};
    }
    return 8;
}

struct Client {
    Lease lease;
    int limit;
    Client(Trace &trace, bool fail) try : lease(trace), limit(load_limit(fail)) {
    } catch (const OpenError &) {
        // 此时成员已清理，只更新构造函数参数引用的外部记录。
        ++trace.logged;
    }
};

int main() {
    Trace trace;
    try {
        Client client{trace, true};
        std::cout << "limit " << client.limit << '\n';
    } catch (const OpenError &) {
        ++trace.caught;
    }
    std::cout << trace.alive << ' ' << trace.logged << ' ' << trace.caught << '\n';
}
