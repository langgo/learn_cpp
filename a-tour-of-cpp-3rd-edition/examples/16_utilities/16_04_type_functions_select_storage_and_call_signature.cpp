/*
文件：examples/16_utilities/16_04_type_functions_select_storage_and_call_signature.cpp
示例：按类型大小选择存储，再决定调用函数时传哪些参数
作用：按类型大小选择内嵌或动态存储，写入两个字符，再分别调用普通函数和需要分配器状态的函数。
知识点：
  - conditional_t 在编译时按条件选一个类型，程序运行时不再判断。
  - unique_ptr 负责释放动态创建的对象；内嵌存储的成员不一定放在线程栈上。
  - invocable 检查能否调用，if constexpr 选择一种调用方式，forward 保留参数原来的值类别。
背景与标准：
  对应《A Tour of C++》第 3 版 §16.4（Type Functions）；书页 217。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20。
*/

#include <cassert>

import std;

// 在对象里面保存一个 T，T 必须能用 {} 初始化；对象不一定放在线程栈上。
template<typename T>
class InlineStore {
public:
    T& get() { return value_; }

private:
    T value_{};
};

// 动态创建一个 T 并负责删除它，T 要能不带参数创建；创建时的异常继续交给调用者。
// get() 返回原对象的引用，对象删除后不能再用；移动后源对象为空，不能从它读取。
template<typename T>
class HeapStore {
public:
    T& get() { return *value_; }

private:
    std::unique_ptr<T> value_ = std::make_unique<T>();
};

// 阈值 16 是本示例的存储策略；sizeof 等于 16 也选择 InlineStore。
template<typename T>
using Store = std::conditional_t<(sizeof(T) <= 16), InlineStore<T>, HeapStore<T>>;
struct Allocator { int bonus = 2; };

// 函数能接收 allocator 就传给它，否则只传普通参数；被选中的写法必须能调用。
// 参数按原来的值类别传给目标函数；是否移动资源或保存参数，由目标函数决定。
// auto 推导返回一个值或 void，不保留引用；调用中的异常继续交给调用者。
template<typename Function, typename... Args>
auto call(Function&& function, Allocator& allocator, Args&&... args)
{
    // 编译时只保留选中的调用，另一个分支不生成这次调用的代码。
    if constexpr (std::invocable<Function, Allocator&, Args...>)
        return std::invoke(std::forward<Function>(function), allocator, std::forward<Args>(args)...);
    else
        return std::invoke(std::forward<Function>(function), std::forward<Args>(args)...);
}

int main()
{
    Store<char> small;

    // 这里创建的动态对象由 unique_ptr 负责删除；get() 的引用只能在对象还在时使用。
    Store<std::array<char, 128>> large;
    small.get() = 'A';
    large.get()[0] = 'B';

    static_assert(std::is_same_v<Store<char>, InlineStore<char>>);
    static_assert(std::is_same_v<Store<std::array<char, 128>>, HeapStore<std::array<char, 128>>>);

    Allocator allocator;
    const int plain = call([](int value) { return value * 2; }, allocator, 3);
    const int aware = call([](Allocator& state, int value) { return value + state.bonus; }, allocator, 3);

    assert(plain == 6 && aware == 5);

    std::cout << "storage=" << small.get() << large.get()[0]
              << " plain=" << plain << " allocator=" << aware << '\n';
}
