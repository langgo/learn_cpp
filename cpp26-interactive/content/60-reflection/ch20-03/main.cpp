#include <iostream>
#include <cstddef>
#include <meta>

struct Point {
    int x;
    int y;
    static consteval std::size_t member_count();

  private:
    int tag;
};

consteval std::size_t Point::member_count() {
    return std::meta::nonstatic_data_members_of(^^Point,
                                                std::meta::access_context::current())
        .size();
}

int main() {
    // 两处查询各用自己的访问上下文，只留下普通整数。
    constexpr auto outside = std::meta::nonstatic_data_members_of(
                                 ^^Point, std::meta::access_context::current())
                                 .size();
    constexpr auto inside = Point::member_count();
    std::cout << outside << " " << inside << "\n";
}
