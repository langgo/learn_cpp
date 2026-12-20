#include <iostream>
#include <memory>
#include <utility>

#if __cpp_lib_out_ptr >= 202106L
struct Session {
    int number;
    int &closed;
    ~Session() {
        ++closed;
    }
};

int open_session(Session **output, bool available, int &closed) {
    if (!available) {
        return 1;
    }
    *output = new Session{2, closed};
    return 0;
}
#endif

int main() {
#if __cpp_lib_out_ptr >= 202106L
    int closed = 0;
    auto active = std::make_unique<Session>(1, closed);
    const bool available = false;
    std::unique_ptr<Session> candidate;
    // 让输出适配器只可能重置这个独立的候选。
    int result = open_session(std::out_ptr(candidate), available, closed);
    if (result == 0) {
        active = std::move(candidate);
    }
    std::cout << result << ' ' << active->number << ' ' << closed << '\n';
#else
    // 缺少标准适配器时不冒充执行了接管路径。
    std::cout << "out_ptr unavailable: standard branch not executed\n";
#endif
}
