// 对应《A Tour of C++》第 3 版 §1.9.2，原书第 18–19 页。
// 教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11；教学重点见本节文档。

#include <cassert>
import std;

int increment_copy(int value)
{
    // 值形参是独立对象；修改它不会改变调用者的原整数。
    return ++value;
}

void increment_reference(int& value) { ++value; }

int main()
{
    int source{7};
    int& reference{source};
    reference = 9;
    assert(source == 9 && &reference == &source);
    int& equal_form = source;
    equal_form = 10;
    // 直接写入未初始化 int 不读取不确定值，是合法的赋值。
    int written_later;
    written_later = 99;
    const int returned{increment_copy(source)};
    assert(source == 10 && returned == 11);
    increment_reference(source);
    std::string text{"old resource"};
    text = "new resource";
    std::cout << "bound value = " << source << ", returned = " << returned << '\n';
    std::cout << "assigned int = " << written_later << ", string = " << text << '\n';
}
