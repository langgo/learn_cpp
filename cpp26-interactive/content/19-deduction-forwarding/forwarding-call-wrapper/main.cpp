#include <iostream>
#include <utility>

template <class F, class T> decltype(auto) call_one(F &&function, T &&argument) {
    // 参数转发与返回类型保留是两件事，必须分别处理。
    return std::forward<F>(function)(std::forward<T>(argument));
}

int main() {
    int number{1};
    auto identity = [](int &value) -> int & {
        return value;
    };
    call_one(identity, number) = 9;

    auto next = [](int &&value) {
        return value + 1;
    };
    int result = call_one(next, 4);
    std::cout << number << ' ' << result << '\n';
}
