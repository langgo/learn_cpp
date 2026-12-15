#include <iostream>
#include <version>

#if __has_include(<simd>)
#include <simd>
#endif

int main() {
#if __has_include(<simd>)
    // 标量广播到各通道；数据并行接口不创建工作线程。
    std::simd::vec<int, 4> values(2);
    auto result = values + 3;
    std::cout << result[0] << " " << result.size() << "\n";
// 没有头文件时只运行提示；有头文件仍需核对具体接口支持。
#else
    std::cout << "simd unavailable: standard branch not executed\n";
#endif
}
