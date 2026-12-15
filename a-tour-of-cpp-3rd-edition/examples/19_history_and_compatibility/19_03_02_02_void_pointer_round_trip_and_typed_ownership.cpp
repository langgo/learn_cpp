/*
文件：examples/19_history_and_compatibility/19_03_02_02_void_pointer_round_trip_and_typed_ownership.cpp
示例：把 int 指针转为 void* 再转回，匹配分配和释放
作用：把已有 int 的地址转成 void* 再转回 int*；另一份 new 出的 int 用 delete 释放，malloc 的存储用 free 释放。
知识点：
  - 转成 void* 不会改变实际对象；转回后读取它，仍要求类型正确且对象还存在。
  - unique_ptr 默认用 delete；设置 free 删除器后，才与 malloc 的分配方式匹配。
  - C++20 的 malloc 能隐式创建 int 这类隐式生命周期对象，不能据此省掉任意类的构造。
背景与标准：
  对应《A Tour of C++》第 3 版 §19.3.2.2（void∗）；原书第 270 页。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20；默认按 C++23 验证。
*/

#include <cassert>

import std;

int main()
{
    int value = 42;
    void* erased = &value;

    // erased 原来指向仍存在的 int，所以转回 int* 后才能读取它。
    int* restored = static_cast<int*>(erased);
    auto owned = std::unique_ptr<int>{new int{*restored}};

    // 这里保留 C 接口的 malloc 分配方式；后面给 unique_ptr 设置 free，按原分配方式释放。
    auto raw = static_cast<int*>(std::malloc(sizeof(int)));
    if (!raw) return 1;
    std::unique_ptr<int, decltype(&std::free)> legacy{raw, &std::free};

    // C++20 允许 malloc 隐式创建 int 这样的对象；不能据此省掉任意类所需的构造。
    *legacy = 7;

    // restored 指向已有的局部 value，不负责释放；owned 负责释放另外 new 出来的 int。
    assert(restored == &value && *owned == 42 && *legacy == 7);

    std::cout << "restored=" << *restored << " owned=" << *owned << " legacy=" << *legacy << '\n';
}
