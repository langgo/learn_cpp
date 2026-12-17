/*
文件：examples/19_history_and_compatibility/19_05_modern_cpp_ownership_and_explicit_enum_values.cpp
示例：让容器保存数据，再显式转换枚举数值
作用：vector 保存 1、2、3，span 把这些元素交给求和函数得到 6；把已知数值 1 转成 read 模式，再输出其整数值。
知识点：
  - vector 和 string 负责保存并释放数据，span 只使用已有元素。
  - C++11 的 enum class 不能自动转成整数，需要显式转换。
  - static_cast 不检查数值是不是业务允许的枚举项，这个检查仍由调用者完成。
背景与标准：
  对应《A Tour of C++》第 3 版 §19.5（Advice）；原书第 274 页。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20；默认按 C++23 验证。
*/

#include <cassert>

import std;

// 写出 read=1、write=2，便于与外部数值对应；名称仍要写 Mode::read 或 Mode::write。
enum class Mode { read = 1, write = 2 };

// 只读原来的元素，不负责释放；调用结束前元素必须还在，不能被其他线程修改，每一步的和不能超出 int 范围。
int total(std::span<const int> values)
{
    int result = 0;
    for (int value : values) result += value;
    return result;
}

int main()
{
    const std::vector<int> values{1, 2, 3};
    const std::string label = "modern";
    const Mode mode = static_cast<Mode>(1); // 本例知道 1 是 read；static_cast 不会检查任意数值是不是业务允许的枚举项。

    // total 直接读取 values 的元素，不做修改；调用期间容器一直存在，元素存储也没有改变。
    const int sum = total(values);

    assert(mode == Mode::read && sum == 6);

    std::cout << label << " sum=" << sum << " mode=" << static_cast<int>(mode) << '\n';
}
