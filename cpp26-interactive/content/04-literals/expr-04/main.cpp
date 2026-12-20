#include <iostream>

int main() {
    const char path[]{R"(C:\notes\draft.txt)"};
    // 自选分隔符可让内容中出现普通的 )" 组合。
    const char message[]{R"tag(first line
    contains )" without ending
    last line)tag"};
    std::cout << path << "\n" << message << "\n";
}
