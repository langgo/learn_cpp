#include <iostream>
#include <atomic>
#include <version>

int main() {
#if defined(__cpp_lib_atomic_min_max)
    std::atomic<int> value{3};
    // 比较与更新不可拆开，返回值是更新之前的内容。
    int before_max = value.fetch_max(7);
    int before_min = value.fetch_min(5);
    std::cout << before_max << " " << before_min << " " << value.load() << "\n";
// 缺少比较更新接口时只运行提示，没有执行原子更新。
#else
    std::cout << "atomic min/max unavailable: standard branch not executed\n";
#endif
}
