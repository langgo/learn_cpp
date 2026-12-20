#include <iostream>
#include <limits>
#include <numeric>

void print_gcd_lcm(unsigned int left, unsigned int right) {
    const auto common = std::gcd(left, right);
    std::cout << common << " ";
    // 非零右操作数意味着公约数非零。先用除法核对乘积上限。
    if (right != 0 &&
        left / common > std::numeric_limits<unsigned int>::max() / right) {
        std::cout << "lcm out of range\n";
        return;
    }
    std::cout << std::lcm(left, right) << "\n";
}

int main() {
    print_gcd_lcm(12, 18);
    print_gcd_lcm(std::numeric_limits<unsigned int>::max(), 2);
    print_gcd_lcm(0, 0);
}
