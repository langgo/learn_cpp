#include <iostream>

namespace settings {
inline int limit{12};
inline void set_limit(int value) {
    limit = value;
}
}

int main() {
    // 单文件观察共享状态；跨文件性质依据 ODR，不由本次输出证明。
    std::cout << "before: " << settings::limit << "\n";
    settings::set_limit(15);
    std::cout << "after: " << settings::limit << "\n";
}
