// 对应《A Tour of C++》第三版 §7.2.2，书第 90 页起。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20；主题：值模板实参。
#include <cassert>
import std;

template<typename T, std::size_t N>
struct Buffer {
    std::array<T, N> elements{};
    constexpr std::size_t size() const { return N; }
};

Buffer<char, 1024> global_buffer;
char message[] = "Weird workaround!";

template<const char* Text>
void write_address_text() { std::cout << Text << '\n'; }

// C++20：公开、非 mutable 的字符数组使这个类型满足结构化类型要求。
template<std::size_t N>
struct FixedString {
    char data[N]{};
    constexpr FixedString(const char (&text)[N])
    {
        for (std::size_t i = 0; i < N; ++i) data[i] = text[i];
    }
};

template<FixedString Text>
void write_value_text() { std::cout << Text.data << '\n'; }

int main()
{
    Buffer<int, 10> local_buffer;
    Buffer<int, 0> empty_buffer;
    assert(local_buffer.elements[0] == 0 && empty_buffer.size() == 0);
    std::cout << "sizes=" << global_buffer.size() << ',' << local_buffer.size() << '\n';
    write_address_text<message>();
    write_value_text<"value string">();
}
