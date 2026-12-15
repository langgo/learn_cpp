#include <array>
#include <condition_variable>
#include <cstddef>
#include <iostream>
#include <mutex>
#include <thread>

int main() {
    constexpr std::size_t capacity = 1;
    static_assert(capacity > 0);
    std::array<int, capacity> queue{};
    std::size_t head = 0;
    std::size_t used = 0;
    std::mutex mutex;
    std::condition_variable not_empty, not_full, checkpoint;
    bool observed_empty = false;
    bool observed_full = false;

    auto put = [&](int value) {
        {
            std::unique_lock lock{mutex};
            if (used == capacity) {
                observed_full = true;
                checkpoint.notify_one();
            }
            not_full.wait(lock, [&] {
                return used < capacity;
            });
            queue[(head + used) % capacity] = value;
            ++used;
        }
        not_empty.notify_one();
    };
    auto take = [&] {
        int value{};
        {
            std::unique_lock lock{mutex};
            if (used == 0) {
                observed_empty = true;
                checkpoint.notify_one();
            }
            not_empty.wait(lock, [&] {
                return used != 0;
            });
            value = queue[head];
            head = (head + 1) % capacity;
            --used;
        }
        not_full.notify_one();
        return value;
    };
    auto wait_for_checkpoint = [&](const bool &observed) {
        std::unique_lock lock{mutex};
        checkpoint.wait(lock, [&] {
            return observed;
        });
    };

    // 队列起初为空，等消费者观察到队空后再入队。
    int first{};
    std::jthread consumer{[&] {
        first = take();
    }};
    wait_for_checkpoint(observed_empty);
    put(7);
    consumer.join();

    // 先填满队列，等生产者观察到队满后再取一项。
    for (std::size_t index = 0; index < capacity; ++index)
        put(20 + static_cast<int>(index));
    std::jthread producer{[&] {
        put(42);
    }};
    wait_for_checkpoint(observed_full);
    const int second = take();
    producer.join();

    std::cout << std::boolalpha << "empty wait " << observed_empty << '\n';
    std::cout << "full wait " << observed_full << '\n';
    std::cout << "values " << first << ' ' << second;
    for (std::size_t index = 0; index < capacity; ++index)
        std::cout << ' ' << take();
    std::cout << '\n';
}
