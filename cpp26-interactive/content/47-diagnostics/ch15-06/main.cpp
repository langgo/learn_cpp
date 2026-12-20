#include <iostream>
#include <cassert>

int main() {
    int count{};
    // 必要修改独立执行，关闭调试断言也不会丢失。
    ++count;
    // 断言只核对已有状态，不承担普通输入错误处理。
    assert(count == 1);
    std::cout << count << "\n";
}
