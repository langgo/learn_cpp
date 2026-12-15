#include <iostream>
#include <thread>
#include <memory>
#include <atomic>
#include <mutex>
#include <version>

struct State {
    std::mutex mutex;
    int value{};
};

int main() {
#if defined(__cpp_lib_atomic_shared_ptr) && __cpp_lib_atomic_shared_ptr >= 201711L
    auto initial = std::make_shared<State>();
    auto replacement = std::make_shared<State>();
    std::atomic<std::shared_ptr<State>> slot{initial};
    std::jthread first([copy = initial] {
        std::lock_guard lock(copy->mutex);
        ++copy->value;
    });
    std::jthread second([&slot] {
        auto copy = slot.load(); // 原子取得指针对象的独立拥有副本。
        std::lock_guard lock(copy->mutex);
        ++copy->value;
    });
    // 第二个任务可能取得任一对象，它持有的副本在槽位替换后仍然有效。
    slot.store(replacement);
    first.join();
    second.join();
    std::cout << initial->value + replacement->value << "\n";
#else
    std::cout << "atomic shared_ptr unavailable: standard branch not executed\n";
#endif
}
