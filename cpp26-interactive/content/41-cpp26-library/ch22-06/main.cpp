#include <iostream>
#include <functional>
#include <version>

int main() {
#if defined(__cpp_lib_copyable_function)
    std::copyable_function<int()> first{[count = 0]() mutable {
        return ++count;
    }};
    // 复制时两个包装各自保存一份值捕获状态。
    auto second = first;
    // 从左到右调用，两个副本的计数分别变化。
    std::cout << first() << " " << first() << " " << second() << "\n";
// 缺少拥有型包装接口时只运行提示，回调调用未执行。
#else
    std::cout << "copyable_function unavailable: standard branch not executed\n";
#endif
}
