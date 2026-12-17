/*
文件：examples/19_history_and_compatibility/19_03_02_keyword_renaming_and_typed_c_boundary.cpp
示例：改掉冲突的 C 标识符，再调用 C 链接函数
作用：记录字段使用避开 C++ 关键字的名称；把两个整数的地址和数量传给 legacy_sum，得到 43。
知识点：
  - C 中能用的名字可能是 C++ 关键字，迁移时要改名。
  - 使用 C 链接仍然需要声明函数，并检查参数类型。
  - 指针不带元素数量，调用者必须传入正确长度；函数只读取数组元素，不负责释放。
背景与标准：
  对应《A Tour of C++》第 3 版 §19.3.2（Compatibility Problems）；原书第 269 页。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11；默认按 C++23 验证。
*/

#include <cassert>

import std;

// class 和 private 在 C++ 中是关键字；C 代码若用它们当名字，迁移时要改名。
struct LegacyRecord { int class_id; int private_value; };

// 读取数组的前 count 个元素，不负责释放；count 不能为负，数组必须至少有 count 个元素，且在调用结束前一直有效，每一步的累加和不能超出 int 范围。
extern "C" int legacy_sum(const int* values, int count)
{
    int total = 0;

    for (int i = 0; i < count; ++i) total += values[i];
    return total;
}

int main()
{
    const LegacyRecord record{1, 42};
    const int values[]{record.class_id, record.private_value};

    // 指针本身不带长度；这里传 count=2，告诉函数只读取这两个元素。
    const int result = legacy_sum(values, 2);

    assert(result == 43);

    std::cout << "legacy_sum=" << result << '\n';
}
