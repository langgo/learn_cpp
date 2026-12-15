#include <iostream>

int main() {
    int count{2};
    // 后置增量的结果是原值，语句完成后 count 已加一。
    int old_value = count++;
    std::cout << old_value << " " << count << "\n";
    // 前置增量先修改对象，表达式表示修改后的对象。
    int new_value = ++count;
    std::cout << new_value << " " << count << "\n";
}
