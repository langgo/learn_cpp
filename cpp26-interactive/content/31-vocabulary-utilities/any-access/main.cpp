#include <any>
#include <iostream>

int main() {
    std::any value{7};
    // 指针形式查询失败返回空指针，值形式查询失败会抛出异常。
    std::cout << std::boolalpha << (std::any_cast<long>(&value) == nullptr) << '\n';
    try {
        std::cout << std::any_cast<long>(value) << '\n';
    } catch (const std::bad_any_cast &) {
        std::cout << "bad_any_cast\n";
    }
    value.reset();
    std::cout << value.has_value() << '\n';
}
