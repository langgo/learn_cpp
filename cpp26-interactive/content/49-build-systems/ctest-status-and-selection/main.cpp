#include <cstdio>
#include <cstring>

int main(int argc, char **argv) {
    // 原始状态与报告文本供测试运行器独立检查。
    const bool force_reject = false;
    const bool reject =
        force_reject || (argc > 1 && std::strcmp(argv[1], "reject") == 0);
    std::puts(reject ? "invalid input" : "accepted");
    return reject ? 7 : 0;
}
