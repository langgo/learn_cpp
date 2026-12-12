// 对应《A Tour of C++》§14.3.2.2（void∗）；原书第 165 页。
// 解释 C++ 不允许 void* 隐式恢复对象指针；显式转换也必须匹配真实对象。

#include <cassert>
#include <iostream>

int main()
{
    // 底层对象是仍存活且可写的 int，后续恢复与写入都依赖这个前提。
    int value = 7;
    // int* 到 void* 可隐式转换，但不代表 void* 可以在 C++ 中隐式变回 int*。
    // 这个观察指针不管理 value 的生命周期，也不拥有需要 delete 的资源。
    void* erased = &value;
    // 用 static_cast 明确恢复已知的原类型；若原来指向 char，仅补上转换仍不能合法写入 int。
    int* restored = static_cast<int*>(erased);
    // 指针指向原 int，本次写入影响 value；这里没有错误类型、越界或对齐不满足的访问。
    *restored = 9;
    // 同时检查地址身份与写回结果，不用未定义行为的运行表现来证明转换规则。
    assert(restored == &value && value == 9);
    std::cout << "restored value=" << value << '\n';
}
