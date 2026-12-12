// 对应《A Tour of C++》第 3 版 §A.4；原书第 278—279 页，PDF 第 291—292 页。
// 教学重点：使用自己命名的库模块，并处理导出声明的查找边界。

import tour_facilities;

// using 声明位于 tour 中；引入该重载供表达式的正常查找使用。
using tour::operator<<;

int main()
{
    tour::array<int, 3> values{3, 1, 2};
    // 用原生指针作为迭代器，避免额外导出内部迭代器的关联运算符。
    tour::sort(values.data(), values.data() + values.size());
    if (values[0] != 1 || values[1] != 2 || values[2] != 3) {
        return 1;
    }
    tour::cout << "custom module: " << values[0] << ' ' << values[1] << ' ' << values[2] << '\n';
}
