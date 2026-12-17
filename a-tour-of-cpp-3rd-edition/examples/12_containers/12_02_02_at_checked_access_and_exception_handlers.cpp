/*
文件：examples/12_containers/12_02_02_at_checked_access_and_exception_handlers.cpp
示例：用 at 检查下标并捕获越界异常
作用：让 Vec 的下标操作调用 at。对三元素序列访问下标 3，捕获越界异常，再确认三个原值还在。
知识点：
  - at 会检查下标；下标不小于 size 时抛出 out_of_range。
  - 非 const 版本可修改元素，const 版本只允许读取元素。
  - 内层 catch 处理越界后继续执行；外层 catch 处理内层未处理的异常。
背景与标准：
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11。
  对应《A Tour of C++》第三版 §12.2.2，原书第 161—162 页。
*/

#include <cassert>

import std;

// 这个教学类只给下标访问加检查；不能通过 vector<T>* 删除 Vec 对象。
template<class T>
struct Vec : std::vector<T> {
    using std::vector<T>::vector;

    // 下标小于 size 才能取得元素；否则抛出 out_of_range，不执行后面的赋值。
    T& operator[](std::size_t index) { return this->at(index); }

    const T& operator[](std::size_t index) const { return this->at(index); }
};

int main()
try {
    Vec<int> values{1, 2, 3};
    const Vec<int>& read_only = values;

    assert(read_only[1] == 2);

    bool caught = false;
    try {
        // 等于 size 的下标在最后一个元素之后；at 先抛异常，所以 99 不会写进容器。
        values[values.size()] = 99;
    } catch (const std::out_of_range&) {
        caught = true;
        std::cout << "range error\n";
    }

    assert(caught && values.size() == 3);

    for (int value : values)
        std::cout << value << '\n';

    return 0;

// 内层 catch 已处理的异常不会到达这里；外层 catch 处理内层未处理的异常。
} catch (const std::out_of_range&) {
    std::cerr << "unhandled range error\n";

    return 1;
} catch (...) {
    std::cerr << "unknown exception\n";

    return 1;
}
