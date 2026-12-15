#include <iostream>
#include <stack>
#include <string>

int main() {
    std::stack<std::string> pending;
    pending.push("first");
    pending.emplace("second");
    while (!pending.empty()) {
        auto value = pending.top(); // 复制为拥有的字符串，删除栈顶后仍可用。
        pending.pop();
        std::cout << value << "\n";
    }
    std::cout << pending.size() << "\n";
}
