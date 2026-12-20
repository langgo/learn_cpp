#include <iostream>
#include <memory>
#include <thread>

thread_local int per_thread{0};

int main() {
    int automatic{5};
    static int program_value{6};
    auto owned = std::make_unique<int>(7);
    std::cout << automatic << " " << program_value << " " << *owned << "\n";
    per_thread = 1;
    int worker_result{0};
    // 每个线程有独立的 per_thread；join 后再读取工作线程的结果。
    std::thread worker{[&worker_result] {
        per_thread = 2;
        worker_result = per_thread;
    }};
    worker.join();
    std::cout << "threads: " << per_thread << " " << worker_result << "\n";
    // owned 是自动对象，它拥有的 int 具有动态存储期。
    owned.reset();
    std::cout << "released: " << std::boolalpha << !owned << "\n";
}
