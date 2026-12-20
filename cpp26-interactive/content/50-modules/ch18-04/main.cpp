#if defined(CPP26_USE_STD_MODULE)
// 标准模式不能代替模块构建；导入需要匹配的编译器与标准库产物。
import std;
#else
// 当前网页执行路径：标准头文件。
#include <iostream>
#include <vector>
#endif

int main() {
    std::vector<int> values{1, 2, 3};
    std::cout << values.size() << "\n";
}
