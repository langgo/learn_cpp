/*
文件：examples/07_templates/07_03_03_03_finally_guard_and_c_resource_cleanup.cpp
示例：Lambda 清理守卫与 C 资源的异常安全
作用：分别在正常返回和异常退出两条路径上使用 malloc 资源，验证两次都执行清理。
知识点：
  - 守卫离开作用域时调用保存的 Lambda，释放 malloc 得到的内存。
  - 禁止复制和移动守卫，避免同一资源被多个守卫重复清理。
  - C++17 保证的纯右值复制消除允许返回不可移动守卫。
  - 建立守卫和执行清理都不抛异常，避免资源还没交给守卫就泄漏，或清理时再抛异常导致程序终止。
背景与标准：
  对应《A Tour of C++》第三版 §7.3.3.3，书第 98 页起。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++17；主题：离开作用域时清理。
*/

#include <cassert>

import std;

// 守卫保存的 Function 必须能移动和调用，而且这两个操作都不能抛异常；守卫不能复制或移动，离开作用域时清理一次。
template<typename Function>
class FinalAction {
public:
    static_assert(std::is_nothrow_move_constructible_v<Function>);
    static_assert(std::is_nothrow_invocable_v<Function&>);

    explicit FinalAction(Function action) noexcept : action_(std::move(action)) {}

    FinalAction(const FinalAction&) = delete;
    FinalAction& operator=(const FinalAction&) = delete;

    FinalAction(FinalAction&&) = delete;
    FinalAction& operator=(FinalAction&&) = delete;

    // 清理不可抛异常，避免在异常展开期间终止程序。
    ~FinalAction() noexcept { action_(); }

private:
    Function action_;
};

// 把清理动作移动到守卫中，再返回这个守卫；清理动作的移动和调用都不能抛异常。
template<typename Function>
[[nodiscard]] auto finally(Function action) noexcept
{
    // 这里直接返回刚创建的守卫。C++17 起保证直接创建结果对象，不调用已经删除的复制或移动构造，这叫保证的复制消除。
    return FinalAction<Function>{std::move(action)};
}

// 内存申请成功后，不管正常返回还是抛异常，都会释放内存并给计数加一；加一不能超出 int 的范围。
// 申请失败抛 bad_alloc；fail 为真时，在建立清理守卫后抛 runtime_error。
void use_c_resource(bool fail, int& cleanup_count)
{
    void* memory = std::malloc(4 * sizeof(int));
    if (!memory) throw std::bad_alloc{};

    // Lambda 保存 memory 地址；建立守卫的步骤不抛异常，所以刚申请的内存马上就有了负责释放它的对象。
    auto cleanup = finally([memory, &cleanup_count]() noexcept {
        std::free(memory);
        ++cleanup_count;
    });

    // 抛出异常会展开局部作用域，cleanup 的析构仍执行 free，与正常返回使用同一释放路径。
    if (fail) throw std::runtime_error{"operation failed"};
}

int main()
{
    // 清理 Lambda 以引用方式访问计数器；调用结束前计数器保持存活，捕获的内存地址按值保存。
    int cleanup_count = 0;
    use_c_resource(false, cleanup_count);
    try { use_c_resource(true, cleanup_count); }
    catch (const std::runtime_error&) { std::cout << "exception handled\n"; }

    assert(cleanup_count == 2);

    std::cout << "cleanup count=" << cleanup_count << '\n';
}
