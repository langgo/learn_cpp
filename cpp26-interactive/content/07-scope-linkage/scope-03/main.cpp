#include <iostream>

unsigned initial_count() {
    std::cout << "initialized\n";
    return 40;
}
unsigned next_visit() {
    // 初始化表达式仅在首次成功经过声明时执行。
    static unsigned count{initial_count()};
    return ++count;
}

int main() {
    std::cout << "first call\n";
    std::cout << next_visit() << "\n";
    std::cout << "second call\n";
    std::cout << next_visit() << "\n";
}
