#include <iostream>
#include <atomic>
#include <thread>

int main() {
    std::atomic<int> count{0};
    auto work = [&count] {
        // 每次读、加、写由一个原子操作完成。
        for (int i = 0; i < 1000; ++i)
            count.fetch_add(1);
    };
    {
        std::jthread first{work};
        std::jthread second{work};
    }
    // 先等待线程完成，再读取确定的总增量。
    std::cout << count.load() << "\n";
}
