module;
#include <cstdio>

export module startup;

int read_quota() {
    std::puts("provider");
    return 7;
}

export int quota = read_quota();
