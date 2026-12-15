/*
文件：examples/02_user_defined_types/02_02_struct_vector_initialization_and_member_access.cpp
示例：公开结构体、成员访问与手工数组管理
作用：读取三个 double 并求和，比较对象、引用和指针如何访问同一成员，再检查输入不足的情况。
知识点：
  - struct 的成员默认公开，使用者要让指针和数组长度保持一致。
  - 引用和指针都使用原对象，不负责释放；使用它们时原对象必须还在。
  - new[] 创建的数组要用 delete[] 释放，读取成功和抛出异常时都不能漏掉。
背景与标准：
  对应《A Tour of C++》第 3 版 §2.2，原书第 22–23 页。
  教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11；教学重点见本节文档。
*/

#include <cassert>

import std;

// 结构体公开数组地址和长度，不会自动释放数组；使用者要负责 delete[]。
struct Vector {
    double* elem{};
    int sz{};
};

// 要求 size > 0 且 value.elem == nullptr，避免覆盖原有数组；原 sz 不参与检查。
// 成功后 value 指向全为零的新数组，由使用者负责释放；失败时 value 不变。
void vector_init(Vector& value, int size)
{
    if (size <= 0 || value.elem != nullptr) {
        throw std::invalid_argument{"invalid initialization"};
    }

    // new 后面的 {} 把所有 double 设为零；结构体销毁不会自动删除这个数组。
    value.elem = new double[static_cast<unsigned>(size)]{};
    value.sz = size;
}

// 从 input 读 size 个 double 并返回和；size 要大于零，读不够就抛出异常。
// 正常返回或抛出异常都会释放数组，但不会把已经读过的输入退回去。
double read_and_sum(std::istream& input, int size)
{
    Vector value{};
    vector_init(value, size);

    // reference 和 pointer 都访问原 value，不创建新数组，也不负责释放。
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
        // 读取失败后先删除数组，再继续抛出异常；流自身抛异常也走这里。
        delete[] value.elem;
        throw;
    }

    for (int index{0}; index != value.sz; ++index) { total += value.elem[index]; }

    // 求和成功也要删除数组，这个 Vector 没有析构函数替使用者做这件事。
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
