// 对应《A Tour of C++》第 3 版 §1.4.1，原书第 7–8 页。
// 教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11；教学重点见本节文档。

#include <cassert>
import std;

int main()
{
    double value{2.2};
    int count{7};
    value = value + count;
    // 只有截断后的整数能用 int 表示，浮点到整数转换才有定义。
    count = static_cast<int>(value * count);
    assert(count == 64);
    unsigned bits{0x0f};
    bits &= 0x0a;
    bits |= 0x10;
    bits ^= 0x02;
    assert(bits == 24);
    int calls{0};
    const bool result{false && (++calls > 0)};
    assert(!result && calls == 0);
    // 前缀和后缀形式都会修改对象；此处将多个修改分开表达。
    int step{5};
    step += 3;
    ++step;
    --step;
    step -= 2;
    step *= 3;
    step /= 2;
    step %= 5;
    std::cout << "mixed = " << value << ", truncated = " << count << '\n';
    std::cout << "bits = " << bits << ", remainder = " << 7 % 3 << '\n';
    std::cout << std::boolalpha << "short circuit = " << result
              << ", calls = " << calls << ", step = " << step << '\n';
}
