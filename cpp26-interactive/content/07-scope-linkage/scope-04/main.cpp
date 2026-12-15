#include <iostream>

extern int limit;
int read_limit();
// 同一源文件中的唯一定义；不是多个翻译单元的模拟。
int limit{12};
int read_limit() {
    return limit;
}

int main() {
    // 此处调用的是前面声明并定义的函数。
    std::cout << "limit: " << read_limit() << "\n";
    limit = 15;
    std::cout << "changed: " << read_limit() << "\n";
}
