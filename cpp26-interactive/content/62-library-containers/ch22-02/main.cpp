#include <iostream>
#include <version>

#if __has_include(<hive>)
#include <hive>
#endif

int main() {
#if defined(__cpp_lib_hive)
    std::hive<int> values;
    auto kept = values.insert(7);
    auto removed = values.insert(9);
    // 被删元素的位置失效；本例保留元素的原迭代器继续有效。
    values.erase(removed);
    std::cout << *kept << " " << values.size() << "\n";
// 这里未执行容器接口，输出提示不能验证位置稳定性。
#else
    std::cout << "hive unavailable: standard branch not executed\n";
#endif
}
