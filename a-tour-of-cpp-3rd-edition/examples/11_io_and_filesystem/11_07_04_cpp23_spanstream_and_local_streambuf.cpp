/*
文件：examples/11_io_and_filesystem/11_07_04_cpp23_spanstream_and_local_streambuf.cpp
示例：在固定字符数组上读写文本
作用：往数组写入 write 42 并读回，检查小数组写不下时的失败；按特性宏选择标准或本地分支。
知识点：
  - spanstream 直接使用调用者的内存，不负责释放，也不会自动扩大容量。
  - 输出 span 只包含写入的字符，不会自动补上零结尾。
  - 容量不够时流会失败；badbit 为 true 时，fail() 也会返回 true。
  - 库不支持标准接口时使用本地 streambuf 教学分支，两条分支分别说明实际执行情况。
背景与标准：
  对应《A Tour of C++》第三版 §11.7.4；原书第 148—149 页。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++23；宏所需头文件与模块共存。
*/

#include <cassert>
#include <version>

import std;

#if __has_include(<spanstream>)
#endif

#if !defined(__cpp_lib_spanstream) || __cpp_lib_spanstream < 202106L
// 这个本地类型只演示流怎样连接固定内存，不是 std::spanstream 的实现。
// 直接使用调用者的可写存储，不复制、不释放、不扩容；流使用期间，原存储必须还在。
class MemorySpanBuffer : public std::streambuf {
    std::span<char> storage_;

public:
    // storage 不能为空，否则初始化首尾指针时可能对空指针做算术运算。
    explicit MemorySpanBuffer(std::span<char> storage) : storage_{storage}
    {
        assert(!storage_.empty());
        setp(storage_.data(), storage_.data() + storage_.size());
        setg(storage_.data(), storage_.data(), storage_.data() + storage_.size());
    }

    MemorySpanBuffer(const MemorySpanBuffer&) = delete;
    MemorySpanBuffer& operator=(const MemorySpanBuffer&) = delete;

    // 返回从开头到当前写位置的字符视图，直接使用原存储，不复制，也不补零结尾。
    std::span<char> written() const
    {
        return storage_.first(static_cast<std::size_t>(pptr() - pbase()));
    }
};
#endif

int main()
{
    // 先创建数组，后创建流；流会先销毁，因此使用数组中的字符时，数组仍然存在。
    std::array<char, 128> buffer{};
#if defined(__cpp_lib_spanstream) && __cpp_lib_spanstream >= 202106L
    // C++23 接口的 span() 只给出已写入的字符，不会自动在后面加零。
    std::ospanstream output{std::span<char>{buffer}};

    output << "write " << 42 << " to memory\n";

    if (!output) return 1;

    const auto written = output.span();
    std::ispanstream input{std::span<const char>{written}};

    std::array<char, 16> bidirectional_buffer{};
    std::spanstream both{std::span<char>{bidirectional_buffer}};

    both << 7;

    both.seekg(0);
    int bidirectional_value = 0;
    if (!(both >> bidirectional_value)) return 2;

    assert(bidirectional_value == 7);

    std::array<char, 4> small{};

    // 数组只能放 4 个字符，写不下 5 个；fail() 能检查失败，但不代表只设置了 failbit。
    std::ospanstream limited{std::span<char>{small}};

    limited << "12345";

    assert(limited.fail());

    std::cout << "implementation: standard C++23 spanstream\n";
#else
    // 当前库没有 spanstream，下面用本地缓冲区连接固定 span 来演示读写。
    MemorySpanBuffer output_buffer{buffer};
    std::ostream output{&output_buffer};

    output << "write " << 42 << " to memory\n";

    if (!output) return 1;

    const auto written = output_buffer.written();
    MemorySpanBuffer input_buffer{written};
    std::istream input{&input_buffer};
    std::array<char, 4> small{};

    // 本地缓冲也不能增长；写不下时，ostream 会记录失败状态。
    MemorySpanBuffer small_buffer{small};
    std::ostream limited{&small_buffer};

    limited << "12345";

    assert(limited.fail());

    std::cout << "implementation: local MemorySpanBuffer; standard API unavailable\n";
#endif

    // 给出已经写入的长度，只读取这段字符，不读取数组中剩下的位置。
    std::string_view text{written.data(), written.size()};

    assert(text == "write 42 to memory\n");

    std::cout << text;

    std::string command;
    int value = 0;
    if (!(input >> command >> value)) return 3;

    assert(command == "write" && value == 42);

    std::cout << "parsed: " << command << ' ' << value << '\n';
    std::cout << "fixed capacity overflow: failbit\n";
}
