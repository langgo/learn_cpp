// 对应《A Tour of C++》第 3 版 §15.2（Pointers）；书页 196。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20。。
#include <cassert>
import std;
int main()
{
    auto owner = std::make_unique<int>(7);
    int* pointer = owner.get();
    int& reference = *owner;
    reference = 9; // 借用者可以修改对象，但不负责删除。
    std::vector<int> values{1, 2, 3};
    std::span<int> view{values};
    std::string text = "hello";
    std::string_view suffix{text.data() + 1, text.size() - 1};
    auto shared = std::make_shared<int>(5);
    std::weak_ptr<int> observer = shared; // weak_ptr 不延长对象生命周期。
    if (auto locked = observer.lock()) {
        std::cout << "shared=" << *locked << '\n';
    }
    shared.reset();
    assert(observer.expired() && *pointer == 9 && view.size() == 3);
    std::cout << "borrowed=" << reference << " span=" << view.size()
              << " text=" << suffix << " expired=" << observer.expired() << '\n';
    // 所有借用都在其对象仍存活时使用；此处不演示悬空访问。
}
