#include <iostream>

#if defined(CPP26_USE_SEPARATED_MODULE)
import separated;
#else
// 网页单文件分支复现接口行为；真实模块构建使用独立实现单元。
int add(int left, int right) {
    return left + right;
}
#endif

int main() {
    std::cout << add(2, 3) << '\n';
}
