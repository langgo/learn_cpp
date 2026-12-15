#include <iostream>
#include <stdexcept>
#include <vector>

int main() {
    std::vector<int> values{42};
    // [] 只使用有效下标。越界示范使用具有异常接口的 at。
    std::cout << values[0] << "\n";
    try {
        static_cast<void>(values.at(values.size()));
    } catch (const std::out_of_range &) {
        std::cout << "at: out of range\n";
    }
// 只有实际使用 libstdc++ 时，才解释它的断言配置。
#if defined(__GLIBCXX__) && defined(_GLIBCXX_ASSERTIONS)
    std::cout << "libstdc++ assertions enabled\n";
#elif defined(__GLIBCXX__)
    std::cout << "libstdc++ assertions not enabled\n";
#else
    std::cout << "libstdc++ not in use\n";
#endif
}
