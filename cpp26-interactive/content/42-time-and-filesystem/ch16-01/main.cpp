#include <iostream>
#include <chrono>

int main() {
    using namespace std::chrono_literals;
    auto elapsed = 1500ms;
    // 转换为整数秒会向零截断不足一秒的部分。
    auto seconds = std::chrono::duration_cast<std::chrono::seconds>(elapsed);
    std::chrono::duration<double> fractional_seconds = elapsed;
    std::cout << elapsed.count() << " ms, " << seconds.count() << " s, "
              << fractional_seconds.count() << " s\n";
}
