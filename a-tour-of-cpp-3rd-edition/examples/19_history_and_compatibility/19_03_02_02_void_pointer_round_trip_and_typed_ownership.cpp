// 对应《A Tour of C++》第 3 版 §19.3.2.2（void∗）；原书第 270 页。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20；默认按 C++23 验证。

#include <cassert>
import std;

int main()
{
    int value = 42;
    void* erased = &value;
    // 只有原对象类型匹配且仍然存活时，才能解引用转换后的指针。
    int* restored = static_cast<int*>(erased);
    auto owned = std::unique_ptr<int>{new int{*restored}};
    // 仅在 C 分配边界保留 malloc；所有权句柄用匹配的 free 释放。
    auto raw = static_cast<int*>(std::malloc(sizeof(int)));
    if (!raw) return 1;
    std::unique_ptr<int, decltype(&std::free)> legacy{raw, &std::free};
    *legacy = 7;
    assert(restored == &value && *owned == 42 && *legacy == 7);
    std::cout << "restored=" << *restored << " owned=" << *owned << " legacy=" << *legacy << '\n';
}
