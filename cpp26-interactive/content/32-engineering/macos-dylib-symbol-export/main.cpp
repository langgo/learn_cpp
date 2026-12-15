#include <iostream>

int read_report() {
    return 42;
}

int main() {
    // 网页直接调用定义，实际导出表在配套动态库工程中核对。
    std::cout << read_report() << '\n';
}
