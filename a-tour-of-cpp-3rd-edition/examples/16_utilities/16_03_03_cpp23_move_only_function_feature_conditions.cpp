/*
文件：examples/16_utilities/16_03_03_cpp23_move_only_function_feature_conditions.cpp
示例：检查 move_only_function 是否可用，并执行不能复制的 lambda
作用：标准库支持时，将持有唯一整数所有权的闭包装入 move_only_function 并取得 7；否则打印缺少接口的提示。
知识点：
  - C++23 的 move_only_function 可以保存只能移动、不能复制的函数对象。
  - 创建 lambda 时把 unique_ptr 放进内部，删除整数的责任也跟着转进去。
  - 功能宏决定编译哪段代码；打印不支持提示时，没有调用这个标准接口。
背景与标准：
  对应《A Tour of C++》第 3 版 §16.3.3（function）；书页 217。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++23；实际接口另需支持 __cpp_lib_move_only_function 的标准库。
*/

#include <cassert>
#include <version>

import std;

int main()
{
#if defined(__cpp_lib_move_only_function) && __cpp_lib_move_only_function >= 202110L
    // lambda 内部保存 unique_ptr，只能移动，不能复制。
    std::move_only_function<int()> operation{
        [owner = std::make_unique<int>(7)] { return *owner; }};

    // operation 已保存 lambda，可以调用；空 move_only_function 不能调用，C++23 下这样做是未定义行为。
    const int result = operation();

    assert(result == 7);

    std::cout << "move-only result=" << result << '\n';
#else
    std::cout << "std::move_only_function unavailable\n";
#endif
}
