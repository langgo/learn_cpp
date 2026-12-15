// 接口先构建为模块产物，供导入方查找。
export module course_math;

namespace math {
// 模块内部的计算函数，只由已导出的接口调用。
int double_value(int value) {
    return value * 2;
}
}

// 导入方可以使用这里导出的名字与函数。
export namespace math {
int twice(int value) {
    return double_value(value);
}
}

namespace math {
export template <typename T> T add_two(T value) {
    return value + double_value(1);
}
}
