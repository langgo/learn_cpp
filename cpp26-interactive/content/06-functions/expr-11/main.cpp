#include <iostream>

int mark(int value) {
    // 输出让调用顺序可观察，不依赖时间或线程调度。
    std::cout << "mark " << value << "\n";
    return value;
}

int main() {
    int count{1};
    // 这里的逗号是运算符，先加到二，再计算十倍。
    int result = (++count, count * 10);
    std::cout << result << " " << count << "\n";
    // 两条完整表达式明确建立前后关系。
    int first = mark(1);
    int second = mark(2);
    std::cout << first + second << "\n";
}
