#include <iostream>

// 拼接结果仍须形成合法记号，不是运行期创建变量。
#define JOIN(a, b) a##b

int main() {
    int JOIN(value, 1){7};
    std::cout << value1 << "\n";
}
