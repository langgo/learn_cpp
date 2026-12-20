#include <iostream>
#include <map>
#include <version>

#if defined(__cpp_lib_constexpr_map) && __cpp_lib_constexpr_map >= 202502L
constexpr int count_one() {
    // 局部容器析构时，在同一次常量求值中释放节点。
    std::map<int, int> counts;
    for (int key : {1, 2, 1})
        ++counts[key];
    return counts.at(1);
}
#endif

int main() {
#if defined(__cpp_lib_constexpr_map) && __cpp_lib_constexpr_map >= 202502L
    constexpr int result = count_one();
    static_assert(result == 2);
    std::cout << result << '\n';
#else
    // 特性宏缺失时只报告当前工具链状态。
    std::cout << "constexpr map unavailable: standard branch not executed\n";
#endif
}
