#include <array>
#include <iostream>
#include <random>

int main() {
    using Engine = std::philox4x32;
    using Word = Engine::result_type;
    const std::array<Word, 4> counter{0, 0, 0, 9};
    Engine generator(123);
    generator.set_counter(counter);
    std::array<Word, 4> expected{};
    for (auto &word : expected)
        word = generator();

    // 计数器和块内位置要分别恢复。
    Engine resumed(123);
    resumed.set_counter(counter);
    const bool at_start = resumed() == expected[0];
    resumed.set_counter(counter);
    resumed.discard(2);
    std::cout << at_start << ' ' << (resumed() == expected[2]) << '\n';
}
