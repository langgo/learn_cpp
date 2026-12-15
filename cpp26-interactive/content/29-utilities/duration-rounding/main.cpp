#include <chrono>
#include <iostream>

int main() {
    using namespace std::chrono;
    const milliseconds positive{1500};
    const milliseconds negative{-1500};
    // cast 朝零截断；floor、ceil、round 明确表达其他舍入规则。
    std::cout << "positive " << duration_cast<seconds>(positive).count() << ' '
              << floor<seconds>(positive).count() << ' '
              << ceil<seconds>(positive).count() << ' '
              << round<seconds>(positive).count() << '\n';
    std::cout << "negative " << duration_cast<seconds>(negative).count() << ' '
              << floor<seconds>(negative).count() << ' '
              << ceil<seconds>(negative).count() << ' '
              << round<seconds>(negative).count() << '\n';
}
