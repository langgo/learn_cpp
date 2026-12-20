#include <iostream>
#include <stop_token>

int main() {
    std::stop_source source;
    int calls = 0;
    std::cout << calls << " ";
    // 实验只移动这次请求的位置，不重复添加一次请求。
    static_cast<void>(source.request_stop());
    {
        std::stop_callback callback{source.get_token(), [&calls]() noexcept {
                                        ++calls;
                                    }};
        // 本例单线程；先观察构造返回时的调用次数。
        std::cout << calls << " ";
        std::cout << std::boolalpha << source.request_stop() << " ";
    }
    // 注销回调不补调用，calls 的寿命覆盖整个注册区间。
    std::cout << calls << "\n";
}
