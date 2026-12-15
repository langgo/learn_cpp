#include <iostream>
#include <stdexcept>
#include <type_traits>

template <class Task> bool run_boundary(Task task) noexcept {
    try {
        task();
        return true;
    } catch (...) {
        return false;
    } // 在 noexcept 边界内封闭失败，错误返回本身不抛。
}
template <class Task> int invoke(Task task) noexcept(noexcept(task())) {
    static_assert(std::is_same_v<std::invoke_result_t<Task &>, int>);
    return task(); // 精确 int 返回，不引入可能抛出的隐式转换。
}

int main() {
    bool ok = run_boundary([] {
        throw std::runtime_error("failure");
    });
    std::cout << std::boolalpha << ok << "\n";
    static_assert(noexcept(invoke([]() noexcept {
        return 7;
    })));
    static_assert(!noexcept(invoke([] {
        return 7;
    })));
    std::cout << invoke([]() noexcept {
        return 7;
    }) << "\n";
}
