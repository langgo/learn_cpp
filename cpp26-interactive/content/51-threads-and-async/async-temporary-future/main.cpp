#include <future>
#include <iostream>

int first() {
    return 7;
}

int main() {
    int first_value = 0;
    // 临时 future 在分号处释放最后一份状态，先等线程结束。
    static_cast<void>(std::async(std::launch::async, [&] {
        first_value = first();
    }));
    std::cout << "discarded " << first_value << '\n';

    auto a = std::async(std::launch::async, [] {
        return 11;
    });
    auto b = std::async(std::launch::async, [] {
        return 22;
    });
    std::cout << "saved " << a.get() << ' ' << b.get() << '\n';
}
