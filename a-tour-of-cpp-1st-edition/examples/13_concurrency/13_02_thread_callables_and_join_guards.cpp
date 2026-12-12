// 对应《A Tour of C++》§13.2（Tasks and threads）；原书第 142 页。
// 函数与函数对象启动线程；用 join 和作用域守卫管理线程及引用生命周期。

#include <functional>
#include <iostream>
#include <string>
#include <thread>

// 守卫借用已有 thread 对象，必须先于它析构；异常离开作用域时也等待任务结束。
class JoinThread {
public:
    explicit JoinThread(std::thread& worker) : worker_{worker} {}
    // joinable 表示尚未连接或分离，不等于任务仍在运行；可连接的 thread 直接析构会 terminate。
    ~JoinThread() { if (worker_.joinable()) worker_.join(); }
    // 禁止复制守卫，避免多个守卫同时承担同一个线程的回收责任。
    JoinThread(const JoinThread&) = delete;
    JoinThread& operator=(const JoinThread&) = delete;
private:
    std::thread& worker_;
};

void greet(std::string& text) { text = "Hello "; }

struct Greeting {
    // 函数对象保存引用，不拥有字符串；const 调用运算符仍可修改被引用的非 const 对象。
    std::string& text;
    void operator()() const { text = "Parallel World!"; }
};

int main()
{
    // 两条线程分别写不同字符串；字符串先构造，在线程和守卫析构后才销毁。
    std::string first;
    std::string second;
    // thread 默认保存参数副本；greet 需要左值引用，因此用 std::ref 包装原字符串。
    std::thread first_worker{greet, std::ref(first)};
    // 立即建立第一个守卫：即使第二条线程构造失败，也能等待并回收第一条线程。
    JoinThread first_guard{first_worker};
    std::thread second_worker{Greeting{second}};
    JoinThread second_guard{second_worker};
    // 线程完成与成功的 join 返回同步：任务写入先行发生（happens-before）于返回后的读取。
    // 两个 join 不规定任务彼此的运行顺序，只保证读取时两项工作均已完成。
    first_worker.join();
    second_worker.join();
    // 统一在主线程输出，避免原书并发输出语句的字符交错。
    std::cout << first << second << '\n';
}
