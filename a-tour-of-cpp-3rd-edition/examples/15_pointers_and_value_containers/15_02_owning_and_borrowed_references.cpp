/*
文件：examples/15_pointers_and_value_containers/15_02_owning_and_borrowed_references.cpp
示例：谁负责删除对象，谁只使用已有对象
作用：借用唯一拥有的整数并修改它，建立容器和字符串视图，再观察共享对象释放后的 weak_ptr 状态。
知识点：
  - unique_ptr 单独负责删除对象；get() 返回的普通指针只用于访问。
  - span 和 string_view 不复制元素，也不负责释放；使用时原数据必须还在。
  - weak_ptr::lock() 成功后得到 shared_ptr，使用它时对象不会被删除；reset() 可以放弃这份删除责任。
背景与标准：
  对应《A Tour of C++》第 3 版 §15.2（Pointers）；书页 196。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20。
*/

#include <cassert>

import std;

int main()
{
    auto owner = std::make_unique<int>(7);

    // get() 不把删除责任交出来；owner 的对象一旦被删除，pointer 和 reference 就不能再访问它。
    int* pointer = owner.get();
    int& reference = *owner;
    reference = 9; // 通过 reference 改的是原整数；删除它仍由 owner 负责。
    std::vector<int> values{1, 2, 3};

    // span 直接使用 vector 的元素；vector 换一块内存后，旧 span 不能继续访问。
    std::span<int> view{values};
    std::string text = "hello";

    // suffix 直接使用 text 中的字符；text 被销毁或更换字符存储后，这段访问可能失效。
    std::string_view suffix{text.data() + 1, text.size() - 1};
    auto shared = std::make_shared<int>(5);
    std::weak_ptr<int> observer = shared; // 即使 weak_ptr 还在，对象也可能已经被删除。
    if (auto locked = observer.lock()) {
        std::cout << "shared=" << *locked << '\n';
    }

    // locked 已在 if 结束时销毁，所以这里 reset() 会放弃最后一份 shared_ptr，并删除对象。
    shared.reset();

    assert(observer.expired() && *pointer == 9 && view.size() == 3);

    std::cout << "borrowed=" << reference << " span=" << view.size()
              << " text=" << suffix << " expired=" << observer.expired() << '\n';

    // 所有普通指针、引用和视图都在原数据还在时使用；不读取已经被删除的对象。
}
