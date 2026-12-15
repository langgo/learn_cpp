#include <iostream>
#include <functional>
#include <version>

#if defined(__cpp_lib_function_ref)
int evaluate(std::function_ref<int(int)> callback, int input) {
    // 仅在这次调用内借用回调。
    return callback(input);
}
#endif

int main() {
#if defined(__cpp_lib_function_ref)
    int offset{};
    auto square = [&offset](int value) {
        return value * value + offset;
    };
    std::cout << evaluate(square, 7) << "\n";
    offset = 3;
    std::cout << evaluate(square, 7) << "\n";
// 缺少借用包装接口时只执行提示分支。
#else
    std::cout << "function_ref unavailable: standard branch not executed\n";
#endif
}
