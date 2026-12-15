/*
文件：examples/07_templates/07_01_type_parameterized_storage.cpp
示例：类型参数化存储与关联引用类型
作用：用同一 Storage 模板保存整数、字符串和 bool，并读取每种容器的首元素。
知识点：
  - 写 Storage<int> 就保存整数，写 Storage<string> 就保存字符串，存储代码可以共用。
  - 还不知道 T 是什么时，用 typename 标明类型名；返回结果沿用容器自己的 const_reference。
  - vector<bool> 的读取接口不能假定总是返回普通元素引用。
背景与标准：
  对应《A Tour of C++》第三版 §7.1，书第 87 页起。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11；主题：引言。
*/

#include <cassert>

import std;

// T 决定保存哪种元素；换一个 T，就能复用这套存储代码。
template<typename T>
struct Storage {
    std::vector<T> values;

    // 返回类型使用 vector 自己的 const_reference：一般元素返回只读引用，bool 返回值。没有首元素时，at 会抛异常。
    typename std::vector<T>::const_reference first() const { return values.at(0); }
};

int main()
{
    Storage<int> numbers{{4, 8}};

    // Storage<int> 与 Storage<string> 是不同类型，分别实例化相同的类模板定义。
    Storage<std::string> words{{"templates", "types"}};
    Storage<bool> bits{{true, false}};

    // vector<bool> 的 const_reference 是 bool，读取结果按值保存。
    const bool bit = bits.first();

    assert(numbers.first() == 4 && words.first() == "templates" && bit);

    std::cout << numbers.first() << ' ' << words.first() << '\n';
    std::cout << std::boolalpha << "bit=" << bit << '\n';
}
