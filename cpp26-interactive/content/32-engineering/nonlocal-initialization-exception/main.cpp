#include <cstdio>

int load_quota() {
    std::puts("load");
    std::fflush(stdout);
    throw 1;
}

#ifdef EAGER
// 此对照在本机单独构建和启动。
int saved = load_quota();
#endif

int run() try {
    std::puts("main");
    const bool load = true;
    if (load) {
#ifdef EAGER
        std::printf("quota %d\n", saved);
#else
        const int quota = load_quota();
        std::printf("quota %d\n", quota);
#endif
    }
    return 0;
} catch (int) {
    std::puts("recover");
    return 0;
}

int main() {
    return run();
}
