/*
文件：examples/20_standard_library_modules/20_04_named_library_exports.cpp
示例：使用自定义模块导出的标准库名称
作用：导入 tour_facilities，用它提供的 array、sort 和 cout 排序并输出三个整数。
知识点：
  - 模块只导出显式选择的名称，不会自动提供整个标准库。
  - 用数组指针表示起点和终点，排序覆盖其中的全部元素。
  - 输出字符串还需要找到 operator<<，仅导出 cout 不够。
背景与标准：
对应《A Tour of C++》第 3 版 §A.4；原书第 278—279 页，PDF 第 291—292 页。
教学重点：使用自己命名的库模块，并处理导出声明的查找边界。
*/

import tour_facilities;

// 把 tour 中的输出运算符引到当前作用域，让下面的输出表达式能找到它。
using tour::operator<<;

int main()
{
    tour::array<int, 3> values{3, 1, 2};

    // 这里直接用数组指针遍历，模块就不必另导出内部迭代器所需的运算符。
    // 从 data() 开始，到 data()+size() 之前结束，正好覆盖全部元素。
    tour::sort(values.data(), values.data() + values.size());
    if (values[0] != 1 || values[1] != 2 || values[2] != 3) {
        return 1;
    }

    tour::cout << "custom module: " << values[0] << ' ' << values[1] << ' ' << values[2] << '\n';
}
