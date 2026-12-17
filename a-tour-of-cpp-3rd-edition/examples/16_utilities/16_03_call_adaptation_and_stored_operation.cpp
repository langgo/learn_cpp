/*
文件：examples/16_utilities/16_03_call_adaptation_and_stored_operation.cpp
示例：把计数器成员适配为可保存的单参数操作
作用：先通过保存的 lambda 给计数器增加 2，再用成员函数适配器增加 3，核对共享对象的累计值为 5。
知识点：
  - lambda 保存 counter 的引用，每次调用都修改同一个计数器。
  - mem_fn 让成员函数能像普通函数一样调用，第一个参数指定操作哪个对象。
  - function 可以保存这个 lambda，但不会让 lambda 引用的计数器活得更久。
背景与标准：
  对应《A Tour of C++》第 3 版 §16.3（Function Adaption）；书页 216。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11。
*/

#include <cassert>

import std;

struct Counter {
    int value = 0;

    // 给计数加上 amount，再返回新值；相加结果不能超出 int 范围。
    int add(int amount) { value += amount; return value; }
};

int main()
{
    Counter counter;

    // lambda 直接使用 counter；调用 stored 时 counter 必须还在。
    auto bound_call = [&](int amount) { return counter.add(amount); };
    auto member_call = std::mem_fn(&Counter::add);
    std::function<int(int)> stored = bound_call; // 保存为统一签名 int(int)。
    const int first = stored(2);

    // member_call 没有保存 counter，调用时把要修改的对象放在第一个参数。
    const int second = member_call(counter, 3);

    assert(first == 2 && second == 5);

    std::cout << "stored=" << first << " member=" << second << '\n';
}
