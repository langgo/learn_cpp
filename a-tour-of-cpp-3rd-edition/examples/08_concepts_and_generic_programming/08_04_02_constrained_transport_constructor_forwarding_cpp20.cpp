// 对应《A Tour of C++》第三版 §8.4.2，书第 116 页起。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20；主题：转发实参。
#include <cassert>
import std;

struct MemoryTransport {
    std::string text;
    std::string construction;
    explicit MemoryTransport(const std::string& value) : text(value), construction("lvalue") {}
    explicit MemoryTransport(std::string&& value) : text(std::move(value)), construction("rvalue") {}
    const std::string& read() const { return text; }
};

template<typename T>
concept InputTransport = requires(const T& transport) {
    { transport.read() } -> std::same_as<const std::string&>;
};

template<InputTransport Transport>
class InputChannel {
public:
    template<typename... Args>
        requires std::constructible_from<Transport, Args&&...>
            && (!(sizeof...(Args) == 1 && (std::same_as<std::remove_cvref_t<Args>, InputChannel> && ...)))
    explicit InputChannel(Args&&... args) : transport_(std::forward<Args>(args)...) {}
    const Transport& transport() const { return transport_; }
private:
    Transport transport_;
};

int main()
{
    std::string source = "kept";
    InputChannel<MemoryTransport> copied{source};
    InputChannel<MemoryTransport> moved{std::string{"temporary"}};
    // 显式复制包装器不会被转发构造函数截获。
    auto copied_channel = copied;
    assert(source == "kept" && copied.transport().read() == "kept");
    assert(moved.transport().read() == "temporary" && copied_channel.transport().read() == "kept");
    std::cout << copied.transport().construction << ' ' << moved.transport().construction << '\n';
    std::cout << copied.transport().read() << ' ' << moved.transport().read() << '\n';
}
