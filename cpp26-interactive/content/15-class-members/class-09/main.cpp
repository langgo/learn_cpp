#include <iostream>
#include <memory>
#include <type_traits>

struct Task {
    virtual void run() const = 0;
    virtual ~Task() = 0;
};
// 纯虚析构仍会在派生析构之后执行，必须有定义。
Task::~Task() {
    std::cout << "task destroyed\n";
}
struct PrintTask : Task {
    void run() const override {
        std::cout << "run\n";
    }
    ~PrintTask() override {
        std::cout << "print destroyed\n";
    }
};

int main() {
    std::unique_ptr<Task> task = std::make_unique<PrintTask>();
    task->run();
    std::cout << std::boolalpha << std::is_abstract<Task>::value << "\n";
}
