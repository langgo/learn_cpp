#include <future>
#include <functional>
#include <iostream>
#include <memory>
#include <thread>

void work(int copied, int &borrowed, std::unique_ptr<int> owner,
          std::promise<int> result) {
    copied = 9;
    borrowed = 8;
    result.set_value(copied + *owner);
}

int main() {
    int copied{1};
    int borrowed{1};
    auto owner = std::make_unique<int>(7);
    std::promise<int> promised;
    auto result = promised.get_future();
    // thread 默认复制参数；ref 显式借用，move 显式转移唯一所有权。
    std::thread worker{work, copied, std::ref(borrowed), std::move(owner),
                       std::move(promised)};
    worker.join();
    std::cout << copied << ' ' << borrowed << ' ' << std::boolalpha << !owner << ' '
              << result.get() << '\n';
}
