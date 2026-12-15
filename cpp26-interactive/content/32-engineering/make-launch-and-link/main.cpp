#include <iostream>

int computed_limit() {
    return 7;
}

int main() {
    // 检查目标应让构建或测试系统看到进程退出状态。
    const int expected = 7;
    const bool ready = computed_limit() == expected;
    std::cout << (ready ? "ready" : "not ready") << '\n';
    return ready ? 0 : 1;
}
