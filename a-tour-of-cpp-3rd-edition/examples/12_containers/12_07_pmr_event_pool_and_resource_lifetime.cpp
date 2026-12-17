/*
文件：examples/12_containers/12_07_pmr_event_pool_and_resource_lifetime.cpp
示例：共享事件的内存池与资源生命周期
作用：让三个事件、每个事件的 512 个整数和队列都从同一内存池申请空间，取出事件后检查首元素之和为 3。
知识点：
  - polymorphic_allocator 把申请和释放操作交给传入的 memory_resource。
  - allocate_shared 配置共享对象的分配器；内部 vector 还要单独接收资源指针。
  - 容器不负责删除内存资源；容器释放存储之前，资源对象必须还在。
  - synchronized_pool_resource 只保护资源操作，不保护共享队列或事件数据。
背景与标准：
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++17。
  对应《A Tour of C++》第三版 §12.7，原书第 167—168 页。
*/

#include <cassert>

import std;

// Event 负责销毁 data 的元素和归还存储，但不删除资源对象；归还存储时资源必须还在。
struct Event {
    std::pmr::vector<int> data;

    // resource 不能是空指针；内部 vector 用它申请空间，并创建 512 个初值为零的整数。
    explicit Event(std::pmr::memory_resource* resource) : data(512, resource) {}
};

int main()
{
    // 池先创建、最后销毁；队列和事件归还存储时，池仍然存在。
    std::pmr::synchronized_pool_resource pool;
    std::pmr::list<std::shared_ptr<Event>> queue{&pool};
    for (int sequence = 0; sequence < 3; ++sequence) {
        // 第一个参数让共享对象使用 pool；最后的 &pool 传给 Event，让内部 vector 也使用 pool。
        auto event = std::allocate_shared<Event>(
            std::pmr::polymorphic_allocator<Event>{&pool}, &pool);
        event->data[0] = sequence;
        queue.push_back(event);
    }

    assert(queue.get_allocator().resource() == &pool);

    int sum = 0;

    // 池只保护申请和归还空间的操作；这里由一个线程处理队列，不能据此认为队列可以安全地并发修改。
    while (!queue.empty()) {
        auto event = queue.front();
        queue.pop_front();
        assert(event->data.size() == 512 && event->data.get_allocator().resource() == &pool);
        sum += event->data[0];

        // 本轮结束时 event 是最后一个 shared_ptr，它会销毁事件并把存储归还池。
    }

    assert(sum == 3 && queue.empty());

    std::cout << "events=3 elements per event=512 sum=" << sum << '\n';
    std::cout << "queue drained=" << std::boolalpha << queue.empty() << '\n';
}
