#include <iostream>
#include <thread>
#include <exception>
#include <stdexcept>

void run_task(bool should_throw) {
    std::exception_ptr failure;
    std::thread worker([&failure, should_throw] {
        try {
            if (should_throw)
                throw std::runtime_error("thread failure");
        } catch (...) {
            failure = std::current_exception();
        }
    });
    worker.join(); // failure 写入完成后，主线程才读取，不与写入并发。
    if (!failure) {
        std::cout << "thread ok\n";
        return;
    }
    try {
        std::rethrow_exception(failure);
    } catch (const std::exception &error) {
        std::cout << error.what() << "\n";
    }
}

int main() {
    run_task(false);
    run_task(true);
}
