#include <iostream>

int main() {
    // 打印编译时展开的文件名，而非运行时目录。
    std::cout << __FILE__ << '\n';
}
