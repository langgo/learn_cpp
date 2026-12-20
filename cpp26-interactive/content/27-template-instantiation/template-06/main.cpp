#include <iostream>

struct Source {
    using value_type = int;
    template <class U> U read() const {
        return U{7};
    }
};
template <class T> int fetch(const T &source) {
    // 依赖名字先明确语法类别，再在具体实例中验证成员。
    typename T::value_type value = source.template read<int>();
    return value;
}

int main() {
    Source source;
    std::cout << fetch(source) << "\n";
}
