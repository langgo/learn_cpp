#include <iostream>
#include <version>
#include <new>

#if __has_include(<inplace_vector>)
#include <inplace_vector>
#endif

int main() {
#if defined(__cpp_lib_inplace_vector)
    // 容量写在类型中；默认构造时尚无活跃元素。
    std::inplace_vector<int, 2> values;
    std::cout << values.size() << " " << values.capacity() << "\n";
    values.push_back(7);
    values.push_back(9);
    std::cout << values.size() << " " << values[0] << "\n";
    // 容量已满时追加失败并抛异常，不会自动扩容。
    try {
        values.push_back(11);
    } catch (const std::bad_alloc &) {
        std::cout << "capacity full\n";
    }
// 缺少库实现时只执行提示，容量失败分支没有运行。
#else
    std::cout << "inplace_vector unavailable: standard branch not executed\n";
#endif
}
