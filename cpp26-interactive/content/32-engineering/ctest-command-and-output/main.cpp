#include <iostream>

int main(int argc, char **) {
    // 业务输出和实参诊断使用各自的流。
    std::cerr << "extra=" << argc - 1 << '\n';
    std::cout << "ready\n";
}
