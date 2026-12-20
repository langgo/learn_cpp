#include <iostream>

int main() {
    // 应用是否启用接口由构建系统选择的宏决定。
#ifdef QUOTA_ENABLED
    std::cout << "enabled\n";
#else
    std::cout << "disabled\n";
#endif
}
