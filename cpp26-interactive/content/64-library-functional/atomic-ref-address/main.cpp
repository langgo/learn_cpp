#include <atomic>
#include <iostream>

int main() {
    alignas(std::atomic_ref<int>::required_alignment) int value = 7;
    alignas(std::atomic_ref<int>::required_alignment) [[maybe_unused]] int other = 7;
    std::atomic_ref<int> first{value};
    auto copy = first;
    std::atomic_ref<int> separate{other};
    // 只比较地址身份，读写仍通过 atomic_ref。
    copy.store(9);
    std::cout << (first.address() == copy.address()) << ' '
              << (first.address() == separate.address()) << ' ' << separate.load()
              << '\n';
}
