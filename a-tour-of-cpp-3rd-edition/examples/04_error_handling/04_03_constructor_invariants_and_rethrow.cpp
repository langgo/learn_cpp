// 对应《A Tour of C++》第三版 §4.3；书内第 45 页。
// 教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11。。
#include <cassert>
import std;

class Buffer {
public:
    explicit Buffer(int count) : values_(checked_size(count)) {}
    std::size_t size() const noexcept { return values_.size(); }
private:
    static std::size_t checked_size(int count) {
        if (count < 0) throw std::length_error{"Buffer: negative size"};
        return static_cast<std::size_t>(count); // 检查后转换，防止负值变成巨大的无符号数。
    }
    std::vector<double> values_;
};

struct AllocationFailure { int requested; }; // 异常类型不必继承 std::exception。

void construct(int count) {
    try {
        const Buffer buffer{count};
        std::cout << "buffer size=" << buffer.size() << '\n';
    } catch (const std::length_error&) {
        std::cout << "local length error\n";
        throw; // 保留正在处理的异常类型与对象。
    }
}

int main() {
    try { construct(-27); }
    catch (const std::length_error& error) { std::cout << "outer " << error.what() << '\n'; }
    construct(0);
    construct(10);
    try { throw std::bad_alloc{}; } // 注入分配失败来验证捕获行为，避免为耗尽内存而申请巨量存储。
    catch (const std::bad_alloc&) { std::cout << "injected bad_alloc\n"; }
    try { throw AllocationFailure{12}; }
    catch (const AllocationFailure& error) {
        assert(error.requested == 12);
        std::cout << "custom requested=" << error.requested << '\n';
    }
}
