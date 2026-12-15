#include <iostream>

int read_report() {
    return 42;
}

int main() {
    // 网页直接调用定义。动态加载由配套的两文件构建验证。
    const int report = read_report();
    std::cout << report << '\n';
}
