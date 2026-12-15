#include <iostream>
#include <type_traits>
#include <cstddef>
#include <cstring>

struct Packet {
    char tag;
    int count;
};
struct alignas(16) Aligned {
    char tag;
};
struct Polymorphic {
    virtual ~Polymorphic() = default;
    int count{0};
};

int main() {
    std::cout << std::boolalpha << "layout: " << std::is_standard_layout<Packet>::value
              << " " << std::is_standard_layout<Polymorphic>::value << "\n";
    // 只检查标准保证，不输出平台相关大小和成员偏移。
    std::cout << "size bounds: " << (sizeof(Packet) >= sizeof(char) + sizeof(int))
              << " " << (sizeof(Aligned) % alignof(Aligned) == 0) << "\n";
    std::cout << "tag at zero: " << (offsetof(Packet, tag) == 0) << "\n";
#ifdef COURSE_TRACE_BYTE_COPY
    static_assert(std::is_trivially_copyable<Packet>::value,
                  "Packet can be copied by bytes");
    Packet source{};
    source.count = 7;
    Packet target{};
    unsigned char saved[sizeof source];
    std::memcpy(saved, &source, sizeof source);
    std::memcpy(&target, &source, sizeof source);
    source.count = 0;
    std::memcpy(&source, saved, sizeof source);
    std::cout << "byte copy: " << target.count << ' ' << source.count << '\n';
#endif
}
