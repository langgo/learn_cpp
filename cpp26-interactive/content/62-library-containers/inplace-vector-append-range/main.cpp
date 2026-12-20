#include <array>
#include <iostream>
#include <new>
#include <version>

#if __has_include(<inplace_vector>)
#include <inplace_vector>
#endif

int main() {
#ifdef __cpp_lib_inplace_vector
    std::inplace_vector<int, 3> ready{10, 20};
    try {
        ready.append_range(std::array{30, 40});
        std::cout << "accepted\n";
    } catch (const std::bad_alloc &) {
        // 这里只观察容量不足时的保证：原先两项保持不变。
        std::cout << "rejected " << ready.size() << ' ' << ready[0] << ' ' << ready[1]
                  << '\n';
        ready.append_range(std::array{30});
    }
    std::cout << ready.size() << ' ' << ready[0] << ' ' << ready[1] << ' ' << ready[2]
              << '\n';
#else
    // 仅报告库支持状态。
    std::cout << "inplace append unavailable\n";
#endif
}
