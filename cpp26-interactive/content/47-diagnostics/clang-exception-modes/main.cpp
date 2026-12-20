#include <iostream>

bool try_port(int raw, int &port) noexcept {
    if (raw < 1 || raw > 65535) {
        return false;
    }
    port = raw;
    return true;
}

int main() {
    int port = 80;
    // 无效输入在修改输出对象之前返回。
    const bool updated = try_port(0, port);
    std::cout << (updated ? "value " : "default ") << port << '\n';
}
