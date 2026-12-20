#include <iostream>
#include <meta>

struct Point {
    int x;
    int y;
};
template <class T> void print_fields(const T &value) {
    // 按访问上下文查询字段，并在编译期为每个字段生成操作。
    template for (constexpr auto member :
                  std::define_static_array(std::meta::nonstatic_data_members_of(
                      ^^T, std::meta::access_context::current()))) {
        // 每个字段都必须支持流输出；这不是任意类型的完整序列化实现。
        std::cout << std::meta::identifier_of(member) << "=" << value.[:member:]
            << "\n";
    }
}

int main() {
    print_fields(Point{2, 3});
    print_fields(Point{7, 8});
}
