#include <iostream>
#include <type_traits>

struct Slot {
    virtual ~Slot() = default;
};
struct Local : Slot {};
struct Remote : virtual Slot {};

int main() {
#if __cpp_lib_is_virtual_base_of >= 202406L
    Local local;
    Remote remote;
    const bool choose_remote = true;
    Slot *slot =
        choose_remote ? static_cast<Slot *>(&remote) : static_cast<Slot *>(&local);
    // 动态转换会验证实际对象的类型。
    const bool matched = dynamic_cast<Remote *>(slot) != nullptr;
    std::cout << std::boolalpha << std::is_base_of_v<Slot, Remote> << ' '
              << std::is_virtual_base_of_v<Slot, Local> << ' '
              << std::is_virtual_base_of_v<Slot, Remote> << ' ' << matched << '\n';
#else
    // 检测分支仅报告特性缺失。
    std::cout << "is_virtual_base_of unavailable: standard branch not executed\n";
#endif
}
