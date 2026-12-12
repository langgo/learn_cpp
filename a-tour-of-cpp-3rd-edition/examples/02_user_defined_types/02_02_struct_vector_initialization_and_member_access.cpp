// 对应《A Tour of C++》第 3 版 §2.2，原书第 22–23 页。
// 教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11；教学重点见本节文档。

#include <cassert>
import std;

struct Vector {
    double* elem{};
    int sz{};
};

void vector_init(Vector& value, int size)
{
    // 这个教学用初始化函数只接收尚未拥有数组的结构体，避免覆盖原有所有权。
    if (size <= 0 || value.elem != nullptr) {
        throw std::invalid_argument{"invalid initialization"};
    }
    value.elem = new double[static_cast<unsigned>(size)]{};
    value.sz = size;
}

double read_and_sum(std::istream& input, int size)
{
    Vector value{};
    vector_init(value, size);
    Vector& reference{value};
    Vector* pointer{&value};
    assert(value.sz == reference.sz && reference.sz == pointer->sz);
    double total{0};
    try {
        for (int index{0}; index != value.sz; ++index) {
            if (!(input >> value.elem[index])) {
                throw std::runtime_error{"missing input"};
            }
        }
    } catch (...) {
        // 读取失败时必须释放已分配数组，流启用异常时也一样。
        delete[] value.elem;
        throw;
    }
    for (int index{0}; index != value.sz; ++index) { total += value.elem[index]; }
    delete[] value.elem;
    return total;
}

int main()
{
    std::istringstream input{"1.5 2.5 3"};
    const double total{read_and_sum(input, 3)};
    assert(total > 6.9 && total < 7.1);
    std::cout << "struct sum = " << total << '\n';
    std::istringstream incomplete{"1"};
    try {
        const double unexpected{read_and_sum(incomplete, 2)};
        std::cout << unexpected << '\n';
        return 1;
    } catch (const std::runtime_error&) {
        std::cout << "incomplete input rejected\n";
    }
}
