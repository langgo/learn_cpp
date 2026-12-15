/*
文件：examples/08_concepts_and_generic_programming/08_04_02_constrained_transport_constructor_forwarding_cpp20.cpp
示例：受约束包装器构造与完美转发
作用：分别由字符串左值和临时值构造通道，并验证包装器自身的复制构造可正常使用。
知识点：
  - Args&& 配合模板推导保留传入左值或右值的信息，这种参数叫转发引用。
  - std::forward 保留调用者传来的左值或右值区别，让成员构造选择复制或移动。
  - constructible_from 检查底层构造能力，排除自身类型避免截获包装器复制。
  - 通道按值保存 Transport；本例的 MemoryTransport 用 string 保存字符。InputTransport 只检查 read 接口，不检查谁保存和释放数据。
背景与标准：
  对应《A Tour of C++》第三版 §8.4.2，书第 116 页起。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20；主题：转发实参。
*/

#include <cassert>

import std;

// text 自己保存字符串；read 只让调用者使用这个成员，不创建副本，成员销毁后不能继续用返回的引用。
struct MemoryTransport {
    std::string text;
    std::string construction;

    explicit MemoryTransport(const std::string& value) : text(value), construction("lvalue") {}

    // value 虽然声明为右值引用，但有了名字，直接使用仍是左值；这里用 std::move 才会移动字符串。
    explicit MemoryTransport(std::string&& value) : text(std::move(value)), construction("rvalue") {}

    const std::string& read() const { return text; }
};

template<typename T>
concept InputTransport = requires(const T& transport) {
    { transport.read() } -> std::same_as<const std::string&>;
};

// 通道把 Transport 保存为自己的成员；Transport 必须提供 InputTransport 规定的只读接口。
template<InputTransport Transport>
class InputChannel {
public:
    // 传入的参数必须能创建 Transport；如果只传入一个 InputChannel 对象，就让普通复制或移动构造处理，不使用这个转发构造。
    // args 有名字，直接使用它们会当作左值；std::forward 根据推导的 Args 恢复调用者原来传入的左值或右值。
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
