/*
文件：examples/04_error_handling/04_03_constructor_invariants_and_rethrow.cpp
示例：构造前的长度检查、异常重抛与自定义异常
作用：拒绝负 Buffer 长度并在两层处理同一个异常，再创建零和正长度，最后主动抛出两种异常检查捕获结果。
知识点：
  - 先检查 count 再转成无符号数，vector 负责保存和释放元素。
  - catch 中的 throw; 继续抛出当前异常，不重新创建另一种异常对象。
  - 异常可以是自定义结构体，主动抛出 bad_alloc 不代表真的耗尽了内存。
背景与标准：
  对应《A Tour of C++》第三版 §4.3；书内第 45 页。
  教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11。
*/

#include <cassert>

import std;

class Buffer {
public:
    // count 可以为零；负值抛出 length_error，分配失败时调用者也拿不到 Buffer。
    // 创建 vector 成员之前先执行 checked_size，通过后才分配元素。
    explicit Buffer(int count) : values_(checked_size(count)) {}

    std::size_t size() const noexcept { return values_.size(); }

private:
    static std::size_t checked_size(int count) {
        if (count < 0) throw std::length_error{"Buffer: negative size"};
        return static_cast<std::size_t>(count); // 检查后转换，防止负值变成巨大的无符号数。
    }

    std::vector<double> values_;
};

// 自定义异常记录请求量，不必继承 std::exception。
struct AllocationFailure { int requested; };

// 创建 Buffer 并输出长度；遇到长度异常先打印再继续抛出，其他异常直接交给调用者。
void construct(int count) {
    try {
        const Buffer buffer{count};
        std::cout << "buffer size=" << buffer.size() << '\n';
    } catch (const std::length_error&) {
        std::cout << "local length error\n";
        throw; // 继续抛出刚捕获的那个异常，不创建新的异常对象。
    }
}

int main() {
    try { construct(-27); }
    catch (const std::length_error& error) { std::cout << "outer " << error.what() << '\n'; }
    construct(0);
    construct(10);

    // 这里没有实际耗尽内存，也未模拟某次具体分配；只检查 bad_alloc 的捕获行为。
    try { 
        throw std::bad_alloc{}; 
    } // 注入分配失败来验证捕获行为，避免为耗尽内存而申请巨量存储。
    catch (const std::bad_alloc&) { 
        std::cout << "injected bad_alloc\n"; 
    }

    try { 
        throw AllocationFailure{12}; 
    }
    catch (const AllocationFailure& error) {
        assert(error.requested == 12);
        std::cout << "custom requested=" << error.requested << '\n';
    }
}
