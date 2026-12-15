#include <future>
#include <iostream>
#include <stdexcept>

int main() {
    int runs = 0;
    std::packaged_task<int()> compute([&] {
        ++runs;
        return 42;
    });
    auto result = compute.get_future();
    // 取得 future 不启动任务。此处在主线程显式调用任务。
    std::cout << "before " << runs << '\n';
    compute();
    std::cout << "result " << result.get() << ' ' << std::boolalpha << result.valid()
              << '\n';

    std::packaged_task<int()> failed([]() -> int {
        throw std::runtime_error{"failed"};
    });
    auto error = failed.get_future();
    failed();
    try {
        static_cast<void>(error.get());
    } catch (const std::runtime_error &problem) {
        std::cout << "caught " << problem.what() << '\n';
    }
}
