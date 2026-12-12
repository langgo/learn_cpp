// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11。
// 对应《A Tour of C++》第三版 §12.2.2，原书第 161—162 页。
#include <cassert>
import std;

// 此教学适配只改变下标访问；不通过基类指针管理其所有权。
template<class T>
struct Vec : std::vector<T> {
    using std::vector<T>::vector;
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
        values[values.size()] = 99;
    } catch (const std::out_of_range&) {
        caught = true;
        std::cout << "range error\n";
    }
    assert(caught && values.size() == 3);
    for (int value : values)
        std::cout << value << '\n';
    return 0;
} catch (const std::out_of_range&) {
    std::cerr << "unhandled range error\n";
    return 1;
} catch (...) {
    std::cerr << "unknown exception\n";
    return 1;
}
