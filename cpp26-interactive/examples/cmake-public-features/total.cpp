#include "total.hpp"

int total(std::span<const int> counts) {
    int sum = 0;
    for (int count : counts) {
        sum += count;
    }
    return sum;
}
