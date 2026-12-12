// 对应《A Tour of C++》§5.8，原书第 68 页。
// 来源说明：补充示例：原书编译模型节没有 twice/Score 程序，本代码展示实例化操作要求。
// 学习重点：模板定义可见性与实例化时的操作要求。
// 最低标准：C++11。模板定义位于调用之前，具体操作随实例化检查。
#include <cassert>
#include <iostream>

struct Score {
    int value;
};

// 自定义类型提供自身的加法运算；返回新的 Score，而不是修改两个输入。
Score operator+(Score left, Score right)
{
    return Score{left.value + right.value};
}

// 实例化通常需要可见的完整定义，所以本例把模板体写在调用之前；只给声明无法生成未知实参的实现。
template<typename T>
T twice(const T& value)
{
    // 这条依赖 T 的表达式按具体实参检查；类型不支持加法时，对应调用无法实例化。
    return value + value;
}

int main()
{
    // int 使用内置加法，Score 使用自定义加法；模板根据操作能力复用代码，无需共同基类或虚调用。
    const int number = twice(21);
    const Score score = twice(Score{7});
    // 断言同时核对两个实例的结果，类型不同而算法的加倍意图相同。
    assert(number == 42 && score.value == 14);
    std::cout << "int=" << number << '\n';
    std::cout << "score=" << score.value << '\n';
}
