#include <cstdio>

import startup;

int read_budget() {
    std::printf("consumer %d\n", quota);
    return quota + 1;
}

int budget = read_budget();

int main() {
    std::printf("main %d\n", budget);
}
