#include <iostream>

enum class Status : unsigned char {
    ready = 1,
    blocked = 2
};

int delay(Status status) {
    switch (status) {
    case Status::ready:
        return 0;
#ifdef HANDLE_BLOCKED
    case Status::blocked:
        return 9;
#endif
    default:
        // 协议仍可能传入一个没有命名的底层值。
        return -1;
    }
}

int main() {
    std::cout << delay(Status::blocked) << ' ' << delay(static_cast<Status>(255))
              << '\n';
}
