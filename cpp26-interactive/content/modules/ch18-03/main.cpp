#include <iostream>

#if defined(CPP26_USE_MODULE)
// 真正导入前必须先构建接口，并让编译器找到匹配的模块产物。
import course_math;
#else
// 当前网页执行路径：单文件补全，不是模块导入。
namespace math {
int twice(int value) {
    return value * 2;
}
}
#endif

int main() {
    std::cout << math::twice(3) << "\n";
}
