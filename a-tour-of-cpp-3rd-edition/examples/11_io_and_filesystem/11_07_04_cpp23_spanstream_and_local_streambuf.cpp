// 对应《A Tour of C++》第三版 §11.7.4；原书第 148—149 页。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++23；宏所需头文件与模块共存。

#include <cassert>
#include <version>
import std;

#if __has_include(<spanstream>)
#endif

#if !defined(__cpp_lib_spanstream) || __cpp_lib_spanstream < 202106L
// 本地教学类型仅演示固定内存缓冲，不实现或替代 std::spanstream。
class MemorySpanBuffer : public std::streambuf {
    std::span<char> storage_;
public:
    explicit MemorySpanBuffer(std::span<char> storage) : storage_{storage}
    {
        // 此教学缓冲区要求 span 非空，以避免对空指针进行算术运算。
        assert(!storage_.empty());
        setp(storage_.data(), storage_.data() + storage_.size());
        setg(storage_.data(), storage_.data(), storage_.data() + storage_.size());
    }
    MemorySpanBuffer(const MemorySpanBuffer&) = delete;
    MemorySpanBuffer& operator=(const MemorySpanBuffer&) = delete;
    std::span<char> written() const
    {
        return storage_.first(static_cast<std::size_t>(pptr() - pbase()));
    }
};
#endif
int main()
{
    std::array<char, 128> buffer{};
#if defined(__cpp_lib_spanstream) && __cpp_lib_spanstream >= 202106L
    // C++23 标准 API：span() 返回已写入区间，输出不自动附加零。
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
    std::ospanstream limited{std::span<char>{small}};
    limited << "12345";
    assert(limited.fail());
    std::cout << "implementation: standard C++23 spanstream\n";
#else
    // 当前库没有 spanstream；仅演示固定 span 与流缓冲区的连接。
    MemorySpanBuffer output_buffer{buffer};
    std::ostream output{&output_buffer};
    output << "write " << 42 << " to memory\n";
    if (!output) return 1;
    const auto written = output_buffer.written();
    MemorySpanBuffer input_buffer{written};
    std::istream input{&input_buffer};
    std::array<char, 4> small{};
    MemorySpanBuffer small_buffer{small};
    std::ostream limited{&small_buffer};
    limited << "12345";
    assert(limited.fail());
    std::cout << "implementation: local MemorySpanBuffer; standard API unavailable\n";
#endif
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
