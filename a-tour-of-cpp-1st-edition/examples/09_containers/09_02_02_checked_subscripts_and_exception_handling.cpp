// 最低标准：C++11
// 对应《A Tour of C++》§9.2.2，原书第 98—99 页。
// 用 at 构成检查式下标，区分异常处理与未定义行为。
#include <cassert>
#include <exception>
#include <iostream>
#include <stdexcept>
#include <vector>

// 这是原书的检查式适配，不是多态继承用途；不能经 vector<T>* 删除 Vec<T>。
template<typename T>
class Vec : public std::vector<T> {
    using Base = std::vector<T>;
public:
    // C++11 继承构造函数沿用 vector 的尺寸、填值、初始化列表等构造方式。
    using Base::Base;
    // typename 标明依赖名字是类型；采用容器自己的下标类型，避免另设 int 接口。
    using Size = typename Base::size_type;
    // 两个重载都用 at 保证检查；const 对象只能获得 const T&，不能通过它改元素。
    // 普通 vector 的 operator[] 不提供这一 C++11 检查保证。
    T& operator[](Size index) { return Base::at(index); }
    const T& operator[](Size index) const { return Base::at(index); }
};

// 函数 try 块提供兜底诊断；意外异常返回失败，不能误报验证成功。
int main()
try {
    Vec<int> values{7, 8};
    const Vec<int>& read_only = values;
    assert(read_only[0] == 7);
    std::cout << "valid: " << read_only[0] << '\n';
    try {
        // size() 是尾后位置，不属于有效下标。
        // 此处先由 at 抛出 out_of_range，赋值不会发生；没有执行未定义的越界访问。
        values[values.size()] = 9;
    }
    // 按 const 引用捕获避免复制异常；捕获后可以继续正常退出。
    // 若异常逃出程序且无人捕获，会调用 terminate，不是容器返回一个任意元素。
    catch (const std::out_of_range&) {
        std::cout << "range error\n";
    }
}
catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 1;
}
catch (...) {
    std::cerr << "unknown exception\n";
    return 1;
}
