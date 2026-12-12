// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++17。
// 对应《A Tour of C++》第三版 §12.7，原书第 167—168 页。
#include <cassert>
import std;

struct Event {
    std::pmr::vector<int> data;
    explicit Event(std::pmr::memory_resource* resource) : data(512, resource) {}
};

int main()
{
    // 先构造池，后构造使用者；逆序析构保证资源仍存在。
    std::pmr::synchronized_pool_resource pool;
    std::pmr::list<std::shared_ptr<Event>> queue{&pool};
    for (int sequence = 0; sequence < 3; ++sequence) {
        auto event = std::allocate_shared<Event>(
            std::pmr::polymorphic_allocator<Event>{&pool}, &pool);
        event->data[0] = sequence;
        queue.push_back(event);
    }
    assert(queue.get_allocator().resource() == &pool);
    int sum = 0;
    while (!queue.empty()) {
        auto event = queue.front();
        queue.pop_front();
        assert(event->data.size() == 512 && event->data.get_allocator().resource() == &pool);
        sum += event->data[0];
        // 本轮结束后最后一个共享拥有者销毁事件；池可复用存储。
    }
    assert(sum == 3 && queue.empty());
    std::cout << "events=3 elements per event=512 sum=" << sum << '\n';
    std::cout << "queue drained=" << std::boolalpha << queue.empty() << '\n';
}
