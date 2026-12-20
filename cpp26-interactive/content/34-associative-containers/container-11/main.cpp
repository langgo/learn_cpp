#include <iostream>
#include <string>

#include <version>
#if __has_include(<flat_map>) && __has_include(<flat_set>)
#include <flat_map>
#include <flat_set>
#endif

int main() {
// 标准接口由特性宏验证支持；拥有底层数据也不保证旧借用永远有效。
#if defined(__cpp_lib_flat_map) && __cpp_lib_flat_map >= 202207L &&                    \
    defined(__cpp_lib_flat_set) && __cpp_lib_flat_set >= 202207L
    std::flat_map<int, std::string> names{{2, "two"}, {1, "one"}};
    std::flat_set<int> keys{3, 1, 3};
    std::cout << names.at(1) << " " << keys.size() << "\n";
    for (auto [key, value] : names)
        std::cout << key << ":" << value << " ";
    std::cout << "\n";
#else
    std::cout << "flat containers unavailable\n";
#endif
}
