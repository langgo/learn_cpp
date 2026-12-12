// 对应《A Tour of C++》§2.6，原书第 21 页。
// 来源说明：补充示例：原书 Advice 没有 Task 程序，本例组合构造、封装与枚举建议。
// 教学重点：实践原书建议：结构体组合数据、类保护状态、构造函数保证初始化。

#include <cassert>
#include <iostream>
#include <stdexcept>
#include <string>

// 将相关的名字与分数组合在一起；公开聚合便于初始化，数据约束由使用它的 Task 检查。
struct Record {
    std::string name;
    int score;
};

// 用命名状态替代整数编码，并让状态保持独立类型。
enum class Status { pending, complete };

class Task {
public:
    // 参数借用记录，成员 record_ 保存副本；状态直接初始化为 pending，避免状态未初始化。
    explicit Task(const Record& record) : record_{record}, status_{Status::pending}
    {
        // 构造失败时没有完整 Task 对象；已构造的 Record 成员会随异常清理。
        if (record.score < 0) {
            throw std::invalid_argument{"negative score"};
        }
    }

    // 用命名操作修改私有状态，调用者不必知道状态的整数表示或成员布局。
    void finish()
    {
        status_ = Status::complete;
    }

    // 只读查询返回比较结果，不允许调用者通过返回值修改状态。
    bool complete() const
    {
        return status_ == Status::complete;
    }

    // 只读引用避免复制名字；它依赖所属 Task 的寿命，不能在任务销毁后继续使用。
    const std::string& name() const
    {
        return record_.name;
    }

private:
    // 私有成员把表示与公开操作分开，外部不能绕过检查改写记录或状态。
    Record record_;
    Status status_;
};

int main()
{
    // 临时 Record 在构造调用期间有效；Task 复制记录后不依赖该临时对象继续存在。
    Task task{Record{"read chapter", 10}};
    // 先核对构造得到 pending，再核对 finish 将同一对象改成 complete。
    assert(!task.complete());
    task.finish();
    assert(task.complete());
    std::cout << std::boolalpha << task.name() << ": complete = " << task.complete() << '\n';
}
