#include <iostream>

#if defined(__cpp_nontype_template_args) && __cpp_nontype_template_args >= 201911L
template <double Factor> double scale(double value) {
    // 比例由尖括号确定，输入仍通过普通函数参数传入。
    return value * Factor;
}
#endif

int main() {
#if defined(__cpp_nontype_template_args) && __cpp_nontype_template_args >= 201911L
    std::cout << scale<1.5>(4.0) << '\n';
    std::cout << scale<0.5>(4.0) << '\n';
#else
    std::cout
        << "floating template arguments unavailable: standard branch not executed\n";
#endif
}
