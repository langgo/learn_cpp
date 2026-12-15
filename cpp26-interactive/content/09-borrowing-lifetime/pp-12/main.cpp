#include <iostream>
#include <type_traits>

typedef int (*OldCallback)(int);
using Callback = int (*)(int);
int twice(int value) {
    return value * 2;
}

int main() {
    // 通过匹配签名调用，不复制函数机器码或动态捕获状态。
    Callback callback = &twice;
    std::cout << callback(3) << " " << std::boolalpha
              << std::is_same_v<Callback, OldCallback> << "\n";
}
