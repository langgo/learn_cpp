#include <iostream>
#include <any>
#include <functional>
#include <string>

int main() {
    int source{7};
    std::any value{source};
    std::any borrowed{std::ref(source)};
    source = 9;
    if (auto integer = std::any_cast<int>(&value))
        std::cout << *integer << "\n";
    // any 可以拥有引用包装，包装里仍然借用 source。
    if (auto wrapped = std::any_cast<std::reference_wrapper<int>>(&borrowed))
        std::cout << wrapped->get() << "\n";
    value = std::string{"seven"};
    // 保存类型改变后，按原类型查询返回空指针。
    std::cout << std::boolalpha << (std::any_cast<int>(&value) == nullptr) << "\n";
}
