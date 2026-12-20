#include <iostream>

namespace api {
namespace v1 {
int quota() {
    return 10;
}
} // namespace v1

// 当前默认入口。旧版限定名仍可用。
inline namespace v2 {
int quota() {
    return 20;
}
} // namespace v2
} // namespace api

int main() {
    std::cout << api::quota() << ' ' << api::v1::quota() << '\n';
}
