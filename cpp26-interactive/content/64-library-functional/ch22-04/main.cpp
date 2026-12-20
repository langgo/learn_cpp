#include <iostream>
#include <optional>
#include <version>

int main() {
#if defined(__cpp_lib_optional) && __cpp_lib_optional >= 202506L
    int source{7};
    int other{11};
    std::optional<int &> reference{source};
    // 解引用后赋值修改原对象；借用不会延长原对象生命周期。
    *reference = 9;
    // 给包装器赋值改绑，给解引用结果赋值修改被借用的整数。
    reference = other;
    *reference = 12;
    // 重置只解除绑定，原对象仍由当前作用域管理。
    reference.reset();
    std::cout << source << " " << other << " " << std::boolalpha
              << reference.has_value() << "\n";
// 特性条件不满足时只运行提示，没有执行引用特化。
#else
    std::cout << "optional reference unavailable: standard branch not executed\n";
#endif
}
