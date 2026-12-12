// 对应《A Tour of C++》第三版 §7.3.3.3，书第 98 页起。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++17；主题：离开作用域时清理。
#include <cassert>
import std;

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

template<typename Function>
[[nodiscard]] auto finally(Function action) noexcept
{
    return FinalAction<Function>{std::move(action)};
}

void use_c_resource(bool fail, int& cleanup_count)
{
    void* memory = std::malloc(4 * sizeof(int));
    if (!memory) throw std::bad_alloc{};
    // 捕获指针值；构造守卫不抛异常，资源取得后没有所有权空档。
    auto cleanup = finally([memory, &cleanup_count]() noexcept {
        std::free(memory);
        ++cleanup_count;
    });
    if (fail) throw std::runtime_error{"operation failed"};
}

int main()
{
    int cleanup_count = 0;
    use_c_resource(false, cleanup_count);
    try { use_c_resource(true, cleanup_count); }
    catch (const std::runtime_error&) { std::cout << "exception handled\n"; }
    assert(cleanup_count == 2);
    std::cout << "cleanup count=" << cleanup_count << '\n';
}
