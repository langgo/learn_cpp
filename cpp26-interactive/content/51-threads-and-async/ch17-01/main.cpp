#include <iostream>
#include <thread>

int main() {
    int result{};
    {
        // 退出内层作用域时等待完成，写入结果发生在后续读取之前。
        std::jthread worker([&result] {
            result = 42;
        });
        // 关联状态不等于任务仍在执行；此处不读取工作线程写入的结果。
        std::cout << "associated: " << std::boolalpha << worker.joinable() << "\n";
    }
    std::cout << "completed: " << result << "\n";
}
