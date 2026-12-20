#include <iostream>
#include <version>

#if __has_include(<generator>)
#include <generator>
#endif
#if defined(__cpp_lib_generator) && __cpp_lib_generator >= 202207L
// 每次产出后暂停，后续迭代继续执行；范围自身管理协程资源。
std::generator<int> numbers() {
    std::cout << "produce 1\n";
    co_yield 1;
    std::cout << "produce 2\n";
    co_yield 2;
    std::cout << "produce 3\n";
    co_yield 3;
}
#endif

int main() {
#if defined(__cpp_lib_generator) && __cpp_lib_generator >= 202207L
    for (int value : numbers())
        std::cout << "consume " << value << '\n';
// 当前库缺少接口时只运行提示，协程产出分支没有执行。
#else
    std::cout << "generator unavailable: standard branch not executed\n";
#endif
}
