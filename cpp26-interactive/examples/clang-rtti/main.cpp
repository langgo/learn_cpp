#include "event.hpp"
#include <iostream>

int quota(Event *event) {
    // 动态向下转换读取对象的运行时类型。
    return dynamic_cast<Retry *>(event) ? 19 : 7;
}

int main() {
    Event event;
    Retry retry;
    std::cout << quota(&event) << ' ' << quota(&retry) << '\n';
}
