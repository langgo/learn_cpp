// 对应《A Tour of C++》第三版 §8.4，书第 114 页起。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20；主题：可变参数模板。
import std;

template<typename T>
concept Printable = requires(std::ostream& output, const T& value) {
    { output << value } -> std::same_as<std::ostream&>;
};

void print_recursive() {}

template<Printable Head, Printable... Tail>
void print_recursive(const Head& head, const Tail&... tail)
{
    std::cout << head << ' ';
    print_recursive(tail...);
}

template<Printable Head, Printable... Tail>
void print_nonempty(const Head& head, const Tail&... tail)
{
    std::cout << head << ' ';
    // 不生成空参数调用，因此不需要同名的无参重载。
    if constexpr (sizeof...(tail) > 0) print_nonempty(tail...);
}

int main()
{
    print_recursive("first:", 1, 2.2, std::string{"hello"});
    std::cout << '\n';
    print_nonempty("second:", 0.2, 'c', std::string{"yuck!"}, 0, 1, 2);
    std::cout << '\n';
    print_recursive();
}
