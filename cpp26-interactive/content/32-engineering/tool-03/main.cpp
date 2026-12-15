#include <iostream>
#include <vector>
#include <cassert>
#include <cstddef>

#if defined(COURSE_TRACE_LOST_OWNER)
namespace {
int first_value_with_lost_owner(std::size_t count) {
    // 资源泄漏：返回元素值后，释放数组所需的地址已丢失。
    int *values = new int[count]{};
    values[0] = 7;
    return values[0];
}
}
#endif

int main() {
    int count{};
    if (!(std::cin >> count) || count < 1 || count > 100) {
        std::cout << "invalid input\n";
        return 0;
    }
    // 数量之后只接受空白，避免把整数前缀当作完整输入。
    std::cin >> std::ws;
    if (!std::cin.eof() || std::cin.bad()) {
        std::cout << "invalid input\n";
        return 0;
    }
#if defined(COURSE_TRACE_LOST_OWNER)
    const int first = first_value_with_lost_owner(static_cast<std::size_t>(count));
    std::cout << count << " " << first << "\n";
#else
    std::vector<int> values(static_cast<std::size_t>(count));
    values[0] = 7;
    // 断言只核对已经完成的动作，不负责创建或修改元素。
    assert(values[0] == 7);
    std::cout << values.size() << " " << values[0] << "\n";
#endif
}
