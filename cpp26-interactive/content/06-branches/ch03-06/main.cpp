#include <iostream>

int main() {
    int command{2};
    switch (command) {
    case 1:
        std::cout << "start\n";
        break;
    case 2:
        // 匹配第二个标签后，执行会顺着语句继续，直到遇到退出语句。
        std::cout << "stop\n";
        break;
    // 未匹配标签时进入此处；上一分支若未退出，也会执行这里。
    default:
        std::cout << "unknown\n";
    }
}
