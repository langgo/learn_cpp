#include <iostream>

#if defined(CPP26_USE_PARTITION_MODULE)
import partition_math;
#else
// 网页分支保持可运行；配套文件验证分区只经主接口导出。
int add(int left, int right) {
    return left + right;
}
#endif

int main() {
    std::cout << add(20, 22) << '\n';
}
