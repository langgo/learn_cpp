#include <iostream>

static int local_limit{8};
namespace {
namespace hidden {
int read() {
    return 9;
}
}
}

int main() {
    // 同一翻译单元可以使用这些文件内辅助实体。
    std::cout << "local: " << local_limit << "\n";
    std::cout << "hidden: " << hidden::read() << "\n";
}
