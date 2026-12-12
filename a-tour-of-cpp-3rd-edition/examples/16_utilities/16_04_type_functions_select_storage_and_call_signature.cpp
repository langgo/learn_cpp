// 对应《A Tour of C++》第 3 版 §16.4（Type Functions）；书页 217。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20。。
#include <cassert>
import std;
template<typename T>
class InlineStore {
public:
    T& get() { return value_; }
private:
    T value_{}; // 对象内嵌存储，不保证一定处于线程栈。
};
template<typename T>
class HeapStore {
public:
    T& get() { return *value_; }
private:
    std::unique_ptr<T> value_ = std::make_unique<T>();
};
template<typename T>
using Store = std::conditional_t<(sizeof(T) <= 16), InlineStore<T>, HeapStore<T>>;
struct Allocator { int bonus = 2; };
template<typename Function, typename... Args>
auto call(Function&& function, Allocator& allocator, Args&&... args)
{
    if constexpr (std::invocable<Function, Allocator&, Args...>)
        return std::invoke(std::forward<Function>(function), allocator, std::forward<Args>(args)...);
    else
        return std::invoke(std::forward<Function>(function), std::forward<Args>(args)...);
}
int main()
{
    Store<char> small;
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
