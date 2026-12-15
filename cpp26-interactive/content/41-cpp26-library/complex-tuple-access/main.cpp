#include <complex>
#include <iostream>
#include <tuple>

int main() {
#if __cpp_lib_tuple_like >= 202311L
    std::complex<double> value{2.0, 3.0};
    static_assert(std::tuple_size_v<decltype(value)> == 2);
    auto real_copy = std::get<0>(value);
    // 引用继续观察并修改原实部，普通值只保存本次读取。
    auto &real_ref = std::get<0>(value);
    value.real(8.0);
    real_copy += 1.0;
    real_ref += 2.0;
    std::cout << real_copy << ' ' << value.real() << ' ' << value.imag() << ' '
              << real_ref << '\n';
#else
    // 标准接口未提供时仅报告检测结果。
    std::cout << "complex tuple unavailable\n";
#endif
}
