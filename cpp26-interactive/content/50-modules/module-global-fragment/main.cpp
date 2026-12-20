#include <iostream>

#if defined(CPP26_USE_WRAPPER_MODULE)
import wrapper;
#else
// 网页分支直接实现行为；真实模块把旧头文件放入全局模块片段。
int run_legacy(int value) {
    return value * 2;
}
#endif

int main() {
    std::cout << run_legacy(3) << '\n';
}
