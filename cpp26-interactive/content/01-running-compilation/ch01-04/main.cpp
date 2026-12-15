#include <iostream>

int main() {
    // 读取本次编译提供的版本数字。
    std::cout << "__cplusplus = " << __cplusplus << "\n";
// 编译前根据标记选择要保留的代码。
#ifdef __cpp_pack_indexing
    std::cout << "pack indexing available\n";
#else
    std::cout << "pack indexing unavailable\n";
#endif
}
