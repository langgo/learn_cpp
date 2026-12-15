#include <iostream>
#include <memory>
#include <utility>
#include <version>

int main() {
#if defined(__cpp_lib_indirect)
    std::indirect<int> first{std::in_place, 7};
    // 复制所管理的值对象，各副本独立拥有自己的存储。
    auto second = first;
    *second = 9;
    std::cout << *first << " " << *second << "\n";
// 缺少值语义包装接口时只运行提示，动态值分支没有执行。
#else
    std::cout << "indirect unavailable: standard branch not executed\n";
#endif
}
